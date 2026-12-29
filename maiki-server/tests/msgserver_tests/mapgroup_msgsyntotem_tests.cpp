#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgSynProfferAttrib.h"
#include "MsgSynTotemList.h"
#include "MsgTotemPreview.h"
#include "MsgMagicFieldList.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgSynProfferAttribLayout : CMsgSynProfferAttrib { typedef CMsgSynProfferAttrib::MSG_Info INFO; using CMsgSynProfferAttrib::m_pInfo; };
struct CMsgSynTotemListLayout : CMsgSynTotemList { typedef CMsgSynTotemList::MSG_Info INFO; using CMsgSynTotemList::m_pInfo; };
struct CMsgTotemPreviewLayout : CMsgTotemPreview { typedef CMsgTotemPreview::MSG_Info INFO; using CMsgTotemPreview::m_pInfo; };
struct CMsgMagicFieldListLayout : CMsgMagicFieldList { typedef CMsgMagicFieldList::MSG_Info INFO; using CMsgMagicFieldList::m_pInfo; };

typedef CMsgSynProfferAttribLayout::INFO	P1;
static_assert(offsetof(P1, idUser) == 0 && offsetof(P1, dwAmount) == 4 && offsetof(P1, setAttrib) == 8 && sizeof(P1) == 0x10, "");
static_assert(offsetof(ST_SYNPROFFERATTRIB, dwData) == 4 && sizeof(ST_SYNPROFFERATTRIB) == 8, "");
static_assert(sizeof(CMsgSynProfferAttrib) == 0x420 && offsetof(CMsgSynProfferAttribLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_SYNPROFFERATTRIB == 2056 && SYN_PROFFER_NONE == 0 && SYN_PROFFER_TOTAL == 1 && SYN_PROFFER_EXPLOIT == 2
		&& SYN_PROFFER_MONEY == 3 && SYN_PROFFER_TRAIN == 4 && SYN_PROFFER_EUDEMON == 5 && SYN_PROFFER_EMONEY == 6
		&& SYN_PROFFER_REDFLOWER == 7 && SYN_PROFFER_WHITEFLOWER == 8, "");
typedef CMsgSynTotemListLayout::INFO	T1;
static_assert(offsetof(T1, usListType) == 0 && offsetof(T1, nData) == 4 && offsetof(T1, nPgAmount) == 8 && offsetof(T1, usData) == 0x0C
		&& offsetof(T1, sAmount) == 0x0E && offsetof(T1, nData2) == 0x10 && offsetof(T1, idSyn) == 0x14 && offsetof(T1, setMember) == 0x18
		&& offsetof(T1, setBattle) == 0x18 && sizeof(T1) == 0x58, "");
static_assert(offsetof(TOTEM_MEMBER_INFO, nRank) == 4 && offsetof(TOTEM_MEMBER_INFO, nPoint) == 8 && offsetof(TOTEM_MEMBER_INFO, infoMember) == 0x0C
		&& offsetof(TOTEM_MEMBER_INFO, infoMember.nStar) == 0x18 && offsetof(TOTEM_MEMBER_INFO, infoMember.szEudName) == 0x20
		&& offsetof(TOTEM_MEMBER_INFO, infoMember.szUserName) == 0x30 && sizeof(TOTEM_MEMBER_INFO) == 0x40, "");
static_assert(offsetof(TOTEM_BATTLE_INFO, nTypeID) == 4 && offsetof(TOTEM_BATTLE_INFO, dwBattle) == 8 && offsetof(TOTEM_BATTLE_INFO, dwStar) == 0x0C
		&& offsetof(TOTEM_BATTLE_INFO, nBattleAdd) == 0x10 && offsetof(TOTEM_BATTLE_INFO, dwTimeLimit) == 0x14
		&& offsetof(TOTEM_BATTLE_INFO, bEnable) == 0x18 && sizeof(TOTEM_BATTLE_INFO) == 0x1C, "");
static_assert(sizeof(CMsgSynTotemList) == 0x420 && offsetof(CMsgSynTotemListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_SYNTOTEMLIST == 2057 && TOTEM_LIST_MEMBER == 0 && TOTEM_LIST_BATTLE == 1, "");
typedef CMsgTotemPreviewLayout::INFO	V1;
static_assert(offsetof(V1, usAction) == 0 && offsetof(V1, usQuery) == 2 && offsetof(V1, info) == 4 && sizeof(V1) == 0x20, "");
static_assert(sizeof(TOTEM_PREVIEW_INFO) == 0x1C, "");
static_assert(sizeof(CMsgTotemPreview) == 0x420 && offsetof(CMsgTotemPreviewLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_TOTEMPREVIEW == 2058 && TOTEMPREVIEW_QUERY == 1, "");
typedef CMsgMagicFieldListLayout::INFO	M1;
static_assert(offsetof(M1, btAction) == 0 && offsetof(M1, sAmount) == 2 && offsetof(M1, setInfo) == 4 && sizeof(M1) == 4 + 0x48, "");
static_assert(offsetof(MK_MAGICFIELD_INFO, idField) == 4 && offsetof(MK_MAGICFIELD_INFO, usMagicType) == 0x0A && offsetof(MK_MAGICFIELD_INFO, nSecs) == 0x1C
		&& offsetof(MK_MAGICFIELD_INFO, szOwnerName) == 0x28 && offsetof(MK_MAGICFIELD_INFO, szGroupName) == 0x38 && sizeof(MK_MAGICFIELD_INFO) == 0x48, "");
static_assert(sizeof(CMsgMagicFieldList) == 0x420 && offsetof(CMsgMagicFieldListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_MAGICFIELDLIST == 2063 && actionMgcFieldNone == 0 && actionMgcFieldNew == 1 && actionMgcFieldAdd == 2 && actionMgcFieldDel == 3, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgSynTotemTests)
{
public:
	TEST_METHOD(SynProfferAttribBuildsTheFrameClientReads)
	{
		CMsgSynProfferAttrib msg;
		Assert::IsTrue(msg.Create(0x1000AB, SYN_PROFFER_MONEY, 1234) != FALSE);
		Assert::AreEqual((OBJID)2056, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x1000AB, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x08));
		Assert::AreEqual((WORD)3, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)1234, WireDword(msg, 0x10));
		Assert::IsTrue(msg.Append(SYN_PROFFER_REDFLOWER, 99) != FALSE);
		Assert::AreEqual(0x1C, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x08));
		Assert::AreEqual((WORD)7, WireWord(msg, 0x14));
		Assert::AreEqual((DWORD)99, WireDword(msg, 0x18));
		Assert::IsFalse(msg.Append(SYN_PROFFER_NONE, 1) != FALSE);
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x08));
	}

	TEST_METHOD(SynTotemListMemberPageBuildsTheFrameClientReads)
	{
		CMsgSynTotemList msg;
		Assert::IsTrue(msg.Create(2, 3, 0, TOTEM_LIST_MEMBER, 0x2711, 17));
		Assert::AreEqual((OBJID)2057, msg.GetType());
		Assert::AreEqual(0x1C, msg.GetSize() + 4);
		Assert::AreEqual((WORD)0, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)17, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0x2711, WireDword(msg, 0x18));

		TOTEM_MEMBER_INFO info;
		memset(&info, 0, sizeof(info));
		info.nPos = 6; info.nRank = 41; info.nPoint = 0;
		info.infoMember.nStar = 1250;
		strcpy(info.infoMember.szEudName, "eud");
		strcpy(info.infoMember.szUserName, "owner");
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x1C + 0x40, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x12));
		Assert::AreEqual((DWORD)6, WireDword(msg, 0x1C));
		Assert::AreEqual((DWORD)41, WireDword(msg, 0x20));
		Assert::AreEqual((DWORD)1250, WireDword(msg, 0x1C + 0x18));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x18 + 0x20, "eud"));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x18 + 0x30, "owner"));
	}

	TEST_METHOD(SynTotemListBattleKeepsTheOriginalHead)
	{
		CMsgSynTotemList msg;
		Assert::IsTrue(msg.Create(4, 1, 0, TOTEM_LIST_BATTLE, 0x2711, 5));
		Assert::AreEqual(0x3C + 4, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x04));
		TOTEM_BATTLE_INFO info;
		memset(&info, 0, sizeof(info));
		info.nPos = 1; info.nTypeID = 9; info.dwBattle = 3; info.dwStar = 77; info.nBattleAdd = 2; info.dwTimeLimit = 1500; info.bEnable = 1;
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x3C + 4 + 0x1C, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)9, WireDword(msg, 0x1C + 4));
		Assert::AreEqual((DWORD)77, WireDword(msg, 0x1C + 0x0C));
		Assert::AreEqual((DWORD)1500, WireDword(msg, 0x1C + 0x14));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x1C + 0x18));
		Assert::IsFalse(msg.Create(0, 1, 0, 2, 0, 0));
	}

	TEST_METHOD(MagicFieldListBuildsTheFrameClientReads)
	{
		MK_MAGICFIELD_INFO info;
		memset(&info, 0, sizeof(info));
		info.idField = 21; info.usMagicType = 3300; info.nSecs = 60;
		CMsgMagicFieldList msg;
		Assert::IsTrue(msg.Create(actionMgcFieldNew, &info));
		Assert::AreEqual((OBJID)2063, msg.GetType());
		Assert::AreEqual(8 + 0x48, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x04));
		Assert::AreEqual((WORD)1, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)21, WireDword(msg, 0x08 + 4));
		Assert::AreEqual((WORD)3300, WireWord(msg, 0x08 + 0x0A));
		Assert::AreEqual((DWORD)60, WireDword(msg, 0x08 + 0x1C));

		Assert::IsTrue(msg.CreateHead(actionMgcFieldDel));
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x04));
		Assert::IsTrue(msg.AppendMember(&info));
		Assert::IsTrue(msg.AppendMember(&info));
		Assert::AreEqual(8 + 2 * 0x48, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x06));
		Assert::IsFalse(msg.CreateHead(actionMgcFieldNone));
		Assert::IsFalse(msg.Create(actionMgcFieldAdd, NULL));
	}
};
