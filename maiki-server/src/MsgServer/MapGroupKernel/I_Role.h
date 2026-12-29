#if !defined(I_ROLE_HEADER)
#define I_ROLE_HEADER

#if _MSC_VER > 1000
#pragma once
#endif

#include <math.h>
#include "define.h"
#include "GameObjSet.h"
#include "TimeOut.h"
struct DAMAGE_INFO;
#include "I_RoleDef.h"
class IRole;
class IMapThing
{
public:
	virtual void	ReleaseByOwner()							PURE_VIRTUAL_FUNCTION
	virtual OBJID	GetID()										PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetObjType()								PURE_VIRTUAL_FUNCTION_0
	virtual int		GetPosX()									PURE_VIRTUAL_FUNCTION_0
	virtual int		GetPosY()									PURE_VIRTUAL_FUNCTION_0
	virtual void	SendShow(IRole* pRole)						PURE_VIRTUAL_FUNCTION

	virtual bool	QueryObj(OBJID idObjType, void** ppv)				PURE_VIRTUAL_FUNCTION_0
	virtual bool	QueryRole(void** ppv)						PURE_VIRTUAL_FUNCTION_0
};
class IStatus;
class CTransformation;
class CTeam;
class CItem;
class CMagic;	class CSkill;	class CMapTrap;
class IRole
{
protected:
	IRole(){}
	~IRole(){}
public:
	virtual void	ReleaseByOwner		()						PURE_VIRTUAL_FUNCTION
public:
	virtual OBJID	GetID				()						PURE_VIRTUAL_FUNCTION_0
	virtual LPCTSTR	GetName				()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetLookFace			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetHair				()						PURE_VIRTUAL_FUNCTION_0
	virtual char	GetLength			()						PURE_VIRTUAL_FUNCTION_0
	virtual char	GetFat				()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetPosX				()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetPosY				()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetDir				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD*	GetEffect			(DWORD* pEffect)		PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetPose				()						PURE_VIRTUAL_FUNCTION_0
	virtual I64		GetExp				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetLev				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetLevTotal			(DWORD dwFlags)			PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetLevAddition		(DWORD dwFlags)			PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetLife				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMaxLife			(DWORD dwFlag)			PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetMinAtk			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMaxAtk			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMgcMinAtk			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMgcMaxAtk			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetAttack			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetAtkHitRate		()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetDef				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetDefence			()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetDex				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetDexterity		()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetDdg				()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetDodge			()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetMagicDef			()						PURE_VIRTUAL_FUNCTION_0

	virtual	DWORD	GetInterAtkRate		()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetIntervalAtkRate	()						PURE_VIRTUAL_FUNCTION_0

	virtual int		GetHelmetTypeID		()						PURE_VIRTUAL_FUNCTION_0
	virtual int		GetArmorTypeID		()						PURE_VIRTUAL_FUNCTION_0
	virtual int		GetWeaponRTypeID	()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetWeaponLTypeID	()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetMountTypeID		()						PURE_VIRTUAL_FUNCTION_0
	virtual int		GetMantleTypeID		()						PURE_VIRTUAL_FUNCTION_0

	virtual int		GetDistance			(int x, int y)			PURE_VIRTUAL_FUNCTION_0
	virtual int		GetDistance			(IMapThing* pTarget)	PURE_VIRTUAL_FUNCTION_0

	virtual CGameMap*	GetMap			()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetSynID			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetSynRank			()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetSynRankShow		()						PURE_VIRTUAL_FUNCTION_0

	virtual bool	IsSimpleMagicAtk	()						PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetSimpleMagicHitRate()						PURE_VIRTUAL_FUNCTION_0

	virtual int		GetTutorExp			()						PURE_VIRTUAL_FUNCTION_0
	virtual UCHAR	GetTutorLevel		()						PURE_VIRTUAL_FUNCTION_0
	virtual UCHAR	GetMercenaryRank	()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMercenaryExp		()						PURE_VIRTUAL_FUNCTION_0
	virtual UCHAR	GetNobilityRank		()						PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetExploit			()						PURE_VIRTUAL_FUNCTION_0
public:

