#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "NetMsg.h"
#include "MsgSynInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgSynInfoLayout : CMsgSynInfo { typedef CMsgSynInfo::MSG_Info INFO; using CMsgSynInfo::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgSynInfoLayout::INFO	SI;

static_assert(offsetof(SI, usType) == 0x00 && offsetof(SI, idSyn) == 0x04 && offsetof(SI, idFealty) == 0x08, "");
static_assert(offsetof(SI, i64SyndicateFund) == 0x0C && sizeof(((SI*)0)->i64SyndicateFund) == 8 && offsetof(SI, dwSyndicateEmoney) == 0x14 && offsetof(SI, dwSyndicatePopulation) == 0x18, "");
static_assert(offsetof(SI, ucRank) == 0x1C && offsetof(SI, ucSaint) == 0x1D && offsetof(SI, ucMemberTitle) == 0x1E, "");
static_assert(offsetof(SI, szName) == 0x1F && offsetof(SI, szLeader) == 0x2F && sizeof(SI) == 0x40, "");
static_assert(sizeof(CMsgSynInfo) == 0x420 && offsetof(CMsgSynInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_SYNINFO == 1114 && SYN_QUERY_NONE == 0 && SYN_QUERY_OTHER == 1 && SYN_QUERY_SNOOP == 2, "");

TEST_CLASS(MapGroupMsgSynInfoTests)
{
public:
	TEST_METHOD(SynInfoPointsAtTheBody)
	{
		CMsgSynInfoLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(SynInfoParsesOnlyItsType)
	{
		char buf[0x40];
		memset(buf, 0, sizeof(buf));
		WORD usType = SYN_QUERY_SNOOP;	memcpy(buf + 0, &usType, 2);
		DWORD idSyn = 0x2711;			memcpy(buf + 4, &idSyn, 4);
		CMsgSynInfoLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_SYNINFO);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((USHORT)SYN_QUERY_SNOOP, msg.m_pInfo->usType);
		Assert::AreEqual((OBJID)0x2711, msg.m_pInfo->idSyn);
		msg.SetType(_MSG_SYNINFO + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
