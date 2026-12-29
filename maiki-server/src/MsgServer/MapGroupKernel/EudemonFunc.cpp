#include "EudemonFunc.h"
#include "BaseFunc.h"
#include "G_Common.h"
#include "EudemonGradeData.h"
int CalcEudemonScore(int nKind, EUDEMON_ATTR_INFO* pAttr, int nDamageType, int nRebornScore, int nCinnabarScore, CEudemonGradeData* pData, CEudemonRbnTypeData* pRbnType, SCORE_INFO* pScore)
{
	CHECKF(pAttr && pData);
	CHECKF(pRbnType);

	int nInitialLifeScore		= ::CalcEudAttrScore(pAttr->nInitLife*100, pData->GetInt(1)*100, pData->GetInt(3), pData->GetInt(2)*100, nKind, false);
	bool bReborn				= pRbnType->GetInt(1) > 0;
	int nLifeGrowRateScore		= ::CalcEudAttrScore(pAttr->nLifeGrowRate, pData->GetInt(4), pData->GetInt(6), pData->GetInt(5), nKind, bReborn);
	int nInitialMinPhyAtkScore	= ::CalcEudAttrScore(pAttr->nInitPhyAtkMin*100, pData->GetInt(7)*100, pData->GetInt(9), pData->GetInt(8)*100, nKind, false);
	bReborn						= pRbnType->GetInt(2) > 0;
	int nMinPhyAtkGrowRateScore	= ::CalcEudGrowScore(pAttr->nPhyAtkGrowRate, pData->GetInt(0x0A), pData->GetInt(0x0C), pData->GetInt(0x0B), nKind, bReborn);
	int nInitialMaxPhyAtkScore	= ::CalcEudAttrScore(pAttr->nInitPhyAtkMax*100, pData->GetInt(0x0D)*100, pData->GetInt(0x0F), pData->GetInt(0x0E)*100, nKind, false);
	int nMaxPhyAtkGrowRateScore	= ::CalcEudGrowScore(pAttr->nPhyAtkGrowRateMax, pData->GetInt(0x10), pData->GetInt(0x12), pData->GetInt(0x11), nKind, bReborn);
	int nInitialPhyDefScore		= ::CalcEudAttrScore(pAttr->nInitDef*100, pData->GetInt(0x13)*100, pData->GetInt(0x15), pData->GetInt(0x14)*100, nKind, false);
	bReborn						= pRbnType->GetInt(3) > 0;
	int nPhyDefGrowRateScore	= ::CalcEudGrowScore(pAttr->nPhyDefGrowRate, pData->GetInt(0x16), pData->GetInt(0x18), pData->GetInt(0x17), nKind, bReborn);
	int nInitialMinMgcAtkScore	= ::CalcEudAttrScore(pAttr->nInitMgcAtkMin*100, pData->GetInt(0x19)*100, pData->GetInt(0x1B), pData->GetInt(0x1A)*100, nKind, false);
	bReborn						= pRbnType->GetInt(4) > 0;
	int nMinMgcAtkGrowRateScore	= ::CalcEudGrowScore(pAttr->nMgcAtkGrowRate, pData->GetInt(0x1C), pData->GetInt(0x1E), pData->GetInt(0x1D), nKind, bReborn);
	int nInitialMaxMgcAtkScore	= ::CalcEudAttrScore(pAttr->nInitMgcAtkMax*100, pData->GetInt(0x1F)*100, pData->GetInt(0x21), pData->GetInt(0x20)*100, nKind, false);
	int nMaxMgcAtkGrowRateScore	= ::CalcEudGrowScore(pAttr->nMgcAtkGrowRateMax, pData->GetInt(0x22), pData->GetInt(0x24), pData->GetInt(0x23), nKind, bReborn);
	int nInitialMgcDefScore		= ::CalcEudAttrScore(pAttr->nInitMgcDef*100, pData->GetInt(0x25)*100, pData->GetInt(0x27), pData->GetInt(0x26)*100, nKind, false);
	bReborn						= pRbnType->GetInt(5) > 0;
	int nMgcDefGrowRateScore	= ::CalcEudGrowScore(pAttr->nMgcDefGrowRate, pData->GetInt(0x28), pData->GetInt(0x2A), pData->GetInt(0x29), nKind, bReborn);

	int nDmgTypeScore = 0;
	if(nDamageType == 5)
		nDmgTypeScore	= pData->GetInt(0x2E);
	int nLuckyScore		= (pAttr->nLuck - pData->GetInt(0x2B)) * pData->GetInt(0x2D) / 100;
	nLuckyScore			= (nLuckyScore > -20) ? nLuckyScore : -20;
	int nRarityScore	= pData->GetInt(0x2F);
	int nTalentScore	= 0;

	int nTotalScore	= nInitialLifeScore + nLifeGrowRateScore + nInitialMinPhyAtkScore + nMinPhyAtkGrowRateScore + nInitialMaxPhyAtkScore
					+ nMaxPhyAtkGrowRateScore + nInitialPhyDefScore + nPhyDefGrowRateScore + nInitialMinMgcAtkScore + nMinMgcAtkGrowRateScore
					+ nInitialMaxMgcAtkScore + nMaxMgcAtkGrowRateScore + nInitialMgcDefScore + nMgcDefGrowRateScore + nDmgTypeScore + nLuckyScore
					+ nRarityScore + nTalentScore + nRebornScore + nCinnabarScore;
	if(pScore)
	{
		pScore->nInitialLifeScore		= nInitialLifeScore;
		pScore->nLifeGrowRateScore		= nLifeGrowRateScore;
		pScore->nInitialMinPhyAtkScore	= nInitialMinPhyAtkScore;
		pScore->nMinPhyAtkGrowRateScore	= nMinPhyAtkGrowRateScore;
		pScore->nInitialMaxPhyAtkScore	= nInitialMaxPhyAtkScore;
		pScore->nMaxPhyAtkGrowRateScore	= nMaxPhyAtkGrowRateScore;
		pScore->nInitialPhyDefScore		= nInitialPhyDefScore;
		pScore->nPhyDefGrowRateScore	= nPhyDefGrowRateScore;
		pScore->nInitialMinMgcAtkScore	= nInitialMinMgcAtkScore;
		pScore->nMinMgcAtkGrowRateScore	= nMinMgcAtkGrowRateScore;
		pScore->nInitialMaxMgcAtkScore	= nInitialMaxMgcAtkScore;
		pScore->nMaxMgcAtkGrowRateScore	= nMaxMgcAtkGrowRateScore;
		pScore->nInitialMgcDefScore		= nInitialMgcDefScore;
		pScore->nMgcDefGrowRateScore	= nMgcDefGrowRateScore;
		pScore->nDmgTypeScore			= nDmgTypeScore;
		pScore->nLuckyScore				= nLuckyScore;
		pScore->nRarityScore			= nRarityScore;
		pScore->nTalentScore			= nTalentScore;
		pScore->nRebornScore			= nRebornScore;
		pScore->nCinnabarScore			= nCinnabarScore;
		if(pRbnType->GetInt(1) > 0)
			pScore->dwRbnFlag	|= 0x01;
		if(pRbnType->GetInt(2) > 0)
			pScore->dwRbnFlag	|= 0x02;
		if(pRbnType->GetInt(3) > 0)
			pScore->dwRbnFlag	|= 0x04;
		if(pRbnType->GetInt(4) > 0)
			pScore->dwRbnFlag	|= 0x08;
		if(pRbnType->GetInt(5) > 0)
			pScore->dwRbnFlag	|= 0x10;
	}

	if(nTotalScore >= 11000)
	{
		::MyLogSave("gmlog/error_eudemon.log", "int nTotalScore(%u) =\t  nInitialLifeScore(%u) + nLifeGrowRateScore(%u) ", nTotalScore, nInitialLifeScore, nLifeGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialMinPhyAtkScore(%u) + nMinPhyAtkGrowRateScore(%u)", nInitialMinPhyAtkScore, nMinPhyAtkGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialMaxPhyAtkScore(%u) + nMaxPhyAtkGrowRateScore(%u)", nInitialMaxPhyAtkScore, nMaxPhyAtkGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialPhyDefScore(%u) + nPhyDefGrowRateScore(%u)", nInitialPhyDefScore, nPhyDefGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialMinMgcAtkScore(%u) + nMinMgcAtkGrowRateScore(%u)", nInitialMinMgcAtkScore, nMinMgcAtkGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialMaxMgcAtkScore(%u) + nMaxMgcAtkGrowRateScore(%u)", nInitialMaxMgcAtkScore, nMaxMgcAtkGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nInitialMgcDefScore(%u) + nMgcDefGrowRateScore(%u)", nInitialMgcDefScore, nMgcDefGrowRateScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nDmgTypeScore(%u) + nLuckyScore(%u)", nDmgTypeScore, nLuckyScore);
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ nRarityScore(%u) + nTalentScore(%u) + nRebornScore(%u)", nRarityScore, nTalentScore, nRebornScore);
	}
	return nTotalScore;
}

int GetRemainSecs(int nSecs, int tStart)
{
	int nRemain = nSecs + tStart - (int)::TimeGet(TIME_SECOND);
	return nRemain < 0 ? 0 : nRemain;
}

#include "Item.h"
#include "ItemData.h"
#include "EudemonInfo.h"

bool FillEudPackageRecord(EUDPACKAGE_RECORD* pInfo, CItem* pItem, int nHatchTime, bool bFull)
{
	CHECKF(pInfo && pItem);
	if(!pItem->IsType(ITEMTYPE_eudemonEgg) && !pItem->IsType(ITEMTYPE_eudemon))
		return false;

	memset(pInfo, 0, sizeof(EUDPACKAGE_RECORD));
	CEudemonInfo	info(pItem);
	pInfo->idItem			= pItem->GetID();
	pInfo->idType			= pItem->GetInt(ITEMDATA_TYPE);
	pInfo->dwRelationship	= info.GetData(EUDEMONDATA_RELATIONSHIP);
	SafeCopy(pInfo->szName, pItem->GetStr(ITEMDATA_NAME), _MAX_NAMESIZE);

	if(pItem->IsType(ITEMTYPE_eudemonEgg))
	{
		pInfo->nRemainSecs	= ::GetRemainSecs(nHatchTime, pItem->GetInt(ITEMDATA_AVAILABLETIME));
	}
	else if(pItem->IsType(ITEMTYPE_eudemon))
	{
		CEudemonData* pData = pItem->QueryEudemonData();
		CHECKF(pData);

		pInfo->usRebornTimes	= info.GetData(EUDEMONDATA_REBORN_TIMES);
		pInfo->usLife			= info.GetData(EUDEMONDATA_LIFE);
		pInfo->usMaxLife		= ((UINT)info.GetData(EUDEMONDATA_LIFE_GROW_RATE) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + info.GetData(EUDEMONDATA_INITIAL_LIFE) * 100) / 100;
		pInfo->usFidelity		= info.GetData(EUDEMONDATA_FIDELITY) / 100;
		pInfo->i64Exp			= info.GetData64(EUDEMONDATA_EXP);
		pInfo->ucExpType		= info.GetExpType();
		pInfo->ucLevel			= info.GetData(EUDEMONDATA_LEVEL);
		pInfo->ucDamageType		= info.GetData(EUDEMONDATA_DAMAGE_TYPE);
		pInfo->ucTalent[0]		= info.GetData(EUDEMONDATA_TALENT1);
		pInfo->ucTalent[1]		= info.GetData(EUDEMONDATA_TALENT2);
		pInfo->ucTalent[2]		= info.GetData(EUDEMONDATA_TALENT3);
		pInfo->ucTalent[3]		= info.GetData(EUDEMONDATA_TALENT4);
		pInfo->ucTalent[4]		= info.GetData(EUDEMONDATA_TALENT5);
		pInfo->usInitLife		= pData->GetInt(EUDEMONDATA_INITIAL_LIFE);
		pInfo->usInitDef		= pData->GetInt(EUDEMONDATA_INITIAL_DEF);
		pInfo->usInitPhy		= pData->GetInt(EUDEMONDATA_INITIAL_PHY);
		pInfo->usInitMagic		= pData->GetInt(EUDEMONDATA_INITIAL_MAGIC);
		pInfo->usRebornLimitAdd	= info.GetData(EUDEMONDATA_REBORN_LIMIT_ADD);
		pInfo->nRemainSecs		= 0;

		if(pItem->GetInt(ITEMDATA_TYPE) % 10 > 0 || info.GetData(EUDEMONDATA_REBORN_TIMES) > 0 || bFull)
		{
			pInfo->dwCardID		= info.GetData(EUDEMONDATA_CARD_ID);
			pInfo->nStarLev		= info.GetData(EUDEMONDATA_STAR_LEV);
			pInfo->usPhyAtkMin	= ((UINT)info.GetData(EUDEMONDATA_PHYATK_GROW_RATE) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + (info.GetData(EUDEMONDATA_INITIAL_PHY) / 100) % 100 * 1000) / 1000;
			pInfo->usPhyAtkMax	= ((UINT)info.GetData(EUDEMONDATA_PHYATK_GROW_RATE_MAX) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + info.GetData(EUDEMONDATA_INITIAL_PHY) % 100 * 1000) / 1000;
			pInfo->usMgcAtkMin	= ((UINT)info.GetData(EUDEMONDATA_MAGICATK_GROW_RATE) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + (info.GetData(EUDEMONDATA_INITIAL_MAGIC) / 100) % 100 * 1000) / 1000;
			pInfo->usMgcAtkMax	= ((UINT)info.GetData(EUDEMONDATA_MAGICATK_GROW_RATE_MAX) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + info.GetData(EUDEMONDATA_INITIAL_MAGIC) % 100 * 1000) / 1000;
			pInfo->usPhyDef		= ((UINT)info.GetData(EUDEMONDATA_PHYDEF_GROW_RATE) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + (info.GetData(EUDEMONDATA_INITIAL_DEF) / 100) % 100 * 1000) / 1000;
			pInfo->usMgcDef		= ((UINT)info.GetData(EUDEMONDATA_MAGICDEF_GROW_RATE) * (info.GetData(EUDEMONDATA_LEVEL) - 1) + info.GetData(EUDEMONDATA_INITIAL_DEF) % 100 * 1000) / 1000;
			pInfo->usLuck		= pData->GetInt(EUDEMONDATA_LUCK);
			pInfo->usCinnabar	= info.GetData(EUDEMONDATA_CINNABAR);
		}

		if(pData->GetInt(EUDEMONDATA_STAR_LEV) / 100 >= 30 && pData->GetInt(EUDEMONDATA_REBORN_TIMES) + 10 <= pData->GetRebornLimit())
			pInfo->ucRebornToday	= (pData->GetInt(EUDEMONDATA_REBORN_DAY) == (int)(::TimeGet(TIME_DAY) % 100)) + 1;
		else
			pInfo->ucRebornToday	= 0;
	}

	if(pItem->IsPlunder())
		pInfo->ucFlag	|= 0x40;
	return true;
}