	virtual bool	IsAlive				()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsDead				()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsTalkEnable		()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsGM				()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsPM				()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsMonster			()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsDelThis			()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsVirtuous()								PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsEvil()									PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsBowman()									PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsShieldEquip()								PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsWing()									PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsSendBlockInfo		()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsNpcKindA			()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsMonsterTypeFlag	()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsNpcKindB			()						PURE_VIRTUAL_FUNCTION_0

	virtual bool	QueryObj			(OBJID idObjType, void** ppv)	PURE_VIRTUAL_FUNCTION_0
	virtual IMapThing*	QueryMapThing	()						PURE_VIRTUAL_FUNCTION_0
	virtual IRole*	FindAroundRole		(OBJID id)				PURE_VIRTUAL_FUNCTION_0
	virtual CUser*	QueryOwnerUser		()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsObjType			(DWORD dwType)			PURE_VIRTUAL_FUNCTION_0
public:
	virtual void	SetDir				(int nDir)							PURE_VIRTUAL_FUNCTION
	virtual void	SetPose				(int nPose)							PURE_VIRTUAL_FUNCTION
	virtual	void	SetStatus			(int nStatus, bool bSynchro=true)						PURE_VIRTUAL_FUNCTION
	virtual	void	ClsStatus			(int nStatus, bool bSynchro=true)						PURE_VIRTUAL_FUNCTION
	virtual bool	AddAttrib			(int idxAttr, __int64 i64Data, int bSynchro)					PURE_VIRTUAL_FUNCTION_0
	virtual void	ProcessOnMove		(int nMoveMode)						PURE_VIRTUAL_FUNCTION
	virtual void	ProcessAfterMove	()									PURE_VIRTUAL_FUNCTION
	virtual void	GetFootPrint		(int& x, int& y)					PURE_VIRTUAL_FUNCTION

	virtual bool	SpendArrow			()									PURE_VIRTUAL_FUNCTION_0

	virtual	IStatus*	QueryStatus(OBJID idType)										PURE_VIRTUAL_FUNCTION_0
	virtual	IStatusSet*	QueryStatusSet()												PURE_VIRTUAL_FUNCTION_0
	virtual bool	AttachStatus		(int nStatus, int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1, DWORD dwData2)	PURE_VIRTUAL_FUNCTION_0
	virtual bool	DetachStatus		(int nStatus)			PURE_VIRTUAL_FUNCTION_0
	virtual void	DetachWellStatus	()						PURE_VIRTUAL_FUNCTION
	virtual void	DetachBadlyStatus	()						PURE_VIRTUAL_FUNCTION
	virtual void	DetachAllStatus		()						PURE_VIRTUAL_FUNCTION

	virtual int		GetEudemonQueryA	()						PURE_VIRTUAL_FUNCTION_0
	virtual int		EudemonActionA		(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)	PURE_VIRTUAL_FUNCTION_0
	virtual int		EudemonActionB		(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)	PURE_VIRTUAL_FUNCTION_0
	virtual int		EudemonActionC		(DWORD dw0)				PURE_VIRTUAL_FUNCTION_0
	virtual void	AwardBattleExp		(__int64 i64Exp, bool bGemEffect=true, DWORD dwData=0)				PURE_VIRTUAL_FUNCTION

	virtual int 	AdjustHitRate		(int nHitRate)									PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustAttack		(int nAtk)										PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustDefence		(int nDef)										PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustMagicAtk		(int nAtk)										PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustMagicDef		(int nDef)										PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustBowDefence	(int nDef)										PURE_VIRTUAL_FUNCTION_0
	virtual int 	AdjustWeaponDamage	(int nDamage)									PURE_VIRTUAL_FUNCTION_0

