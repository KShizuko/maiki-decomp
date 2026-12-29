#include "Statistic.h"
#include "MapGroup.h"
#include "User.h"
#include "MsgStatisticEvent.h"
MYHEAP_IMPLEMENTATION(CStatistic,s_heap)
CStatistic::CStatistic()
{
	ClearEvent();
}

CStatistic::~CStatistic()
{
	ClearEvent();
	ClearTemp();
}

bool CStatistic::Create(PROCESS_ID idProcess, CUser* pOwner, IRecordset* pRes)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	ClearEvent();

	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	idEvent	= pRes->GetInt(2);
			int		nData	= pRes->GetInt(3);
			EVENTDATA	data;
			data.nData		= nData;
			data.nSaveData	= nData;
			data.nAddData	= 0;
			data.nMaxAdd	= GetMaxAdd(idEvent);
			InsertEvent(idEvent, data);
			pRes->MoveNext();
		}
	}
	return true;
}

bool CStatistic::Init(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(pUser);
	m_pOwner	= pUser;
	m_idProcess	= idProcess;
	return true;
}

void CStatistic::AddEvent(OBJID idEvent, int nData)
{
	if(nData > 0)
	{
		AddData(idEvent, nData);
		if(GetAddData(idEvent) >= GetMaxAdd(idEvent))
			SaveEvent(idEvent);
	}
}

void CStatistic::Part79(int nData)
{
}

bool CStatistic::SaveInfo()
{
	return SaveAll();
}

bool CStatistic::IsValidEvent(OBJID idEvent)
{
	return idEvent >= 1000000000;
}

int CStatistic::GetAddData(OBJID idEvent)
{
	EVENT_SET::iterator iter = m_setEvent.find(idEvent);
	if(iter != m_setEvent.end())
		return iter->second.nAddData;
	return 0;
}

int CStatistic::GetEventData(OBJID idEvent)
{
	EVENT_SET::iterator iter = m_setEvent.find(idEvent);
	if(iter != m_setEvent.end())
		return iter->second.nData;
	return 0;
}

bool CStatistic::IsEventType1(OBJID idEvent)	{ return idEvent >= 1000000000 && idEvent <= 1099999999; }
bool CStatistic::IsEventType2(OBJID idEvent)	{ return idEvent >= 1100000000 && idEvent <= 1199999999; }
bool CStatistic::IsEventType3(OBJID idEvent)	{ return idEvent >= 1200000000 && idEvent <= 1299999999; }
bool CStatistic::IsEventType4(OBJID idEvent)	{ return idEvent >= 2000000000 && idEvent <= 2999999999u; }
bool CStatistic::IsEventType5(OBJID idEvent)	{ return idEvent >= 3000000000u && idEvent <= 3999999999u; }
bool CStatistic::IsEventType6(OBJID idEvent)	{ return idEvent >= 4000000000u; }

void CStatistic::SendEvent(UCHAR ucAction, OBJID idEvent, USHORT usPage, int nType)
{
	if(!m_pOwner)
		return;

	switch(ucAction)
	{
	case 0:
		if(IsValidEvent(idEvent))
		{
			CMsgStatisticEvent msgEvent;
			IF_OK(msgEvent.Create(m_pOwner->GetID(), idEvent, GetEventData(idEvent), ucAction))
				m_pOwner->SendMsg(&msgEvent);
		}
		break;
	case 1:
		SendList(1000000000, 1099999999, ucAction, usPage, true);
		break;
	case 2:
		SendList(1100000000, 1199999999, ucAction, 1, false);
		break;
	case 3:
		SendList(1200000000, 1299999999, ucAction, 1, false);
		break;
	case 4:
		SendList(2000000000, 2200000000u, ucAction, 1, false);
		break;
	case 5:
		SendList(3000000000u, 3999999999u, ucAction, 1, false);
		break;
	case 6:
		SendList(4000000000u, 4199999999u, ucAction, 1, false);
		break;
	case 7:
		SendTempList(1000000000, 1099999999, ucAction, nType, 10);
		break;
	}
}

void CStatistic::SendList(OBJID idBegin, OBJID idEnd, UCHAR ucAction, USHORT usPage, bool bPaged)
{
	CMsgStatisticEvent msgEvent;
	UINT	nCount	= 0;
	bool	bFirst	= true;
	if(usPage < 1)
		return;

	USHORT	usFirst, usLast;
	if(!bPaged)
	{
		usFirst	= usPage*5 - 5;
		usLast	= usPage*5 - 1;
	}
	else if(usPage == 1)
	{
		usFirst	= 0;
		usLast	= 4;
	}
	else
	{
		usLast	= usPage*4;
		usFirst	= usLast - 3;
	}

	for(EVENT_SET::iterator iter = m_setEvent.begin(); iter != m_setEvent.end(); iter++)
	{
		if(iter->first >= idBegin && iter->first <= idEnd)
		{
			if(nCount >= usFirst && nCount <= usLast)
			{
				if(bFirst)
				{
					IF_NOT(msgEvent.Create(m_pOwner->GetID(), iter->first, iter->second.nData, ucAction, usPage))
						return;
					bFirst	= false;
				}
				else
				{
					msgEvent.Append(iter->first, iter->second.nData);
				}
			}
			nCount++;
		}
	}
	if(bFirst)
	{
		IF_NOT(msgEvent.Create(m_pOwner->GetID(), 0, 0, ucAction, usPage))
			return;
	}
	m_pOwner->SendMsg(&msgEvent);
}

