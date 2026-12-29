#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "I_Role.h"
#include "MsgTeamMemberInfo.h"
#include "MsgTeamPos.h"
#include "MsgEffectInfo.h"
#include "MsgMagicIntone.h"
#include "MsgAI_Player.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgTeamMemberInfoLayout : CMsgTeamMemberInfo { typedef CMsgTeamMemberInfo::MSG_Info INFO; using CMsgTeamMemberInfo::m_pInfo; };
struct CMsgTeamPosLayout : CMsgTeamPos { typedef CMsgTeamPos::MSG_Info INFO; using CMsgTeamPos::m_pInfo; };
struct CMsgEffectInfoLayout : CMsgEffectInfo { typedef CMsgEffectInfo::MSG_Info INFO; using CMsgEffectInfo::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
struct CMsgMagicIntoneLayout : CMsgMagicIntone { typedef CMsgMagicIntone::MSG_Info INFO; using CMsgMagicIntone::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
struct CMsgAI_PlayerLayout : CMsgAI_Player { typedef CMsgAI_Player::MSG_Info INFO; using CMsgAI_Player::m_pInfo; };

#ifdef	NDEBUG
static_assert(sizeof(CMsgTeamMemberInfoLayout::INFO) == 0x10 && offsetof(CMsgTeamMemberInfoLayout::INFO, id) == 4
		&& offsetof(CMsgTeamMemberInfoLayout::INFO, dwData) == 8 && offsetof(CMsgTeamMemberInfoLayout::INFO, ucData2) == 0x0C
		&& offsetof(CMsgTeamMemberInfoLayout::INFO, dwData2) == 0x0C, "");
static_assert(sizeof(TeamPosInfo) == 8 && offsetof(TeamPosInfo, usPosX) == 4 && offsetof(TeamPosInfo, usPosY) == 6
		&& offsetof(CMsgTeamPosLayout::INFO, setTeamPos) == 4, "");
static_assert(sizeof(CMsgEffectInfoLayout::INFO) == 0x1C && offsetof(CMsgEffectInfoLayout::INFO, dwSecs) == 4
		&& offsetof(CMsgEffectInfoLayout::INFO, dwData) == 8 && offsetof(CMsgEffectInfoLayout::INFO, dwEffect) == 0x0C, "");
static_assert(sizeof(EudemonPos_ST) == 8 && sizeof(CMsgMagicIntoneLayout::INFO) == 0x18 && offsetof(CMsgMagicIntoneLayout::INFO, usPosX) == 4
		&& offsetof(CMsgMagicIntoneLayout::INFO, usType) == 8 && offsetof(CMsgMagicIntoneLayout::INFO, ucAction) == 0x0C
		&& offsetof(CMsgMagicIntoneLayout::INFO, ucDir) == 0x0D && offsetof(CMsgMagicIntoneLayout::INFO, ucAmount) == 0x0E
		&& offsetof(CMsgMagicIntoneLayout::INFO, setEudemon) == 0x10, "");
static_assert(offsetof(CMsgAI_PlayerLayout::INFO, idOwner) == 4 && offsetof(CMsgAI_PlayerLayout::INFO, setEffect) == 8
		&& offsetof(CMsgAI_PlayerLayout::INFO, dwLookFace) == 0x18 && offsetof(CMsgAI_PlayerLayout::INFO, usPosX) == 0x1C
		&& offsetof(CMsgAI_PlayerLayout::INFO, usPosY) == 0x1E && offsetof(CMsgAI_PlayerLayout::INFO, ucDir) == 0x20
		&& offsetof(CMsgAI_PlayerLayout::INFO, ucPose) == 0x21 && offsetof(CMsgAI_PlayerLayout::INFO, idMap) == 0x24
		&& offsetof(CMsgAI_PlayerLayout::INFO, szBuf) == 0x28 && sizeof(CMsgAI_PlayerLayout::INFO) == 0x2C, "");
static_assert(sizeof(CMsgTeamMemberInfo) == 0x420 && sizeof(CMsgTeamPos) == 0x420 && sizeof(CMsgEffectInfo) == 0x420
		&& sizeof(CMsgMagicIntone) == 0x420 && sizeof(CMsgAI_Player) == 0x42C && offsetof(CMsgTeamPosLayout, m_pInfo) == 0x41C, "");
#endif
static_assert(std::is_same<decltype(((CMsgTeamPos*)0)->Append(1, 2, 3)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgAI_Player*)0)->Create((IRole*)0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgEffectInfo*)0)->Create((OBJID)1, (const DWORD*)0, (DWORD)0, (DWORD)0)), BOOL>::value, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

