#if !defined(AFX_TASKNPC_H__D7A2DFC3_2C2C_4F67_BB52_8F55409E76BC__INCLUDED_)
#define AFX_TASKNPC_H__D7A2DFC3_2C2C_4F67_BB52_8F55409E76BC__INCLUDED_

#include "MyHeap.h"
#include "GameData.h"
class CNpcShop;
#include "NpcStorage.h"
class CNpcTable;
#include "Myheap.h"
#include "Role.h"
#include "AutoPtr.h"
class IAuction;
#if _MSC_VER > 1000
#pragma once
#endif

class CUser;
class CGameMap;

const	int	ADD_NEW_NPC				= 0;
const	int LAY_NEW_NPC				= 10;
const	int PRE_CHANGE_POSITION		= 11;
const	int CHANGE_POSITION			= 12;
const	int DYNANPCDIEDELAY_SECS	= 3;
const	int	GOAL_EXP_PERCENT		= 10;
const	int	SYNFLAG_SIZEADD			= 7;
const	int	SYNWAR_GAINMONEY_PERCENT			= 10;
const	int	DEFAULT_NPC_SIZEADD			= 4;
const	int SYNWARLETTERNPC_CHECKINTERVAL = 60*20;
const	int	_MAX_NPCTASK			=8;
const	int	MAX_NPCDATA				=4;

enum {
		SYNFLAGNPC_FIXFUND=0,SYNFLAGNPC_FIGHTBEGIN,SYNFLAGNPC_FIGHTEND,SYNFLAGNPC_MOREMAPID,
		SYNWARLETTER_ISATTACK=0,SYNWARLETTER_ATTACK_SYNID=1,SYNWARLETTER_OCCUPYTIME=2,SYNWARLETTER_DEPOSIT=3,
		SYNDRESS_SORT=0,SYNDRESS_SETTING=1,
		GOALNPC_LEVEL=3,
		TIMERNPC_TIME=3,
		TRUNKNPC_SIZE=3,
		EUDEMON_BROODER_NPC_SIZE=2, EUDEMON_STORAGE_NPC_SIZE=3,
		STORAGENPC_SIZE=3,
		NEIGHBORNPC_X=1,NEIGHBORNPC_Y=2,NEIGHBORNPC_SERIAL=3,
};

enum NPCTYPE{
		_NPC_NONE				= 0,
		_SHOPKEEPER_NPC			= 1,
		_TASK_NPC				= 2,
		_STORAGE_NPC			= 3,
		_TRUNCK_NPC				= 4,
		_FACE_NPC				= 5,
		_FORGE_NPC				= 6,
		_EMBED_NPC				= 7,
		_STATUARY_NPC			= 9,
		_SYNFLAG_NPC			= 10,
		_ROLE_PLAYER			= 11,
		_ROLE_HERO				= 12,
		_ROLE_MONSTER			= 13,
		_BOOTH_NPC				= 14,
		_SYNTRANS_NPC			= 15,
		_ROLE_BOOTH_FLAG_NPC	= 16,
		_ROLE_MOUSE_NPC			= 17,
		_ROLE_MAGICITEM			= 18,
		_ROLE_DICE_NPC			= 19,
		_ROLE_SHELF_NPC			= 20,
		_WEAPONGOAL_NPC			= 21,
		_MAGICGOAL_NPC			= 22,
		_BOWGOAL_NPC			= 23,
		_ROLE_TARGET_NPC		= 24,
		_ROLE_FURNITURE_NPC		= 25,
		_ROLE_CITY_GATE_NPC		= 26,
		_ROLE_NEIGHBOR_DOOR		= 27,
		_ROLE_CALL_PET			= 28,
		_EUDEMON_TRAINPLACE_NPC	= 29,
		 _AUCTION_NPC			= 30,
		 _ROLE_MINE_NPC			= 31,
		 
		 _ROLE_3DFURNITURE_NPC	= 101,
		 
		 _SYN_NPC_WARLETTER     = 110,
};

