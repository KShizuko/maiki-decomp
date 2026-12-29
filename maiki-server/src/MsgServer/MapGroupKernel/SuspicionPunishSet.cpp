#include "SuspicionPunishSet.h"
#include "MapGroup.h"

char	szSusPunishTable[] = "cq_suspicion_punish";
CSusPunishSet::CSusPunishSet()
{
}

CSusPunishSet::~CSusPunishSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CSusPunishData* pData = it->second;
		SAFE_RELEASE(pData);
	}
}

bool CSusPunishSet::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_suspicion_punish");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CSusPunishData* pData = CSusPunishData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(pRes))
				return false;

			m_map[pRes->GetInt(0)] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CSusPunishData* CSusPunishSet::QueryPunish(SUS_SET& setSus)
{
	if(setSus.size() == 0)
		return NULL;

	SUS_SET	setNeed;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		setNeed.clear();
		CSusPunishData* pData = it->second;
		if(pData)
		{
			for(int i = 0; i < 8; i++)
			{
				int nType = pData->GetInt((SUSPUNISHDATA)(SUSPUNISHDATA_SUSPICION1 + i));
				if(nType > 0)
					setNeed[nType]++;
			}

			if(IsMatch(setSus, setNeed))
				return pData;
		}
	}

	return NULL;
}

bool CSusPunishSet::IsMatch(SUS_SET& setSus, SUS_SET& setNeed)
{
	if(setSus.size() == 0 || setNeed.size() == 0)
		return false;
	if(setSus.size() < setNeed.size())
		return false;

	for(SUS_SET::iterator it = setNeed.begin(); it != setNeed.end(); it++)
	{
		SUS_SET::iterator iter = setSus.find(it->first);
		if(iter == setSus.end() || iter->second < it->second)
			return false;
	}

	return true;
}
