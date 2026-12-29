#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgSynMemberInfo.h"
#include "SynProfferSort.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgSynMemberInfoLayout : CMsgSynMemberInfo { typedef CMsgSynMemberInfo::MSG_Info INFO; using CMsgSynMemberInfo::m_pInfo; };
typedef CMsgSynMemberInfoLayout::INFO	SM;

static_assert(offsetof(SM, usRank) == 0x00 && sizeof(((SM*)0)->usRank) == 2, "");
static_assert(offsetof(SM, ucProfession) == 0x02 && offsetof(SM, ucNobilityRank) == 0x03 && offsetof(SM, ucLevel) == 0x04, "");
static_assert(offsetof(SM, sPk) == 0x06 && sizeof(((SM*)0)->sPk) == 2 && offsetof(SM, dwLookFace) == 0x08, "");
static_assert(offsetof(SM, szName) == 0x0C && sizeof(((SM*)0)->szName) == 16, "");
static_assert(offsetof(SM, szMate) == 0x1C && sizeof(((SM*)0)->szMate) == 16, "");
static_assert(offsetof(SM, dwGodBless) == 0x2C && sizeof(((SM*)0)->dwGodBless) == 4, "");
static_assert(offsetof(SM, ucTotemProfferRank) == 0x30 && offsetof(SM, ucTotalProfferRank) == 0x31, "");
static_assert(sizeof(SM) == 0x34, "");
static_assert(sizeof(CMsgSynMemberInfo) == 0x420 && offsetof(CMsgSynMemberInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_SYNMEMBERINFO == 1112, "");
static_assert(SYNPROFFERSORT_TOTEM == 5 && SYNPROFFERSORT_TOTAL == 1, "");

TEST_CLASS(MapGroupMsgSynMemberInfoTests)
{
public:
	TEST_METHOD(SynMemberInfoLayoutIs2008s)
	{
		Assert::AreEqual((size_t)0x34, sizeof(SM));
	}
};