bool CStatistic::AddData(OBJID idEvent, int nData)
{
	if(nData <= 0 || !IsValidEvent(idEvent))
		return false;

	EVENT_SET::iterator iter = m_setEvent.find(idEvent);
	if(iter != m_setEvent.end())
	{
		iter->second.nData		+= nData;
		iter->second.nAddData	+= nData;
		return true;
	}

	EVENTDATA	data;
	data.nData		= nData;
	data.nSaveData	= nData;
	data.nAddData	= 0;
	data.nMaxAdd	= GetMaxAdd(idEvent);
	m_setEvent.insert(EVENT_SET::value_type(idEvent, data));

	SQLBUF	szSQL;
	sprintf(szSQL, "INSERT %s SET player_id = %u,event_type =%u,data = %d", "cq_statistic", m_pOwner->GetID(), idEvent, nData);
	Database()->ExecuteSQL(szSQL, true);
	return true;
}

bool CStatistic::InsertEvent(OBJID idEvent, EVENTDATA data)
{
	if(!IsValidEvent(idEvent))
		return false;
	m_setEvent.insert(EVENT_SET::value_type(idEvent, data));
	return true;
}

bool CStatistic::ClearEvent()
{
	m_setEvent.clear();
	return true;
}

int CStatistic::GetMaxAdd(OBJID idEvent)
{
	return 10000;
}

OBJID CStatistic::GetEventSubType(OBJID idEvent)
{
	if((idEvent >= 1000000000 && idEvent <= 1100009998) || (idEvent >= 2200000000u && idEvent <= 2200009999u))
		return idEvent % 10000;
	return idEvent;
}

bool CStatistic::SaveEvent(OBJID idEvent)
{
	if(!IsValidEvent(idEvent))
		return false;

	EVENT_SET::iterator iter = m_setEvent.find(idEvent);
	if(iter == m_setEvent.end())
		return false;

	iter->second.nAddData	= 0;
	iter->second.nSaveData	= iter->second.nData;

	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET data=%d WHERE player_id=%u AND event_type =%u  LIMIT 1", "cq_statistic", iter->second.nData, m_pOwner->GetID(), idEvent);
	Database()->ExecuteSQL(szSQL, true);
	return true;
}

bool CStatistic::SaveAll()
{
	for(EVENT_SET::iterator iter = m_setEvent.begin(); iter != m_setEvent.end(); iter++)
	{
		if(iter->second.nSaveData < iter->second.nData)
		{
			SQLBUF	szSQL;
			sprintf(szSQL, "UPDATE %s SET data=%d WHERE player_id=%u AND event_type =%u  LIMIT 1", "cq_statistic", iter->second.nData, m_pOwner->GetID(), iter->first);
			Database()->ExecuteSQL(szSQL, true);
		}
	}
	return true;
}

bool CStatistic::AddTemp(OBJID idEvent, int nData, int nType)
{
	if(nData <= 0 || !IsValidEvent(idEvent))
		return false;

	int nTotal = nData;
	TEMP_SET::iterator iter = m_setTemp.find(idEvent);
	if(iter != m_setTemp.end())
	{
		iter->second.nData	+= nData;
		nTotal	= iter->second.nData;
	}
	else
	{
		TEMPDATA	data;
		data.nType	= nType;
		data.nData	= nData;
		m_setTemp.insert(TEMP_SET::value_type(idEvent, data));
	}

	if(idEvent == 1000000000 && nTotal >= 300)
		FlushTemp(1);
	return true;
}

bool CStatistic::FlushTemp(int nType)
{
	if(nType == 1)	SendEvent(7, 0, 1, 1);
	int nCount = 0;
	TEMP_SET::iterator iter = m_setTemp.begin();
	while(iter != m_setTemp.end())
	{
		DEAD_LOOP_BREAK(nCount, 10000)
		TEMP_SET::iterator iterCur = iter++;
		if(iterCur->second.nType == nType)
		{
			AddEvent(iterCur->first, iterCur->second.nData);
			m_setTemp.erase(iterCur);
		}
	}
	return true;
}

bool CStatistic::ClearTemp(int nType)
{
	int nCount = 0;
	TEMP_SET::iterator iter = m_setTemp.begin();
	while(iter != m_setTemp.end())
	{
		DEAD_LOOP_BREAK(nCount, 10000)
		TEMP_SET::iterator iterCur = iter++;
		if(iterCur->second.nType == nType)
			m_setTemp.erase(iterCur);
	}
	return true;
}

bool CStatistic::ClearTemp()
{
	m_setTemp.clear();
	return true;
}

void CStatistic::SendTempList(OBJID idBegin, OBJID idEnd, UCHAR ucAction, int nType, int nPerMsg)
{
	bool	bFirst	= true;
	int		nCount	= 0;
	CMsgStatisticEvent msgEvent;
	for(TEMP_SET::iterator iter = m_setTemp.begin(); iter != m_setTemp.end(); iter++)
	{
		if(iter->first >= idBegin && iter->first <= idEnd && iter->second.nType == nType)
		{
			if(bFirst)
			{
				IF_NOT(msgEvent.Create(m_pOwner->GetID(), iter->first, iter->second.nData, ucAction))
					return;
				bFirst	= false;
			}
			else
				msgEvent.Append(iter->first, iter->second.nData);

			if(++nCount >= nPerMsg)
			{
				m_pOwner->SendMsg(&msgEvent);
				bFirst	= true;
				nCount	= 0;
			}
		}
	}
	if(nCount > 0)
		m_pOwner->SendMsg(&msgEvent);
}
