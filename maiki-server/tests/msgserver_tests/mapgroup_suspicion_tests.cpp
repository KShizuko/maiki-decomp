#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "Suspicion.h"
#include "IpLog.h"
#include "SuspicionMgr.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(SUS_EVENT_INFO) == 0x110 && offsetof(SUS_EVENT_INFO, idUser) == 0x00 && offsetof(SUS_EVENT_INFO, idTarget) == 0x04
		&& offsetof(SUS_EVENT_INFO, usType) == 0x08 && offsetof(SUS_EVENT_INFO, szMsg) == 0x0A && offsetof(SUS_EVENT_INFO, dwEndTime) == 0x10C, "");
static_assert(sizeof(SUSPICION_PUNISH_INFO) == 0x82C && offsetof(SUSPICION_PUNISH_INFO, idAccount) == 0x00 && offsetof(SUSPICION_PUNISH_INFO, idUser) == 0x04
		&& offsetof(SUSPICION_PUNISH_INFO, szName) == 0x08 && offsetof(SUSPICION_PUNISH_INFO, nPunishResult) == 0x18
		&& offsetof(SUSPICION_PUNISH_INFO, setSus) == 0x1C && sizeof(((SUSPICION_PUNISH_INFO*)0)->setSus[0]) == 0x102, "");
static_assert(SUSEVENTDATA_UserID == 1 && SUSEVENTDATA_TargetID == 2 && SUSEVENTDATA_Suspicion == 3 && SUSEVENTDATA_Msg == 4 && SUSEVENTDATA_EndTime == 5, "");
static_assert(PUNISHSTATUS_OwnerType == 1 && PUNISHSTATUS_OwnerID == 2 && PUNISHSTATUS_PunishStatus == 3 && PUNISHSTATUS_EndTime == 4, "");
static_assert(GMCHECKPUNISHDATA_TYPE == 1 && GMCHECKPUNISHDATA_USER_NAME == 3 && GMCHECKPUNISHDATA_SUSPICION1 == 5 && GMCHECKPUNISHDATA_MSG1 == 6, "");
static_assert(SUSPICIONLOGDATA_SERVER_ID == 1 && SUSPICIONLOGDATA_USER_NAME == 4 && SUSPICIONLOGDATA_SUSPICION1 == 6 && SUSPICIONLOGDATA_LOG_TIME == 22 && SUSPICIONLOGDATA_CHECK_GM == 23, "");
static_assert(IPLOGDATA_ACCOUNT_ID == 1 && IPLOGDATA_IP_ADDR5 == 18 && IPLOGDATA_LOGIN_TIME5 == 21 && IPLOGDATA_LAST_IP_CODE == 22 && IPLOGDATA_LAST_LOGIN_TIME == 23, "");

#ifdef	NDEBUG
static_assert(sizeof(CIpLog) == 0x14 && offsetof(CIpLog, m_pData) == 0x04 && offsetof(CIpLog, m_pOwner) == 0x08 && sizeof(CAutoLink<CUser>) == 0x0C, "");
static_assert(offsetof(CSuspicion, m_pOwner) == 0x04 && offsetof(CSuspicion, m_nTimerSecs) == 0x10 && offsetof(CSuspicion, m_nTimerStamp) == 0x14
		&& offsetof(CSuspicion, m_setEvent) == 0x18, "");
#endif

TEST_CLASS(SuspicionHeaderTests)
{
public:
	TEST_METHOD(TypeOneEventIsZeroed)
	{
		SUS_EVENT_INFO* p = new SUS_EVENT_INFO;
		Assert::AreEqual((OBJID)0, p->idUser);
		Assert::AreEqual((OBJID)0, p->idTarget);
		Assert::AreEqual((USHORT)0, p->usType);
		Assert::AreEqual('\0', p->szMsg[0]);
		Assert::AreEqual('\0', p->szMsg[255]);
		Assert::AreEqual((DWORD)0, p->dwEndTime);
		delete p;
	}

	TEST_METHOD(IpLogSlotColumns)
	{
		Assert::AreEqual(3, (int)IPLOG_SLOT(IPLOGDATA_IP_CODE1, IP_INDEX_MIN));
		Assert::AreEqual(19, (int)IPLOG_SLOT(IPLOGDATA_IP_CODE1, IP_INDEX_MAX));
		Assert::AreEqual(8, (int)IPLOG_SLOT(IPLOGDATA_IP_SCORE1, 1));
		Assert::AreEqual(21, (int)IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, IP_INDEX_MAX));
		Assert::AreEqual(18, (int)IPLOG_SLOT(IPLOGDATA_IP_ADDR1, IP_INDEX_MAX));
	}

	TEST_METHOD(SuspicionTypesAsTheImageWritesThem)
	{
		Assert::AreEqual(1, (int)SUSPICION_IP);
		Assert::AreEqual(2, (int)SUSPICION_TRADE_IP);
		Assert::AreEqual(3, (int)SUSPICION_TRADE_SUM);
		Assert::AreEqual(4, (int)SUSPICION_TRADE_GIVER);
		Assert::AreEqual(7, (int)SUSPICION_PARTNER);
		Assert::AreEqual(9, (int)SUSPICION_EMONEY);
		Assert::AreEqual(10, (int)SUSPICION_TRADE_EMONEY);
		Assert::AreEqual(11, (int)SUSPICION_SUSPECT_IP);
		Assert::AreEqual(12, (int)SUSPICION_LIMIT);
	}
};