enum NPCSORT{
		NPCSORT_NONE		= 0,
		NPCSORT_TASK		= 1,
		NPCSORT_RECYCLE		= 2,
		NPCSORT_SCENE		= 4,
		NPCSORT_LINKMAP		= 8,
		NPCSORT_DIEACTION	= 16,
		NPCSORT_DELENABLE	= 32,
		NPCSORT_EVENT		= 64,
		NPCSORT_TABLE		= 128,

		NPCSORT_USELINKID	= NPCSORT_LINKMAP | NPCSORT_DIEACTION | NPCSORT_EVENT,
};

struct NPCINFO_ST{
	OBJID	idOwner;
	int		nOwnerType;
	OBJID	idMap;
	int		nPosX;
	int		nPosY;
	int		nType;
	int		nLookFace;
	int		setTask[_MAX_NPCTASK];
	int		setData[MAX_NPCDATA];
	NAMESTR	szData;
	OBJID	idLink;
	int		nLife;
	OBJID	idBase;
	int		nSort;
	char	cLength;
	char	cFat;
	int		setSize[4];
};

enum NPCDATA{
		NPCDATA_OWNERID=1,
		NPCDATA_OWNERTYPE,
		NPCDATA_NAME,
		NPCDATA_TYPE,
		NPCDATA_LOOKFACE,		STATUARYDATA_DIR=NPCDATA_LOOKFACE,
		NPCDATA_LENGTH,
		NPCDATA_FAT,
		NPCDATA_IDXSERVER,
		NPCDATA_MAPID,
		NPCDATA_POSX_,
		NPCDATA_POSY_,
		NPCDATA_TASK0,		STATUARYDATA_HELMET=NPCDATA_TASK0,
		NPCDATA_TASK1,		STATUARYDATA_ARMOR=NPCDATA_TASK1,
		NPCDATA_TASK2,		STATUARYDATA_WEAPONR=NPCDATA_TASK2,
		NPCDATA_TASK3,		STATUARYDATA_WEAPONL=NPCDATA_TASK3,
		NPCDATA_TASK4,		STATUARYDATA_FRAME=NPCDATA_TASK4,
		NPCDATA_TASK5,		STATUARYDATA_POSE=NPCDATA_TASK5,
		NPCDATA_TASK6,		STATUARYDATA_LOOKFACE=NPCDATA_TASK6,
		NPCDATA_TASK7,		STATUARYDATA_RANKSHOW_HAIR=NPCDATA_TASK7,
		NPCDATA_DATA0,
		NPCDATA_DATA1,
		NPCDATA_DATA2,
		NPCDATA_DATA3,
		NPCDATA_DATASTR,
		NPCDATA_LINKID,
		NPCDATA_LIFE,
		NPCDATA_MAXLIFE,
		NPCDATA_BASE,
		NPCDATA_SORT,
		NPCDATA_ITEMTYPE,

		NPCDATA_SIZE_FRONT,
		NPCDATA_SIZE_BACK,
		NPCDATA_SIZE_LEFT,
		NPCDATA_SIZE_RIGHT,
		NPCDATA_DEFENCE,
		NPCDATA_MAGIC_DEF,
		NPCDATA_OWNER_NAME,
		NPCDATA_DEFAULT_OWNER_NAME,
		NPCDATA_INITIAL_PRICE,
		NPCDATA_PRICE,
		NPCDATA_DEPOSIT,
		NPCDATA_BUY_RATIO,
		NPCDATA_FEE_TYPE,
		NPCDATA_INCOME_VALUE,
		NPCDATA_PREFERENTIAL,
		NPCDATA_HARVEST_DATE,
};

typedef	IGameData<NPCDATA>	INpcData;
char	szNpcTable[];
typedef	CGameData<NPCDATA,szNpcTable,szID>	CNpcData;
char	szDynTable[];
typedef	CGameData<NPCDATA,szDynTable,szID>	CDynaNpcData;

