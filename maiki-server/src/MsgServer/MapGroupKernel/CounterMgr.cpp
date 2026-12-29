#include "CounterMgr.h"
#include "MapGroup.h"
#include "GameConfig.h"

char	szCounterTable[] = "cq_counter";
char	szControlTable[] = "cq_control";
#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }
CCounterMgr::CCounterMgr()
{
	m_tSave.Startup(1800);
}

CCounterMgr::~CCounterMgr()
{
	ClearControls();
	ClearCounters();
}

bool CCounterMgr::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_counter");
	CAutoPtr<IRecordset> pRes1 = Database()->CreateNewRecordset(szSQL, true);
	if(pRes1)
	{
		for(UINT i = 0; i < pRes1->RecordCount(); i++)
		{
			CCounterData* pData = CCounterData::CreateNew();
			IF_OK(pData)
			{
				IF_OK(pData->Create(pRes1))
					AddCounter(pData);
				else
					SAFE_RELEASEBYOWNER(pData);
			}
			pRes1->MoveNext();
		}
	}

	sprintf(szSQL, "SELECT * FROM %s", "cq_control");
	CAutoPtr<IRecordset> pRes2 = Database()->CreateNewRecordset(szSQL, true);
	if(pRes2)
	{
		for(UINT i = 0; i < pRes2->RecordCount(); i++)
		{
			CControlData* pData = CControlData::CreateNew();
			IF_OK(pData)
			{
				IF_OK(pData->Create(pRes2))
				{
					m_setControl.insert(MAP_CONTROL::value_type(pData->GetInt(CONTROLDATA_ID_), pData));
					AddControl(pData);
				}
				else
					SAFE_RELEASEBYOWNER(pData);
			}
			pRes2->MoveNext();
		}
	}

	return true;
}

void CCounterMgr::OnTimer()
{
	if(m_tSave.ToNextTime())
		SaveAll();
}

bool CCounterMgr::IsOpen(OBJID idControl, bool bCheck, DWORD* pCount)
{
	pCount[0]	= 0;
	pCount[1]	= 0;
	pCount[2]	= 0;

	MAP_CONTROL::iterator it = m_setControl.find(idControl);
	if(it == m_setControl.end())
		return false;

	CControlData* pData = it->second;
	if(!pData)
		return false;

	if(bCheck)
		CheckControl(pData, pCount);

	return pData->GetInt(CONTROLDATA_OPEN_FLAG) > 0;
}

bool CCounterMgr::CheckControl(CControlData* pData, DWORD* pCount)
{
	CHECKF(pData);

	COUNTERINFO	setReq[3];
	memset(setReq, 0, sizeof(setReq));
	bool bOpen = false;
	if(!ParseControl(pData, setReq))
		return bOpen;

	bool bReq0 = CheckReq(setReq[0], &pCount[0]);
	bool bReq1 = CheckReq(setReq[1], &pCount[1]);
	bool bReq2 = CheckReq(setReq[2], &pCount[2]);
	bOpen = bReq0 && bReq1 && bReq2;
	if(pData->GetInt(CONTROLDATA_OPEN_FLAG) != (bOpen ? 1 : 0))
	{
		pData->SetInt(CONTROLDATA_OPEN_FLAG, bOpen);
		pData->Update();
	}

	return bOpen;
}

