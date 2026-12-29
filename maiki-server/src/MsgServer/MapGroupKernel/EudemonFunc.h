#if !defined(MK_EUDEMONFUNC_H)
#define MK_EUDEMONFUNC_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"

class CUser;
class CItem;
class CEudemon;
#include "EudemonGradeData.h"

struct EUDGROW_INFO
{
	OBJID		idEudemon;
	DWORD		dwType;
	int			nOldValue;
	int			nNewValue;
	CEudemon*	pEudemon;
	EUDGROW_INFO()	{ idEudemon = 0; dwType = 0; nOldValue = 0; nNewValue = 0; pEudemon = 0; }
};

struct EUDEMON_ATTR_INFO
{
	int		nLifeGrowRate;
	int		nPhyAtkGrowRateMax;
	int		nPhyAtkGrowRate;
	int		nPhyDefGrowRate;
	int		nMgcAtkGrowRateMax;
	int		nMgcAtkGrowRate;
	int		nMgcDefGrowRate;
	int		nInitPhyAtkMin;
	int		nInitPhyAtkMax;
	int		nInitMgcAtkMin;
	int		nInitMgcAtkMax;
	int		nInitDef;
	int		nInitMgcDef;
	int		nInitLife;
	int		nLuck;
};

struct SCORE_INFO
{
	int		nInitialLifeScore;
	int		nLifeGrowRateScore;
	int		nInitialMinPhyAtkScore;
	int		nMinPhyAtkGrowRateScore;
	int		nInitialMaxPhyAtkScore;
	int		nMaxPhyAtkGrowRateScore;
	int		nInitialPhyDefScore;
	int		nPhyDefGrowRateScore;
	int		nInitialMinMgcAtkScore;
	int		nMinMgcAtkGrowRateScore;
	int		nInitialMaxMgcAtkScore;
	int		nMaxMgcAtkGrowRateScore;
	int		nInitialMgcDefScore;
	int		nMgcDefGrowRateScore;
	int		nDmgTypeScore;
	int		nLuckyScore;
	int		nRarityScore;
	int		nTalentScore;
	int		nRebornScore;
	int		nCinnabarScore;
	DWORD	dwRbnFlag;
};

struct EUDPACKAGE_RECORD
{
	OBJID		idItem;
	OBJID		idType;
	USHORT		usPhyAtkMin;
	USHORT		usPhyAtkMax;
	USHORT		usMgcAtkMin;
	USHORT		usMgcAtkMax;
	USHORT		usPhyDef;
	USHORT		usMgcDef;
	USHORT		usLife;
	USHORT		usMaxLife;
	USHORT		usFidelity;
	USHORT		usRebornTimes;
	DWORD		dwPart16;
	__int64		i64Exp;
	UCHAR		ucExpType;
	UCHAR		ucLevel;
	UCHAR		ucFlag;
	UCHAR		ucRebornToday;
	USHORT		usLuck;
	UCHAR		ucDamageType;
	UCHAR		ucTalent[5];
	USHORT		usInitLife;
	USHORT		usInitDef;
	USHORT		usInitPhy;
	USHORT		usInitMagic;
	DWORD		dwCardID;
	int			nStarLev;
	int			nRemainSecs;
	USHORT		usRebornLimitAdd;
	USHORT		usCinnabar;
	DWORD		dwRelationship;
	char		szName[_MAX_NAMESIZE];
};

int		CalcEudemonScore(int nKind, EUDEMON_ATTR_INFO* pAttr, int nDamageType, int nRebornScore, int nCinnabarScore, CEudemonGradeData* pData, CEudemonRbnTypeData* pRbnType, SCORE_INFO* pScore);
int		GetRemainSecs(int nSecs, int tStart);
bool	FillEudPackageRecord(EUDPACKAGE_RECORD* pInfo, CItem* pItem, int nHatchTime, bool bFull);

#endif
