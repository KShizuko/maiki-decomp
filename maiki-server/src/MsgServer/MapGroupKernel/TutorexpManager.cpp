#include "TutorexpManager.h"
#include "MapGroup.h"
#include "AutoPtr.h"
CTutorexpManager::CTutorexpManager()
{
}

CTutorexpManager::~CTutorexpManager()
{
	for(MAP_TUTOREXP::iterator iter = m_setTutorexp.begin(); iter != m_setTutorexp.end(); iter++)
	{
		TUTOREXP_INFO* pInfo = iter->second;
		if(pInfo)	{ SAFE_RELEASE(pInfo->pData); delete pInfo; }

		ASSERT(!"tutorexp mgr leak.");
	}
}

CTutorexpData* CTutorexpManager::CreateTutorexp(const TUTOREXP_ST* pSt)
{
	OBJID idTutor	= pSt->idTutor;
	CTutorexpData* pData = CTutorexpData::CreateNew();
	if(!pData)
		return NULL;
	if(!pData->Create(idTutor, Database()))
		return NULL;
	if(pData->GetID() != ID_NONE)
		return NULL;
	pData->SetInt(TUTOREXPDATA_ID, idTutor);
	pData->SetInt(TUTOREXPDATA_TUTOR_LEV, pSt->nTutorLev);
	pData->InsertRecord();
	TUTOREXP_INFO* pInfo = new TUTOREXP_INFO;
	CHECKF(pInfo);
	pInfo->setUser.push_back(idTutor);
	pInfo->pData	= pData;
	m_setTutorexp.insert(MAP_TUTOREXP::value_type(idTutor, pInfo));
	return pData;
}

CTutorexpData* CTutorexpManager::AddTutorexpRef(OBJID idUser, OBJID idTutor)
{
	MAP_TUTOREXP::iterator iter = m_setTutorexp.find(idTutor);
	if(iter != m_setTutorexp.end())
	{
		TUTOREXP_INFO* pInfo = iter->second;
		CHECKF(pInfo);
		UINT i = 0;
		for(i = 0; i < pInfo->setUser.size(); i++)
		{
			if(pInfo->setUser[i] == idUser)
				break;
		}
		if(i == pInfo->setUser.size())
			pInfo->setUser.push_back(idUser);
		return pInfo->pData;
	}

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM cq_tutorexp WHERE tutor_id=%u", idTutor);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return NULL;
	CTutorexpData* pData = CTutorexpData::CreateNew();
	if(!pData || !pData->Create(pRes))
		return NULL;
	TUTOREXP_INFO* pInfo = new TUTOREXP_INFO;
	CHECKF(pInfo);
	pInfo->setUser.push_back(idUser);
	pInfo->pData	= pData;
	m_setTutorexp.insert(MAP_TUTOREXP::value_type(idTutor, pInfo));
	return pData;
}

void CTutorexpManager::ReleaseTutorexpRef(OBJID idUser, OBJID idTutor)
{
	MAP_TUTOREXP::iterator iter = m_setTutorexp.find(idTutor);
	if(iter == m_setTutorexp.end())
		return;
	TUTOREXP_INFO* pInfo = iter->second;
	if(!pInfo)
		return;
	for(int i = pInfo->setUser.size() - 1; i >= 0; i--)
	{
		if(pInfo->setUser[i] == idUser)
		{
			pInfo->setUser.erase(pInfo->setUser.begin() + i);
			break;
		}
	}
	if(pInfo->setUser.size() == 0)
	{
		m_setTutorexp.erase(idTutor);
		SAFE_RELEASE(pInfo->pData);
		delete pInfo;
	}
}

CTutorexpData* CTutorexpManager::QueryTutorexp(OBJID idTutor)
{
	MAP_TUTOREXP::iterator iter = m_setTutorexp.find(idTutor);
	if(iter == m_setTutorexp.end())
		return NULL;
	TUTOREXP_INFO* pInfo = iter->second;
	CHECKF(pInfo);
	return pInfo->pData;
}

CTutorexpManager::MAP_USERDATA	CTutorexpManager::s_setUserData;

TUTOREXP_USERDATA* CTutorexpManager::QueryUserData(OBJID idUser)
{
	MAP_USERDATA::iterator iter = s_setUserData.find(idUser);
	if(iter == s_setUserData.end())
		return NULL;
	return &iter->second;
}

void CTutorexpManager::SetUserData0(int nData, OBJID idUser)
{
	MAP_USERDATA::iterator iter = s_setUserData.find(idUser);
	if(iter != s_setUserData.end())
	{
		iter->second.nPart1	= nData;
		iter->second.nPart2	= 0;
		return;
	}
	TUTOREXP_USERDATA	info;
	info.nPart1	= nData;
	info.nPart2	= 0;
	s_setUserData.insert(MAP_USERDATA::value_type(idUser, info));
}

void CTutorexpManager::SetUserData1(int nData, OBJID idUser)
{
	MAP_USERDATA::iterator iter = s_setUserData.find(idUser);
	if(iter != s_setUserData.end())
	{
		iter->second.nPart2	= nData;
		return;
	}
	TUTOREXP_USERDATA	info;
	info.nPart1	= 0;
	info.nPart2	= nData;
	s_setUserData.insert(MAP_USERDATA::value_type(idUser, info));
}
