#include "TutorDataSet.h"
#include "GameObjOrderSet.h"
#include "AutoPtr.h"
#include "MapGroup.h"

char	szBattleLimitTable[]	= "cq_battle_limit_type";
char	szTutorTypeTable[]		= "cq_tutor_type";
CBattleLimitSet::CBattleLimitSet()	{ m_setData = NULL; }
CBattleLimitSet::~CBattleLimitSet()
{

	SAFE_RELEASE(m_setData);
}
bool CBattleLimitSet::Create()
{
	m_setData	= CGameObjOrderSet<CBattleLimitData>::CreateNew(true);

	CHECKF(m_setData);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_battle_limit_type");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CBattleLimitData* pData = CBattleLimitData::CreateNew();

			CHECKF(pData);
			if(pData->Create(pRes))
				m_setData->AddObj(pData);
			pRes->MoveNext();
		}
	}
	return true;
}
CTutorTypeSet::CTutorTypeSet()	{ m_setData = NULL; }
CTutorTypeSet::~CTutorTypeSet()
{

	SAFE_RELEASE(m_setData);
}
bool CTutorTypeSet::Create()
{
	m_setData	= CGameObjOrderSet<CTutorTypeData>::CreateNew(true);

	CHECKF(m_setData);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_tutor_type");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CTutorTypeData* pData = CTutorTypeData::CreateNew();

			CHECKF(pData);
			if(pData->Create(pRes))
				m_setData->AddObj(pData);
			pRes->MoveNext();
		}
	}
	return true;
}
CTutorTypeData* CTutorTypeSet::QueryTutorType(int nLev)
{
	int nAmount = m_setData->GetAmount();
	if(nAmount <= 0)
		return NULL;
	CTutorTypeData* pData = m_setData->GetObj(nLev + 1);
	if(!pData)
		pData = m_setData->GetObjByIndex(nAmount - 1);
	return pData;
}
CStudentTypeSet::CStudentTypeSet()	{}
CStudentTypeSet::~CStudentTypeSet()	{}
bool CStudentTypeSet::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ORDER BY student_type, student_rank", "cq_student_type");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			STUDENTTYPE	st;
			st.nRank		= pRes->GetInt(1);
			st.nType		= pRes->GetInt(2);
			st.nUserLevMin	= pRes->GetInt(3);
			st.nUserLevMax	= pRes->GetInt(4);
			st.nUplevTime	= pRes->GetInt(5);
			st.nGodTime		= pRes->GetInt(6);
			st.nRebornTimes	= pRes->GetInt(7);
			if(st.nType == 0)
				m_setType0.push_back(st);
			else if(st.nType == 1)
				m_setType1.push_back(st);
			else
				ASSERT(!"Invalid data.");
			pRes->MoveNext();
		}
	}
	return true;
}
const STUDENTTYPE* CStudentTypeSet::QueryByRank(int nType, int nRank)
{
	STUDENT_SET* pSet = NULL;
	if(nType == 0)
		pSet = &m_setType0;
	else if(nType == 1)
		pSet = &m_setType1;
	if(!pSet)
		return NULL;
	for(UINT i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].nRank == nRank)
			return &(*pSet)[i];
	}
	return NULL;
}
const STUDENTTYPE* CStudentTypeSet::QueryByLev(int nType, int nLev)
{
	STUDENT_SET* pSet = NULL;
	if(nType == 0)
		pSet = &m_setType0;
	else if(nType == 1)
		pSet = &m_setType1;
	if(!pSet)
		return NULL;
	for(UINT i = 0; i < pSet->size(); i++)
	{
		if((*pSet)[i].nUserLevMin <= nLev && nLev <= (*pSet)[i].nUserLevMax)
			return &(*pSet)[i];
	}
	return NULL;
}
