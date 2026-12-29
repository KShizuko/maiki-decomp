#ifndef _PET_H
#define _PET_H

#include "Player.h"
#include "Magic.h"
#include "3DRoleData.h"
#include <map>
#include <deque>
const int NUM_SCALE = 4;

typedef struct {
	USHORT	usType;
	USHORT	usLevel;
	USHORT	usShow;
}PetRankInfo;

typedef struct {
	DWORD	dwData[0x15];
}PetRecord145C;

typedef struct {
	OBJID	idPet;
	DWORD	dwKey;
}PetCoolDownPost;

class CPet	: public CPlayer
{
	friend struct PetProbe;	friend class CHero;
public:
	enum {_PET_IDLE, _PET_BEHAVIOR_READY, _PET_BEHAVIOR_FIND_HOST, _PET_ATTACK, _PET_MAGICATTACK};
	enum
	{
			_PET_SE_STATUS_ASSISTANT	=	1,
			_PET_SE_ATTACK_ASSISTANT	=	2,
			_PET_SE_REVENGE				=	3,
			_PET_SE_GUARD				=	4,
			_PET_SE_WARLIKE				=	5,
			_PET_SE_JUSTICAL_A			=	6,
			_PET_SE_JUSTICAL_B			=	7,
			_PET_SE_JUSTICAL_C			=	8,
	};
	enum
	{
			_PET_ENV_ELUDE				=	1,
			_PET_ENV_FEARLESS			=	2,
	};
	enum{_NORMAL_MAGIC = 1, _ALTITUTE_MAGIC = 2, _UITIMATE_MAGIC = 3, _COMBO_MAGIC = 4};
public:
	CPet();
	virtual ~CPet();

	int		GetAtkRange	(void);
	void	SetAlignPos(int nX, int nY)	{m_Info.posNext.x = nX; m_Info.posNext.y = nY;}
	void	GetAlignPos(CMyPos& pos)	{pos = m_Info.posNext;}
public:
	void	LockAttack		(CPlayer* pTarget);
	void	Run				(int nPosX, int nPosY);
	void	Transfer		(int nPosX, int nPosY);
	void	Direction		(int nPosX, int nPosY);
	void	SocialAction	(DWORD idAction, int nDir);
	DWORD	SetCommand		(CCommand* pCommand);
	BOOL	ProcessCommand	();

	void	Process		(void* pInfo);
	void	ProcessAI	();

	void	SetAIType(int nType);

	void	SetAtkTarget(OBJID idTarget) ;
	int		GetAtkTime(OBJID idTarget) {if (idTarget == m_idAtkTarget) return m_nAtkTime; else return 0;}
	void	ClearTarget()	{m_idTarget = ID_NONE;}

	void	SetCoolDown		(USHORT usKey, DWORD dwTime, UCHAR ucFlag);
	UCHAR	GetCoolDownFlag	(USHORT usKey);
	DWORD	GetCoolDownTime	(USHORT usKey);
	BOOL	TestKeyDeque	(int nKey);
	void	ClearKeyDeque	()	{m_setKey.clear();}
	void	AddKeyDeque		(int nKey)	{m_setKey.push_back(nKey);}
	void	SetRankEffectTime(DWORD dwTime)	{m_dwRankEffectTime = dwTime;}
	void	SetRankInfo		(const PetRankInfo* pInfo);
	PetRankInfo*	GetRankInfo	()	{return &m_infoRank;}
	DWORD	GetStarAmount	() const	{return m_dwStar;}
	void	SetRecord145C	(const PetRecord145C* pRecord);
	PetRecord145C*	GetRecord145C	()	{return m_pRecord145C;}
public:
	static CPet*	CreateNewPet	(OBJID idPet, int nType,OBJID idItem);
	void	SetItemID (OBJID idItem) {m_idItem = idItem;}
	OBJID   GetItemID ( ) { return m_idItem;}
public:
	void	ReplaceStatus(CRoleStatus dwStatus);
	void    ProcessMagic();
	void    ProcessMagicBusy();
	void    StartMagicBusy(DWORD dwDuration);
	void	EndMagicBusy();
	BOOL	IsMagicAttackBusy(){return m_bMagicAttackBusy || this->IsMagicLock();}

