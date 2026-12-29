#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "Family.h"
#include "MsgFamily.h"
#include "MsgFamilyInfo.h"
#include "MsgFamilyAttrInfo.h"
#include "MsgFamilyMemberInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgFamilyLayout : CMsgFamily { typedef CMsgFamily::MSG_Info INFO; using CMsgFamily::m_pInfo; using CMsgFamily::m_StrPacker; };
struct CMsgFamilyInfoLayout : CMsgFamilyInfo { typedef CMsgFamilyInfo::MSG_Info INFO; using CMsgFamilyInfo::m_pInfo; };
struct CMsgFamilyAttrInfoLayout : CMsgFamilyAttrInfo { typedef CMsgFamilyAttrInfo::MSG_Info INFO; using CMsgFamilyAttrInfo::m_pInfo; };
struct CMsgFamilyMemberInfoLayout : CMsgFamilyMemberInfo { typedef CMsgFamilyMemberInfo::MSG_Info INFO; using CMsgFamilyMemberInfo::m_pInfo; };

typedef CMsgFamilyLayout::INFO	F1;
static_assert(offsetof(F1, usAction) == 0x00 && offsetof(F1, idTarget) == 0x04 && offsetof(F1, dwData) == 0x08 && offsetof(F1, dwData2) == 0x0C
		&& offsetof(F1, szBuf) == 0x10 && sizeof(F1) == 0x14, "");
