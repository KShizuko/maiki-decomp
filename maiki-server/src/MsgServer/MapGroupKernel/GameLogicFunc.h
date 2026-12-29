#if !defined(MAPGROUP_GAMELOGICFUNC_H)
#define MAPGROUP_GAMELOGICFUNC_H

#if _MSC_VER > 1000
#pragma once
#endif

class CUser;

bool	IsLevGapEnough		(int nLev, int nOtherLev);
int		GetBetrayalLevel	(DWORD dwFlag);
__int64	ExpPointToExp		(int nExpPoint, int nUserLev);
int		ExpToUpLevTime		(__int64 i64Exp, int nUserLev);
float	ExpToUpLevTimeF		(__int64 i64Exp, int nUserLev);
void	CheckActionCheat	(CUser* pUser, int nCode, int nCheck);
int		GetEffectByStatus	(int nStatus);
DWORD*	GetStatusEffect		(int nStatus, DWORD* setEffect);
void	TokenTraceLog		(int nType, OBJID idSource, OBJID idTarget, int nNumber);
int		GetCard2Emoney		();
int		GetCardEmoney		();
int		GetHatchSecs		(CUser* pUser, int nPackType);
int		GetSortGrade		(int nStarLev, int nRank);
int		GetRelation			(CUser* pUser, CUser* pTarget);
bool	IsVipEnough			(CUser* pUser, int nLev);

#endif