class CFakeRole : public IRole
{
public:
	CFakeRole() {}
	virtual OBJID	GetID()						{ return 3000017; }
	virtual LPCTSTR	GetName()					{ return "Synthetic"; }
	virtual DWORD	GetLookFace()				{ return 0x00012345; }
	virtual int		GetPosX()					{ return 50; }
	virtual int		GetPosY()					{ return 60; }
	virtual int		GetDir()					{ return 3; }
	virtual DWORD*	GetEffect(DWORD* pEffect)	{ pEffect[0] = 0x11; pEffect[1] = 0x22; pEffect[2] = 0x33; pEffect[3] = 0x80000000; return pEffect; }
	virtual int		GetPose()					{ return 100; }
	virtual CGameMap*	GetMap()				{ return NULL; }
	virtual CUser*	QueryOwnerUser()			{ return NULL; }
};

TEST_CLASS(MapGroupGroup5TeamTests)
{
public:
	TEST_METHOD(TeamMemberInfoBuildsClientBytes)
	{
		CMsgTeamMemberInfo msg;
		Assert::IsTrue(msg.Create(TEAMMEMBERINFO_MEMBERAMOUNT, 1000201, 3) == TRUE);
		Assert::AreEqual((OBJID)1122, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)TEAMMEMBERINFO_MEMBERAMOUNT, WireWord(msg, 4));
		Assert::AreEqual((WORD)0, WireWord(msg, 6));
		Assert::AreEqual((DWORD)1000201, WireDword(msg, 8));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x0C));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x10));
		Assert::IsTrue(msg.Create(TEAMMEMBERINFO_TEAMMAGIC, 1000202, 4001, (UCHAR)7) == TRUE);
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)TEAMMEMBERINFO_TEAMMAGIC, WireWord(msg, 4));
		Assert::AreEqual((DWORD)1000202, WireDword(msg, 8));
		Assert::AreEqual((DWORD)4001, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x10));
		Assert::IsTrue(msg.Create(TEAMMEMBERINFO_TEAMSHAREEXP, 1000203, 99) == TRUE);
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x10));
	}

	TEST_METHOD(TeamPosCreateAndAppendBuildClientBytes)
	{
		CMsgTeamPos msg;
		Assert::IsTrue(msg.Create() == TRUE);
		Assert::AreEqual((OBJID)1125, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::AreEqual((WORD)0, WireWord(msg, 4));
		Assert::IsTrue(msg.Append(1000301, 101, 201) == TRUE);
		Assert::IsTrue(msg.Append(1000302, 102, 202) == TRUE);
		Assert::IsTrue(msg.Append(1000303, 103, 203) == TRUE);
		Assert::IsTrue(msg.Append(1000304, 104, 204) == TRUE);
		Assert::AreEqual(8 + 8*4, msg.GetSize() + 4);
		Assert::AreEqual((WORD)4, WireWord(msg, 4));
		Assert::AreEqual((DWORD)1000301, WireDword(msg, 8));
		Assert::AreEqual((WORD)101, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)201, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)1000304, WireDword(msg, 8 + 8*3));
		Assert::AreEqual((WORD)104, WireWord(msg, 0x0C + 8*3));
		Assert::AreEqual((WORD)204, WireWord(msg, 0x0E + 8*3));
	}

	TEST_METHOD(TeamPosParseCopiesWithoutTypeCheck)
	{
		CMsgTeamPos src;
		Assert::IsTrue(src.Create() == TRUE);
		Assert::IsTrue(src.Append(1000305, 7, 8) == TRUE);
		CMsgTeamPos dst;
		Assert::IsTrue(dst.Create((char*)NULL, (DWORD)0) == FALSE);
		Assert::IsTrue(dst.Create(src.GetBuf(), (DWORD)src.GetSize()) == TRUE);
		Assert::AreEqual((OBJID)_MSG_NONE, dst.GetType());
		Assert::AreEqual(0, dst.GetSize());
		Assert::AreEqual(0, memcmp(src.GetBuf(), dst.GetBuf(), src.GetSize()));
	}

	TEST_METHOD(MagicIntoneCreateAndAppendBuildClientBytes)
	{
		CMsgMagicIntone msg;
		Assert::IsTrue(msg.Create(1000401, 1, 6001, 3, 111, 222, 5) == TRUE);
		Assert::AreEqual((OBJID)1115, msg.GetType());
		Assert::AreEqual(0x1C, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)1000401, WireDword(msg, 4));
		Assert::AreEqual((WORD)111, WireWord(msg, 8));
		Assert::AreEqual((WORD)222, WireWord(msg, 0x0A));
		Assert::AreEqual((WORD)6001, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)3, WireWord(msg, 0x0E));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x10));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x11));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x12));
		EudemonPos_ST info0 = { 2000000501, 0, 0 };
		EudemonPos_ST info1 = { 2000000502, 33, 44 };
		Assert::IsTrue(msg.Append(info0) == TRUE);
		Assert::IsTrue(msg.Append(info1) == TRUE);
		Assert::AreEqual(0x1C + 16, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x12));
		Assert::AreEqual((DWORD)2000000501, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)2000000502, WireDword(msg, 0x14 + 8));
		Assert::AreEqual((WORD)33, WireWord(msg, 0x18 + 8));
		Assert::AreEqual((WORD)44, WireWord(msg, 0x1A + 8));
	}

	TEST_METHOD(MagicIntoneAndEffectInfoParseCheckTheType)
	{
		char buf[0x18] = { 0 };
		CMsgMagicIntoneLayout intone;
		Assert::IsTrue(intone.Create(buf, sizeof(buf)) == FALSE);
		intone.SetType(1115);
		Assert::IsTrue(intone.Create(buf, sizeof(buf)) == TRUE);
		Assert::IsTrue(intone.Create((char*)NULL, (DWORD)0) == FALSE);
		CMsgEffectInfoLayout effect;
		Assert::IsTrue(effect.Create(buf, 0x10) == FALSE);
		effect.SetType(1127);
		Assert::IsTrue(effect.Create(buf, 0x10) == TRUE);
		effect.SetType(1126);
		Assert::IsTrue(effect.Create(buf, 0x10) == FALSE);
	}

	TEST_METHOD(EffectInfoCreateBuilds2008Bytes)
	{
		DWORD setEffect[4] = { 0x11, 0x22, 0x33, 0x80000000 };
		CMsgEffectInfo msg;
		Assert::IsTrue(msg.Create((OBJID)3000017, setEffect, (DWORD)600, (DWORD)7) == TRUE);
		Assert::AreEqual((OBJID)1127, msg.GetType());
		Assert::AreEqual(0x20, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)3000017, WireDword(msg, 4));
		Assert::AreEqual((DWORD)600, WireDword(msg, 8));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0x11, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)0x22, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0x33, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)0x80000000, WireDword(msg, 0x1C));
	}

	TEST_METHOD(AI_PlayerBuildsTheNpcServersLayout)
	{
		CFakeRole role;
		CMsgAI_Player msg;
		Assert::IsTrue(msg.Create(&role));
		Assert::AreEqual((OBJID)20004, msg.GetType());
		Assert::AreEqual(0x2B + 1 + 1 + 9, msg.GetSize());
		Assert::AreEqual((DWORD)3000017, WireDword(msg, 4 + 0));
		Assert::AreEqual((DWORD)0, WireDword(msg, 4 + 4));
		Assert::AreEqual((DWORD)0x11, WireDword(msg, 4 + 8));
		Assert::AreEqual((DWORD)0x22, WireDword(msg, 4 + 0x0C));
		Assert::AreEqual((DWORD)0x33, WireDword(msg, 4 + 0x10));
		Assert::AreEqual((DWORD)0x80000000, WireDword(msg, 4 + 0x14));
		Assert::AreEqual((DWORD)0x00012345, WireDword(msg, 4 + 0x18));
		Assert::AreEqual((WORD)50, WireWord(msg, 4 + 0x1C));
		Assert::AreEqual((WORD)60, WireWord(msg, 4 + 0x1E));
		Assert::AreEqual((BYTE)3, WireByte(msg, 4 + 0x20));
		Assert::AreEqual((BYTE)100, WireByte(msg, 4 + 0x21));
		Assert::AreEqual((DWORD)0, WireDword(msg, 4 + 0x24));
		Assert::AreEqual((BYTE)1, WireByte(msg, 4 + 0x28));
		Assert::AreEqual((BYTE)9, WireByte(msg, 4 + 0x29));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x2A, "Synthetic", 9));
		Assert::IsTrue(msg.Create((char*)NULL, (DWORD)0) == FALSE);
		Assert::IsTrue(msg.Create(msg.GetBuf(), (DWORD)msg.GetSize()) == FALSE);
	}
};