#include "GameObjSet.h"
enum NPCINCOMEDATA{
		NPCINCOMEDATA_NPCID=1,
		NPCINCOMEDATA_OWNERID,
		NPCINCOMEDATA_OWNERTYPE,
		NPCINCOMEDATA_INCOME_EXP,
		NPCINCOMEDATA_INCOME_MONEY,	NPCINCOMEDATA_INCOME_EMONEY,
};
char	szNpcIncomeTable[];
typedef	CGameData<NPCINCOMEDATA,szNpcIncomeTable,szID>	CNpcIncomeData;
typedef	IGameObjSet<CNpcIncomeData>	INpcIncomeSet;
enum { PAYTYPE_MONEY = 0, PAYTYPE_Emoney = 1 };
class CNpcEudEvolve;
class CNpcMercenaryMission;
class CNpcTrunk;	class CNpcEudTrunk;
class CNpcTask;
class CNpcScene;
class CNpcLink;
class CNpcBet;
class CAuction;
class CNpc : public CGameObj, public CRole
{
protected:
	CNpc();
	virtual ~CNpc();
public:
	static CNpc* CreateNew()								{ return new CNpc; }
	bool	Create(PROCESS_ID idProcess, NPCINFO_ST* pInfo, OBJID idItemType, LPCTSTR szName);
	bool	Create(PROCESS_ID idProcess, IRecordset* pRecordset, bool bDynaNpc);

	IRole*			QueryRole()									{ return (IRole*)this; }
	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp)		{ return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp); }
public:
	virtual void	ReleaseByOwner()							{ delete this; }
	virtual OBJID	GetID()										{ return m_id; }
	virtual int 	GetObjType()								{ return CGameObj::GetObjType(); }
	virtual int		GetPosX()									{ return m_nPosX; }
	virtual int		GetPosY()									{ return m_nPosY; }
	virtual void	SendShow(IRole* pRole);
	virtual void	Release				()						{ delete this; }
public:
	virtual LPCTSTR	GetName				();

	virtual DWORD	GetLookFace			()						{ if(GetType()==_STATUARY_NPC) return m_pData->GetInt(STATUARYDATA_LOOKFACE); return m_pData->GetInt(NPCDATA_LOOKFACE); }
	virtual char	GetLength			()						{ return m_pData->GetInt(NPCDATA_LENGTH); }
	virtual char	GetFat				()						{ return m_pData->GetInt(NPCDATA_FAT); }
	virtual DWORD	GetHair				()						{ return m_pData->GetInt(STATUARYDATA_RANKSHOW_HAIR)&0xFFFF; }
	virtual int 	GetDir				()						{ return MaskDir(m_pData->GetInt(NPCDATA_LOOKFACE))%MAX_DIRSIZE; }
	virtual int 	GetPose				()						{ return m_pData->GetInt(STATUARYDATA_POSE); }
	virtual DWORD	GetLev				()						{ if(IsNpcKindA()) return GetData(GOALNPC_LEVEL); return 0; }
	virtual DWORD	GetLevTotal			(DWORD dwFlags)			{ return GetLev(); }
	virtual DWORD	GetLife				()						{ return m_pData->GetInt(NPCDATA_LIFE); }
	virtual DWORD	GetMaxLife			(DWORD dwFlag)						{ return m_pData->GetInt(NPCDATA_MAXLIFE); }
	virtual DWORD	GetDef				()						{ return GetDefence(); }
	virtual DWORD	GetAtkHitRate		()						{ ASSERT(!"GetAtkHitRate"); return 0; }
	virtual DWORD	GetDefence			()						{ if(IsDynaNpc()) return m_pData->GetInt(NPCDATA_DEFENCE); return 0; }	virtual DWORD	GetMagicDef			()						{ if(IsDynaNpc()) return m_pData->GetInt(NPCDATA_MAGIC_DEF); return 0; }
	virtual int		GetArmorTypeID		();
	virtual int		GetWeaponRTypeID	();
	virtual int 	GetWeaponLTypeID	();
	virtual int 	GetMountTypeID		();

	virtual DWORD	GetSynID			()						{ return m_pData->GetInt(NPCDATA_OWNERTYPE)==OWNER_SYN ? m_pData->GetInt(NPCDATA_OWNERID) : ID_NONE; }
	virtual DWORD	GetSynRankShow		()						{ return m_pData->GetInt(STATUARYDATA_RANKSHOW_HAIR)>>16; }

