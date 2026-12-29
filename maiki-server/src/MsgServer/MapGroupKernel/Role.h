#if !defined(AFX_ROLE_H__A27D6633_2132_4F63_AA77_4EB7740D2D67__INCLUDED_)
#define AFX_ROLE_H__A27D6633_2132_4F63_AA77_4EB7740D2D67__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <list>
#include <vector>
#include <windows.h>
#include "common.h"
#include "define.h"
#include "I_Role.h"
#include "GameMap.h"

const int	OWN_SET_MAX		= 1;
class CRole : public IRole, public IMapThing
{
protected:
	CRole();
	virtual ~CRole();

public:
	virtual OBJID	GetID				()						{ return 0; }
	virtual LPCTSTR	GetName				()						{ return 0; }

	virtual DWORD	GetLookFace			()						{ return 0; }
	virtual DWORD	GetHair				()						{ return 0; }
	virtual char	GetLength			()						{ return 0; }
	virtual char	GetFat				()						{ return 0; }
	virtual int 	GetPosX				()						{ return 0; }
	virtual int 	GetPosY				()						{ return 0; }
	virtual int 	GetDir				()						{ return 0; }
	virtual DWORD*	GetEffect			(DWORD* pEffect);
	virtual int 	GetPose				()						{ return 0; }
	virtual I64		GetExp				()						{ return 0; }
	virtual DWORD	GetLev				()						{ return 0; }
	virtual DWORD	GetLevTotal			(DWORD dwFlags)			{ return 0; }
	virtual DWORD	GetLevAddition		(DWORD dwFlags)			{ return 0; }

	virtual DWORD	GetLife				()						{ return 0; }
	virtual DWORD	GetMaxLife			(DWORD dwFlag)			{ return 0; }

	virtual DWORD	GetMinAtk			()						{ return 0; }
	virtual DWORD	GetMaxAtk			()						{ return 0; }
	virtual DWORD	GetMgcMinAtk		()						{ return 0; }
	virtual DWORD	GetMgcMaxAtk		()						{ return 0; }
	virtual DWORD	GetAttack			()						{ return 0; }
	virtual DWORD	GetAtkHitRate		()						{ return 0; }

	virtual DWORD	GetDef				()						{ return 0; }
	virtual DWORD	GetDefence			()						{ return 0; }

	virtual DWORD	GetDex				()						{ return 0; }
	virtual DWORD	GetDexterity		()						{ return 0; }

	virtual DWORD	GetDdg				()						{ return 0; }
	virtual DWORD	GetDodge			()						{ return 0; }

	virtual DWORD	GetMagicDef			()						{ return 0; }

	virtual	DWORD	GetInterAtkRate		()						{ return 0; }
	virtual DWORD	GetIntervalAtkRate	()						{ return 0; }

	virtual int		GetHelmetTypeID		()						{ return 0; }
	virtual int		GetArmorTypeID		()						{ return 0; }
	virtual int		GetWeaponRTypeID	()						{ return 0; }
	virtual int 	GetWeaponLTypeID	()						{ return 0; }
	virtual int 	GetMountTypeID		()						{ return 0; }
	virtual int		GetMantleTypeID		()						{ return 0; }

	virtual int		GetDistance			(int x, int y)			{ return __max(abs(GetPosX() - x), abs(GetPosY() - y)); }
	virtual int		GetDistance			(IMapThing* pTarget)	{ return __max(abs(GetPosX() - pTarget->GetPosX()), abs(GetPosY() - pTarget->GetPosY())); }
	virtual CGameMap*	GetMap			()						{ CHECKF(m_pMap); return m_pMap; }

	virtual DWORD	GetSynID			()						{ return ID_NONE; }
	virtual DWORD	GetSynRank			()						{ return RANK_NONE; }
	virtual DWORD	GetSynRankShow		()						{ return RANK_NONE; }

	virtual bool	IsSimpleMagicAtk	()						{ return 0; }
	virtual int 	GetSimpleMagicHitRate()						{ return 0; }

	virtual int		GetTutorExp			()						{ return 0; }
	virtual UCHAR	GetTutorLevel		()						{ return 0; }
	virtual UCHAR	GetMercenaryRank	()						{ return 0; }
	virtual DWORD	GetMercenaryExp		()						{ return 0; }
	virtual UCHAR	GetNobilityRank		()						{ return 0; }
	virtual DWORD	GetExploit			()						{ return 0; }
public:

	virtual bool	IsAlive				()						{ return false; }
	virtual bool	IsDead				()						{ return false; }
	virtual bool	IsTalkEnable		()						{ return false; }
	virtual bool	IsGM				()						{ return false; }
	virtual bool	IsPM				()						{ return false; }
	virtual bool	IsMonster			()						{ return false; }
	virtual bool	IsDelThis			()						{ return false; }
	virtual bool	IsVirtuous			()						{ return false; }
	virtual bool	IsEvil				()						{ return true; }
	virtual bool	IsBowman			()						{ return false; }
	virtual bool	IsShieldEquip		()						{ return false; }
	virtual bool	IsWing				()						{ return false; }
	virtual bool	IsSendBlockInfo		()						{ return false; }
	virtual bool	IsNpcKindA			()						{ return false; }
	virtual bool	IsMonsterTypeFlag	()						{ return false; }
	virtual bool	IsNpcKindB			()						{ return false; }

