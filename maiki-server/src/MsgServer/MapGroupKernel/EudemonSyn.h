#if !defined(MK_EUDEMONSYN_H)
#define MK_EUDEMONSYN_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
#include "ItemData.h"
#include "EudemonFunc.h"
#include "EudemonGradeDataSet.h"
#include "EudemonRbnTypeSet.h"
#include "EudemonRbnRqrSet.h"
#include "Eudemon.h"
#include "MapGroup.h"

class CEudemonSyn
{
public:
	CEudemonSyn(CItem* pItem)	{ CHECK(pItem); m_pItem = pItem; m_pEudemon = pItem->QueryEudemonData(); }

public:
	CRbnRqrData*	GetRebornRqr()
	{
		if(!m_pItem || !m_pEudemon)
			return NULL;
		OBJID idType = m_pItem->GetInt(ITEMDATA_TYPE);
		CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
		IF_NOT(pEudemonRbnTypeData)
			return NULL;
		CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
		IF_NOT(pGradeData)
			return NULL;

		float fRate = 0;
		int nFactorCount = 0;
		if(pEudemonRbnTypeData->GetInt(1) > 0)
		{
			int nDelta = pGradeData->GetInt(5) - pGradeData->GetInt(4);
			IF_NOT(nDelta >= 0)
				return NULL;
			if(nDelta)
			{
				nFactorCount++;
				fRate = (m_pEudemon->GetInt((EUDEMONDATA)7) - pGradeData->GetInt(4)) * 100.0f / nDelta;
			}
		}
		if(pEudemonRbnTypeData->GetInt(2) > 0)
		{
			int nDeltaMax = pGradeData->GetInt(0x11) - pGradeData->GetInt(0x10);
			IF_NOT(nDeltaMax >= 0)
				return NULL;
			int nDeltaMin = pGradeData->GetInt(0x0B) - pGradeData->GetInt(0x0A);
			IF_NOT(nDeltaMin >= 0)
				return NULL;
			float fMax = 0, fMin = 0;
			if(nDeltaMax)
				fMax = (m_pEudemon->GetInt((EUDEMONDATA)8) - pGradeData->GetInt(0x10)) * 100.0f / nDeltaMax;
			if(nDeltaMin)
				fMin = (m_pEudemon->GetInt((EUDEMONDATA)5) - pGradeData->GetInt(0x0A)) * 100.0f / nDeltaMin;
			if(nDeltaMax && nDeltaMin)
				fRate += (fMin + fMax) * 0.5f;
			else
				fRate += fMin + fMax;
			nFactorCount++;
		}
		if(pEudemonRbnTypeData->GetInt(3) > 0)
		{
			int nDelta = pGradeData->GetInt(0x17) - pGradeData->GetInt(0x16);
			IF_NOT(nDelta >= 0)
				return NULL;
			if(nDelta)
			{
				nFactorCount++;
				fRate += (m_pEudemon->GetInt((EUDEMONDATA)0x24) - pGradeData->GetInt(0x16)) * 100.0f / nDelta;
			}
		}
		if(pEudemonRbnTypeData->GetInt(4) > 0)
		{
			int nDeltaMax = pGradeData->GetInt(0x23) - pGradeData->GetInt(0x22);
			IF_NOT(nDeltaMax >= 0)
				return NULL;
			int nDeltaMin = pGradeData->GetInt(0x1D) - pGradeData->GetInt(0x1C);
			IF_NOT(nDeltaMin >= 0)
				return NULL;
			float fMax = 0, fMin = 0;
			if(nDeltaMax)
				fMax = (m_pEudemon->GetInt((EUDEMONDATA)9) - pGradeData->GetInt(0x22)) * 100.0f / nDeltaMax;
			if(nDeltaMin)
				fMin = (m_pEudemon->GetInt((EUDEMONDATA)6) - pGradeData->GetInt(0x1C)) * 100.0f / nDeltaMin;
			if(nDeltaMax && nDeltaMin)
				fRate += (fMin + fMax) * 0.5f;
			else
				fRate += fMin + fMax;
			nFactorCount++;
		}
		if(pEudemonRbnTypeData->GetInt(5) > 0)
		{
			int nDelta = pGradeData->GetInt(0x29) - pGradeData->GetInt(0x28);
			IF_NOT(nDelta >= 0)
				return NULL;
			if(nDelta)
			{
				nFactorCount++;
				fRate += (m_pEudemon->GetInt((EUDEMONDATA)0x25) - pGradeData->GetInt(0x28)) * 100.0f / nDelta;
			}
		}
		IF_NOT(nFactorCount > 0)
			return NULL;
		return QueryRbnRqr((int)(fRate / nFactorCount));
	}
	CRbnRqrData*	QueryRbnRqr(int nRate)
	{
		CHECKF(m_pItem);
		CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(m_pItem->GetInt(ITEMDATA_TYPE));
		CHECKF(pGradeData);
		return EudemonRbnRqrSet()->QueryRbnRqr(pGradeData->GetInt(50), nRate + 1000);
	}