public:
	virtual bool	IsAlive				()						{ return !(IsDynaNpc() && m_pData->GetInt(NPCDATA_MAXLIFE)>0 && m_pData->GetInt(NPCDATA_LIFE)<=0 || IsDeleted()); }
	virtual bool	IsDelThis			()						{ return IsDeleted() && m_tDie.IsTimeOut(); }

	virtual bool	QueryObj(OBJID idObjType, void** ppv)		{ if(idObjType==OBJ_NPC) return *ppv=this,true; return *ppv=NULL,false; }
	virtual bool	QueryRole(void** ppv)						{ return *ppv=QueryRole(),true; }
	virtual CUser*	QueryOwnerUser		()						{ return NULL; }

public:
	virtual	void	SetStatus			(int nStatus, bool bSynchro=true);
	virtual	void	ClsStatus			(int nStatus, bool bSynchro=true);
	virtual bool	AddAttrib			(int idxAttr, __int64 i64Data, int bSynchro);
	virtual void	ProcessOnMove		(int nMoveMode)						{}

	virtual	IStatus*	QueryStatus(OBJID idType)							{ ASSERT(IsDynaNpc()); return CRole::QueryStatus(idType); }
	virtual	IStatusSet*	QueryStatusSet()									{ ASSERT(IsDynaNpc()); return CRole::QueryStatusSet(); }

public:

public:
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual void	OnTimer(time_t tCurr, int* pTimerState);

public:
	virtual bool	MoveToward(int nDir)									{ return 0; }
	virtual void	TransPos(int nPosX, int nPosY);
	virtual void	JumpPos(int nPosX, int nPosY)							{}
	virtual bool	SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction)		{ return 0; }
	virtual void	GetFootPrint	(int& nPosX, int& nPosY)				{ nPosX = GetPosX(); nPosY = GetPosY(); }

public:
	virtual void	ClrAttackTarget		()									{ SetAttackTarget(NULL); }
	virtual bool	SetAttackTarget(IRole* pTarget)							{ return true; }
	virtual bool	AutoSkillAttack(IRole* pTarget)							{ return false; }
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)				{ return false; }
	virtual int		Attack(IRole* pTarget)									{ ASSERT(!"Attack"); return 0; }
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y)	{ ASSERT(!"MagicAttack"); return 0; }
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay)					{ ASSERT(!"Kill"); }
	virtual void	BeKill(IRole* pTarget = NULL);
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0)			{ return false; }
	virtual bool	IsBeAtkable(DWORD dwData);
	virtual int		GetAttackRange(int nTargetSizeAdd)						{ ASSERT(!"GetAttackRange"); return 0; }
	virtual int		GetSizeAdd()											{ if(IsSynFlag() || GetType()==124) return SYNFLAG_SIZEADD; return DEFAULT_NPC_SIZEADD; }
	virtual	int		GetLuck()												{ return 0; }
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)		{ ASSERT(!"SendDamageMsg"); }
private:

public:
	int 			GetSort()									{ return m_pData->GetInt(NPCDATA_SORT); }
	int 			GetType()									{ return m_pData->GetInt(NPCDATA_TYPE); }
	void			ChangeDir(int nLook)						{ m_pData->SetInt(NPCDATA_LOOKFACE, MakeLookFace(MaskLook(GetLookFace()), MaskDir(nLook))); }
	bool			IsRecycleEnable()							{ return (GetSort() & NPCSORT_RECYCLE) != 0; }
	enum { MATE_ENABLE=true };
	bool			IsOwnerOf(CUser* pUser, bool bMateEnable=false);
	bool			IsDieAction()								{ return (GetSort() & NPCSORT_DIEACTION) != 0; }
	bool			IsStatuary()								{ return GetType() == _STATUARY_NPC; }
	bool			IsGoal()									{ return GetType()==_WEAPONGOAL_NPC || GetType()==_MAGICGOAL_NPC || GetType()==_BOWGOAL_NPC; }
	bool			IsSynFlag()									{ return GetType() == _SYNFLAG_NPC; }
	bool			IsAwardScore()								{ return GetType() == _SYNFLAG_NPC; }
	bool			IsDelEnable();
	bool			IsSynNpc()									{ return GetInt(NPCDATA_OWNERTYPE)==OWNER_SYN && GetInt(NPCDATA_OWNERID)!=ID_NONE; }
	bool			IsUserNpc()									{ return GetInt(NPCDATA_OWNERTYPE)==OWNER_USER && GetInt(NPCDATA_OWNERID)!=ID_NONE; }
	int 			GetStorageSize()							{ return GetData(STORAGENPC_SIZE); }
	bool			IsSynMoneyEmpty();
	bool			IsShelfNpc()								{ return m_pData->GetInt(NPCDATA_TYPE) == _ROLE_SHELF_NPC; }
	bool			IsSynWarLetter()							{ return GetType() == _SYN_NPC_WARLETTER; }
	virtual bool	IsNpcKindA			()						{ return IsGoal(); }
	virtual bool	IsNpcKindB			()						{ return GetType()==_SYNFLAG_NPC || GetType()==_ROLE_CITY_GATE_NPC || GetType()==124; }
	virtual bool	IsShopNpcKind3		();
	virtual bool	IsShopNpcKind2		()						{ return m_pData->GetInt(NPCDATA_TYPE) == _SHOPKEEPER_NPC && m_pData->GetInt(NPCDATA_DATA1) == 2; }
	virtual bool	IsShopNpcKind1		()						{ return m_pData->GetInt(NPCDATA_TYPE) == _SHOPKEEPER_NPC && m_pData->GetInt(NPCDATA_DATA1) == 1; }
	virtual bool	IsShopNpcKind4		()						{ return m_pData->GetInt(NPCDATA_TYPE) == _SHOPKEEPER_NPC && m_pData->GetInt(NPCDATA_DATA1) == 4; }
	virtual bool	IsShopNpc123		()						{ return m_pData->GetInt(NPCDATA_TYPE) == 123; }
	bool			IsCannotBeDel()								{ return GetType() == _SYNFLAG_NPC || GetType() == 124; }
	
public:
	bool			SendSelfToBlock();
	bool			SendLeaveFromBlock();
	bool			ActivateNpc(IRole* pRole, int nAction);
	CItem*			Recycle(OBJID idUser);
	bool			DelNpc();
protected:
	bool			DeleteRecord()								{ CHECKF(IsDynaNpc()); return m_pData->DeleteRecord(); }
	void			CheckFightTime();
	void			RecruitLife();
public:	void			BroadcastScore();