	virtual bool	QueryObj			(OBJID idObjType, void** ppv)	{ return false; }
	virtual IMapThing*	QueryMapThing	()						{ return (IMapThing*)this; }
	virtual IRole*	FindAroundRole		(OBJID id)				{ return GetMap()->QueryRole(GetPosX(), GetPosY(), id); }
	virtual CUser*	QueryOwnerUser		()						{ return NULL; }
	virtual bool	IsObjType			(DWORD dwType)			{ return (QueryMapThing()->GetObjType() & dwType & 0x000FFFFF) != 0; }

public:
	virtual void	SetDir				(int nDir)							{}
	virtual void	SetPose				(int nPose)							{}
	virtual	void	SetStatus			(int nStatus, bool bSynchro=true)	{}
	virtual	void	ClsStatus			(int nStatus, bool bSynchro=true)	{}
	virtual bool	AddAttrib			(int idxAttr, __int64 i64Data, int bSynchro)			{ return false; }
	virtual void	ProcessOnMove		(int nMoveMode)						{}
	virtual void	ProcessAfterMove	()									{}
	virtual void	GetFootPrint		(int& x, int& y)					{}

	virtual bool	SpendArrow			()									{ return true; }
	virtual	IStatus*	QueryStatus(OBJID idType)							{ CHECKF(m_setStatus); return m_setStatus->GetObj(idType); }
	virtual	IStatusSet*	QueryStatusSet()									{ CHECKF(m_setStatus); return m_setStatus; }
	virtual bool	AttachStatus		(int nStatus, int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1, DWORD dwData2);
	virtual bool	DetachStatus		(int nStatus);
	virtual void	DetachWellStatus	();
	virtual void	DetachBadlyStatus	();
	virtual void	DetachAllStatus		();
	static bool		IsWellStatus(int nStatus);
	static bool		IsBadlyStatus(int nStatus);

	virtual int		GetEudemonQueryA	()									{ return 0; }
	virtual int		EudemonActionA		(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)	{ return 0; }
	virtual int		EudemonActionB		(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)	{ return 0; }
	virtual int		EudemonActionC		(DWORD dw0)							{ return 0; }
	virtual void	AwardBattleExp		(__int64 i64Exp, bool bGemEffect=true, DWORD dwData=0)	{}
	virtual int 	AdjustHitRate		(int nHitRate)						{ return nHitRate; }
	virtual int 	AdjustAttack		(int nAtk)							{ return nAtk; }
	virtual int 	AdjustDefence		(int nDef)							{ return nDef; }
	virtual int 	AdjustMagicAtk		(int nAtk)							{ return nAtk; }
	virtual int 	AdjustMagicDef		(int nDef)							{ return nDef; }
	virtual int 	AdjustBowDefence	(int nDef)							{ return nDef; }
	virtual int 	AdjustWeaponDamage	(int nDamage)						{ return nDamage; }
	virtual int		GetAdjustData		(int nData)							{ return 0; }
	virtual int		GetTypeDataByIndex	(int nIndex)						{ return 0; }
	virtual void	SetFightPause		(int nInterval)						{}
	virtual void	SaveInfo			()									{}

public:
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false)	{}
	virtual bool	SendMsg(CNetMsg* pMsg)									{ return true; }
	virtual bool	SendSysMsg(const char* fmt, ...)						{ return true; }
	virtual void	OnTimer(time_t tCurr, int* pTimerState)					{}

public:
	virtual bool	MoveToward(int nDir, bool bSync = true);
	virtual void	TransPos(int nPosX, int nPosY);
	virtual void	JumpPos(int nPosX, int nPosY);
	virtual bool	SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction);
	virtual void	ActiveTransPos(int nPosX, int nPosY);
	virtual bool	SendSelfToBlock()										{ return false; }

public:
	virtual void	ClrAttackTarget		()									{}
	virtual bool	SetAttackTarget(IRole* pTarget = NULL)					{ return false; }
	virtual bool	AutoSkillAttack(IRole* pTarget, bool bFlag)				{ return false; }
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)				{ return false; }
	virtual int		Attack(IRole* pTarget, DAMAGE_INFO* pInfo)				{ return 0; }
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true)					{ return false; }
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y)	{ return false; }
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay)					{}
	virtual void	BeKill(IRole* pTarget = NULL);
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0)			{ return false; }
	virtual bool	IsBeAtkable(DWORD dwData)								{ return false; }
	virtual int		GetAttackRange(int nTargetSizeAdd)						{ return 0; }
	virtual int		GetSizeAdd()											{ return 0; }
	virtual	int		GetLuck()												{ return 0; }
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)	{}

	virtual bool	TransferShield(bool bMagic, IRole* pAtker, int nDamage)	{ return false; }
	virtual IRole*	QuerySelfRole		()						{ return this; }
	virtual void	SelfRoleAction		(DWORD dw0, DWORD dw1, DWORD dw2)	{}
	virtual bool	IsEudemonEquipQuery	()						{ return false; }
	virtual void	EudemonEquipAction	()						{}