	void	GetAttrInfo(EUDEMON_ATTR_INFO* pInfo)
	{
		CHECK(pInfo);
		CEudemonItem obj(m_pItem);
		pInfo->nInitLife			= obj.GetData(0x23);
		pInfo->nLifeGrowRate		= obj.GetData(7);
		pInfo->nInitPhyAtkMin		= obj.GetData(0x20) / 100 % 100;
		pInfo->nInitPhyAtkMax		= obj.GetData(0x20) % 100;
		pInfo->nPhyAtkGrowRate		= obj.GetData(5);
		pInfo->nPhyAtkGrowRateMax	= obj.GetData(8);
		pInfo->nInitDef				= obj.GetData(0x22) / 100 % 100;
		pInfo->nInitMgcDef			= obj.GetData(0x22) % 100;
		pInfo->nPhyDefGrowRate		= obj.GetData(0x24);
		pInfo->nInitMgcAtkMin		= obj.GetData(0x21) / 100 % 100;
		pInfo->nInitMgcAtkMax		= obj.GetData(0x21) % 100;
		pInfo->nMgcAtkGrowRate		= obj.GetData(6);
		pInfo->nMgcAtkGrowRateMax	= obj.GetData(9);
		pInfo->nMgcDefGrowRate		= obj.GetData(0x25);
		pInfo->nLuck				= obj.GetData(0x13);
	}

	int		CalcScore(SCORE_INFO* pScore)
	{
		if(!m_pItem)
			return 0;
		CEudemonItem obj(m_pItem);
		OBJID idType = m_pItem->GetInt(ITEMDATA_TYPE);
		CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
		if(!pGradeData)
		{
			::DataLogSave("Type [%u] not found in cq_grade", idType);
			return 0;
		}
		CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
		if(!pEudemonRbnTypeData)
		{
			::DataLogSave("table cq_eudemon_rbn_type [%u] not found.", idType);
			return 0;
		}
		EUDEMON_ATTR_INFO info;
		memset(&info, 0, sizeof(info));
		GetAttrInfo(&info);
		return ::CalcEudemonScore((idType % 1000) / 10, &info, obj.GetData(0x14), obj.GetData(0x1C) & 0xFFFF, obj.GetData(0x30), pGradeData, pEudemonRbnTypeData, pScore);
	}

	DWORD	GetGrowRateScore(int nType)
	{
		SCORE_INFO score;
		memset(&score, 0, sizeof(score));
		DWORD dwScore = 0;
		CalcScore(&score);
		if(nType == 0)
		{
			if(score.dwRbnFlag & 1)
				dwScore += score.nLifeGrowRateScore;
			if(score.dwRbnFlag & 2)
				dwScore += score.nMaxPhyAtkGrowRateScore + score.nMinPhyAtkGrowRateScore;
			if(score.dwRbnFlag & 4)
				dwScore += score.nPhyDefGrowRateScore;
			if(score.dwRbnFlag & 8)
				dwScore += score.nMaxMgcAtkGrowRateScore + score.nMinMgcAtkGrowRateScore;
			if(score.dwRbnFlag & 0x10)
				dwScore += score.nMgcDefGrowRateScore;
		}
		return dwScore;
	}

protected:
	CItem*			m_pItem;
	CEudemonData*	m_pEudemon;
};

#endif