public:
	int				GetInt		(NPCDATA idx)					{ CHECKF(m_pData); return m_pData->GetInt(idx); }
	__int64			GetInt64	(NPCDATA idx)					{ CHECKF(m_pData); return m_pData->GetInt64(idx); }
	LPCTSTR			GetStr		(NPCDATA idx)					{ CHECKF(m_pData); return m_pData->GetStr(idx); }
	int				GetData		(int idx)						{ CHECKF(m_pData); CHECKF(idx>=0 && idx<MAX_NPCDATA); return m_pData->GetInt(NPCDATA(NPCDATA_DATA0 + idx)); }
	OBJID			GetMapID	();

	void			SetInt		(NPCDATA idx, int nData, bool bUpdate = false)	{ CHECK(m_pData && IsDynaNpc()); m_pData->SetInt(idx, nData); if(bUpdate) m_pData->Update(); }
	void			SetInt64	(NPCDATA idx, __int64 i64Data, bool bUpdate = false)	{ CHECK(m_pData && IsDynaNpc()); m_pData->SetInt64(idx, i64Data); if(bUpdate) m_pData->Update(); }
	void			SetStr		(NPCDATA idx, LPCTSTR szData, int nSize, bool bUpdate = false)	{ CHECK(m_pData && IsDynaNpc()); m_pData->SetStr(idx, szData, nSize); if(bUpdate) m_pData->Update(); }
	void			SetData		(int idx, int nData, BOOL bUpdate)	{ 
										CHECK(m_pData && IsDynaNpc()); 
									CHECK(idx < MAX_NPCDATA);
										m_pData->SetInt(NPCDATA(NPCDATA_DATA0 + idx), nData); 
										if(bUpdate) m_pData->Update(); }
	void			SaveInfo	();	void DelSynAdvert(OBJID idSyn);
	BOOL			ChangePos		(OBJID idMap, int nPosX, int nPosY);
	bool			SetSynOwnerID(OBJID idSyn, BOOL bWithLinkMap);
	bool			SetUserOwnerID(OBJID idUser, BOOL bWithLinkMap);

