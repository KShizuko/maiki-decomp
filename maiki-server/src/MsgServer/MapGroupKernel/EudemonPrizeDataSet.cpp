#include "EudemonPrizeDataSet.h"
#include "MapGroup.h"

char	szEudPrizeTable[] = "cq_eudemon_prize_list";
CEudemonPrizeSet::~CEudemonPrizeSet()
{
	for(MAP_PRIZE::iterator it = m_setPrize.begin(); it != m_setPrize.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CEudemonPrizeSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_prize_list");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID idWinner = pRes->GetInt(EUDPRIZEDATA_WINNER_ID);
			CEudPrizeData* pData = CEudPrizeData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			CEudPrizeData* pOld = m_setPrize[idWinner];
			if(!pOld || pOld->GetInt(EUDPRIZEDATA_BONUS_TYPE) > pData->GetInt(EUDPRIZEDATA_BONUS_TYPE))
				m_setPrize[idWinner] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

int CEudemonPrizeSet::GetPrizeAmount(int nBonusType)
{
	switch(nBonusType)
	{
	case 1000:
		return 270000;
	case 2000:
		return 81000;
	case 3001:
		return 13500;
	case 3002:
		return 5400;
	case 3003:
		return 2700;
	default:
		if(nBonusType >= 3004 && nBonusType <= 3010)
			return 1350;
		if(nBonusType >= 3011 && nBonusType <= 3020)
			return 810;
		if(nBonusType >= 3021 && nBonusType <= 3100)
			return 540;
	}

	return 0;
}