	virtual int		GetAdjustData		(int nData)				PURE_VIRTUAL_FUNCTION_0
	virtual int		GetTypeDataByIndex	(int nIndex)			PURE_VIRTUAL_FUNCTION_0
	virtual void	SetFightPause		(int nInterval)									PURE_VIRTUAL_FUNCTION
	virtual void	SaveInfo			()												PURE_VIRTUAL_FUNCTION

public:
public:

public:
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false)	PURE_VIRTUAL_FUNCTION
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false)	PURE_VIRTUAL_FUNCTION
	virtual bool	SendMsg(CNetMsg* pMsg)									PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendSysMsg(const char* fmt, ...)						PURE_VIRTUAL_FUNCTION_0
	virtual void	OnTimer(time_t tCurr, int* pTimerState)					PURE_VIRTUAL_FUNCTION

public:
	virtual bool	MoveToward(int nDir, bool bSync = true)					PURE_VIRTUAL_FUNCTION_0
	virtual void	TransPos(int nPosX, int nPosY)							PURE_VIRTUAL_FUNCTION
	virtual void	JumpPos(int nPosX, int nPosY)							PURE_VIRTUAL_FUNCTION
	virtual bool	SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction)				PURE_VIRTUAL_FUNCTION_0
	virtual void	ActiveTransPos(int nPosX, int nPosY)					PURE_VIRTUAL_FUNCTION
	virtual bool	SendSelfToBlock()										PURE_VIRTUAL_FUNCTION_0

	virtual void	AddToBCRoleSet			(IRole* pRole, bool bSendMsg)	PURE_VIRTUAL_FUNCTION
	virtual void	RemoveFromBCRoleSet		(OBJID idRole)					PURE_VIRTUAL_FUNCTION
	virtual void	AddToBCMapItemSet		(IMapThing* pThing)				PURE_VIRTUAL_FUNCTION
	virtual void	RemoveFromBCMapItemSet	(OBJID idMapItem)				PURE_VIRTUAL_FUNCTION
	
public:
	virtual void	ClrAttackTarget		()									PURE_VIRTUAL_FUNCTION
	virtual bool	SetAttackTarget(IRole* pTarget = NULL)					PURE_VIRTUAL_FUNCTION_0
	virtual bool	AutoSkillAttack(IRole* pTarget, bool bFlag)				PURE_VIRTUAL_FUNCTION_0
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)				PURE_VIRTUAL_FUNCTION_0
	virtual int		Attack(IRole* pTarget, DAMAGE_INFO* pInfo)				PURE_VIRTUAL_FUNCTION_0
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true)					PURE_VIRTUAL_FUNCTION_0
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y)	PURE_VIRTUAL_FUNCTION_0
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay)									PURE_VIRTUAL_FUNCTION
	virtual void	BeKill(IRole* pTarget = NULL)							PURE_VIRTUAL_FUNCTION
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsBeAtkable(DWORD dwData)								PURE_VIRTUAL_FUNCTION_0
	virtual int		GetAttackRange(int nTargetSizeAdd)						PURE_VIRTUAL_FUNCTION_0
	virtual int		GetSizeAdd()											PURE_VIRTUAL_FUNCTION_0
	virtual	int		GetLuck				()									PURE_VIRTUAL_FUNCTION_0
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)	PURE_VIRTUAL_FUNCTION

	virtual bool	TransferShield(bool bMagic, IRole* pAtker, int nDamage)	PURE_VIRTUAL_FUNCTION_0
	virtual IRole*	QuerySelfRole		()						PURE_VIRTUAL_FUNCTION_0
	virtual void	SelfRoleAction		(DWORD dw0, DWORD dw1, DWORD dw2)	PURE_VIRTUAL_FUNCTION
	
	virtual bool	IsEudemonEquipQuery	()						PURE_VIRTUAL_FUNCTION_0
	virtual void	EudemonEquipAction	()						PURE_VIRTUAL_FUNCTION
