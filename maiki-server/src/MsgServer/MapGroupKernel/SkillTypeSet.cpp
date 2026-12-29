#include "SkillTypeSet.h"
#include "MapGroup.h"

char	szSkillTypeTable[] = "cq_lifeskilltype";
CSkillType::CSkillType()
{
}

CSkillType::~CSkillType()
{
	for(MAP_TYPE::iterator it = m_setType.begin(); it != m_setType.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CSkillType::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_lifeskilltype");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			int nType	= pRes->GetInt(SKILLTYPEDATA_TYPE);
			int nLevel	= pRes->GetInt(SKILLTYPEDATA_LEVEL);
			CHECKF(nType <= 65535);

			int nKey = (nType << 16) | nLevel;
			CSkillTypeData* pData = CSkillTypeData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setType[nKey] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CSkillTypeData* CSkillType::QuerySkillType(int nType, int nLevel)
{
	int nKey = (nType << 16) | nLevel;
	return m_setType[nKey];
}