public:
	virtual void	AwardSynWarScore(CNpc* pNpc, int nScore)				{}
	virtual bool	IsImmunity(IRole* pRole)								{ return false; }
	virtual DWORD	GetProfession()											{ return 0; }
	virtual int		GetGemExpEffect()										{ return 0; }
	virtual int		GetGemMgcExpEffect()									{ return 0; }
	virtual bool	SpendEquipItem(int nSubType, int nNum, bool bSynchro)	{ return false; }
	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false)		{ return nRawExp; }
	virtual bool	DecEquipmentDurability(bool bBeAttack, bool bMagic, int bDurValue=1)	{ return false; }
	virtual void	SendGemEffect()											{}
	virtual bool	IsEmbedGemType(int nGemType)							{ return false; }

	virtual DWORD	GetMana()												{ return 0; }
	virtual DWORD	GetMaxMana()											{ return 0; }

	virtual int		GetEnergy()												{ return 0; }
	virtual DWORD	GetMaxEnergy()											{ return 0; }
	virtual DWORD	GetInfoWord14A()										{ return 0; }
	virtual bool	CheckWeaponSubType(int nSubType, int nNum = 0)			{ return false; }
	virtual DWORD	GetPotential()											{ return 0; }
	virtual CTransformation* QueryTransformation()							{ return NULL; }
	virtual bool	IsArrowPass(int x, int y, int nAlt=ARROW_FLY_ALT)		{ return true; }
	virtual CTeam*	GetTeam()												{ return NULL; }
	virtual CItem*	GetEquipItemByPos(int nPosition)						{ return NULL; }
	virtual bool	CheckCrime(IRole* pRole)								{ return false; }
	virtual void	SetDelay(int nDelay)									{}

	virtual CItem*	GetWeaponR()											{ return NULL; }
	virtual CItem*	GetWeaponL()											{ return NULL; }

	virtual bool	DropItem(OBJID idItem, int x, int y)					{ return false; }
	virtual DWORD	GetSoulSum()											{ return 0; }
	virtual bool	Synchro()												{ return true; }
	virtual CItem*	FindSpaceTransSpell()									{ return NULL; }
	virtual void	AddEquipmentDurability(int nPosition, int nAddValue)				{}
	virtual bool	SynPosition(int nPosX, int nPosY, int nMaxDislocation = 8)			{ return true; }
	virtual bool	Transform(DWORD dwType, int nKeepSecs, bool bSynchro = true)		{ return false; }
	virtual bool	AddItem (CItem* pItem, bool bSynchro, bool bUpdate = true)			{ return false; }

	virtual bool	IsInFan(const POINT& pos, const POINT& posSource, int nRange, int nWidth, const POINT& posCenter);
	virtual int		AdjustData(int nData, int nAdjust, int nMaxData=0)	{ return CRole::AdjustDataEx(nData, nAdjust, nMaxData); }
	static int		AdjustDataEx(int nData, int nAdjust, int nMaxData=0);

	virtual int		MagicTypeAction		(OBJID idMagicType, DWORD dw1, DWORD dw2, DWORD dw3);
	virtual bool	MagicQueryAction	(DWORD dw0, DWORD dw1, DWORD dw2);
	virtual	CMagic*	QueryMagic()											{ return NULL; }
	virtual int		SkillTypeAction		(OBJID idSkillType, DWORD dw1, DWORD dw2, DWORD dw3);
	virtual bool	SkillQueryAction	(DWORD dw0, DWORD dw1, DWORD dw2);
	virtual	CSkill*	QuerySkill()											{ return NULL; }
	virtual void	AddOwnTrap			(int nType, OBJID idTrap);
	virtual void	ClrOwnTrap			(int nType);
	void	SetEffect(int nEffect);		void	ClrEffect(int nEffect);		bool	TestEffect(int nEffect);		bool	IsEffectEqual(const DWORD* pEffect);		void	ClearEffect();		void	KeepEffect(const int* pEffects, int nCount);

protected:
	IStatusSet*		m_setStatus;

	PROCESS_ID	m_idProcess;

	CGameMap*	m_pMap;
	int			m_nPosX;
	int			m_nPosY;
	int			m_nDir;

	typedef std::list<OBJID>	BROADCAST_SET;
	BROADCAST_SET	m_setBCRole;
	BROADCAST_SET	m_setBCMapItem;

	typedef std::vector<OBJID>	OWN_SET;
	OWN_SET			m_setOwnTrap[OWN_SET_MAX];
	DWORD			m_dwEffect[4];

public:
	virtual bool	UpdateBroadcastSet(bool bClearSet = false);
	virtual void	ClrBroadcastSet();

public:
	virtual void	AddToBCRoleSet			(IRole* pRole, bool bSendMsg);
	virtual void	RemoveFromBCRoleSet		(OBJID idRole);
	virtual void	AddToBCMapItemSet		(IMapThing* pThing);
	virtual void	RemoveFromBCMapItemSet	(OBJID idMapItem);
};

#endif
