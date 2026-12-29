#include "DataInterim.h"
#include "BaseFunc.h"

CDataInterim::CDataInterim()
	: m_dwPart20(0), m_nLastClearSecs(0)
{
}

CDataInterim::~CDataInterim()
{
}

bool CDataInterim::Set(OBJID idKey, DWORD dwType, int nSecs, DWORD dwData0, DWORD dwData1, DWORD dwData2)
{
	DATA_KEY	key(idKey, dwType);
	DWORD	dwExpire = ::TimeGet(TIME_SECOND) + nSecs;

	DATA_MAP::iterator iter = m_setData.find(key);
	if(iter != m_setData.end())
	{
		iter->second.dwExpire	= dwExpire;
		iter->second.dwData0	= dwData0;
		iter->second.dwData1	= dwData1;
		iter->second.dwData2	= dwData2;
		return true;
	}

	MK_DATAINTERIM_DATA	data;
	data.dwExpire	= dwExpire;
	data.dwData0	= dwData0;
	data.dwData1	= dwData1;
	data.dwData2	= dwData2;
	m_setData.insert(DATA_MAP::value_type(key, data));
	return true;
}

MK_DATAINTERIM_DATA* CDataInterim::Get(OBJID idKey, DWORD dwType)
{
	DATA_MAP::iterator iter = m_setData.find(DATA_KEY(idKey, dwType));
	if(iter != m_setData.end())
		return &iter->second;
	return NULL;
}

void CDataInterim::Del(OBJID idKey, DWORD dwType)
{
	DATA_MAP::iterator iter = m_setData.find(DATA_KEY(idKey, dwType));
	if(iter != m_setData.end())
		m_setData.erase(iter);
}

void CDataInterim::OnTimer(time_t tCurr)
{
	if(clock()/CLOCKS_PER_SEC >= m_nLastClearSecs + DATAINTERIM_CLEAR_SECS)
	{
		m_nLastClearSecs = clock()/CLOCKS_PER_SEC;
		ClearTimeOut();
	}
}

void CDataInterim::ClearTimeOut()
{
	DWORD	dwNow = ::TimeGet(TIME_SECOND);

	DATA_MAP::iterator iter = m_setData.begin();
	while(iter != m_setData.end())
	{
		DATA_MAP::iterator iterCur = iter++;
		if(dwNow >= iterCur->second.dwExpire)
			m_setData.erase(iterCur);
	}
}
