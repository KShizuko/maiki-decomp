#include "LotteryData.h"
#include "MapGroup.h"

char	szLotteryTable[] = "cq_lottery";
CLotteryDataSet::CLotteryDataSet()		{}
CLotteryDataSet::~CLotteryDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CLotteryDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_lottery");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	id = pRes->GetInt(0);
			CLotteryData* pData = CLotteryData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_map[id] = pData;
			pRes->MoveNext();
		}
	}
	return true;
}
int CLotteryDataSet::SumChance(int nType, int nRank)
{
	if(m_map.size() == 0)
		return 0;

	int nSum = 0;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(LOTTERYDATA_TYPE) == nType && it->second->GetInt(LOTTERYDATA_RANK) == nRank)
			nSum += it->second->GetInt(LOTTERYDATA_CHANCE);
	}
	return nSum;
}
CLotteryData* CLotteryDataSet::Pick(int nType, int nRank, int nRand)
{
	if(m_map.size() == 0)
		return NULL;

	int nSum = 0;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(LOTTERYDATA_TYPE) == nType && it->second->GetInt(LOTTERYDATA_RANK) == nRank)
		{
			nSum += it->second->GetInt(LOTTERYDATA_CHANCE);
			if(nRand < nSum)
				return it->second;
		}
	}
	return NULL;
}