public:
	virtual void	AwardSynWarScore(CNpc* pNpc, int nScore)				PURE_VIRTUAL_FUNCTION
	virtual bool	IsImmunity(IRole* pRole)								PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetProfession()											PURE_VIRTUAL_FUNCTION_0
	virtual int		GetGemExpEffect()										PURE_VIRTUAL_FUNCTION_0
	virtual int		GetGemMgcExpEffect()									PURE_VIRTUAL_FUNCTION_0
	virtual bool	SpendEquipItem(int nSubType, int nNum, bool bSynchro)	PURE_VIRTUAL_FUNCTION_0
	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false)		PURE_VIRTUAL_FUNCTION_0
	virtual bool	DecEquipmentDurability(bool bBeAttack, bool bMagic, int bDurValue=1)	PURE_VIRTUAL_FUNCTION_0
	virtual void	SendGemEffect()											PURE_VIRTUAL_FUNCTION
	virtual bool	IsEmbedGemType(int nGemType)							PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetMana()												PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMaxMana()											PURE_VIRTUAL_FUNCTION_0

	virtual int		GetEnergy()												PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetMaxEnergy		()						PURE_VIRTUAL_FUNCTION_0

	virtual DWORD	GetInfoWord14A		()						PURE_VIRTUAL_FUNCTION_0
	virtual bool	CheckWeaponSubType(int nSubType, int nNum = 0)			PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetPotential()											PURE_VIRTUAL_FUNCTION_0
	virtual CTransformation* QueryTransformation()							PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsArrowPass(int x, int y, int nAlt=ARROW_FLY_ALT)		PURE_VIRTUAL_FUNCTION_0
	virtual CTeam*	GetTeam()												PURE_VIRTUAL_FUNCTION_0
	virtual CItem*	GetEquipItemByPos(int nPosition)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	CheckCrime(IRole* pRole)								PURE_VIRTUAL_FUNCTION_0
	virtual void	SetDelay(int nDelay)									PURE_VIRTUAL_FUNCTION

	virtual CItem*	GetWeaponR			()									PURE_VIRTUAL_FUNCTION_0
	virtual CItem*	GetWeaponL			()									PURE_VIRTUAL_FUNCTION_0

	virtual bool	DropItem(OBJID idItem, int x, int y)					PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetSoulSum()											PURE_VIRTUAL_FUNCTION_0
	virtual void	AddEquipmentDurability(int nPosition, int nAddValue)	PURE_VIRTUAL_FUNCTION
	virtual bool	SynPosition(int nPosX, int nPosY, int nMaxDislocation = 8)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	Transform(DWORD dwType, int nKeepSecs, bool bSynchro = true)					PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsInFan(const POINT& pos, const POINT& posSource, int nRange, int nWidth, const POINT& posCenter)	PURE_VIRTUAL_FUNCTION_0
	virtual bool	AddItem (CItem* pItem, bool bSynchro, bool bUpdate = true)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	Synchro()												PURE_VIRTUAL_FUNCTION_0
	virtual int		AdjustData(int nData, int nAdjust, int nMaxData=0)		PURE_VIRTUAL_FUNCTION_0
	virtual CItem*	FindSpaceTransSpell()									PURE_VIRTUAL_FUNCTION_0

	virtual int		MagicTypeAction		(OBJID idMagicType, DWORD dw1, DWORD dw2, DWORD dw3)	PURE_VIRTUAL_FUNCTION_0
	virtual bool	MagicQueryAction	(DWORD dw0, DWORD dw1, DWORD dw2)	PURE_VIRTUAL_FUNCTION_0
	virtual	CMagic*	QueryMagic()											PURE_VIRTUAL_FUNCTION_0

	virtual int		SkillTypeAction		(OBJID idSkillType, DWORD dw1, DWORD dw2, DWORD dw3)	PURE_VIRTUAL_FUNCTION_0
	virtual bool	SkillQueryAction	(DWORD dw0, DWORD dw1, DWORD dw2)	PURE_VIRTUAL_FUNCTION_0
	virtual	CSkill*	QuerySkill()											PURE_VIRTUAL_FUNCTION_0

	virtual void	AddOwnTrap			(int nType, OBJID idTrap)	PURE_VIRTUAL_FUNCTION
	virtual void	ClrOwnTrap			(int nType)				PURE_VIRTUAL_FUNCTION
};

#endif