bool CCounterMgr::ParseControl(CControlData* pData, COUNTERINFO* pReq)
{
	CHECKF(pData);

	bool bOk = false;
	if(pData->GetInt(CONTROLDATA_TYPE0) > 0)
	{
		if(ParseReq(pData->GetInt(CONTROLDATA_TYPE0), pData->GetStr(CONTROLDATA_REQUIREMENT0), &pReq[0]))
			bOk = true;
		else
			::DataLogSave("%s: wrong parameter configuration. [id=%u][type0]", "cq_control", pData->GetInt(CONTROLDATA_ID_));
	}
	if(pData->GetInt(CONTROLDATA_TYPE1) > 0)
	{
		if(ParseReq(pData->GetInt(CONTROLDATA_TYPE1), pData->GetStr(CONTROLDATA_REQUIREMENT1), &pReq[1]))
			bOk = true;
		else
			::DataLogSave("%s: wrong parameter configuration. [id=%u][type1]", "cq_control", pData->GetInt(CONTROLDATA_ID_));
	}
	if(pData->GetInt(CONTROLDATA_TYPE2) > 0)
	{
		if(ParseReq(pData->GetInt(CONTROLDATA_TYPE2), pData->GetStr(CONTROLDATA_REQUIREMENT2), &pReq[2]))
			bOk = true;
		else
			::DataLogSave("%s: wrong parameter configuration. [id=%u][type2]", "cq_control", pData->GetInt(CONTROLDATA_ID_));
	}

	if(!bOk)
		::DataLogSave("%s: type0, type1 and type2 can't all be 0. [id=%u]", "cq_control", pData->GetInt(CONTROLDATA_ID_));
	return bOk;
}

bool CCounterMgr::ParseReq(int nType, LPCTSTR lpcszReq, COUNTERINFO* pReq)
{
	CHECKF(lpcszReq && strlen(lpcszReq));

	COUNTERINFO	info;
	memset(&info, 0, sizeof(info));
	bool bRet = false;
	info.wType = nType;
	switch(info.wType)
	{
	case 1:
	case 4:
	case 5:
		bRet = (sscanf(lpcszReq, "%u,%u", &info.dwData2, &info.dwData3) == 2);
		break;
	case 2:
	case 3:
		bRet = (sscanf(lpcszReq, "%u,%u", &info.dwData1, &info.dwData2) == 2);
		break;
	case 6:
	case 7:
		bRet = (sscanf(lpcszReq, "%u,%u,%u", &info.dwData1, &info.dwData2, &info.dwData3) == 3);
		info.dwData2 /= 100;
		break;
	case 8:
		bRet = (sscanf(lpcszReq, "%u,%u,%u", &info.dwData1, &info.dwData2, &info.dwData3) == 3);
		break;
	default:
		return false;
	}

	if(bRet)
		*pReq = info;
	return bRet;
}

bool CCounterMgr::CheckReq(COUNTERINFO info, DWORD* pCount)
{
	DWORD dwCount = GetCount(info);
	*pCount = dwCount;

	switch(info.wType)
	{
	case 0:
		return true;
	case 1:
		{
			if(dwCount <= 0)
				return false;
			DWORD dwBegin	= ::TimeAddHour(dwCount * 100, info.dwData2 * 24) / 100;
			DWORD dwEnd		= ::TimeAddHour(dwCount * 100, info.dwData3 * 24) / 100;
			DWORD dwToday	= ::TimeGet(TIME_MINUTE) / 10000;
			if(dwToday >= dwBegin && dwToday <= dwEnd)
				return true;
		}
		break;
	case 2:
	case 3:
		if(dwCount >= info.dwData2)
			return true;
		break;
	case 4:
	case 5:
	case 6:
	case 7:
		if(dwCount >= info.dwData3)
			return true;
		break;
	case 8:
		if(dwCount >= info.dwData2 && dwCount <= info.dwData3)
			return true;
		break;
	}

	return false;
}

