#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "NetMsg.h"
#include "MsgSynAttrInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgSynAttrInfoLayout : CMsgSynAttrInfo { typedef CMsgSynAttrInfo::MSG_Info INFO; using CMsgSynAttrInfo::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgSynAttrInfoLayout::INFO	SA;

static_assert(offsetof(SA, idSyn) == 0x00 && offsetof(SA, nProffer) == 0x04, "");
static_assert(offsetof(SA, i64SyndicateFund) == 0x08 && sizeof(((SA*)0)->i64SyndicateFund) == 8, "");
static_assert(offsetof(SA, dwSyndicateEmoney) == 0x10 && offsetof(SA, dwSyndicatePopulation) == 0x14 && offsetof(SA, dwSyndicateRepute) == 0x18, "");
static_assert(offsetof(SA, usMantle) == 0x1C && offsetof(SA, usRankShow) == 0x1E && sizeof(((SA*)0)->usRankShow) == 2, "");
static_assert(offsetof(SA, ucSynRank) == 0x20 && offsetof(SA, ucLevel) == 0x21 && offsetof(SA, ucMemberTitle) == 0x22, "");
static_assert(offsetof(SA, szLeader) == 0x23 && sizeof(((SA*)0)->szLeader) == 16 && sizeof(SA) == 0x34, "");
static_assert(sizeof(CMsgSynAttrInfo) == 0x420 && offsetof(CMsgSynAttrInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_SYNATTRINFO == 1106, "");
static_assert(offsetof(SynAttrInfoStruct, idSyn) == 0x04 && offsetof(SynAttrInfoStruct, usMantle) == 0x08 && offsetof(SynAttrInfoStruct, usRankShow) == 0x0A
		&& offsetof(SynAttrInfoStruct, nProffer) == 0x10 && offsetof(SynAttrInfoStruct, ucLevel) == 0x1C, "");

TEST_CLASS(MapGroupMsgSynAttrInfoTests)
{
public:
	TEST_METHOD(SynAttrInfoPointsAtTheBody)
	{
		CMsgSynAttrInfoLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(SynAttrInfoWithoutSyndicate)
	{
		SynAttrInfoStruct info;
		memset(&info, 0, sizeof(info));
		info.idSyn = 0x0BB9;	info.usMantle = 0x0102;		info.usRankShow = 0x03E8;	info.nProffer = 0x00012345;	info.ucLevel = 7;
		CMsgSynAttrInfoLayout msg;
		Assert::IsTrue(msg.Create(&info, NULL) == TRUE);
		Assert::AreEqual((OBJID)_MSG_SYNATTRINFO, msg.GetType());
		Assert::AreEqual(0x34, msg.GetSize());
		unsigned char want[0x34];
		memset(want, 0, sizeof(want));
		want[0x00] = 0xB9;	want[0x01] = 0x0B;
		want[0x04] = 0x45;	want[0x05] = 0x23;	want[0x06] = 0x01;
		want[0x1C] = 0x02;	want[0x1D] = 0x01;
		want[0x1E] = 0xE8;	want[0x1F] = 0x03;
		want[0x21] = 7;
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(SynAttrInfoParsesOnlyItsType)
	{
		char buf[0x34];
		memset(buf, 0, sizeof(buf));
		DWORD idSyn = 0x0BB9;	memcpy(buf + 0, &idSyn, 4);
		CMsgSynAttrInfoLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_SYNATTRINFO);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)0x0BB9, msg.m_pInfo->idSyn);
		msg.SetType(_MSG_SYNATTRINFO + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
