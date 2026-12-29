#include "SkillData.h"
#include "MapGroup.h"
#include "AutoPtr.h"
char	szSkillTable[]	= "cq_skill";
MYHEAP_IMPLEMENTATION(CSkillData,s_heap)
CSkillData::~CSkillData()
{
	SAFE_RELEASE(m_pData);
}
bool CSkillData::Create(IRecordset* pRes)
{
	m_pData	= CGameSkillData::CreateNew();
	if(m_pData && m_pData->Create(pRes))
		return true;

	SAFE_RELEASE(m_pData);
	return false;
}
bool CSkillData::Create(IDatabase* pDb, OBJID id)
{
	m_pData	= CGameSkillData::CreateNew();
	if(m_pData && m_pData->Create(pDb, id))
		return true;

	SAFE_RELEASE(m_pData);
	return false;
}
LPCTSTR CSkillData::GetStr(int nIdx)
{

	CHECKF(m_pData);
	if(!m_pType)
	{
		IF_NOT(FindType())
		{
			LOGERROR("CSkillData::GetStr: skill type not found. type[%d],level[%d]", m_pData->GetInt(SKILLDATA_TYPE), m_pData->GetInt(SKILLDATA_LEVEL));
			return NULL;
		}
	}
	if(nIdx < SKILLTYPEDATA_OFFSET)
		return m_pData->GetStr((SKILLDATA)nIdx);
	return m_pType->GetStr((SKILLTYPEDATA)(nIdx - SKILLTYPEDATA_OFFSET));
}
int CSkillData::GetInt(int nIdx)
{

	CHECKF(m_pData);

	if(!m_pType)
	{
		IF_NOT(FindType())
		{
			LOGERROR("CSkillData::GetInt: skill type not found. type[%d],level[%d]", m_pData->GetInt(SKILLDATA_TYPE), m_pData->GetInt(SKILLDATA_LEVEL));
			return 0;
		}
	}
	if(nIdx < SKILLTYPEDATA_OFFSET)
		return m_pData->GetInt((SKILLDATA)nIdx);
	return m_pType->GetInt((SKILLTYPEDATA)(nIdx - SKILLTYPEDATA_OFFSET));
}
void CSkillData::SetInt(int nIdx, int nData)
{

	CHECK(nIdx < SKILLTYPEDATA_OFFSET);
	m_pData->SetInt((SKILLDATA)nIdx, nData);

	if(nIdx == SKILLDATA_LEVEL)
	{

		CHECK(FindType());
	}
}
bool CSkillData::FindType()
{

	CHECKF(m_pData);
	if(m_pData->GetInt(SKILLDATA_TYPE) >= 500 && m_pData->GetInt(SKILLDATA_TYPE) < 600)
		m_pType	= SkillType()->QuerySkillType(m_pData->GetInt(SKILLDATA_TYPE), 0);
	else
		m_pType	= SkillType()->QuerySkillType(m_pData->GetInt(SKILLDATA_TYPE), m_pData->GetInt(SKILLDATA_LEVEL));
	return m_pType != NULL;
}