DWORD CCounterMgr::GetCount(COUNTERINFO info)
{
	DWORD dwCount = 0;
	switch(info.wType)
	{
	case 1:
		{
			CConfigData* pConfig = ConfigSet()->QueryConfig(8000);
			if(pConfig)
				dwCount = pConfig->GetInt(CONFIGDATA_DATA1) / 10000;
		}
		break;
	case 2:
		{
			MAP_COUNTER::iterator it = m_setCounter2.find(info.dwData1);
			if(it != m_setCounter2.end() && it->second)
				dwCount = it->second->GetInt(COUNTERDATA_AMOUNT);
		}
		break;
	case 3:
		{
			MAP_COUNTERINFO::iterator it = m_setCounter3.find(info.dwData1);
			if(it != m_setCounter3.end())
				dwCount = it->second.dwData3;
		}
		break;
	case 4:
		{
			for(UINT i = 0; i < m_setCounter4.size(); i++)
			{
				CCounterData* pData = m_setCounter4[i];
				if(pData && pData->GetInt(COUNTERDATA_REQ_DATA1) == info.dwData2)
				{
					dwCount = pData->GetInt(COUNTERDATA_AMOUNT);
					break;
				}
			}
		}
		break;
	case 5:
		{
			for(UINT i = 0; i < m_setCounter5.size(); i++)
			{
				if(m_setCounter5[i].dwData2 == info.dwData2)
				{
					dwCount = m_setCounter5[i].dwData3;
					break;
				}
			}
		}
		break;
	case 6:
		{
			for(UINT i = 0; i < m_setCounter6.size(); i++)
			{
				CCounterData* pData = m_setCounter6[i];
				if(pData && pData->GetInt(COUNTERDATA_REQ_DATA0) == info.dwData1 && pData->GetInt(COUNTERDATA_REQ_DATA1) == info.dwData2)
				{
					dwCount = pData->GetInt(COUNTERDATA_AMOUNT);
					break;
				}
			}
		}
		break;
	case 7:
		{
			for(UINT i = 0; i < m_setCounter7.size(); i++)
			{
				if(m_setCounter7[i].dwData1 == info.dwData1 && m_setCounter7[i].dwData2 == info.dwData2)
				{
					dwCount = m_setCounter7[i].dwData3;
					break;
				}
			}
		}
		break;
	case 8:
		{
			MAP_COUNTER::iterator it = m_setCounter8.find(info.dwData1);
			if(it != m_setCounter8.end() && it->second)
				dwCount = it->second->GetInt(COUNTERDATA_AMOUNT);
		}
		break;
	}

	return dwCount;
}

bool CCounterMgr::AddCounter(CCounterData* pData)
{
	CHECKF(pData);

	switch((WORD)pData->GetInt(COUNTERDATA_TYPE))
	{
	case 1:
		return true;
	case 2:
		m_setCounter2[pData->GetInt(COUNTERDATA_REQ_DATA0)] = pData;
		return true;
	case 4:
		m_setCounter4.push_back(pData);
		return true;
	case 6:
		m_setCounter6.push_back(pData);
		return true;
	case 8:
		m_setCounter8[pData->GetInt(COUNTERDATA_REQ_DATA0)] = pData;
		return true;
	}

	return false;
}

bool CCounterMgr::AddControl(CControlData* pData)
{
	CHECKF(pData);

	COUNTERINFO	setReq[3];
	memset(setReq, 0, sizeof(setReq));
	bool bRet = false;
	if(ParseControl(pData, setReq))
	{
		bRet &= InitCounter(setReq[0]);
		bRet &= InitCounter(setReq[1]);
		bRet &= InitCounter(setReq[2]);
	}

	return bRet;
}

