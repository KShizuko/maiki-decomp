#include "VirtualTime.h"
#include "MapGroup.h"
#include "GameConfig.h"
#include "UserManager.h"
#include "MsgVirtualTime.h"

const DWORD	VTIME_DAY_AMOUNT	= 21972;
CVirtualTime::CVirtualTime()
	: m_tmDay(1), m_tmSunrise(1), m_tmSunset(1), m_dwAddSec(0), m_dwSpeed(1), m_bNight(true), m_tLast(::TimeGet(TIME_SECOND)), m_dwVirtualSec(0)
{
}

CVirtualTime::~CVirtualTime()
{
}

bool CVirtualTime::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE id <= %u ORDER BY id", "cq_calendar", VTIME_DAY_AMOUNT);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	CHECKF(pRes);

	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		VTIME_DAY	day;
		day.usYear		= pRes->GetInt(1);
		day.ucMonth		= pRes->GetInt(2);
		day.ucDay		= pRes->GetInt(3);
		day.ucSolarTerm	= pRes->GetInt(4);
		day.usSunrise	= pRes->GetInt(5);
		day.usSunset	= pRes->GetInt(6);
		m_vecVitualTime.push_back(day);
		pRes->MoveNext();
	}

	tm	tmStart;
	memset(&tmStart, 0, sizeof(tmStart));
	CConfigData* pConfig = ConfigSet()->QueryConfig(1032);
	if(pConfig)
	{
		DWORD dwStart = pConfig->GetInt(CONFIGDATA_DATA1);
		tmStart.tm_year	= dwStart / 1000000 - 1900;
		tmStart.tm_mon	= dwStart % 1000000 / 10000 - 1;
		tmStart.tm_mday	= dwStart % 10000 / 100;
		tmStart.tm_hour	= dwStart % 100;
	}
	else
	{
		time_t	tNow;
		time(&tNow);
		tm* pTm = localtime(&tNow);
		tmStart.tm_year	= pTm->tm_year;
		tmStart.tm_mon	= pTm->tm_mon;
		tmStart.tm_mday	= pTm->tm_mday;
		tmStart.tm_hour	= pTm->tm_hour;

		char szInsert[1024];
		sprintf(szInsert, "INSERT INTO %s VALUES(0, %d, %d, 0, 0, 0, 0,'','时间系统开始日期')", "cq_config", 1032,
				(((pTm->tm_year + 1900) * 100 + pTm->tm_mon + 1) * 100 + pTm->tm_mday) * 100 + pTm->tm_hour);
		Database()->ExecuteSQL(szInsert, false);
	}
	m_tLast	= mktime(&tmStart);

	DWORD	dwNow			= GetTime();
	WORD	usSecElapsed	= dwNow % 3600;
	VTIME_DAY* pVTime = QueryDay(dwNow);
	CHECKF(pVTime);

	m_tmDay.SetInterval(3600 - usSecElapsed);
	m_tmDay.Update();
	if(usSecElapsed < pVTime->usSunrise)
	{
		m_tmSunrise.SetInterval(pVTime->usSunrise - usSecElapsed);
		m_tmSunrise.Update();
	}
	if(usSecElapsed < pVTime->usSunset)
	{
		m_tmSunset.SetInterval(pVTime->usSunset - usSecElapsed);
		m_tmSunset.Update();
	}

	m_bNight	= true;
	if(usSecElapsed >= pVTime->usSunrise && usSecElapsed < pVTime->usSunset)
		m_bNight	= false;

	return true;
}

DWORD CVirtualTime::GetTimeData(int nType)
{
	DWORD dwNow = GetTime();
	VTIME_DAY* pTime = QueryDay(dwNow);
	CHECKF(pTime);

	switch(nType)
	{
	case 0:
		return pTime->usYear;
	case 1:
		return pTime->ucMonth;
	case 2:
		return pTime->ucDay;
	case 3:
		return pTime->ucSolarTerm;
	case 4:
		return pTime->usSunrise;
	case 5:
		return pTime->usSunset;
	case 7:
		return dwNow;
	case 8:
		return pTime->usYear * 10000 + pTime->ucMonth * 100 + pTime->ucDay;
	default:
		return dwNow % 3600;
	}
}

VTIME_DAY* CVirtualTime::QueryDay(DWORD dwTime)
{
	DWORD idDayIndex = GetTime() / 3600 % VTIME_DAY_AMOUNT;
	CHECKF(idDayIndex < m_vecVitualTime.size());

	return &m_vecVitualTime[idDayIndex];
}

