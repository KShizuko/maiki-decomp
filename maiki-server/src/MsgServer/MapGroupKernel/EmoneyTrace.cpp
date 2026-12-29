#include "EmoneyTrace.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "AutoPtr.h"
#include "BaseFunc.h"

void CEmoneyTrace::LogResult()
{
	for(MAP_EMONEY::iterator it = m_setEmoney.begin(); it != m_setEmoney.end(); it++)
	{
		if(it->second)
			::SysLogSave("EmoneyTrace", "Type:%d Emoney:%d", it->first, it->second);
	}
	::SysLogSave("EmoneyTrace", "Start:%I64d Finish:%I64d", m_i64Start, m_i64Finish);
	::SysLogSave("EmoneyTrace", "DelUser Start:%I64d Finish:%I64d", m_i64DelUserStart, m_i64DelUserFinish);

	int nIncome = 0;
	int nPayout = 0;
	int setIncome[7] = { 1, 6, 8, 0x0E, 0x12, 0x18, 0x2B };
	int setPayout[30] = { 0x0A, 0x0B, 0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x13, 0x14, 0x15, 0x16, 0x17, 0x19, 0x1A, 0x1B,
							0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A };
	int i;
	for(i = 0; i < 7; i++)
	{
		if(m_setEmoney[setIncome[i]])
			nIncome += m_setEmoney[setIncome[i]];
	}
	for(i = 0; i < 30; i++)
	{
		if(m_setEmoney[setPayout[i]])
			nPayout += m_setEmoney[setPayout[i]];
	}
	__int64 i64Final = (__int64)nIncome - nPayout - m_i64Finish - m_i64DelUserFinish + m_i64Start + m_i64DelUserStart;
	::SysLogSave("EmoneyTrace", "Income:%d Payout:%d Final:%I64d", nIncome, nPayout, i64Final);
	::SysLogSave("EmoneyTrace", "UserAttrib emoney changed:%I64d", m_i64Changed);
}

__int64 CEmoneyTrace::SumUserEmoney()
{
	char szSQL[128] = "SELECT CAST(SUM(emoney) AS SIGNED) FROM cq_user";
	__int64 i64Sum = 0;
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
		i64Sum = pRes->GetInt64(0);
	return i64Sum;
}

__int64 CEmoneyTrace::SumDelUserEmoney()
{
	char szSQL[128] = "SELECT CAST(SUM(emoney) AS SIGNED) FROM cq_deluser";
	__int64 i64Sum = 0;
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
		i64Sum = pRes->GetInt64(0);
	return i64Sum;
}

void CEmoneyTrace::Startup()
{
	m_i64Start			= SumUserEmoney();
	m_i64DelUserStart	= SumDelUserEmoney();
}

void CEmoneyTrace::Finish()
{
	m_i64Finish			= SumUserEmoney();
	m_i64DelUserFinish	= SumDelUserEmoney();
	LogResult();
}

void CEmoneyTrace::AddDelUserEmoney(int nType, int nNumber)
{
	MAP_EMONEY::iterator it = m_setEmoney.find(nType);
	if(it != m_setEmoney.end())
		it->second += nNumber;
	else
		m_setEmoney.insert(MAP_EMONEY::value_type(nType, nNumber));
}

void CEmoneyTrace::AddUserEmoney(__int64 i64Data)
{
	m_i64Changed	+= i64Data;
}
