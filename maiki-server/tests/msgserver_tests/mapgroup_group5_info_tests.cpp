#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "GameMap.h"
#include "MsgMapInfo.h"
#include "MsgMagicInfo.h"
#include "MsgCallPetInfo.h"
#include "MsgTeamMember.h"
#include "MsgBout.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(TeamMemberInfo) == 0x3C && offsetof(TeamMemberInfo, id) == 0x10 && offsetof(TeamMemberInfo, dwLookFace) == 0x14
		&& offsetof(TeamMemberInfo, usMaxHp) == 0x18 && offsetof(TeamMemberInfo, usHp) == 0x1A && offsetof(TeamMemberInfo, usProfession) == 0x1C
		&& offsetof(TeamMemberInfo, usLevel) == 0x1E, "");
static_assert(offsetof(TeamMemberInfo, szSynName) == 0x20 && offsetof(TeamMemberInfo, ucNobilityRank) == 0x30 && offsetof(TeamMemberInfo, dwJoinTeamTime) == 0x34
		&& offsetof(TeamMemberInfo, usMana) == 0x38 && offsetof(TeamMemberInfo, usMaxMana) == 0x3A, "");
#ifdef	NDEBUG
static_assert(sizeof(CMsgMapInfo::MSG_Info) == 0x0C && offsetof(CMsgMapInfo::MSG_Info, idDoc) == 4 && offsetof(CMsgMapInfo::MSG_Info, dwType) == 8, "");
static_assert(sizeof(CMsgMagicInfo::MSG_Info) == 0x0C && offsetof(CMsgMagicInfo::MSG_Info, dwExp) == 4 && offsetof(CMsgMagicInfo::MSG_Info, usType) == 8
		&& offsetof(CMsgMagicInfo::MSG_Info, usLevel) == 0x0A, "");
static_assert(sizeof(CMsgCallPetInfo::MSG_Info) == 0x14 && offsetof(CMsgCallPetInfo::MSG_Info, dwLookFace) == 4 && offsetof(CMsgCallPetInfo::MSG_Info, nAIType) == 8
		&& offsetof(CMsgCallPetInfo::MSG_Info, usPosX) == 0x0C && offsetof(CMsgCallPetInfo::MSG_Info, usPosY) == 0x0E && offsetof(CMsgCallPetInfo::MSG_Info, idItem) == 0x10, "");
static_assert(offsetof(CMsgTeamMember::MSG_Info, ucAmount) == 1 && offsetof(CMsgTeamMember::MSG_Info, setMember) == 4, "");
static_assert(sizeof(CMsgBout::MSG_Info) == 0x1C && offsetof(CMsgBout::MSG_Info, idBeInviter) == 4 && offsetof(CMsgBout::MSG_Info, ucAction) == 8
		&& offsetof(CMsgBout::MSG_Info, nPos00X) == 0x0C && offsetof(CMsgBout::MSG_Info, nPos00Y) == 0x10 && offsetof(CMsgBout::MSG_Info, nPos11X) == 0x14
		&& offsetof(CMsgBout::MSG_Info, nPos11Y) == 0x18, "");
static_assert(offsetof(CMsgMapInfo, m_pInfo) == 0x41C && offsetof(CMsgMagicInfo, m_pInfo) == 0x41C && offsetof(CMsgCallPetInfo, m_pInfo) == 0x41C
		&& offsetof(CMsgTeamMember, m_pInfo) == 0x41C && offsetof(CMsgBout, m_pInfo) == 0x41C, "");
static_assert(sizeof(CMsgMapInfo) == 0x420 && sizeof(CMsgMagicInfo) == 0x420 && sizeof(CMsgCallPetInfo) == 0x420 && sizeof(CMsgTeamMember) == 0x420
		&& sizeof(CMsgBout) == 0x420, "");
#endif
static_assert(std::is_same<decltype(((CMsgMapInfo*)0)->Create((CGameMap*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgTeamMember*)0)->Create(3)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgTeamMember*)0)->Append((CUser*)0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgBout*)0)->Create((OBJID)1, (OBJID)2, (UCHAR)BOUT_MSG_INVITE)), bool>::value, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }
static const char*	WireStr(CNetMsg& msg, int nWire)	{ return msg.GetBuf() + nWire - 4; }