void CVirtualTime::SetSpeed(DWORD dwSpeed)
{
	CHECK(dwSpeed > 0);

	m_dwSpeed	= dwSpeed;
}

void CVirtualTime::AddTime(DWORD dwAddSec)
{
	CHECK(dwAddSec != 0);

	m_dwAddSec	+= dwAddSec;
	DWORD dwNow = GetTime();
	VTIME_DAY* pVTime = QueryDay(dwNow);
	CHECK(pVTime);

	WORD usSecElapsed = dwNow % 3600;
	m_tmDay.SetInterval(3600 - usSecElapsed);
	m_tmDay.Update();
	if(usSecElapsed < pVTime->usSunrise)
	{
		m_tmSunrise.SetInterval(pVTime->usSunrise - usSecElapsed);
		m_tmSunrise.Update();
	}
	if(usSecElapsed < pVTime->usSunset)
	{
		m_tmSunset.SetInterval(pVTime->usSunset - usSecElapsed);
		m_tmSunset.Update();
	}
	{
		CMsgVirtualTime msg;
		IF_OK(msg.Create(VTIME_UPDATE, pVTime, usSecElapsed))
			BroadcastMsg(&msg);
	}
}

DWORD CVirtualTime::GetTime()
{
	DWORD tNow = ::TimeGet(TIME_SECOND);
	m_dwVirtualSec	+= (tNow - m_tLast) * m_dwSpeed;
	m_tLast			= tNow;
	return m_dwAddSec + m_dwVirtualSec;
}

void CVirtualTime::OnTimer()
{
	if(m_tmDay.IsActive() && m_tmDay.TimeOver())
	{
		m_tmDay.SetInterval(3600);
		m_tmDay.Update();

		VTIME_DAY* pVTime = QueryDay(GetTime());
		CHECK(pVTime);
		m_tmSunrise.SetInterval(pVTime->usSunrise);
		m_tmSunrise.Update();
		m_tmSunset.SetInterval(pVTime->usSunset);
		m_tmSunset.Update();
		CMsgVirtualTime msg;
		IF_OK(msg.Create(VTIME_UPDATE, pVTime, 0))
			BroadcastMsg(&msg);
	}

	if(m_tmSunrise.IsActive() && m_tmSunrise.TimeOver())
	{
		USHORT usSec = 3600 - m_tmDay.GetRemain();
		CMsgVirtualTime msg;
		if(msg.Create(VTIME_SUNRISE, QueryDay(0), usSec))
			BroadcastMsg(&msg);
		m_tmSunrise.Clear();
		m_bNight	= false;
	}

	if(m_tmSunset.IsActive() && m_tmSunset.TimeOver())
	{
		USHORT usSec = 3600 - m_tmDay.GetRemain();
		CMsgVirtualTime msg;
		if(msg.Create(VTIME_SUNSET, QueryDay(0), usSec))
			BroadcastMsg(&msg);
		m_tmSunset.Clear();
		m_bNight	= true;
	}
}

void CVirtualTime::BroadcastMsg(CNetMsg* pMsg)
{
	CHECK(pMsg);
	UserManager()->BroadcastMsg(pMsg);
}

void CVirtualTime::SendTime(CUser* pUser)
{
	CHECK(pUser);

	DWORD dwNow = GetTime();
	VTIME_DAY* pVTime = QueryDay(dwNow);
	CHECK(pVTime);
	USHORT usSecElapsed = dwNow % 3600;
	{
		CMsgVirtualTime msg;
		IF_OK(msg.Create(VTIME_LOGIN, pVTime, usSecElapsed))
			pUser->SendMsg(&msg);
	}
}

void CVirtualTime::ShowTime(CUser* pUser)
{
	if(!pUser)
		return;

	DWORD dwNow = GetTime();
	VTIME_DAY* pVTime = QueryDay(dwNow);
	CHECK(pVTime);

	char szMsg[1024];
	sprintf(szMsg, "Year:%d, Month:%d, day:%d, sec:%d, day remain:%d/3600(%d), sunrise remain:%d/%d(%d), sumset remain:%d/%d(%d)",
			pVTime->usYear, pVTime->ucMonth, pVTime->ucDay, (WORD)(dwNow % 3600),
			3600 - m_tmDay.GetRemain(), m_tmDay.GetRemain(),
			pVTime->usSunrise - m_tmSunrise.GetRemain(), pVTime->usSunrise, m_tmSunrise.GetRemain(),
			pVTime->usSunset - m_tmSunset.GetRemain(), pVTime->usSunset, m_tmSunset.GetRemain());
	pUser->SendSysMsg(szMsg);
}
