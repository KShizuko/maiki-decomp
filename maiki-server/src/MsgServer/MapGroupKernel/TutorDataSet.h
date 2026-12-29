#if !defined(MK_TUTORDATASET_H)
#define MK_TUTORDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "I_GameObjSet.h"
#include <vector>

enum BATTLELIMITDATA
{
	BATTLELIMITDATA_ID_=0,
	BATTLELIMITDATA_TUTOR_LIMIT,
	BATTLELIMITDATA_FAMILY_BATTLE_LIMIT,
};
char	szBattleLimitTable[];
typedef	CGameData<BATTLELIMITDATA, szBattleLimitTable, szID>	CBattleLimitData;
enum TUTORTYPEDATA
{
	TUTORTYPEDATA_ID_=0,
	TUTORTYPEDATA_USER_LEV,
	TUTORTYPEDATA_STUDENT_NUM,
	TUTORTYPEDATA_BATTLE_LEV_SHARE,
	TUTORTYPEDATA_EXP_NEED,
	TUTORTYPEDATA_FETCH_FACTOR,
	TUTORTYPEDATA_COACH_TIME,
};
char	szTutorTypeTable[];
typedef	CGameData<TUTORTYPEDATA, szTutorTypeTable, szID>	CTutorTypeData;

class CBattleLimitSet
{
public:
	CBattleLimitSet();
	CBattleLimitData*	GetBattleLimit(OBJID id)		{ CHECKF(m_setData); return m_setData->GetObj(id); }
	~CBattleLimitSet();
	void	Release()			{ delete this; }
	bool	Create();
protected:
	IGameObjSet<CBattleLimitData>*	m_setData;
};

class CTutorTypeSet
{
public:
	CTutorTypeSet();
	CTutorTypeData*		GetTutorType(OBJID idType)	{ CHECKF(m_setData); return m_setData->GetObj(idType); }
	~CTutorTypeSet();
	void	Release()			{ delete this; }
	bool	Create();
	CTutorTypeData*		QueryTutorType(int nLev);
protected:
	IGameObjSet<CTutorTypeData>*	m_setData;
};

struct STUDENTTYPE
{
	int		nRank;
	int		nType;
	int		nUserLevMin;
	int		nUserLevMax;
	int		nUplevTime;
	int		nGodTime;
	int		nRebornTimes;
};

class CStudentTypeSet
{
public:
	CStudentTypeSet();
	~CStudentTypeSet();
	void	Release()			{ delete this; }
	bool	Create();
	const STUDENTTYPE*	QueryByRank(int nType, int nRank);
	const STUDENTTYPE*	QueryByLev(int nType, int nLev);
protected:
	typedef std::vector<STUDENTTYPE>	STUDENT_SET;
	STUDENT_SET		m_setType0;
	STUDENT_SET		m_setType1;
};

#endif
