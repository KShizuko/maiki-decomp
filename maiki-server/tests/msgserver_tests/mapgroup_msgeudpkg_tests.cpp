#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgEudPackage.h"
#include "Msg2050.h"
#include "EudemonFunc.h"
#include "BroodPackage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgEudPackageLayout : CMsgEudPackage { typedef CMsgEudPackage::MSG_Info INFO; using CMsgEudPackage::m_pInfo; };
struct CMsg2050Layout : CMsg2050 { typedef CMsg2050::MSG_Info INFO; using CMsg2050::m_pInfo; };
struct CBroodPackageLayout : CBroodPackage { using CBroodPackage::m_pOwner; using CBroodPackage::m_setItem; using CBroodPackage::m_nType;
	using CBroodPackage::m_ucMsgType; using CBroodPackage::m_bPart13; using CBroodPackage::m_nSize; };

#ifdef	NDEBUG
typedef CMsgEudPackageLayout::INFO	EP;
static_assert(offsetof(EP, id) == 0x00 && offsetof(EP, ucAction) == 0x04 && offsetof(EP, ucType) == 0x05 && offsetof(EP, dwData) == 0x06
		&& offsetof(EP, usSize) == 0x0A && offsetof(EP, idItem) == 0x0A && offsetof(EP, setInfo) == 0x0C && sizeof(EP) == 0x6C, "");
static_assert(sizeof(CMsgEudPackage) == 0x420 && offsetof(CMsgEudPackageLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(EUDPACKAGE_RECORD, idItem) == 0x00 && offsetof(EUDPACKAGE_RECORD, idType) == 0x04 && offsetof(EUDPACKAGE_RECORD, usPhyAtkMin) == 0x08
		&& offsetof(EUDPACKAGE_RECORD, usRebornTimes) == 0x1A && offsetof(EUDPACKAGE_RECORD, i64Exp) == 0x20 && offsetof(EUDPACKAGE_RECORD, ucExpType) == 0x28
		&& offsetof(EUDPACKAGE_RECORD, usLuck) == 0x2C && offsetof(EUDPACKAGE_RECORD, ucTalent) == 0x2F && offsetof(EUDPACKAGE_RECORD, usInitLife) == 0x34
		&& offsetof(EUDPACKAGE_RECORD, dwCardID) == 0x3C && offsetof(EUDPACKAGE_RECORD, nRemainSecs) == 0x44 && offsetof(EUDPACKAGE_RECORD, usRebornLimitAdd) == 0x48
		&& offsetof(EUDPACKAGE_RECORD, dwRelationship) == 0x4C && offsetof(EUDPACKAGE_RECORD, szName) == 0x50, "");
static_assert(sizeof(EUDPACKAGE_RECORD) == 0x60, "");
typedef CMsg2050Layout::INFO	S2;
static_assert(offsetof(S2, idEudemon) == 0x00 && offsetof(S2, dwData) == 0x04 && offsetof(S2, setScore) == 0x08 && sizeof(S2) == 0x5C
		&& sizeof(((S2*)0)->setScore) == sizeof(SCORE_INFO), "");
static_assert(sizeof(CMsg2050) == 0x420 && offsetof(CMsg2050Layout, m_pInfo) == 0x41C, "");
static_assert(sizeof(SCORE_INFO) == 0x54 && offsetof(SCORE_INFO, nRebornScore) == 0x48 && offsetof(SCORE_INFO, dwRbnFlag) == 0x50, "");
static_assert(sizeof(CBroodPackage) == 0x18 && offsetof(CBroodPackageLayout, m_pOwner) == 0x04 && offsetof(CBroodPackageLayout, m_setItem) == 0x08
		&& offsetof(CBroodPackageLayout, m_nType) == 0x0C && offsetof(CBroodPackageLayout, m_ucMsgType) == 0x10
		&& offsetof(CBroodPackageLayout, m_bPart13) == 0x11 && offsetof(CBroodPackageLayout, m_nSize) == 0x14, "");
#endif

static_assert(_MSG_EUDPACKAGE == 1117 && _MSG_2050 == 2050, "");
static_assert(MSGPACKAGE_QUERYLIST == 0 && MSGPACKAGE_CHECKIN == 1 && MSGPACKAGE_CHECKOUT == 2 && MSGPACKAGE_QUERYLIST2 == 3
		&& MSGPACKAGE_OPERATE == 4 && MSGPACKAGE_OPERATE2 == 5 && MSGPACKAGE_EXCHGEGG == 6 && MSGPACKAGE_PACKAGE_SIZE == 7
		&& MSGPACKAGE_SPENDEMONEY_STATUS == 8 && MSGPACKAGE_CHECKIDCARD == 9, "");
static_assert(MSGPACKAGE_TYPE_EUDEMON_BROODER == 40 && MSGPACKAGE_TYPE_EUDEMON_STORAGE == 50 && MSGPACKAGE_TYPE_EUD_BROOD_PACKAGE == 70
		&& MSGPACKAGE_TYPE_EUDEMON_BROODER_VIP == 80 && MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP == 90 && MSGPACKAGE_TYPE_EUDEMON_BATCHBROODER == 100
		&& MSGPACKAGE_TYPE_EUDEMON_STORAGE_VIP == 110 && MSGPACKAGE_TYPE_USERHATCHBATCH == 120 && MSGPACKAGE_TYPE_EUDEMON_REBORNTIMES_INC == 131, "");
static_assert(_STORE_EUD_BROOD_PACKAGE == 209, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }

TEST_CLASS(MapGroupMsgEudPkgTests)
{
public:
	TEST_METHOD(Create2050Builds2008Bytes)
	{
		SCORE_INFO score;
		DWORD* p = (DWORD*)&score;
		for(int i = 0; i < sizeof(score) / 4; i++)
			p[i] = 0x100 + i;
		CMsg2050 msg;
		msg.Create(0x7B000001, &score);
		Assert::AreEqual((OBJID)2050, msg.GetType());
		Assert::AreEqual(0x60, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x7B000001, WireDword(msg, 4));
		Assert::AreEqual((DWORD)0, WireDword(msg, 8));
		for(int k = 0; k < 21; k++)
			Assert::AreEqual((DWORD)(0x100 + k), WireDword(msg, 0x0C + 4 * k));
	}

	TEST_METHOD(Create2050WithDataWritesTheSelector)
	{
		SCORE_INFO score;
		memset(&score, 0, sizeof(score));
		score.nLifeGrowRateScore = 17;
		score.nCinnabarScore = 33;
		score.dwRbnFlag = 0x1F;
		CMsg2050 msg;
		msg.Create(42, 12, &score);
		Assert::AreEqual(0x60, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)42, WireDword(msg, 4));
		Assert::AreEqual((DWORD)12, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)17, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)33, WireDword(msg, 0x58));
		Assert::AreEqual((DWORD)0x1F, WireDword(msg, 0x5C));
	}
};
