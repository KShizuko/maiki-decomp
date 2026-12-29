#include "CharmSort.h"
#include "AutoPtr.h"
#include "T_StlSort.h"
CCharmSortMgr::CCharmSortMgr()
{
	m_setRed.clear();
	m_setRed2.clear();
	m_setWhite.clear();
	m_setWhite2.clear();
}

CCharmSortMgr::~CCharmSortMgr()
{
	m_setRed.clear();
	m_setRed2.clear();
	m_setWhite.clear();
	m_setWhite2.clear();
}

bool CCharmSortMgr::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	m_setRed.clear();
	m_setWhite.clear();

	char	szSQL[1024];
	sprintf(szSQL, "SELECT id, level, name, flower FROM %s WHERE lookface like '%s' && flower > 0 ORDER BY flower DESC LIMIT %d", _TBL_USER, "%2", CHARMSORT_LOAD_AMOUNT);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CHARM_INFO	info(pRes->GetInt(0), pRes->GetInt(1), pRes->GetStr(2), pRes->GetInt(3));
			m_setRed.push_back(info);
			pRes->MoveNext();
		}
	}

	sprintf(szSQL, "SELECT id, level, name, flower_w FROM %s WHERE lookface like '%s' && flower_w > 0 ORDER BY flower_w DESC LIMIT %d", _TBL_USER, "%2", CHARMSORT_LOAD_AMOUNT);
	CAutoPtr<IRecordset> pRes2 = pDb->CreateNewRecordset(szSQL);
	if(pRes2)
	{
		for(int i = 0; i < pRes2->RecordCount(); i++)
		{
			CHARM_INFO	info(pRes2->GetInt(0), pRes2->GetInt(1), pRes2->GetStr(2), pRes2->GetInt(3));
			m_setWhite.push_back(info);
			pRes2->MoveNext();
		}
	}

	return true;
}

bool CCharmSortMgr::UpdateCharm(OBJID id, int nLevel, LPCTSTR szName, int nType, int nValue)
{
	CHARM_SET* pSet = NULL;
	switch(nType)
	{
	case CHARMSORT_TYPE_RED:	pSet = &m_setRed;	break;
	case CHARMSORT_TYPE_WHITE:	pSet = &m_setWhite;	break;
	default:	return false;
	}
	if(!id || nValue <= 0 || !szName)
		return false;

	for(int i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].id == id)
		{
			(*pSet)[i].nValue = nValue;
			StlSort(pSet->begin(), pSet->end());
			return true;
		}
	}

	pSet->push_back(CHARM_INFO(id, nLevel, szName, nValue));
	StlSort(pSet->begin(), pSet->end());
	if(pSet->size() > CHARMSORT_LOAD_AMOUNT)
		pSet->pop_back();
	return true;
}

bool CCharmSortMgr::UpdateCharm2(OBJID id, int nLevel, LPCTSTR szName, int nType, int nValue)
{
	CHARM_SET* pSet = NULL;
	switch(nType)
	{
	case CHARMSORT_TYPE_RED:	pSet = &m_setRed2;	break;
	case CHARMSORT_TYPE_WHITE:	pSet = &m_setWhite2;	break;
	default:	return false;
	}
	if(!id || nValue <= 0 || !szName)
		return false;

	for(int i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].id == id)
		{
			(*pSet)[i].nValue = nValue;
			StlSort(pSet->begin(), pSet->end());
			return true;
		}
	}

	pSet->push_back(CHARM_INFO(id, nLevel, szName, nValue));
	StlSort(pSet->begin(), pSet->end());
	if(pSet->size() > CHARMSORT_LOAD_AMOUNT)
		pSet->pop_back();
	return true;
}

int CCharmSortMgr::GetRank(OBJID id, int nType)
{
	CHARM_SET* pSet = NULL;
	switch(nType)
	{
	case CHARMSORT_TYPE_RED:	pSet = &m_setRed;	break;
	case CHARMSORT_TYPE_WHITE:	pSet = &m_setWhite;	break;
	default:	return 0;
	}
	if(!id)
		return 0;
	for(int i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].id == id)
			return i+1;
	}
	return 0;
}

int CCharmSortMgr::GetRank2(OBJID id, int nType)
{
	CHARM_SET* pSet = NULL;
	switch(nType)
	{
	case CHARMSORT_TYPE_RED:	pSet = &m_setRed2;	break;
	case CHARMSORT_TYPE_WHITE:	pSet = &m_setWhite2;	break;
	default:	return 0;
	}
	if(!id)
		return 0;
	for(int i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].id == id)
			return i+1;
	}
	return 0;
}

#include "User.h"
#include "UserManager.h"
#include "MapGroup.h"
#include "Network/MsgName.h"
bool CCharmSortMgr::SendList(CUser* pUser, int nPage, int nType)
{
	if(!pUser || nPage <= 0)
		return false;
	int nStart	= nPage*10 - 9;
	int nEnd	= nPage*10;
	if(nType == CHARMSORT_TYPE_RED)
	{
		int nSize = (m_setRed.size() > CHARMSORT_SEND_AMOUNT) ? CHARMSORT_SEND_AMOUNT : m_setRed.size();
		if(nEnd >= nSize)
			nEnd = nSize;
		int nTotalPage = nSize/10 + ((nSize%10 > 0) ? 1 : 0);
		CMsgName	msg;
		IF_NOT(msg.CreateHead(NAMEACT_RED_FLOWER_SORT, nTotalPage))
			return false;
		for(int i = nStart-1; i < nEnd; i++)
		{
			if((unsigned int)i >= m_setRed.size()) break;	char szMsg[256];
			CUser* pTarget = UserManager()->GetUser(m_setRed[i].id);
			if(pTarget)
				sprintf(szMsg, "%d %s %d %d", i+1, pTarget->GetName(), pTarget->GetLev(), m_setRed[i].nValue);
			else
				sprintf(szMsg, "%d %s %d %d", i+1, m_setRed[i].szName, m_setRed[i].nLevel, m_setRed[i].nValue);
			CHECKF(msg.AppendStr(szMsg));
		}
		pUser->SendMsg(&msg);
	}
	else if(nType == CHARMSORT_TYPE_WHITE)
	{
		int nSize = (m_setWhite.size() > CHARMSORT_SEND_AMOUNT) ? CHARMSORT_SEND_AMOUNT : m_setWhite.size();
		if(nEnd >= nSize)
			nEnd = nSize;
		int nTotalPage = nSize/10 + ((nSize%10 > 0) ? 1 : 0);
		CMsgName	msg;
		IF_NOT(msg.CreateHead(NAMEACT_WHITE_FLOWER_SORT, nTotalPage))
			return false;
		for(int i = nStart-1; i < nEnd; i++)
		{
			if((unsigned int)i >= m_setWhite.size()) break;	char szMsg[256];
			CUser* pTarget = UserManager()->GetUser(m_setWhite[i].id);
			if(pTarget)
				sprintf(szMsg, "%d %s %d %d", i+1, pTarget->GetName(), pTarget->GetLev(), m_setWhite[i].nValue);
			else
				sprintf(szMsg, "%d %s %d %d", i+1, m_setWhite[i].szName, m_setWhite[i].nLevel, m_setWhite[i].nValue);
			CHECKF(msg.AppendStr(szMsg));
		}
		pUser->SendMsg(&msg);
	}
	return false;
}