bool CCounterMgr::InitCounter(COUNTERINFO info)
{
	switch(info.wType)
	{
	case 0:
	case 1:
		return true;
	case 2:
		{
			if(m_setCounter2.find(info.dwData1) != m_setCounter2.end())
				return true;

			CCounterData* pData = CCounterData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(Database(), ID_NONE))
			{
				SAFE_RELEASEBYOWNER(pData);
				return false;
			}
			pData->SetInt(COUNTERDATA_TYPE, info.wType);
			pData->SetInt(COUNTERDATA_REQ_DATA0, info.dwData1);
			pData->SetInt(COUNTERDATA_REQ_DATA1, 0);
			pData->SetInt(COUNTERDATA_AMOUNT, 0);
			pData->InsertRecord();
			m_setCounter2[info.dwData1] = pData;
			return true;
		}
		break;
	case 3:
		{
			if(m_setCounter3.find(info.dwData1) != m_setCounter3.end())
				return true;

			COUNTERINFO	data;
			data.wType		= info.wType;
			data.dwData1	= info.dwData1;
			data.dwData2	= 0;
			data.dwData3	= 0;
			m_setCounter3[info.dwData1] = data;
			return true;
		}
		break;
	case 4:
		{
			for(VEC_COUNTER::iterator it = m_setCounter4.begin(); it != m_setCounter4.end(); it++)
			{
				if(*it && (*it)->GetInt(COUNTERDATA_REQ_DATA1) == info.dwData2)
					return true;
			}

			CCounterData* pData = CCounterData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(Database(), ID_NONE))
			{
				SAFE_RELEASEBYOWNER(pData);
				return false;
			}
			DWORD dwAmount = CountUser(info.dwData2);
			pData->SetInt(COUNTERDATA_TYPE, info.wType);
			pData->SetInt(COUNTERDATA_REQ_DATA0, 0);
			pData->SetInt(COUNTERDATA_REQ_DATA1, info.dwData2);
			pData->SetInt(COUNTERDATA_AMOUNT, dwAmount);
			pData->InsertRecord();
			m_setCounter4.push_back(pData);
			return true;
		}
		break;
	case 5:
		{
			for(VEC_COUNTERINFO::iterator it = m_setCounter5.begin(); it != m_setCounter5.end(); it++)
			{
				if(it->dwData2 == info.dwData2)
					return true;
			}

			COUNTERINFO	data;
			data.wType		= info.wType;
			data.dwData1	= 0;
			data.dwData2	= info.dwData2;
			data.dwData3	= 0;
			m_setCounter5.push_back(data);
			return true;
		}
		break;
	case 6:
		{
			for(VEC_COUNTER::iterator it = m_setCounter6.begin(); it != m_setCounter6.end(); it++)
			{
				if(*it && (*it)->GetInt(COUNTERDATA_REQ_DATA0) == info.dwData1 && (*it)->GetInt(COUNTERDATA_REQ_DATA1) == info.dwData2)
					return true;
			}

			CCounterData* pData = CCounterData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(Database(), ID_NONE))
			{
				SAFE_RELEASEBYOWNER(pData);
				return false;
			}
			DWORD dwAmount = CountEudemon(info.dwData1, info.dwData2);
			pData->SetInt(COUNTERDATA_TYPE, info.wType);
			pData->SetInt(COUNTERDATA_REQ_DATA0, info.dwData1);
			pData->SetInt(COUNTERDATA_REQ_DATA1, info.dwData2);
			pData->SetInt(COUNTERDATA_AMOUNT, dwAmount);
			pData->InsertRecord();
			m_setCounter6.push_back(pData);
			return true;
		}
		break;
	case 7:
		{
			for(VEC_COUNTERINFO::iterator it = m_setCounter7.begin(); it != m_setCounter7.end(); it++)
			{
				if(it->dwData1 == info.dwData1 && it->dwData2 == info.dwData2)
					return true;
			}

			COUNTERINFO	data;
			data.wType		= info.wType;
			data.dwData1	= info.dwData1;
			data.dwData2	= info.dwData2;
			data.dwData3	= 0;
			m_setCounter7.push_back(data);
			return true;
		}
		break;
	case 8:
		{
			if(m_setCounter8.find(info.dwData1) != m_setCounter8.end())
				return true;

			CCounterData* pData = CCounterData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(Database(), ID_NONE))
			{
				SAFE_RELEASEBYOWNER(pData);
				return false;
			}
			pData->SetInt(COUNTERDATA_TYPE, info.wType);
			pData->SetInt(COUNTERDATA_REQ_DATA0, info.dwData1);
			pData->SetInt(COUNTERDATA_REQ_DATA1, 0);
			pData->SetInt(COUNTERDATA_AMOUNT, 0);
			pData->InsertRecord();
			m_setCounter8[info.dwData1] = pData;
			return true;
		}
		break;
	}

	return false;
}