public:
	void SetOccupyTime();
	int GetLostFixMoney();
	int GetMaxFixMoney();
	void OnFightEnd();
	OBJID GetApplyAttackerSynID();
	
	DWORD			GetShowLookFace	();
	__int64			GetBusValue		();
	__int64			GetBusPrice		();
	bool			PurchaseBoothByUser	(CUser* pUser, int nPayType);
	bool			PurchaseBoothBySyn	(CUser* pUser);
	__int64			GetOwnerShare		(__int64 nPrice);
	void			PayOldOwner			(__int64 nPrice);
	void			AddUserIncome		(OBJID idUser, __int64 nIncome);
	void			AddSynIncome		(OBJID idSyn, __int64 nIncome);
	void			AddFamilyIncome		(OBJID idFamily, __int64 nIncome);
	__int64			GetUserIncome		(OBJID idUser);
	__int64			GetSynIncome		(OBJID idSyn);
	__int64			GetFamilyIncome		(OBJID idFamily);
	void			SendBusInfo			(CUser* pTarget);
	void			DropBoothByUser		(CUser* pUser);
	void			DropBoothBySyn		(CUser* pUser);
	void			ExpelBooth			(CUser* pUser, OBJID idBooth);
	bool			IsBoothOwner		(CUser* pUser);
	bool			CheckBoothUser		();
	void			CheckAdNpcLease		();
	DWORD			GetSecsToNextReset	();
	void			DecAdNpcPrice		();
	__int64			GetLandUserIncome	(OBJID idUser);	void	AddLandUserIncome(OBJID idUser, __int64 nIncome);
	__int64			GetLandPrice		();
	__int64			GetLandValue		();
	bool			PurchaseLandByUser	(CUser* pUser, int nPayType);
	void			SendLandInfo		(CUser* pTarget);
	void			PayLandOldOwner		(__int64 nPrice);
	void			DropLandByUser		(CUser* pUser);
	__int64			GetLandOwnerShare	(__int64 nPrice);
	bool			PurchaseAdNpcBySyn	(CUser* pUser, int nCost, LPCTSTR pszContent);
	bool			SendAdInfo			(CUser* pUser, int nMsgType);
	void			AddAdSynIncome		(OBJID idSyn, int nIncome);
	bool			UpdateAdContent		(CUser* pUser, LPCTSTR pszContent);
	int				GetAdNpcLowestPurchasePrice	();
	int				GetAdSynIncome		(OBJID idSyn);
	int				FetchAdIncomeBySyn	(CUser* pUser);
	virtual bool		IsShopNpc()							{ return m_pData->GetInt(NPCDATA_TYPE) == _SHOPKEEPER_NPC; }
	virtual CNpcShop*	QueryShop()							{ CHECKF(m_pShop); return m_pShop; }
	virtual bool		IsShopNpcEmpty()					{ return (IsShopNpc() || IsShopNpc123()) && GetData(0) == 0; }
	virtual bool		IsTaskNpc()							{ return m_pData->GetInt(NPCDATA_TYPE)==_TASK_NPC || m_pData->GetInt(NPCDATA_TYPE)==126 || (m_pData->GetInt(NPCDATA_SORT)&NPCSORT_TASK)!=0; }
	virtual CNpcTask*	QueryTask()							{ CHECKF(m_pTask); return m_pTask; }

	virtual	bool		IsStorageNpc()						{ return m_pData->GetInt(NPCDATA_TYPE) == _STORAGE_NPC; }
	virtual	bool		IsAuctionNpc()				        { return m_pData->GetInt(NPCDATA_TYPE) == _AUCTION_NPC; }
    virtual IAuction*   QueryAuction()                      {CHECKF(m_pAuction);return m_pAuction ;}

	virtual	bool		IsTrunkNpc()						{ return m_pData->GetInt(NPCDATA_TYPE) == _TRUNCK_NPC || m_pData->GetInt(NPCDATA_TYPE) == _ROLE_SHELF_NPC; }
	virtual CNpcTrunk*	QueryTrunk()						{ if(!m_pTrunk) CreateFuncTrunk(m_idProcess); CHECKF(m_pTrunk); return m_pTrunk; }
	virtual void		ClearUserStorage(OBJID idUser);
	virtual bool		IsEudemonBrooderNpc()				{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC; }
	virtual CNpcEudTrunk*	QueryEudemonBrooder()				{ if (!m_pEudemonBrooder) CreateFuncEudemonBrooder(m_idProcess); CHECKF (m_pEudemonBrooder); return m_pEudemonBrooder; }
	virtual bool		IsEudemonBrooderVipNpc()			{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC; }
	virtual CNpcEudTrunk*	QueryEudemonBrooderVip()			{ if (!m_pEudemonBrooderVip) CreateFuncEudemonBrooderVip(m_idProcess); CHECKF (m_pEudemonBrooderVip); return m_pEudemonBrooderVip; }
	virtual bool		IsEudemonBatchBrooderNpc()			{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC; }
	virtual CNpcEudTrunk*	QueryEudemonBatchBrooder()			{ if (!m_pEudemonBatchBrooder) CreateFuncEudemonBatchBrooder(m_idProcess); CHECKF (m_pEudemonBatchBrooder); return m_pEudemonBatchBrooder; }

	virtual bool		IsEudemonStorageNpc()				{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC && GetData(0) == 1; }
	virtual CNpcEudTrunk*	QueryEudemonStorage()				{ if (!m_pEudemonStorage) CreateFuncEudemonStorage(m_idProcess); CHECKF (m_pEudemonStorage); return m_pEudemonStorage; }
	virtual bool		IsEudemonStorageVipNpc()			{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC && GetData(0) == 1; }
	virtual CNpcEudTrunk*	QueryEudemonStorageVip()			{ if (!m_pEudemonStorageVip) CreateFuncEudemonStorageVip(m_idProcess); CHECKF (m_pEudemonStorageVip); return m_pEudemonStorageVip; }
	virtual bool		IsEudemonTrusteeshipNpc()			{ return m_pData->GetInt(NPCDATA_TYPE) == _EUDEMON_TRAINPLACE_NPC; }
	virtual CNpcEudTrunk*	QueryEudemonTrusteeship()			{ if (!m_pEudemonTrusteeship) CreateFuncEudemonTrusteeship(m_idProcess); CHECKF (m_pEudemonTrusteeship); return m_pEudemonTrusteeship; }
	virtual bool		IsEudemonEvoNpc()					{ return m_pData->GetInt(NPCDATA_TYPE) == 32; }
	virtual CNpcEudEvolve*	QueryEudemonEvo()				{ if (!m_pEudemonEvo) CreateFuncEudemonEvo(m_idProcess); CHECKF (m_pEudemonEvo); return m_pEudemonEvo; }
	virtual bool		IsSceneNpc()						{ return (m_pData->GetInt(NPCDATA_SORT) & NPCSORT_SCENE) != 0; }
	virtual CNpcScene*	QueryScene()						{ CHECKF(m_pScene); return m_pScene; }

	virtual bool		IsLinkNpc()							{ return (m_pData->GetInt(NPCDATA_SORT) & NPCSORT_LINKMAP) != 0; }
	virtual CNpcLink*	QueryLinkMap()						{ CHECKF(m_pLinkMap); return m_pLinkMap; }

	virtual CNpcTable*	QueryTable()						{ return m_pTable; }

	virtual bool		IsBetNpc()							{ return m_pData->GetInt(NPCDATA_TYPE) == _ROLE_DICE_NPC; }
	virtual CNpcBet*	QueryBet()							{ CHECKF(m_pBet); return m_pBet; }

	OBJID				GetRecordID()						{ CHECKF(m_pData); return m_pData->GetID(); } 
	bool				IsDeleted()							{ return m_tDie.IsActive(); }

	bool				IsDynaNpc()							{ return m_bDynaNpc; }
	virtual bool		IsMercenaryMissionNpc()				{ return m_pData->GetInt(NPCDATA_TYPE) == 121; }
	virtual CNpcMercenaryMission*	QueryMercenaryMission()	{ CHECKF(m_pMercenaryMission); return m_pMercenaryMission; }
