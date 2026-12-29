#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "BizPartner.h"
#include "MsgPartner.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgPartnerLayout : CMsgPartner { typedef CMsgPartner::MSG_Info INFO; using CMsgPartner::m_pInfo; };
typedef CMsgPartnerLayout::INFO	P1;

static_assert(offsetof(P1, usAction) == 0 && offsetof(P1, usPart66) == 2 && offsetof(P1, idTarget) == 4 && offsetof(P1, info) == 4
		&& sizeof(P1) == 0x24, "");
static_assert(offsetof(PARTNERINFO, idPartner) == 0 && offsetof(PARTNERINFO, nHoursLeft) == 4 && offsetof(PARTNERINFO, dwLookFace) == 8
		&& offsetof(PARTNERINFO, szName) == 0x0C && offsetof(PARTNERINFO, bOnline) == 0x1C && sizeof(PARTNERINFO) == 0x20, "");
static_assert(offsetof(P1, info) + offsetof(PARTNERINFO, szName) == 0x10, "");
static_assert(offsetof(P1, info) + offsetof(PARTNERINFO, bOnline) == 0x20, "");
static_assert(sizeof(CMsgPartner) == 0x420 && offsetof(CMsgPartnerLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_PARTNER == 2059, "");
static_assert(actionPartnerNone == 0 && actionPartnerInvite == 1 && actionPartnerAccept == 2 && actionPartnerRefuse == 3
		&& actionPartnerBreak == 4 && actionQueryPartnerData == 5 && actionQueryPartnerInfo == 6 && actionPartnerOnline == 7
		&& actionPartnerOffline == 8 && actionPartnerRoleDel == 9, "");
static_assert(APPLY_BIZ_PARTNER == 13, "");

TEST_CLASS(MapGroupMsgPartnerTests)
{
public:
	TEST_METHOD(PartnerBodyLinesUpWithClient)
	{
		Assert::AreEqual(0x04, (int)offsetof(P1, usAction) + 4);
		Assert::AreEqual(0x08, (int)offsetof(P1, idTarget) + 4);
		Assert::AreEqual(0x14, (int)(offsetof(P1, info) + offsetof(PARTNERINFO, szName)) + 4);
		Assert::AreEqual(0x24, (int)(offsetof(P1, info) + offsetof(PARTNERINFO, bOnline)) + 4);
		Assert::AreEqual(0x28, (int)sizeof(P1) + 4);
	}
};
