#if !defined(AFX_BATTLESYSTEM_H__291473E1_45B6_4A0A_8567_548852B93C33__INCLUDED_)
#define AFX_BATTLESYSTEM_H__291473E1_45B6_4A0A_8567_548852B93C33__INCLUDED_

#include "T_SingleObjSet2.h"
#include "GameData.h"
enum LEVUPEXPDATA{
		LEVUPEXPDATA_LEVEL		=0,
		LEVUPEXPDATA_EXP,
		LEVUPEXPDATA_STU_EXP,
};
char	szZcxKey[];
char	szLevupexpTable[];
typedef	CGameData<LEVUPEXPDATA, szLevupexpTable, szZcxKey>	CLevupexpData;
typedef	ISingleObjSet2<CLevupexpData>	ILevupexpSet;
typedef	CSingleObjSet2<CLevupexpData>	CLevupexpSet;

const int	_EXP_TYPE	= 1000;
enum {
	EXP_TYPE_USER		= 0,
	EXP_TYPE_EUDEMON	= 1,
};

enum {
	MAGICTYPE_NONE		= 0,
	MAGICTYPE_NORMAL	= 1,
	MAGICTYPE_XPSKILL	= 2,
};

enum TUTOREXPDATA {
	TUTOREXPDATA_ID			= 0,
	TUTOREXPDATA_TUTOR_LEV,
	TUTOREXPDATA_EXP,
	TUTOREXPDATA_TUTOREXP,	TUTOREXPDATA_GODTIME,	TUTOREXPDATA_UPLEVTIME,	TUTOREXPDATA_REBORNTIMES,
};
char	szTutorKey[];
char	szTutorexpTable[];
typedef CGameData<TUTOREXPDATA, szTutorexpTable, szTutorKey>	CTutorexpData;

class IRole;
#include "DisdainDataSet.h"
#include "EudDmgDataSet.h"

#if _MSC_VER > 1000
#pragma once
#endif

enum { DAMAGETYPE_PHYSICAL = 0, DAMAGETYPE_MAGIC = 1 };
struct DAMAGE_INFO
{
	USHORT		usType;
	UCHAR		ucXpSkill;
	UCHAR		ucBiteFlag;
	int			nDamage;
	int			nLifeLost;
	DWORD		dwDmgStyle;
};

class CBattleCalcSystem
{
public:
	CBattleCalcSystem()		{ _nDamage = 0; _nAtk = 0; _nDef = 0; _bMinDamage = false; _pAtker = NULL; _pTarget = NULL; _pInfo = NULL; }
	bool		Create		(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef);
	int			Calc		();

public:
	static int	GetEudemonStarFactor	(int nStar);
	static int	GetMonsterStarFactor	(int nStar);
	static int	GetOtherAtkDamage		(CEudDmgData* pData, int nMaxLife);
	static int	GetMstAtkOtherDamage	(CEudDmgData* pData, int nMaxLife);

protected:
	void		DamageAdjust_EudemonPk	();
	void		AttackAdjust_Disdain	();
	void		CalcBaseDamage			();
	void		DamageAdjust_Disdain	();
	void		DamageAdjust_Official	();
	void		DamageAdjust_MinDamage	();
	void		DamageAdjust_Element	();
	void		DamageAdjust_Status		();
	void		DamageAdjust_Weapon		();
	void		DamageAdjust_XpSkill	();

protected:
	int				_nDamage;
	int				_nAtk;
	int				_nDef;
	bool			_bMinDamage;
	IRole*			_pAtker;
	IRole*			_pTarget;
	DAMAGE_INFO*	_pInfo;
};

class CBattleSystem
{
public:
	CBattleSystem(PROCESS_ID idProcess, IRole* pOwner);
	virtual ~CBattleSystem();

public:
	void		ResetBattle				();
	BOOL		CreateBattle			(OBJID idTarget);
	IRole*		GetOwner				()					{return m_pOwner;}

	BOOL		ProcAttack_Hand2Hand	();
	BOOL		IsBattleMaintain		();
	OBJID		GetTargetID				()					{return m_idTarget;}
	BOOL		IsActived				()					{return m_idTarget!=ID_NONE;}

public:
	static int	AdjustDrop(int nDrop, int nAtkLev, int nDefLev);
	static int	CalcPower(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef, bool bCanDodge);
	static int	CalcPower(int nMagic, IRole* pAtker, IRole* pTarget, const int& nAdjustAtk, const int& nAdjustDef, bool bCanDodge=false);
	static int	CalcPowerCached(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int nAdjustAtk, int nAdjustDef, bool bCanDodge);
	static void	ResetPowerCache();

	static int	CalcAttack		(DAMAGE_INFO* pDmgInfo, IRole* pAtker, int* pAdjustAtk);
	static int	CalcDefence		(DAMAGE_INFO* pDmgInfo, IRole* pTarget, int* pAdjustDef);
	static int	CalcMagicAttack	(DAMAGE_INFO* pDmgInfo, IRole* pAtker, int* pAdjustAtk);
	static int	CalcMagicDefence(DAMAGE_INFO* pDmgInfo, IRole* pTarget, int* pAdjustDef);
	static int	CalcDamage		(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef);
	static int	AdjustElement	(int nDamage, IRole* pAtker, IRole* pTarget);
	static int	AdjustExp		(IRole* pAtker, IRole* pTarget, int nExp);
	static void	GetBiteData		(int* pInfo, int nLev, bool bFlag);
	static CDisdainData*	GetDisdainData	(IRole* pAtker, IRole* pTarget);
	static bool	IsXpState		(IRole* pRole);

public:
	static BOOL	IsTargetDodged			(IRole* pAtker, IRole* pTarget);

private:
	OBJID			m_idTarget;
	IRole*			m_pOwner;

	PROCESS_ID		m_idProcess;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
