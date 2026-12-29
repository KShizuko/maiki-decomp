#include "VarData.h"
#include "MapGroup.h"

MYHEAP_IMPLEMENTATION(CVarDataSet,s_heap)
CVarDataSet::CVarDataSet()
{
	m_pDb	= NULL;
}

CVarDataSet::~CVarDataSet()
{
}
void CVarDataSet::Release()
{
	Save();
	delete this;
}
bool CVarDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	m_pDb	= pDb;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_vardata");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	idObj	= pRes->GetInt(1);
			int		nType	= pRes->GetInt(2);
			if(idObj)
			{
				int nData = pRes->GetInt(3);
				MAP_VAR::iterator iter = m_setVar.find(nType);
				if(iter != m_setVar.end())
				{
					MAP_DATA::iterator it = iter->second.find(idObj);
					if(it != iter->second.end())
						it->second = nData;
					else
						iter->second.insert(MAP_DATA::value_type(idObj, nData));
				}
				else
				{
					MAP_DATA setData;
					setData.insert(MAP_DATA::value_type(idObj, nData));
					m_setVar.insert(MAP_VAR::value_type(nType, setData));
				}
			}
			pRes->MoveNext();
		}
	}

	sprintf(szSQL, "DELETE FROM %s WHERE id>=0", "cq_vardata");
	m_pDb->ExecuteSQL(szSQL, false);
	return true;
}

int* CVarDataSet::QueryData(OBJID idObj, int nType)
{
	if(!idObj)
		return NULL;

	MAP_VAR::iterator iter = m_setVar.find(nType);
	if(iter == m_setVar.end())
		return NULL;

	MAP_DATA::iterator it = iter->second.find(idObj);
	if(it == iter->second.end())
		return NULL;

	return &it->second;
}

void CVarDataSet::SetData(OBJID idObj, int nType, int nData)
{
	if(!idObj)
		return;

	MAP_VAR::iterator iter = m_setVar.find(nType);
	if(iter != m_setVar.end())
	{
		MAP_DATA::iterator it = iter->second.find(idObj);
		if(it != iter->second.end())
			it->second = nData;
		else
			iter->second.insert(MAP_DATA::value_type(idObj, nData));
	}
	else
	{
		MAP_DATA setData;
		setData.insert(MAP_DATA::value_type(idObj, nData));
		m_setVar.insert(MAP_VAR::value_type(nType, setData));
	}
}

void CVarDataSet::ClearType(int nType)
{
	MAP_VAR::iterator iter = m_setVar.find(nType);
	if(iter != m_setVar.end())
		iter->second.clear();
}

void CVarDataSet::Save()
{
	if(!m_pDb)
		return;

	char szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE id>=0", "cq_vardata");
	m_pDb->ExecuteSQL(szSQL, false);

	for(MAP_VAR::iterator iter = m_setVar.begin(); iter != m_setVar.end(); iter++)
	{
		for(MAP_DATA::iterator it = iter->second.begin(); it != iter->second.end(); it++)
		{
			sprintf(szSQL, "INSERT INTO %s set obj_id=%u,type=%u,data0=%d", "cq_vardata", it->first, iter->first, it->second);
			m_pDb->ExecuteSQL(szSQL, false);
		}
	}
}

void CVarDataSet::OnTimer(int* pTimerState)
{
	if(pTimerState && pTimerState[2] && pTimerState[0] == 0 && pTimerState[1] == 0)
		ClearType(1);
}
