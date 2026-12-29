#include "CastleBuildType.h"
#include "MapGroup.h"

char	szBuildTypeTable[] = "cq_buildingtype";
CCastleBuildTypeSet::CCastleBuildTypeSet()		{}
CCastleBuildTypeSet::~CCastleBuildTypeSet()
{
	for(MAP_BUILDTYPE::iterator it = m_setBuildType.end(); it != m_setBuildType.end(); it++)
	{
		CBuildTypeData* pData = it->second;
		if(pData)
		{
			pData->Update();
			pData->Release();
		}
	}
	m_setBuildType.clear();
}

bool CCastleBuildTypeSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_buildingtype");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID id = pRes->GetInt(BUILDTYPEDATA_ID_);
			CBuildTypeData* pData = CBuildTypeData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setBuildType[id] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CBuildTypeData* CCastleBuildTypeSet::QueryBuildType(OBJID idType)
{
	MAP_BUILDTYPE::iterator it = m_setBuildType.find(idType);
	if(it != m_setBuildType.end())
		return it->second;

	return NULL;
}