static_assert(offsetof(CMsgFamilyLayout, m_pInfo) == 0x41C && offsetof(CMsgFamilyLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(F1) + 1 == 0x3ED, "");
typedef CMsgFamilyInfoLayout::INFO	F2;
static_assert(offsetof(F2, idFamily) == 0x00 && offsetof(F2, szName) == 0x04 && offsetof(F2, nRank) == 0x14 && offsetof(F2, idLeader) == 0x18
		&& offsetof(F2, szLeader) == 0x1C && offsetof(F2, nRepute) == 0x2C && offsetof(F2, dwMoneyHigh) == 0x30 && offsetof(F2, dwMoneyLow) == 0x34
		&& offsetof(F2, nAmount) == 0x38 && offsetof(F2, dwCreateDate) == 0x3C && offsetof(F2, szCreator) == 0x40 && sizeof(F2) == 0x50, "");
static_assert(sizeof(CMsgFamilyInfo) == 0x420 && offsetof(CMsgFamilyInfoLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(MK_FAMILY_INFO, szName) == 0x04 && offsetof(MK_FAMILY_INFO, nRank) == 0x14 && offsetof(MK_FAMILY_INFO, idLeader) == 0x18
		&& offsetof(MK_FAMILY_INFO, szLeader) == 0x1C && offsetof(MK_FAMILY_INFO, nRepute) == 0x2C && offsetof(MK_FAMILY_INFO, i64Money) == 0x30
		&& offsetof(MK_FAMILY_INFO, nAmount) == 0x38 && offsetof(MK_FAMILY_INFO, dwCreateDate) == 0x3C && offsetof(MK_FAMILY_INFO, szCreator) == 0x40
		&& sizeof(MK_FAMILY_INFO) == 0x50, "");
typedef CMsgFamilyAttrInfoLayout::INFO	F3;
static_assert(offsetof(F3, usAction) == 0x00 && offsetof(F3, attr.idFamily) == 0x04 && offsetof(F3, attr.szFamilyName) == 0x08
		&& offsetof(F3, attr.usFamilyRank) == 0x18 && offsetof(F3, attr.szLeaderName) == 0x1A && offsetof(F3, attr.dwMoneyHigh) == 0x2C
		&& offsetof(F3, attr.dwMoneyLow) == 0x30 && offsetof(F3, attr.nRepute) == 0x34 && offsetof(F3, attr.idChallengeMap) == 0x3C
		&& offsetof(F3, attr.nStarTower) == 0x48 && offsetof(F3, attr.usRank) == 0x4C && offsetof(F3, attr.nProffer) == 0x50, "");
static_assert(offsetof(F3, brief) == 0x04 && offsetof(F3, list.idFamily) == 0x04 && offsetof(F3, list.setId) == 0x08 && sizeof(F3) == 0x54, "");
static_assert(sizeof(CMsgFamilyAttrInfo) == 0x420 && offsetof(CMsgFamilyAttrInfoLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(MK_FAMILYATTR_INFO, usFamilyRank) == 0x14 && offsetof(MK_FAMILYATTR_INFO, szLeaderName) == 0x16 && offsetof(MK_FAMILYATTR_INFO, i64Money) == 0x28
		&& offsetof(MK_FAMILYATTR_INFO, nRepute) == 0x30 && offsetof(MK_FAMILYATTR_INFO, nFightMapAttr) == 0x40 && offsetof(MK_FAMILYATTR_INFO, nStarTower) == 0x44
		&& offsetof(MK_FAMILYATTR_INFO, usRank) == 0x48 && offsetof(MK_FAMILYATTR_INFO, nProffer) == 0x4C && sizeof(MK_FAMILYATTR_INFO) == 0x50, "");
static_assert(offsetof(MK_FAMILYATTR_BRIEF, nJoinDate) == 0x10 && offsetof(MK_FAMILYATTR_BRIEF, dwAutoExercise) == 0x14 && sizeof(MK_FAMILYATTR_BRIEF) == 0x18, "");
typedef CMsgFamilyMemberInfoLayout::INFO	F4;
static_assert(sizeof(F4) == 0x34 && sizeof(MK_FAMILY_MEMBER_INFO) == 0x34, "");
static_assert(offsetof(MK_FAMILY_MEMBER_INFO, szMate) == 0x10 && offsetof(MK_FAMILY_MEMBER_INFO, dwLookFace) == 0x20 && offsetof(MK_FAMILY_MEMBER_INFO, ucLevel) == 0x24
		&& offsetof(MK_FAMILY_MEMBER_INFO, ucProfession) == 0x25 && offsetof(MK_FAMILY_MEMBER_INFO, nProffer) == 0x28 && offsetof(MK_FAMILY_MEMBER_INFO, usPart14) == 0x2C
		&& offsetof(MK_FAMILY_MEMBER_INFO, usRank) == 0x2E && offsetof(MK_FAMILY_MEMBER_INFO, dwAutoExercise) == 0x30, "");
static_assert(sizeof(CMsgFamilyMemberInfo) == 0x420 && offsetof(CMsgFamilyMemberInfoLayout, m_pInfo) == 0x41C, "");

static_assert(_MSG_FAMILY == 2051 && _MSG_FAMILYINFO == 2052 && _MSG_FAMILYATTRINFO == 2053 && _MSG_FAMILYMEMBERINFO == 2054, "");
static_assert(actionFamilySet == 1 && actionFamilyJoinApply == 2 && actionFamilyApplyAgree == 3 && actionFamilyJoinInvite == 4 && actionFamilyInviteAgree == 5
		&& actionFamilySetMemberList == 12 && actionFamilyNameSet == 16 && actionFamilyMemberJoin == 18 && actionFamilyMemberLeave == 19
		&& actionFamilySetMemberInfo == 23 && actionFamilyJoinMapChallenge == 24 && actionFamilyQueryMapChallenge == 25 && actionFamilyQueryMapList == 27
		&& actionFamilyQueryPrizeInfo == 28 && actionFamilyAwardSucc == 31 && actionFamilyMapChallengeExist == 33 && actionFamilyTruceApply == 34, "");
static_assert(FAMILYATTRINFO_ATTR == 1 && actionSetEnemyID == 2 && actionSetAllyID == 3 && FAMILYATTRINFO_BRIEF == 4, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static const char*	WireStr(CNetMsg& msg, int nWire)	{ return msg.GetBuf() + nWire - 4; }

TEST_CLASS(MapGroupMsgFamilyTests)
{
public:
	TEST_METHOD(CreateFamilyInfoBuilds2008Bytes)
	{
		MK_FAMILY_INFO info;
		memset(&info, 0, sizeof(info));
		info.id = 0x11223344;	strcpy(info.szName, "FamA");	info.nRank = 3;	info.idLeader = 1000042;	strcpy(info.szLeader, "Lead");
		info.nRepute = 77;	info.i64Money = 0x0000000500000006LL;	info.nAmount = 9;	info.dwCreateDate = 20081231;	strcpy(info.szCreator, "Crea");
		CMsgFamilyInfo msg;
		Assert::IsTrue(msg.Create(&info));
		Assert::AreEqual((OBJID)2052, msg.GetType());
		Assert::AreEqual(0x54, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x04));
		Assert::AreEqual("FamA", WireStr(msg, 0x08));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)1000042, WireDword(msg, 0x1C));
		Assert::AreEqual("Lead", WireStr(msg, 0x20));
		Assert::AreEqual((DWORD)77, WireDword(msg, 0x30));
		Assert::AreEqual((DWORD)5, WireDword(msg, 0x34));
		Assert::AreEqual((DWORD)6, WireDword(msg, 0x38));
		Assert::AreEqual((DWORD)9, WireDword(msg, 0x3C));
		Assert::AreEqual((DWORD)20081231, WireDword(msg, 0x40));
		Assert::AreEqual("Crea", WireStr(msg, 0x44));
	}

	TEST_METHOD(CreateFamilyAttrInfoBuildsAction1)
	{
		MK_FAMILYATTR_INFO info;
		memset(&info, 0, sizeof(info));
		info.idFamily = 0x7001;	strcpy(info.szFamilyName, "FamB");	info.usFamilyRank = 2;	strcpy(info.szLeaderName, "Boss");
		info.i64Money = -2;	info.nRepute = 10;	info.nAmount = 11;	info.idChallengeMap = 12;	info.idFamilyMap = 13;
		info.nFightMapAttr = 14;	info.nStarTower = 15;	info.usRank = 100;	info.nProffer = 16;
		CMsgFamilyAttrInfo msg;
		Assert::IsTrue(msg.Create(&info));
		Assert::AreEqual((OBJID)2053, msg.GetType());
		Assert::AreEqual(0x58, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)0x7001, WireDword(msg, 0x08));
		Assert::AreEqual("FamB", WireStr(msg, 0x0C));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x1C));
		Assert::AreEqual("Boss", WireStr(msg, 0x1E));
		Assert::AreEqual((DWORD)0xFFFFFFFF, WireDword(msg, 0x30));
		Assert::AreEqual((DWORD)0xFFFFFFFE, WireDword(msg, 0x34));
		Assert::AreEqual((DWORD)10, WireDword(msg, 0x38));
		Assert::AreEqual((DWORD)11, WireDword(msg, 0x3C));
		Assert::AreEqual((DWORD)12, WireDword(msg, 0x40));
		Assert::AreEqual((DWORD)13, WireDword(msg, 0x44));
		Assert::AreEqual((DWORD)14, WireDword(msg, 0x48));
		Assert::AreEqual((DWORD)15, WireDword(msg, 0x4C));
		Assert::AreEqual((WORD)100, WireWord(msg, 0x50));
		Assert::AreEqual((DWORD)16, WireDword(msg, 0x54));
	}

	TEST_METHOD(CreateFamilyAttrInfoBuildsAction4)
	{
		MK_FAMILYATTR_BRIEF brief = { 1000001, 0x7002, 10, 500, 123, 1 };
		CMsgFamilyAttrInfo msg;
		Assert::IsTrue(msg.Create(&brief));
		Assert::AreEqual(0x58, msg.GetSize() + 4);
		Assert::AreEqual((WORD)4, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)1000001, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)0x7002, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x1C));
	}

	TEST_METHOD(CreateFamilyAttrInfoListStopsAtFive)
	{
		OBJID setId[7] = { 1, 2, 3, 4, 5, 6, 7 };
		CMsgFamilyAttrInfo msg;
		Assert::IsTrue(msg.Create(actionSetEnemyID, 0x7003, 7, setId));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)0x7003, WireDword(msg, 0x08));
		for(int i = 0; i < 5; i++)
			Assert::AreEqual((DWORD)(i + 1), WireDword(msg, 0x0C + 4 * i));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x20));
		CMsgFamilyAttrInfo msg2;
		Assert::IsTrue(msg2.Create(actionSetAllyID, 0x7004, 2, setId));
		Assert::AreEqual((WORD)3, WireWord(msg2, 0x04));
		Assert::AreEqual((DWORD)2, WireDword(msg2, 0x10));
		Assert::AreEqual((DWORD)0, WireDword(msg2, 0x14));
	}

	TEST_METHOD(CreateFamilyMemberInfoCopiesRecord)
	{
		MK_FAMILY_MEMBER_INFO info;
		BYTE* p = (BYTE*)&info;
		for(int i = 0; i < sizeof(info); i++)
			p[i] = (BYTE)(0x30 + i);
		CMsgFamilyMemberInfo msg;
		Assert::IsTrue(msg.Create(&info));
		Assert::AreEqual((OBJID)2054, msg.GetType());
		Assert::AreEqual(0x38, msg.GetSize() + 4);
		Assert::AreEqual(0, memcmp(msg.GetBuf(), &info, sizeof(info)));
		CMsgFamilyMemberInfo msg2;
		Assert::IsFalse(msg2.Create((const MK_FAMILY_MEMBER_INFO*)NULL));
	}
};
