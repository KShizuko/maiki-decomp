#include "User.h"
#include "MapGroup.h"
#include "MsgUserAttrib.h"
#include "EudemonOfficial.h"
#include "DynaSort.h"
#include "GameLogicFunc.h"
#include "SoulValueLevSet.h"
#include "LevExp.h"
#include "GameConfig.h"
#include "GameMap.h"
const OBJID EVOCATOR_WING_MAGIC = 2011;	const int EVOCATOR_WING_OFFICIAL = 11;	const int STATUS_SOUL_FULL = 154;	const int STATUS_WING = 184;
bool CUser::UpdateSoulValueLev(bool bSend)
{
	if(!IsProfession(PROFSORT_EVOCATOR))
		return false;

	CSoulValueLevData* pData = SoulValueLevSet()->FindByReqLev(GetLev());
	if(!pData)
		return false;
	int nSoulLev = pData->GetInt(SOULVALUELEVDATA_SOUL_LEV);
	if(nSoulLev != m_data.m_Info.ucSoul_value_lev)
	{
		m_data.SetSoulValueLev(nSoulLev, true);
		if(bSend)
		{
			CMsgUserAttrib	msg;
			IF_OK(msg.Create(GetID(), _USERATTRIB_SOUL_VALUE_MAX, this->GetMaxSoulValue()))
				SendMsg(&msg);
		}
	}
	return true;
}

int CUser::UpdateEvocatorLev(bool bSend, bool bSave)
{
	if(!IsProfession(PROFSORT_EVOCATOR))
		return 0;

	int nWingLev = 0;
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial)
	{
		EUDOFFICIAL_INFO* pInfo = pOfficial->IsRankEnable(EVOCATOR_WING_OFFICIAL);
		if(pInfo)
		{
			int nStar = pInfo->nStar / 100;
			int nRank = DynaSortMgr()->GetEudRank(pInfo->id, pInfo->idType, 40);
			nWingLev = ::GetSortGrade(nStar, nRank);
		}
	}
	if(bSend && m_ucWingLev != nWingLev)
	{
		CMsgUserAttrib	msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_WING_LEVEL, nWingLev))
			BroadcastRoomMsg(&msg, true);
	}
	if(m_ucWingLev != nWingLev)
	{
		MagicQueryAction(EVOCATOR_WING_MAGIC, 1, 1);
		if(nWingLev > 0)
			MagicTypeAction(EVOCATOR_WING_MAGIC, nWingLev - 1, 0, 1);
		else
			DetachStatus(STATUS_WING);
	}
	if(bSave)
		m_ucWingLev = nWingLev;
	return nWingLev;
}

double CUser::CalcSoulByExp(__int64 i64Exp, __int64 i64ExpAdd)
{
	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	if(!pData)
	{
		if(GetLev() >= (DWORD)ConfigSet()->GetType2001())
			pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev() - 1);
		if(!pData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u~%u] wrong.", GetEudemonQueryA(), GetLev() - 1, GetLev());
			return 0;
		}
	}
	int nExpBallMax	= pData->GetInt(LEVEXPDATA_EXPBALLMAX);
	int nSoulAdj	= pData->GetInt(LEVEXPDATA_SOULADJ);
	CHECKF(nExpBallMax != 0);

	return (double)((i64Exp + i64ExpAdd) * 10000) / nExpBallMax * nSoulAdj * 0.01;
}

void CUser::AddSoulValue(double dValue)
{
	CHECK(this->IsProfession(PROFSORT_EVOCATOR));
	if(dValue < 0.00001f)
		return;
	if(QueryStatus(STATUS_SOUL_FULL))
		return;

	int nSoul		= GetEnergy();
	int nMaxSoul	= GetMaxSoulValue();
	if(nSoul >= nMaxSoul)
		return;

	double dAdd = dValue;
	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
			dAdd = dValue * 0.5;
		else if(nFatigue == 2)
			return;
	}
	double dSum = m_fSoulValueRest + dAdd;
	int nAdd = (int)dSum;
	if(nAdd == 0)
	{
		m_fSoulValueRest = (float)(dAdd + m_fSoulValueRest);
		return;
	}
	int nValue;
	if(nSoul + nAdd >= nMaxSoul)
	{
		nValue = nMaxSoul;
		m_fSoulValueRest = 0;
	}
	else
	{
		nValue = nSoul + nAdd;
		m_fSoulValueRest = (float)(dSum - nAdd);
	}
	SetAttrib(_USERATTRIB_SOUL_VALUE, nValue, SYNCHRO_TRUE);
}

bool CUser::CanAddSoulValue()
{
	if(IsProfession(PROFSORT_EVOCATOR) && !QueryStatus(STATUS_SOUL_FULL) && (DWORD)GetEnergy() < GetMaxSoulValue())
		return true;
	return false;
}

void CUser::StartEvocatorDelay(int nSecs)
{
	m_dwEvocatorDelay = nSecs;
}

bool CUser::IsPart62()
{
	if(!IsAlive() || !IsProfession(PROFSORT_EVOCATOR))
		return false;
	if(QueryStatus(STATUS_WING) || QueryStatus(175) || QueryStatus(164) || QueryStatus(157))
		return false;
	if(m_ucWingLev <= 0 || IsMounted())
		return false;

	CGameMap* pMap = GetMap();
	if(!pMap)
		return true;
	if(pMap->IsInRegionType(0x80, GetPosX(), GetPosY()))
		return true;
	if(::TimeGet(TIME_SECOND) > m_dwEvocatorDelay)
		return true;
	return false;
}