DWORD CCounterMgr::CountEudemon(DWORD idClass, DWORD nStar)
{
	char szSQL[1024];
	if(idClass == 0)
		sprintf(szSQL, "SELECT COUNT(*) AS amount FROM %s as e LEFT JOIN %s AS u ON e.player_id=u.id WHERE e.star_lev>=%d AND (e.reborn_times>0 OR e.item_type%%10>0)",
				"cq_eudemon", "cq_user", nStar * 100);
	else
		sprintf(szSQL, "SELECT COUNT(*) AS amount FROM %s as e LEFT JOIN %s AS u ON e.player_id=u.id WHERE ((e.item_type%%1000)-(e.item_type)%%10)=%u AND e.star_lev>=%d AND (e.reborn_times>0 OR e.item_type%%10>0)",
				"cq_eudemon", "cq_user", idClass % 1000 - idClass % 10, nStar * 100);

	DWORD dwAmount = 0;
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes && pRes->RecordCount() > 0)
		dwAmount = pRes->GetInt(0);

	return dwAmount;
}

DWORD CCounterMgr::CountUser(int nLevel)
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT COUNT(*) AS amount FROM %s WHERE level>=%d", "cq_user", nLevel);

	DWORD dwAmount = 0;
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes && pRes->RecordCount() > 0)
		dwAmount = pRes->GetInt(0);

	return dwAmount;
}

void CCounterMgr::EudStarUp(DWORD idType, int nOldStar, int nNewStar)
{
	DWORD idClass = ItemTypeClass(idType);
	for(VEC_COUNTER::iterator it = m_setCounter6.begin(); it != m_setCounter6.end(); it++)
	{
		CCounterData* pData = *it;
		if(pData && pData->GetInt(COUNTERDATA_REQ_DATA0) == idClass
				&& pData->GetInt(COUNTERDATA_REQ_DATA1) > nOldStar && pData->GetInt(COUNTERDATA_REQ_DATA1) <= nNewStar)
		{
			DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
			if(dwAmount < 0xFFFFFFFF)
				pData->SetInt(COUNTERDATA_AMOUNT, dwAmount + 1);
		}
	}
}

void CCounterMgr::EudStarDown(DWORD idType, int nStar)
{
	DWORD idClass = ItemTypeClass(idType);
	for(VEC_COUNTER::iterator it = m_setCounter6.begin(); it != m_setCounter6.end(); it++)
	{
		CCounterData* pData = *it;
		if(pData && pData->GetInt(COUNTERDATA_REQ_DATA0) == idClass && pData->GetInt(COUNTERDATA_REQ_DATA1) <= nStar)
		{
			DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
			if(dwAmount > 0)
				pData->SetInt(COUNTERDATA_AMOUNT, dwAmount - 1);
		}
	}
}

void CCounterMgr::MemEudStarUp(DWORD idType, int nOldStar, int nNewStar)
{
	DWORD idClass = ItemTypeClass(idType);
	for(VEC_COUNTERINFO::iterator it = m_setCounter7.begin(); it != m_setCounter7.end(); it++)
	{
		if(it->dwData1 == idClass && it->dwData2 > nOldStar && it->dwData2 <= nNewStar && it->dwData3 < 0xFFFFFFFF)
			it->dwData3++;
	}
}

void CCounterMgr::MemEudAdd(DWORD idType, int nStar)
{
	DWORD idClass = ItemTypeClass(idType);
	for(VEC_COUNTERINFO::iterator it = m_setCounter7.begin(); it != m_setCounter7.end(); it++)
	{
		if(it->dwData1 == idClass && it->dwData2 <= nStar && it->dwData3 < 0xFFFFFFFF)
			it->dwData3++;
	}
}