private:
	bool				CreateFuncObj(PROCESS_ID idProcess);
	bool				CreateFuncTrunk(PROCESS_ID idProcess);
	bool				CreateFuncEudemonBrooder(PROCESS_ID idProcess);
	bool				CreateFuncEudemonStorage(PROCESS_ID idProcess);
	bool				CreateFuncEudemonBrooderVip(PROCESS_ID idProcess);
	bool				CreateFuncEudemonBatchBrooder(PROCESS_ID idProcess);
	bool				CreateFuncEudemonStorageVip(PROCESS_ID idProcess);
	bool				CreateFuncEudemonTrusteeship(PROCESS_ID idProcess);
	bool				CreateFuncEudemonEvo(PROCESS_ID idProcess);
	bool				CheckSortMutex();
	void				UpdateHoldFloor(bool bEnter);

protected:
	INpcIncomeSet*		m_setIncome;
	OBJID				m_idBoothUser;	friend class CBooth;
	CNpcMercenaryMission*	m_pMercenaryMission;
	CNpcShop*			m_pShop;
	IAuction*           m_pAuction;
	CNpcTask*			m_pTask;
	CNpcTrunk*			m_pTrunk;
	CNpcScene*			m_pScene;
	CNpcLink*			m_pLinkMap;
	CNpcBet*			m_pBet;
	CAutoPtr<CNpcTable>	m_pTable;

	CNpcEudTrunk*		m_pEudemonBrooder;
	CNpcEudTrunk*		m_pEudemonStorage;
	CNpcEudTrunk*		m_pEudemonStorageVip;
	CNpcEudEvolve*		m_pEudemonEvo;
	CNpcEudTrunk*		m_pEudemonBrooderVip;
	CNpcEudTrunk*		m_pEudemonTrusteeship;
	CNpcEudTrunk*		m_pEudemonBatchBrooder;

protected:
	OBJID			m_id;
	INpcData*		m_pData;
	bool			m_bDynaNpc;
	CTimeOut		m_tSynWarLife;

protected:
	CTimeOut		m_tSynEvent;
	CTimeOut		m_tBroadcastScore;
	CTimeOut		m_tDie;
	CTimeOut		m_tSynWarLetter;
	bool			m_bFeeOK;
	CAutoLink<CNpc>	m_link;
	int				m_nAwardRate;
	CTimeOutMS		m_tPriceDecay;
	BYTE			m_ucPart72;

	MYHEAP_DECLARATION(s_heap)
};

#endif
