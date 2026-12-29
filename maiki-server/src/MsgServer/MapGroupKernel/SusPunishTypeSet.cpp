#include "SusPunishTypeSet.h"
#include "MapGroup.h"

char	szPunishTypeTable[] = "cq_punish_type";
CSusPunishTypeSet::CSusPunishTypeSet()
{
}

CSusPunishTypeSet::~CSusPunishTypeSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CPunishTypeData* pData = it->second;
		SAFE_RELEASE(pData);
	}
}

bool CSusPunishTypeSet::Create()
{
	char szSQL[1024];

	sprintf(szSQL, "SELECT * FROM %s", "cq_punish_type");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CPunishTypeData* pData = CPunishTypeData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(pRes))
				return false;

			m_map[pRes->GetInt(0)] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CPunishTypeData* CSusPunishTypeSet::GetObj(int idType)
{
	MAP_DATA::iterator it = m_map.find(idType);
	if(it != m_map.end())
		return it->second;

	return NULL;
}