void CCounterMgr::MemEudDel(DWORD idType, int nStar)
{
	DWORD idClass = ItemTypeClass(idType);
	for(VEC_COUNTERINFO::iterator it = m_setCounter7.begin(); it != m_setCounter7.end(); it++)
	{
		if(it->dwData1 == idClass && it->dwData2 <= nStar && it->dwData3 > 0)
			it->dwData3--;
	}
}

void CCounterMgr::UserLevelUp4(int nOldLev, int nNewLev)
{
	for(VEC_COUNTER::iterator it = m_setCounter4.begin(); it != m_setCounter4.end(); it++)
	{
		CCounterData* pData = *it;
		if(pData && pData->GetInt(COUNTERDATA_REQ_DATA1) > nOldLev && pData->GetInt(COUNTERDATA_REQ_DATA1) <= nNewLev)
		{
			DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
			if(dwAmount < 0xFFFFFFFF)
				pData->SetInt(COUNTERDATA_AMOUNT, dwAmount + 1);
		}
	}
}

void CCounterMgr::UserLevelDown4(int nLev)
{
	for(VEC_COUNTER::iterator it = m_setCounter4.begin(); it != m_setCounter4.end(); it++)
	{
		CCounterData* pData = *it;
		if(pData && pData->GetInt(COUNTERDATA_REQ_DATA1) <= nLev)
		{
			DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
			if(dwAmount > 0)
				pData->SetInt(COUNTERDATA_AMOUNT, dwAmount - 1);
		}
	}
}

void CCounterMgr::UserLevelUp5(int nOldLev, int nNewLev)
{
	for(VEC_COUNTERINFO::iterator it = m_setCounter5.begin(); it != m_setCounter5.end(); it++)
	{
		if(it->dwData2 > nOldLev && it->dwData2 <= nNewLev && it->dwData3 < 0xFFFFFFFF)
			it->dwData3++;
	}
}

void CCounterMgr::UserEnter(int nLev)
{
	for(VEC_COUNTERINFO::iterator it = m_setCounter5.begin(); it != m_setCounter5.end(); it++)
	{
		if(it->dwData2 <= nLev && it->dwData3 < 0xFFFFFFFF)
			it->dwData3++;
	}
}

void CCounterMgr::UserLeave(int nLev)
{
	for(VEC_COUNTERINFO::iterator it = m_setCounter5.begin(); it != m_setCounter5.end(); it++)
	{
		if(it->dwData2 <= nLev && it->dwData3 < 0xFFFFFFFF)
			it->dwData3--;
	}
}

void CCounterMgr::AddKillCount(DWORD idType)
{
	MAP_COUNTER::iterator it = m_setCounter2.find(idType);
	if(it != m_setCounter2.end())
	{
		CCounterData* pData = it->second;
		IF_OK(pData)
		{
			DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
			if(dwAmount < 0xFFFFFFFF)
				pData->SetInt(COUNTERDATA_AMOUNT, dwAmount + 1);
		}
	}

	MAP_COUNTERINFO::iterator iter = m_setCounter3.find(idType);
	if(iter != m_setCounter3.end() && iter->second.dwData3 < 0xFFFFFFFF)
		iter->second.dwData3++;
}

void CCounterMgr::AddCounterValue(DWORD idKey, DWORD nAdd)
{
	MAP_COUNTER::iterator it = m_setCounter8.find(idKey);
	if(it == m_setCounter8.end())
		return;

	CCounterData* pData = it->second;
	IF_OK(pData)
	{
		DWORD dwAmount = pData->GetInt(COUNTERDATA_AMOUNT);
		if(0xFFFFFFFF - nAdd > dwAmount)
			pData->SetInt(COUNTERDATA_AMOUNT, dwAmount + nAdd);
	}
}