	void	MagicLock(){m_bMagicLock = true;}
	void	UnMagicLock(){m_bMagicLock = false;}
	BOOL	IsMagicLock(){return m_bMagicLock;}

	BOOL	MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce=false);
	void	MagicAttack(OBJID idMagicType, CMyPos posTarget);
	int		GetPetMagicSort(OBJID idMagicType);
	void	DelMagic(OBJID idMagicType);
	int		GetMagicAmount(int nSort=0);
	CMagic*   GetMagicByIndex(int nIndex,int nSort = 0);
	CMagic*   GetMagic(OBJID idMagicType);
	OBJID   GetIDMyTarget(){return m_idAtkTarget;}
	void	AddPetSoul(int nAmount);
	void	AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp);
	void	SetSocialityId(DWORD idAction)	{m_idActionSociality = idAction;}
	DWORD	GetSocialityId() const	{return m_idActionSociality;}
private:
	std::map<DWORD, std::pair<UCHAR, DWORD> >	m_mapCoolDown;
	DWORD	m_dwRankEffectTime;
	std::deque<int>	m_setKey;
	PetRecord145C*	m_pRecord145C;
	PetRankInfo	m_infoRank;
	OBJID   m_idItem;

	OBJID   m_idAtkTarget;
	OBJID	m_idMagicType;
	int		m_nAtkTime;

	DWORD	m_AliveLook;
	DWORD	m_dw1220;
public:
	BOOL	m_bFlag1224;
private:
	DWORD	m_dw1228;

	VECTOR_MAGIC		m_setMagic;
	DWORD				m_dwMagicAttackBegin;
	DWORD				m_dwMagicAttackBusy;
	BOOL				m_bMagicAttackBusy;
	DWORD				m_idActionSociality;
	bool				m_bStatusKnown;

	void   DestroyMagicSet();
private:
	int		m_nBehaviorType;
	DWORD	m_dwIdleEnd;
	OBJID	m_idTarget;
	PetInfo m_AIInfo;

	OBJID	m_idHeroTarget;
	BOOL	m_bRevengeID;
	int     m_nAll[NUM_SCALE];
public:
	BOOL	m_bFirstAtk;
	void	SetHeroTarget(OBJID idTarger){m_idHeroTarget = idTarger;}
	DWORD	m_dwStar;
	DWORD	m_dwData14FC;
	DWORD	m_dwData1500;
private:
	BOOL	SearchEnemy();
	void	SearchEnemy(int nMethod);

	void	AttackAI_1();
	void	AttackAI_2();
	void	AttackAI_3();
	void	AttackAI_4();
	void	AttackAI_5();
	void	AttackAI_6();
	void	AttackAI_7();
	void	AttackAI_8();
	void	AttackAI_9();
	void	AttackAI_10();
	void	AttackAI_11();
	void	AttackAI_12();
	void	AttackAI_13();
	void	AttackAI_14();
	void	AttackAI_15();
	void	AttackAI_16To24(int nMethod);
	void    AttackAI_25();
	BOOL	CheckEnemy(CPlayer* pPlayer,int nRange=12 , BOOL bHero = true);

	void	CheckTarget();
	BOOL	CheckTargetDie();
	BOOL	CheckTargetNotFound();
	BOOL	CheckTargetTooFar();

	void	Idle(DWORD dwDelay);
private:
	void	ProcessAI_Idle();
	void	ProcessAI_Ready();
	void	ProcessAI_GenerateNewBehavior();
	void	ProcessAI_FindHost(int nDistance = 6);
	void	ProcessAI_Attack();
	BOOL    ProcessAI_MagicAtk();

};

#endif