TEST_CLASS(MapGroupGroup5InfoTests)
{
public:
	TEST_METHOD(MagicInfoBuildsClientBytes)
	{
		CMsgMagicInfo msg;
		Assert::IsTrue(msg.Create(1000123, 1001, 3, 456789) == TRUE);
		Assert::AreEqual((OBJID)_MSG_MAGICINFO, msg.GetType());
		Assert::AreEqual((OBJID)1103, msg.GetType());
		Assert::AreEqual(0x10, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)1000123, WireDword(msg, 4));
		Assert::AreEqual((DWORD)456789, WireDword(msg, 8));
		Assert::AreEqual((WORD)1001, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)3, WireWord(msg, 0x0E));
	}

	TEST_METHOD(CallPetInfoBuildsClientBytes)
	{
		CMsgCallPetInfo msg;
		Assert::IsTrue(msg.Create(2000001, 0x12345, 7, 311, 222, 901) == TRUE);
		Assert::AreEqual((OBJID)_MSG_PETINFO, msg.GetType());
		Assert::AreEqual((OBJID)2035, msg.GetType());
		Assert::AreEqual(0x18, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2000001, WireDword(msg, 4));
		Assert::AreEqual((DWORD)0x12345, WireDword(msg, 8));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)311, WireWord(msg, 0x10));
		Assert::AreEqual((WORD)222, WireWord(msg, 0x12));
		Assert::AreEqual((DWORD)901, WireDword(msg, 0x14));
		CMsgCallPetInfo msg2;
		Assert::IsTrue(msg2.Create(2000002, 1, 2, 3, 4) == TRUE);
		Assert::AreEqual((DWORD)ID_NONE, WireDword(msg2, 0x14));
	}

	TEST_METHOD(CallPetInfoAndTeamMemberParsesCopyWithoutTypeCheck)
	{
		char buf[0x18];
		memset(buf, 0, sizeof(buf));
		buf[0] = 0x2A;
		CMsgCallPetInfo pet;
		Assert::IsTrue(pet.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((char)0x2A, pet.GetBuf()[0]);
		Assert::IsTrue(pet.Create((char*)NULL, (DWORD)0) == FALSE);
		CMsgTeamMember team;
		Assert::IsTrue(team.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((char)0x2A, team.GetBuf()[0]);
		Assert::IsTrue(team.Create((char*)NULL, (DWORD)0) == FALSE);
	}

	TEST_METHOD(MapInfoAndMagicInfoParsesCheckTheType)
	{
		CMsgMagicInfo src;
		Assert::IsTrue(src.Create(1, 1001, 1, 0) == TRUE);
		CMsgMagicInfo dst;
		Assert::IsTrue(dst.Create(src.GetBuf(), src.GetSize()) == FALSE);
		Assert::IsTrue(dst.Create((char*)NULL, (DWORD)0) == FALSE);
		CMsgMapInfo map;
		Assert::IsTrue(map.Create(src.GetBuf(), src.GetSize()) == FALSE);
		Assert::IsTrue(map.Create((char*)NULL, (DWORD)0) == FALSE);
	}

	TEST_METHOD(TeamMemberCreateBuildsOneClientEntry)
	{
		TeamMemberInfo info;
		memset(&info, 0, sizeof(info));
		strcpy(info.szName, "Member");
		info.id = 1000777; info.dwLookFace = 1230045; info.usMaxHp = 900; info.usHp = 456; info.usProfession = 21; info.usLevel = 77;
		strcpy(info.szSynName, "Guild"); info.ucNobilityRank = 3; info.dwJoinTeamTime = 0x12345678; info.usMana = 120; info.usMaxMana = 300;
		CMsgTeamMember msg;
		Assert::IsTrue(msg.Create(_MSG_TEAMMEMBER_GETMEMBER, info) == TRUE);
		Assert::AreEqual((OBJID)_MSG_TEAMMEMBER, msg.GetType());
		Assert::AreEqual((OBJID)1026, msg.GetType());
		Assert::AreEqual(8 + 60, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)2, WireByte(msg, 4));
		Assert::AreEqual((BYTE)1, WireByte(msg, 5));
		Assert::AreEqual("Member", WireStr(msg, 8));
		Assert::AreEqual((DWORD)1000777, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)1230045, WireDword(msg, 0x1C));
		Assert::AreEqual((WORD)900, WireWord(msg, 0x20));
		Assert::AreEqual((WORD)456, WireWord(msg, 0x22));
		Assert::AreEqual((WORD)21, WireWord(msg, 0x24));
		Assert::AreEqual((WORD)77, WireWord(msg, 0x26));
		Assert::AreEqual("Guild", WireStr(msg, 0x28));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x38));
		Assert::AreEqual((DWORD)0x12345678, WireDword(msg, 0x3C));
		Assert::AreEqual((WORD)120, WireWord(msg, 0x40));
		Assert::AreEqual((WORD)300, WireWord(msg, 0x42));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x44));
	}

	TEST_METHOD(TeamMemberCreateHeadHasNoEntry)
	{
		CMsgTeamMember msg;
		Assert::IsTrue(msg.Create(_MSG_TEAMMEMBER_BY_QUERY) == TRUE);
		Assert::AreEqual((OBJID)1026, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)3, WireByte(msg, 4));
		Assert::AreEqual((BYTE)0, WireByte(msg, 5));
	}
};