void CCounterMgr::ClearControls()
{
	for(MAP_CONTROL::iterator it = m_setControl.begin(); it != m_setControl.end(); it++)
	{
		CControlData* pData = it->second;
		SAFE_RELEASEBYOWNER(pData);
	}
	m_setControl.clear();
}

void CCounterMgr::ClearCounters()
{
	m_setCounter5.clear();
	m_setCounter7.clear();
	m_setCounter3.clear();

	for(UINT i = 0; i < m_setCounter4.size(); i++)
	{
		CCounterData* pData = m_setCounter4[i];
		if(pData)
		{
			pData->Update();
			SAFE_RELEASEBYOWNER(pData);
		}
	}
	m_setCounter4.clear();

	for(UINT i = 0; i < m_setCounter6.size(); i++)
	{
		CCounterData* pData = m_setCounter6[i];
		if(pData)
		{
			pData->Update();
			SAFE_RELEASEBYOWNER(pData);
		}
	}
	m_setCounter6.clear();

	for(MAP_COUNTER::iterator it = m_setCounter2.begin(); it != m_setCounter2.end(); it++)
	{
		CCounterData* pData = it->second;
		if(pData)
		{
			pData->Update();
			SAFE_RELEASEBYOWNER(pData);
		}
	}
	m_setCounter2.clear();

	for(MAP_COUNTER::iterator it = m_setCounter8.begin(); it != m_setCounter8.end(); it++)
	{
		CCounterData* pData = it->second;
		if(pData)
		{
			pData->Update();
			SAFE_RELEASEBYOWNER(pData);
		}
	}
	m_setCounter8.clear();
}

void CCounterMgr::SaveAll()
{
	for(MAP_COUNTER::iterator it = m_setCounter2.begin(); it != m_setCounter2.end(); it++)
	{
		if(it->second)
			it->second->Update();
	}
	for(MAP_COUNTER::iterator it = m_setCounter8.begin(); it != m_setCounter8.end(); it++)
	{
		if(it->second)
			it->second->Update();
	}
	for(UINT i = 0; i < m_setCounter4.size(); i++)
	{
		if(m_setCounter4[i])
			m_setCounter4[i]->Update();
	}
	for(UINT i = 0; i < m_setCounter6.size(); i++)
	{
		if(m_setCounter6[i])
			m_setCounter6[i]->Update();
	}
}

DWORD CCounterMgr::ItemTypeClass(DWORD idType)
{
	if(!idType)
		return 0;

	DWORD idLow = idType % 10000;
	return idLow % 1000 - idLow % 10 + 1071000;
}

void CCounterMgr::UserLevelUp(int nOldLev, int nNewLev)
{
	UserLevelUp4(nOldLev, nNewLev);
	UserLevelUp5(nOldLev, nNewLev);
}

void CCounterMgr::EudemonStarUp(DWORD idType, int nOldStar, int nNewStar)
{
	EudStarUpAll(idType, nOldStar, nNewStar);
	MemEudStarUpAll(idType, nOldStar, nNewStar);
}

void CCounterMgr::EudStarUpAll(DWORD idType, int nOldStar, int nNewStar)
{
	EudStarUp(0, nOldStar, nNewStar);
	EudStarUp(idType, nOldStar, nNewStar);
}

void CCounterMgr::EudStarDownAll(DWORD idType, int nStar)
{
	EudStarDown(0, nStar);
	EudStarDown(idType, nStar);
}

void CCounterMgr::MemEudStarUpAll(DWORD idType, int nOldStar, int nNewStar)
{
	MemEudStarUp(0, nOldStar, nNewStar);
	MemEudStarUp(idType, nOldStar, nNewStar);
}

void CCounterMgr::MemEudAddAll(DWORD idType, int nStar)
{
	MemEudAdd(0, nStar);
	MemEudAdd(idType, nStar);
}

void CCounterMgr::MemEudDelAll(DWORD idType, int nStar)
{
	MemEudDel(0, nStar);
	MemEudDel(idType, nStar);
}
