#if !defined(AFX_USER_H__BF5C20F1_5DBE_4E65_9099_E96EFAD7ECBA__INCLUDED_1)
#define AFX_USER_H__BF5C20F1_5DBE_4E65_9099_E96EFAD7ECBA__INCLUDED_1

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "UserData.h"
#include "Friend.h"
#include "Tutor.h"
#include "Item.h"
#include "Timeout.h"
#include "SquareDeal.h"
#include "battleSystem.h"
#include "UserWeaponSkill.h"
#include "Myheap.h"
#include "team.h"
#include <math.h>
#include "Package.h"
#include "SynAttr.h"
#include "booth.h"
#include "autolink.h"
#include "Enemy.h"
#include "AutoPtr.h"
#include "UserPackage.h"
#include "Role.h"
#include "BizPartner.h"
#include <vector>
#include <deque>
using namespace std;
#include "EquipMentForgeTestInfo.h"
#include "UserTable.h"
#include "define.h"
#include "UserEudPackage.h"

const int	_MAX_USERFRIENDSIZE				= 100;
const int	_MAX_TUTORSIZE					= 15;
const DWORD	_MAX_MONEYLIMIT					= 4000000000;
const int	USER_PACKAGE_SIZE				= 20;
const int	USERDROPITEM_RANGE				= 5;
const int	USERDROPITEM_RANGE2				= 9;
const int	JUMP_ALT						= 200;
const int	FLY_ALT							= 100;
const int	PERCENT_DECDUR					= 5;
const int	CRIME_KEEP_SECS					= 30;
const int   SELF_DEFENCE_SECS               = 20;
const int	SYNCRIME_KEEP_SECS				= 30;
const int	MAX_MENUTASKSIZE				= 20;

const int	PKVALUE_HALFKILL				= 2;
const int	PKVALUE_ONEKILL					= 10;
const int	PKVALUE_REDNAME					= 21;
const int	PKVALUE_BLACKNAME				= 101;

const int	CHANCE_MAKEHOLE					= 300;

const int	SUPERMAN_KILLMONSTER_INCTIME		= 800;
const int	SUPERMAN_KILLMONSTER_TIMELIMIT		= 120*1000;
const int	TORNADO_KILLMONSTER_INCTIME			= 1000;
const int	TORNADO_KILLMONSTER_TIMELIMIT		= 120*1000;

const int	MASK_CHANGELOOK					= 10000000;
const int	MAX_SIZEADD						= 2;

const int	CHGMAP_LOCK_SECS				= 15;
const int	SYNWAR_NOMONEY_DAMAGETIMES		= 10;
const int	PICK_MORE_MONEY					= 1000;
const int	SYNCHRO_SECS					= 5;

const int	IDENT_FEE						= 100;
const int	UNIDENT_SALE_FEE				= 1;

const int	MAX_USER_XP						= 100;
const int	ADD_XP_SECS						= 30;
const int	ADD_XP_VALUE					= 15;
const int	MAX_XPFULL_SECS					= 60;

const int	ADJUST_EXPFORMAT_LEVEL			= 70;

const int	ADDSTUDENT_TUTOREXP				= 10;
const int	DELSTUDENT_TUTOREXP				= 1000;
const int	LEAVETUTOR_LEVEL				= 10;
const int	_MIN_GIVEEXP_LEV				= 30;
const int	TUTOREXP_PERCENT				= 40;
const int	TUTOREXP2_PERCENT				= 10;
const int	GETEXP_PER_TUTOREXP0			= 500;
const int	GETEXP_PER_TUTOREXP1			= 700;
const int	GETEXP_PER_TUTOREXP2			= 1000;

const int	SYNREPUTE_SECS					= 6*60;
const int	SYNREPUTE_VAL_PEREACH			= 10;		    
const int	SYNREPUTE_VAL_PROFFER			= 1;

#define		SYNMEM_TIMEONLINE_INTERVAL		15*60
#define		SYNMEM_TIMEONLINE_INCREPUTE		10
const int	EQUIPMENT_EXP_ADD_SECS			= 10*60;
const int	EQUIPMENT_EXP_ADD_SECS_AFTER9	= 15*60;
const int	WEAPON_UPEXP_MAXVALUE			= 8;
const int	ARMOR_UPEXP_MAXVALUE			= 10;
const int	NECKLACE_UPEXP_MAXVALUE			= 12;
const int	SHOE_UPEXP_MAXVALUE			= 14;
const int	BANGLE_UPEXP_MAXVALUE		= 16;
const int	MAX_LEVEL_WARLEVEL	= 9;
const int   DEC_WARGHOSTEXP_FORREPAIR = 3 ;

const int	PROFFER_BEKILL					= 100;
const int	SYNREPUTE_BEKILL				= 100;

const int	NEWBIE_LEVEL					= 40;
const int	_MIN_TUTOR_LEVEL				= 50;
enum { FLYMAP_ERROR=-1, FLYMAP_NORMAL, FLYMAP_MAPGROUP };
enum { ATTACK_TIME=false, BEATTACK_TIME=true, BY_WEAPON=false, BY_MAGIC=true };

enum {SEX_NONE = 0, SEX_MAN, SEX_WOMAN, SEX_ASEXUAL, SEX_ALL};

const unsigned char SEX_REQ_MAN			=	0x01;
const unsigned char SEX_REQ_WOMAN		=	0x02;
const unsigned char SEX_REQ_EUNUCH		=	0x04;

const int	MASTER_USERLEV				= 120;
const int	MAX_USERLEV					= 255;

typedef	IGameObjSet<CUserWeaponSkill>		IUserWeaponSkillSet;
typedef	CGameObjSet<CUserWeaponSkill>		CUserWeaponSkillSet;

enum 
{	
		RACE_NONE	= 0,
		RACE_HUMAN	= 1,
		RACE_SPRITE = 2,
		RACE_DARKSPRITE = 3,
};

enum {	PROFSORT_MAGICIAN	=1, 
		PROFSORT_SOLDIER	=2, 
		PROFSORT_ARCHER		=3,	PROFSORT_EVOCATOR = 3,

		PROFSORT_WIZARD		=4, 
		PROFSORT_DAOIST		=10, 
		PROFSORT_DAOISTGOLD	=11, 
		PROFSORT_DAOISTWOOD	=12, 
		PROFSORT_DAOISTWATER=13, 
		PROFSORT_DAOISTFIRE	=14, 
		PROFSORT_DAOISTEARTH=15, 
		};

enum {
	NOBILITY_RANK_NONE		= 0,
	NOBILITY_RANK_BARON		= 1,
	NOBILITY_RANK_VISCOUNT	= 2,
	NOBILITY_RANK_EARL		= 3,
	NOBILITY_RANK_MARQUESS	= 4,
	NOBILITY_RANK_DUKE		= 5,
};

enum SHORTCUTKEYDATA { SHORTCUTKEYDATA_ID=0, SHORTCUTKEYDATA_PLAYERID, SHORTCUTKEYDATA_ITEMKEY, SHORTCUTKEYDATA_MAGICKEY, SHORTCUT_KEY_ITEM = SHORTCUTKEYDATA_ITEMKEY, SHORTCUT_KEY_MAGIC = SHORTCUTKEYDATA_MAGICKEY };	extern char szShortcutKeyTable[];	typedef CGameData<SHORTCUTKEYDATA, szShortcutKeyTable, szID> CShortcutKeyData;
#include <map>
struct TUTORCONTRI_INFO { int nType; OBJID idStudent; char szName[_MAX_NAMESIZE]; int nUplevTime; int nGodTime; int nRebornTimes; };	typedef vector<TUTORCONTRI_INFO> TUTORCONTRI_SET;	typedef map<OBJID, TUTORCONTRI_SET*> STUDENTCONTRI_MAP;	struct FELLOWSTUDENT_INFO { OBJID idUser; char szName[_MAX_NAMESIZE]; };	typedef vector<FELLOWSTUDENT_INFO> FELLOWSTUDENT_SET;
enum TUTORCONTRIDATA { TUTORCONTRIDATA_ID=0, TUTORCONTRIDATA_TUTORID, TUTORCONTRIDATA_STUDENTID, TUTORCONTRIDATA_STUDENTNAME, TUTORCONTRIDATA_GODTIME, TUTORCONTRIDATA_UPLEVTIME, TUTORCONTRIDATA_REBORNTIMES };	enum GRANDTUTORCONTRIDATA { GRANDTUTORCONTRIDATA_ID=0, GRANDTUTORCONTRIDATA_GRANDTUTORID, GRANDTUTORCONTRIDATA_TUTORID, GRANDTUTORCONTRIDATA_STUDENTID, GRANDTUTORCONTRIDATA_STUDENTNAME, GRANDTUTORCONTRIDATA_GODTIME, GRANDTUTORCONTRIDATA_UPLEVTIME, GRANDTUTORCONTRIDATA_REBORNTIMES };
extern char szTutorContriTable[];	extern char szGrandTutorContriTable[];	typedef CGameData<TUTORCONTRIDATA, szTutorContriTable, szID> CTutorContriData;	typedef CGameData<GRANDTUTORCONTRIDATA, szGrandTutorContriTable, szID> CGrandTutorContriData;
struct SUBUSER_INFO { OBJID id; char szName[_MAX_NAMESIZE]; UCHAR ucUserType; bool bOnline; bool bDel; char mk17; int nLevel; DWORD dwProfession; DWORD dwLastLogin; };
class IUserStorage
{
public:
	virtual bool	SendStorageInfo(OBJID idNpc, int nPosition = ITEMPOSITION_STORAGE)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE)	PURE_VIRTUAL_FUNCTION_0
	virtual CItem*	CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE)	PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetStorageCount()																		PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetWeight(OBJID idItem)																	PURE_VIRTUAL_FUNCTION_0
	virtual OBJID	GetItemType(OBJID idItem)																PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetAmountLimit(OBJID idItem)															PURE_VIRTUAL_FUNCTION_0
};

const int	MASTER_WEAPONSKILLLEVEL	= 12;
const int	MAX_WEAPONSKILLLEVEL	= 20;
const int	nWeaponSkillLeveUpNeedExp[20] = {
				0,
				1200,
				68000,
				250000,
				640000,
				1600000,
				4000000,
				10000000,
				22000000,
				40000000,
				90000000,
				190000000/2,
				285000000/2,
				427500000/2,
				641250000/2,
				961875000/2,
				1442812500/2,
				2164218750/2,
				3246328125/2,
				4200000000/2
};

enum INFO_ID{
		INFO_NONE=0,
		INFO_ITEM,
		INFO_FRIEND,
		INFO_ENEMY,
		INFO_WEAPONSKILL,
		INFO_MAGIC,
		INFO_SYNATTR,
		INFO_STATUS,
		INFO_TEAM,
};

enum REMOTE_CALL{
		REMOTE_CALL_DROP_LEADER,
		REMOTE_CALL_LEAVE_SYN,
		REMOTE_CALL_TEAM_CLOSE_MONEY,
		REMOTE_CALL_TEAM_CLOSE_ITEM,
		REMOTE_CALL_TEAM_CLOSE_GEM_ACCESS,
		REMOTE_CALL_TEAM_HUNTKILL,
};

struct EXPOFFER_INFO { __int64 i64Exp2Role; __int64 i64ExpPart11; };
struct MK_ONTIMER_INFO { int nHour; int nMinute; int bNewMinute; };	struct MK_USER_LOGIN_INFO;
class	IChangeTeam
{
public:
	virtual bool AddTeamMember(OBJID idUser)				PURE_VIRTUAL_FUNCTION_0
	virtual bool DelTeamMember(OBJID idUser)				PURE_VIRTUAL_FUNCTION_0
	virtual bool DelTeam()									PURE_VIRTUAL_FUNCTION_0
	virtual bool SendInfo(SOCKET_ID idSocket, OBJID idAgent)				PURE_VIRTUAL_FUNCTION_0
	virtual bool AddTeamMemberEx(DWORD dwData)				PURE_VIRTUAL_FUNCTION_0
	virtual bool DelTeamMemberEx(DWORD dwData)				PURE_VIRTUAL_FUNCTION_0
};

class CNetMsg;
class CPackage;
class CTransformation;
class CAgent;
class CTaskDetail;
class CSkill;
class CMapTrap;
class CSyndicate;
class CBattleSystem;
class IUserPackage;
class CStatistic;	class CHungGame;	class CFlowerMgr;	class CBusiness;	class CSynHireAndDismiss;	class CUserStorage;	struct MK_RELATION_RECORD { OBJID idRole; int nData; int nType; };
class CFreeUnionMagicSet;	class CBroodPackage;	class CEudemonPackage;	class CUserHatchBatchPackage;	class CLostItemStorage;	struct MK_USER_TUTOR_SHARE { DWORD dwShareExp[2]; DWORD dwPart32[2]; int nSharePoint; int nShareGodTime; float fShare; int nTutorUplevTime; int nTutorGodTime; float fTutorReborn; int nGrandUplevTime; int nGrandGodTime; float fPart48; DWORD dwPart47; };
class CBizPartner;	class CContactPerson;	class CEudemonOfficial;	class CEudStorageSet;	class CControlCenter;
struct MK_DEFENCE_INFO { bool bActive; bool bXpWait; bool bXpFull; bool bBurstEnd; int nDefence; int nMagicDefence; DWORD dwPhysicalSwitch; DWORD dwMagicSwitch; int nOfferBattle; OBJID idBattleSource; int nBattle;	MK_DEFENCE_INFO() { Reset(); }	void Reset() { bActive = bXpWait = bXpFull = bBurstEnd = false; nDefence = nMagicDefence = 0; dwPhysicalSwitch = 0; nOfferBattle = 0; idBattleSource = 0; nBattle = 0; } };
class CUser : public CGameObj, public CRole, IUserStorage, IChangeTeam
{
protected:
	CUser();
	virtual ~CUser();
public:
	static		CUser*		CreateNew	()				{ return new CUser; }
	void		ReleaseByOwner			()				{ delete this; }
	void		OnTimer					(time_t tCurr, int* pTimerState);
	CStatistic*			QueryStatistic		()		{ CHECKF(m_pStatistic); return m_pStatistic; }
	CHungGame*			QueryHungGame		()		{ CHECKF(m_pHungGame); return m_pHungGame; }
	CFlowerMgr*			QueryFlowerMgr		()		{ CHECKF(m_pFlowerMgr); return m_pFlowerMgr; }
	CBusiness*			QueryBusiness		()		{ CHECKF(m_pBusiness); return m_pBusiness; }
	CSynHireAndDismiss*	QuerySynHireAndDismiss()	{ CHECKF(m_pSynHireAndDismiss); return m_pSynHireAndDismiss; }

	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp);
	virtual		CUser*		FindAroundUser	(OBJID id);
protected:
	virtual		bool		QueryRole		(void** ppv)	{ return *ppv=(IRole*)this,true; }
	virtual		bool		QueryObj		(OBJID idObjType, void** ppv);
	virtual		CUser*		QueryOwnerUser	()				{ return this; }
public:
	virtual		IMapThing*	QueryMapThing	()				{ return (IMapThing*)this; }
	IRole*					QueryRole		()				{ return (IRole*)this; }
	IChangeTeam*			QueryChangeTeam	()				{ return (IChangeTeam*)this; }
protected:
	virtual		IUserWeaponSkillSet*	QueryWeapenSkill()	{ return m_pUserWeaponSkillSet; }

public:
	virtual		int			GetObjType		()			{ return CGameObj::GetObjType(); }
	virtual		void		SendShow		(IRole* pRole);

public:
	virtual OBJID	GetID			()				{ return m_data.m_Info.id; }
	virtual LPCTSTR	GetName			()				{ return m_data.m_Info.szName; }
	virtual LPCTSTR	GetMate			()				{ return m_data.m_Info.szMate; }
	virtual int		GetSex			()				{ if(m_data.GetLookFace()%2 == 0) return SEX_WOMAN; return SEX_MAN; }
	virtual void	SetEmotion		(int nEmotion)	{ m_nEmotin = nEmotion; }
	virtual DWORD	GetMoney		()				{ return m_data.m_Info.dwMoney; }
	virtual I64		GetMoneySaved	()				{ return m_data.m_Info.i64Money_saved; }
	virtual OBJID	GetMateID			();	virtual DWORD	GetMagicAttack		();	virtual DWORD	GetDefence2			();	virtual bool	SpendEMoney			(DWORD dwEMoney, OBJID idTarget, bool bSynchro);	virtual float	GetEnergyCostRate	();	virtual float	GetEnergyRate2		();	virtual void	SpendEnergyTimes	(int nTimes);	virtual bool	IsEnergyEnough		(int nTimes);	virtual void	RecoverEnergy		();	virtual void	SetPart99			(DWORD dwData)	{ m_dwPart99 = dwData; }	virtual DWORD	GetPart99			()	{ return m_dwPart99; }	virtual DWORD	GetStatus			()	{ return m_data.m_Info.dwStatus; }	virtual void	ClearAllStatus		();	virtual void	IncLev				(int nLev);	virtual void	AllotPoint			();
	virtual OBJID	GetAttackTargetID	();
	virtual bool	BroadcastTeamLife	(bool bMaxLife);	virtual bool	BroadcastTeamMana	(bool bMaxMana);	virtual bool	BroadcastTeamPos	();	virtual bool	BroadcastTeamLev	();	virtual void	ProcessPk			(CUser* pTargetUser);	virtual int		GetLevTotalEx		(BYTE ucMode);
	virtual int		GetNecklaceTypeID	()			{ if(m_pNecklace) return m_pNecklace->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetRingRTypeID		()			{ if(m_pRingR) return m_pRingR->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetRingLTypeID		()			{ if(m_pRingL) return m_pRingL->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetShoesTypeID		()			{ if(m_pShoes) return m_pShoes->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual char*	GetMedal			()			{ return m_data.m_Info.setMedal; }
	virtual DWORD	GetMedalSelect		()			{ return m_data.m_Info.dwMedal_select; }
	virtual void	SetMedalSelect		(DWORD dwMedalSelect)	{ m_data.SetMedalSelect(dwMedalSelect, true); }
	virtual char*	GetTitle			()			{ return m_data.m_Info.setTitle; }
	virtual DWORD	GetMetempsychosis	()			{ return m_data.m_Info.ucMetempsychosis; }
	virtual DWORD	GetMaxLifePercent	()			{ return m_data.m_Info.dwMaxlifePercent; }	virtual void	SetDelThis			()			{ m_bDelThis = true; }
	virtual bool	IsAutoAllot			(void)		{ return (m_data.m_Info.ucAuto_allot != 0); }
	virtual bool	IsNewbie			()			{ return GetLev() < NEWBIE_LEVEL; }
	virtual void	BroadcastMapMsg		(CNetMsg* pMsg, bool bSendSelf);
	virtual void	BroadcastMapMsg		(LPCTSTR szMsg, bool bSendSelf);	virtual void	BroadcastMapMsg(USHORT unAttribute, LPCTSTR szMsg, bool bSendSelf);
	virtual bool	SendSysMsg			(int nChannel, const char* fmt, ...);	virtual bool	SendMessageBox		(const char* fmt, ...);	virtual bool	SendDataArray		(int nType, int nSize, long* lData);
	virtual DWORD	GetMasterSynID		();
	virtual UCHAR	GetMemberTitle		();
	virtual void	SetNobilityRank		(DWORD dwNobilityRank, bool bUpdate = true)	{ m_data.SetNobilityRank(dwNobilityRank, bUpdate); }

	virtual DWORD	GetLookFace			();
	virtual DWORD	GetHair				()	{ return m_data.m_Info.dwHair; }
	virtual char	GetLength			()	{ return m_data.m_Info.cLength; }
	virtual char	GetFat				()	{ return m_data.m_Info.cFat; }
	virtual int 	GetPosX				()	{return m_nPosX;}
	virtual int 	GetPosY				()	{return m_nPosY;}
	virtual int 	GetDir				();
	virtual int 	GetPose				();
	virtual I64		GetExp				()	{ return m_data.m_Info.i64Exp; }
	virtual DWORD	GetLev				()			{ return m_data.GetLev(); }
	virtual DWORD	GetLevTotal			(DWORD dwFlags);
	virtual DWORD	GetLevAddition		(DWORD dwFlags);
	virtual DWORD	GetLife				();
	virtual DWORD	GetMaxLife			(DWORD dwFlag);
	virtual DWORD	GetMinAtk			();
	virtual DWORD	GetMaxAtk			();
	virtual DWORD	GetMgcMinAtk			();
	virtual DWORD	GetMgcMaxAtk			();
	virtual DWORD	GetAttack			();
	virtual DWORD	GetAtkHitRate		();
	virtual DWORD	GetDef				();
	virtual DWORD	GetDefence			();
	virtual DWORD	GetDex				();
	virtual DWORD	GetDexterity		();
	virtual DWORD	GetDdg				();
	virtual DWORD	GetDodge			();
	virtual DWORD	GetMagicDef			();
	virtual	DWORD	GetInterAtkRate		();
	virtual DWORD	GetIntervalAtkRate	();
	virtual int		GetHelmetTypeID		()			{ if(m_pHelmet) return m_pHelmet->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetArmorTypeID		()			{ if(m_pCoat && CItem::IsType(m_pCoat->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind47)) return m_pCoat->GetInt(ITEMDATA_TYPE); if(m_pArmor) return m_pArmor->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetWeaponRTypeID	()			{ if(m_pWeaponR) return m_pWeaponR->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int 	GetWeaponLTypeID	()			{ if(m_pWeaponL) return m_pWeaponL->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int 	GetMountTypeID		()			{ if(m_pMount) return m_pMount->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetMantleTypeID		()			{ if(m_pMantle) return m_pMantle->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetDistance			(int x, int y)			{ return __max(abs(GetPosX() - x), abs(GetPosY() - y)); }
	virtual int		GetDistance			(IMapThing* pTarget)	{ int nDistX = abs(GetPosX() - pTarget->GetPosX()); int nDistY = abs(GetPosY() - pTarget->GetPosY()); return __max(nDistX, nDistY); }
	virtual DWORD	GetSynID			()	{ return QuerySynAttr()->GetSynID(); }
	virtual DWORD	GetSynRank			()	{ if(QuerySynAttr()->GetSynID()==ID_NONE) return RANK_NONE; return QuerySynAttr()->GetSynRank(); }
	virtual DWORD	GetSynRankShow		()	{ if(QuerySynAttr()->GetSynID()==ID_NONE) return RANK_NONE; return QuerySynAttr()->GetSynRankShow(); }
	virtual bool	IsSimpleMagicAtk	();
	virtual int 	GetSimpleMagicHitRate();
	virtual int		GetTutorExp			()	{ return m_data.m_Info.nTutorExp; }
	virtual UCHAR	GetTutorLevel		()	{ return m_data.m_Info.ucTutorLevel; }
	virtual UCHAR	GetMercenaryRank	()	{ return m_data.m_Info.ucMercenaryRank; }
	virtual DWORD	GetMercenaryExp		()	{ return m_data.m_Info.dwMercenaryExp; }
	virtual UCHAR	GetNobilityRank		()	{ return m_data.m_Info.ucNobilityRank; }
	virtual DWORD	GetExploit			()	{ return m_data.m_Info.dwExploit; }
	virtual bool	IsAlive				();
	virtual bool	IsDead				()			{ return (GetStatus() & 1) != 0; }
	virtual bool	IsGM				()			{ return (strstr(GetName(), "[GM]") || strstr(GetName(), "[PM]")); }
	virtual bool	IsPM				()			{ return (strstr(GetName(), "[PM]") != NULL); }
	virtual bool	IsTalkEnable		()	{ return true; }
	virtual bool	IsMonster			()	{ return false; }
	virtual bool	IsDelThis			()	{ return m_bDelThis; }
	virtual bool	IsVirtuous()					{ return GetPk() < PKVALUE_BLACKNAME && !QueryStatus(STATUS_CRIME); }
	virtual bool	IsEvil()						{ return GetPk() >= PKVALUE_BLACKNAME || QueryStatus(STATUS_CRIME); }
	virtual bool	IsBowman			()			{ return m_pWeaponR && m_pWeaponR->IsBowSort(); }
	virtual bool	IsShieldEquip		()			{ return m_pWeaponL && m_pWeaponL->IsShield(); }
	virtual bool	IsWing()	{ return false; }
	virtual bool	IsSendBlockInfo		()	{ return true; }
	virtual IRole*	FindAroundRole		(OBJID id)		{ return GetMap()->QueryRole(GetPosX(), GetPosY(), id); }
	virtual void	SetDir				(int nDir)		{ m_nDir = nDir%8; }
	virtual void	SetPose				(int nPose)	{ m_nPose = nPose; }
	virtual	void	SetStatus			(int nStatus, bool bSynchro=true);
	virtual	void	ClsStatus			(int nStatus, bool bSynchro=true);
	virtual bool	AddAttrib			(int idxAttr, __int64 i64Data, int bSynchro);
	virtual void	ProcessOnMove		(int nMoveMode);
	virtual void	ProcessAfterMove	();
	virtual void	GetFootPrint		(int& x, int& y);
	virtual bool	SpendArrow			();
	virtual int		GetEudemonQueryA	()	{ return 0; }
	virtual int		EudemonActionA		(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4);
	virtual int		EudemonActionB		(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4);
	virtual int		EudemonActionC		(DWORD dw0);
	virtual void	AwardBattleExp		(__int64 i64Exp, bool bGemEffect=true, DWORD dwData=0);
	virtual int 	AdjustHitRate		(int nHitRate);
	virtual int 	AdjustAttack		(int nAtk);
	virtual int 	AdjustDefence		(int nDef);
	virtual int 	AdjustMagicAtk		(int nAtk);
	virtual int 	AdjustMagicDef		(int nDef);
	virtual int 	AdjustBowDefence	(int nDef);
	virtual int 	AdjustWeaponDamage	(int nDamage);
	virtual int		GetTypeDataByIndex	(int nIndex);
	virtual void	SetFightPause		(int nInterval)	{ m_nFightPause = nInterval; }
	virtual void	SaveInfo			();
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual bool	SendMsg(CNetMsg* pMsg);
	virtual bool	SendSysMsg(const char* fmt, ...);
	virtual bool	SendSelfToBlock();
	virtual void	ClrAttackTarget		();
	virtual bool	SetAttackTarget(IRole* pTarget = NULL);
	virtual bool	AutoSkillAttack(IRole* pTarget, bool bFlag);
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)	{ return false; }
	virtual int		Attack(IRole* pTarget, DAMAGE_INFO* pInfo);
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y);
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay);
	virtual void	BeKill(IRole* pTarget = NULL);
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0);
	virtual bool	IsBeAtkable(DWORD dwData);
	virtual int		GetAttackRange(int nTargetSizeAdd);
	virtual int		GetSizeAdd();
	virtual	int		GetLuck				();
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo);
	virtual bool	TransferShield(bool bMagic, IRole* pAtker, int nDamage);
	virtual IRole*	QuerySelfRole		();
	virtual void	SelfRoleAction		(DWORD dw0, DWORD dw1, DWORD dw2);
	virtual bool	IsEudemonEquipQuery	();
	virtual void	EudemonEquipAction	();
	virtual void	AwardSynWarScore(CNpc* pNpc, int nScore);
	virtual bool	IsImmunity(IRole* pRole);
	virtual DWORD	GetProfession()	{ return m_data.GetProfession(); }
	virtual int		GetGemExpEffect();
	virtual int		GetGemMgcExpEffect();
	virtual bool	SpendEquipItem(int nSubType, int nNum, bool bSynchro);
	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false);
	virtual bool	DecEquipmentDurability(bool bBeAttack, bool bMagic, int bDurValue=1);
	virtual void	SendGemEffect();
	virtual bool	IsEmbedGemType(int nGemType);
	virtual DWORD	GetMana()	{ return m_data.GetMana(); }
	virtual DWORD	GetMaxMana();
	virtual int		GetEnergy()		{ return m_data.m_Info.dwSoul_value; }
	virtual DWORD	GetMaxEnergy		();
	virtual DWORD	GetInfoWord14A		()		{ return m_data.m_Info.usEnergy; }
	virtual bool	CheckWeaponSubType(int nSubType, int nNum = 0);
	virtual DWORD	GetPotential()	{ return m_data.m_Info.nPotential; }
	virtual CTransformation* QueryTransformation()	{ return m_pTransformation; }
	virtual bool	IsArrowPass(int x, int y, int nAlt=ARROW_FLY_ALT);
	virtual CTeam*	GetTeam()	{ return m_pTeam; }
	virtual CItem*	GetEquipItemByPos(int nPosition);
	virtual bool	CheckCrime(IRole* pRole);
	virtual void	SetDelay(int nDelay)	{ m_nFightPause = nDelay; }
	virtual CItem*	GetWeaponR			()	{ return m_pWeaponR; }
	virtual CItem*	GetWeaponL			()	{ return m_pWeaponL; }
	virtual DWORD	GetSoulSum();
	virtual void	AddEquipmentDurability(int nPosition, int nAddValue);
	virtual bool	SynPosition(int nPosX, int nPosY, int nMaxDislocation = 8);
	virtual bool	Transform(DWORD dwType, int nKeepSecs, bool bSynchro = true);
	virtual bool	Synchro();
	virtual CItem*	FindSpaceTransSpell();
	virtual bool	UpdateBroadcastSet(bool bClearSet = false);

	BOOL		CreateTeam			();	BOOL		AcceptTeamMember	(CUser* pMemeber);	BOOL		AcceptTeamInvit		(CUser* pLeader);	BOOL		QuitTeam			();	bool		DismissTeam			();	BOOL		KickOut				(OBJID idMember);
	void		SetTeam				(CTeam* pTeam);	void		ClrTeam				();	void		ProcessTeamTimer	();	void		SendShow			(CUser* pNewMember);	void		AppendTeam			(TeamInfoStruct* pInfo);	void		SelectSearchTeam	(OBJID idTeamLeader);
	virtual bool AddTeamMember(OBJID idUser);	virtual bool DelTeamMember(OBJID idUser);	virtual bool DelTeam();	virtual bool SendInfo(SOCKET_ID idSocket, OBJID idAgent);	virtual bool AddTeamMemberEx(DWORD dwData);	virtual bool DelTeamMemberEx(DWORD dwData);
	void		SetTeamMemberAmount	(BYTE ucAmount, bool bSynchro);	void		SetTeamShareExp	(DWORD dwExp, bool bSynchro);	DWORD		GetTeamShareExp	()	{ return m_dwTeamShareExp; }	void		AddTeamStatus	(BYTE ucStatus, bool bSynchro);	void		DelTeamStatus	(BYTE ucStatus, bool bSynchro);	void		SetJoinTeamTime	(DWORD dwTime)	{ m_dwJoinTeamTime = dwTime; }
	void		ClsXpVal			(bool bSynchro = SYNCHRO_TRUE);	bool		BurstTeamXp	();	bool		IsTeamXpState	();	void		SetTeamXP	(int nPercent);	bool		TeamMemberChangeMap	(int nPosX, int nPosY);	void		AwardTeamXPExp	(__int64 i64Exp, int nMode);
	DWORD		GetSpeed			()				{ return m_data.GetSpeed();}	DWORD		AdjustSpeed			(int nSpeed);	void		CallBackAllEudemon	(bool bFlag);	CTutor*		GetStudent			(OBJID idStudent);
	int			GetXp				()				{ return m_dwXP; }	void		SetXp				(int nXp);	int		GetAddXpValue	();	bool		CheckLevExpData	(int nType);	__int64	GetXpShareAwardExp	();	void		AwardTeamXpSoulValue	();
	__int64	AdjustXpShareExp	(IRole* pTarget, int nExp);	void		AddExpOffer		(const EXPOFFER_INFO& infoExpOffer, bool bAll);	int		CalcKillShareExp	(IRole* pAtker, IRole* pTarget, int nExp, EXPOFFER_INFO* pInfo);	void		AwardTeamTutorExp	(CUser* pMember, int nExp);	int		GetBattleValue	(int nMode);	__int64*	QueryXpShareExp	()	{ return &m_i64XpShareExp; }
	CEnemy*		QueryEnemy()						{ return m_pEnemy; }
	friend class CMsgAction;	friend class CMsgTalk;	bool DebugShowAction() { m_bDebugAction = !m_bDebugAction; return m_bDebugAction; }	bool	EnterMap();	bool	ChangeMap();	void	Jump(int nPosX, int nPosY);	bool	IsAllNonsuchEquip();	void	TransformGhost();	void	AbortTransform();	void	CreateOK();
	bool	SendItemSet();	void	SendBonusInfo();	void	SendAllEudemonInfo();	bool	ResendSpecialStatus();	void	SendLostItemAmount();	bool	SendGoodFriend();	void	SendVisShopItemUse();	void	SendLoginTimeIp();
	void	SendAllWeaponSkillInfo();	void	SendAllMagicInfo();	void	QuerySupermanSecs();	void	SendMagicCoolDowns();	void	SendMainUserInfo();	void	SendSubUserInfo();	void	SendBittenInfo();
	void	SendTutorInfo();	void	NotifyTutorStatus(int nStatus);	void	AccumulateOffline();	void	SendOnlineOfflineTime();	char	GetAdultAccountType()	{ return m_cAgeType; }	DWORD	GetLastLogout()	{ return m_data.m_Info.dwLast_logout; }	void	SetCoachTime(USHORT usData, bool bUpdate)	{ m_data.SetCoachTime(usData, bUpdate); }
	void	SetCheatMark(OBJID idCheatKind, DWORD dwCheatMark);	void	CheckAuthCode(DWORD dwCode);	void	ProcessMsgAction(int nAction, int nData, OBJID id);	void	SendAllEquipInfoTo(CUser* pRecv);	bool	CreateBooth(int nPosX, int nPosY, int nDir, OBJID idNpc);	void	SynchroAttrib(class CAttribSynchroObj* pObj, int nMode);
	bool	ExchangeCoat(OBJID idItemCoat, OBJID nItemTypeExchg);	void	ClaimEudTrainReward(OBJID idEudemonType, int nRewardLev);	bool	LearnSkillPay(DWORD dwData, DWORD dwTimeStamp);	bool	QueryEudemonScore(OBJID idEudemon, int n2, int nType);
	DWORD	GetPasswordId()	{ return m_data.m_Info.dwPassword_id; }	void	SetPasswordId(DWORD dwId, bool bUpdate)	{ m_data.SetPasswordId(dwId, bUpdate); }	DWORD	GetPasswordCardId()	{ return m_dwPasswordCardId; }	void	SetPasswordCardId(DWORD dwId)	{ m_dwPasswordCardId = dwId; }	BYTE	IsCardCheckOutAble();	void	SendPasswordCardQuestion(int nType);	void	EraseCard3(DWORD dwUsedBy);	bool	CheckPasswordCard(int nType, const BYTE* pAnswer, int nLen);	bool	CompareCard(const BYTE* pAnswer, const int* pPos, int nLen);
	bool	HasSubUser();	SUBUSER_INFO*	QueryMainUserInfo()	{ return &m_infoMainUser; }	SUBUSER_INFO*	FindSubUser(OBJID id);	void	AddDelSubUser(const SUBUSER_INFO* pInfo);	void	DelSubUser(OBJID id);	class CFamily*	QueryFamily();	void	UpdateMate(const char* pszName, bool bUpdate);	bool	IsSynchro()	{ return !(m_tSynchro.IsActive() && !m_tSynchro.TimeOver()); }
	void	SetSynWarKill(int nKill);	void	SetSynWarBeKill(int nBeKill);
	bool	Create(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idUser, struct MK_USER_LOGIN_INFO* pInfo);
	static int	GetLook(DWORD dwLookFace)	{ return dwLookFace%1000; }
	enum { STEP_NONE=0, STEP_LOGIN, STEP_ENTERMAP };
	bool	LeaveMapGroup();	void	SaveShortcutKey();	int		GetSynWarBeKill();
	static		CUser*	CreateNewUser	(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo);	bool	Init();	bool	IsCheater(OBJID idKind);	void	KickoutCheat(OBJID idKind);	bool	ProcessLogoutTimer();
	void	SendLight();	bool	CheckMountMap(CGameMap* pMap);
	void	SendCheatProbe();	void	AskAuthCode();	void	ProcessMineTimer();	void	CheckEquipDurability();	void	BittenRestore();	void	StartCheaterCheck();	void	StartCheckAuthCode(int nSecs);
	void	SetMaxLifePercent	(int nPercent, BOOL bUpdate = TRUE);	void	SetLife(int nLife, BOOL bUpdate=false);	bool	LeaveMap();
	DWORD	GetForce()	{ return m_data.GetForce();}	DWORD	GetHealth()	{ return m_data.GetHealth();}	DWORD	GetSoul()	{ return m_data.GetSoul();}
	DWORD	GetProfessionSort()	{ return (m_data.GetProfession()%1000)/10; }	DWORD	GetProfessionLevel()	{ return m_data.GetProfession()%10; }	bool	IsGhost()	{ return m_bGhost; }
	void	AddEnergy(int nEnergy)	{ m_data.m_Info.usEnergy = ::CutRange<int>(m_data.m_Info.usEnergy+nEnergy, 0, GetStatusMaxEnergy()); }	DWORD	GetStone()	{ return m_data.m_Info.dwStone; }	DWORD	GetSoulValue()	{ return GetEnergy(); }
	int		GetEquipMinQuality();	int		GetEquipBattleValue();	struct BATTLECHANGE_INFO { CItem* pItem; class CEudemon* pEudemon; int nType; };	void	UpdateBattleValue(BATTLECHANGE_INFO* pInfo);	int		GetBittenLevAddition();	int		GetMagicFieldEffect();
	void	ClrTargetStatus125();	bool	SynchroTransform();	int		GetBattleLevXpAdd();	bool	IsEquipUpLevelLimit(CItem* pEquip);	void	SendAllItemInfo();	void	SendFriendInfo();	void	KillCallPet(bool bNow=false);	void	BroadcastNobilityRank();
	void	ProcessPkTimer();	void	ProcXpVal();	void	ProcSlowHealLifeUp();	void	ProcSlowHealManaUp();	void	ProcSlowHealSoulUp();	void	ProcessTick(DWORD dwClientTime);	void	DeleteAllFriend();
	class CUserWeaponSkill*	GetWeaponSkill(int nSkillType);	BOOL	AwardWeaponSkill(int nSkillType, int nLev);	bool	JoinMap(OBJID idMap, int nPosX, int nPosY);	bool	AppendObjInfo(INFO_ID nType, void* pInfo);
	bool	AppendItem(struct ItemInfoStruct* pInfo);	bool	AppendFriend(struct FriendInfoStruct* pInfo);	bool	AppendWeaponSkill(struct UserWeaponSkillInfoStruct* pInfo);	bool	AppendStatus(struct StatusInfoStruct* pInfo);
	bool	GiveMoneyTo(CUser* pTarget, DWORD dwMoney, bool bSynchro);	DWORD	GainWood(DWORD dwWood, bool bSynchro);	bool	IsJumpPass(int x, int y, int nAlt);
	bool	IsVipRebornInPkGame();	void	RebornAllEudemons();	bool	IsSynWarMapOwner();	void	SetXpMagicType(int nType);	bool	ClrBattleLevXpBonus();	void	SynchroLookFace();
	void	AddRelationRecord(OBJID idRole, int nData, int nType);	void	DelRelationRecord(OBJID idRole, int nType);	void	RefreshRelationRecord();	void	OnRelationRecord(const MK_RELATION_RECORD& rec);	void	SynchroMaxMana();	void	DeleteAllItem();
	void	SendBattleLevList(CUser* pTarget);	void	SendBattleLevExtraList(CUser* pTarget);
	bool	UnequipMagicItem(int nPosition);	void	CalcFightRate()	{ m_nFightRate = GetInterAtkRate(); }	int		CalcDeathExpLost();	void	PkAward(CUser* pTarget, __int64 i64ExpLost);	void	RandDropItemByPk(bool bLowChance);	void	PkItemDrop(IRole* pKiller);	int		PkPunish(CUser* pKiller);
	void	TeamHuntKill(OBJID idTarget, int nTargetLev, const char* pszTargetName);	bool	IsMyWantedTarget(CUser* pTarget);	bool	IsHostileSynMember(CUser* pTarget);	bool	DelAllBadge();	bool	AddBadge();	void	ResetWantedInfo()	{ memset(m_data.m_Info.m_Part122, 0L, 0x170-0x154); }
	void	UpdateWeight();	bool	UseWatchMoppet(IRole* pKiller);	int		AddSynWarBeKill(int nAdd);	class CEudemon*	QueryExpGuardEudemon(int nType);
	bool	StartLogoutTimer(int nMode);	void	CancelLogoutTimer();
	bool	IsAllQuit();	void	SubUserAllCancelQuit();	void	SetAllHungMode2();
	bool	BurstXp(int nType);
	void	SendEudemonInfo(CUser* pTarget);	void	SendEudemonAttrib(OBJID idEudemon);
	void	PickItemCheatReport(DWORD dwData);	void	IgnoreClientReport(DWORD dwData);	void	CheatProbeAnswer(DWORD dwData);	void	CheatFound(DWORD dwCode);
	bool	UseTransScroll(CUser* pTarget, int nMode);
	bool	RecordMemoryGem(OBJID idItem);	bool	UseMemoryGem(OBJID idItem);	bool	UseKiwiFruit(OBJID idEudemon, OBJID idItem, int nMode);
	int		GetAccProtectState(int nType);	void	SetAccProtectState(int nState, bool bUpdate);	void	QueryAccProtectState();
	void	SendAccProtectState();
	void	SaveMoneyInfo();
	bool	IsStudentFull();
	bool	AddTutor(OBJID idTutor, LPCTSTR szName);	void	RestoreTutor();	bool	BetrayTutor();	bool	DelStudent(OBJID idStudent);
	void	SetStudentBetrayal(OBJID idStudent, DWORD dwFlag);	bool	DelTutor();	bool	DelTutorRef();	bool	AddStudentRef(const TutorInfoStruct* pInfo);	bool	DelStudentRef(OBJID idStudent);
	bool	CreateAllTutor(IDatabase* pDb);	void	DeleteAllTutor();	void	AddTutorProfit(float fExp);
	bool	IsExpBallRefineFull();	bool	RefineExpBall(__int64 i64Exp);	int		GetExpPercent();	int		AwardKillSourceExp(IRole* pKiller, IRole* pTarget, int nSourceType, bool bAward, DWORD dwData);	__int64	AwardExpCrystal(int nPercent);
	void	OnLogin();	void	ResetDailyData();	bool	SaveAllWeaponSkillInfo();	void	RebuildVarData();
	bool	CreateAllFriend(IDatabase* pDb);	bool	CreateEnemy();	bool	CreateAllItem(IDatabase* pDb);	void	SaveItemInfo();	bool	CreateSynAttr();	bool	CreateEudemonPackage(IDatabase* pDb);	bool	CreateEudBroodPack();	bool	CreateHatchBatchPackage();	BOOL	CreateWeaponSkill(IDatabase* pDb);
	bool	CreateMagic();	bool	CreateSkill();	bool	CreateUserStorage();	bool	CreateLostItemStorage();	bool	CreateEudStorageSet();	void	LoadPasswordCard();	void	UpdateEquipmentExp_Init();	bool	CreateTaskDetail();	bool	CreateShortcutKey();
	void	ProcessEquipUnlock(bool bSend);	bool	CheckBusiness();	void	SendBusinessFirstLogin();	void	StartBittenTimer();	int		GetVipExpPercent();	void	SendFriendRecord();
	bool	IsTeamXpMember();	bool	ChangeMapGroup(PROCESS_ID idProcess, OBJID idMap, int nPosX, int nPosY);	void	ProcessPkGame();
	bool	EquipMagicItem(CItem* pItem, int nPosition);	void	SynchroSupermanOrder(int nOrder);	void	CalcSupermanKills();	void	RemoteCall(struct REMOTE_CALL0* pInfo);	OBJID	GetCallPetID();	CMonster*	QueryCallPet()	{ return m_pCallPet; }	DWORD	GetMaxLife()	{ return GetMaxLife(1); }
	void	DetachEudemonStatus(int nStatus);	bool	SendFreeUnionMagicInfo();	void	UpdateEquipmentExp();	void	UpdateEquipmentExp_Stop(DWORD dwPos);	void	UpdateEquipmentExp_Startup(DWORD dwPos, int nSecs);	bool	IsPackFull(int nPosition);
	int		GetBattleLev();
	void	UpdateTutorShareBattle();	void	ProcessTutorBetrayal();	void	AddStudentContribution(int nUplevTime, int nGodTime, float fRebornTimes);	void	AwardToTutorProfit();	void	SendTutorContribution();	void	SendTutorPositions();	void	DeleteContributions(OBJID idTutor, OBJID idStudent);	void	SendTutorExpData();	bool	ExchangeTutorExpBall();	int		TutorExpQuery();	bool	UplevEudemonByTutorExp(OBJID idEudemon, int nUpTimes);	void	SendStudentAwardList();	int		SendStudentAward(OBJID idStudent);	void	SendFellowStudentList();	bool	AddGodTimePart120(int nGodTime);
	void	SetUserType(UCHAR ucType, bool bUpdate);	void	SendSubUserLevel();	void	LoadSubUser();	void	LoadMainUser();	void	LoadDelSubUser();	void	SubUserLogin();	DWORD	GetLastLogin();
	SUBUSER_INFO*	GetSubUserByIndex(int nIndex);	void	AddSubUser(const SUBUSER_INFO* pInfo);	void	SetSubUserOnline(OBJID idUser, bool bOnline);	void	SetSubUserLevel(OBJID idUser, int nLev);	void	SetAllQuit(bool bAllQuit);	void	SendMsgToSubUser(CNetMsg* pMsg, bool bSendSelf);
	int		GetAddPoint();
	void	ShareXpExpToFriend();	bool	AddFriendShareExp(OBJID idFriend, int nShare);	int		CalcSharePoint(int nLev, int nLevExpType, struct EXPSHARE_INFO* pInfo);	void	SaveFriendShareExp();	int		CollectFriendShareExp(bool bClear);	void	SendFriendShareExp();	void	AwardFriendShareExp();	void	GetBitePrize(int nLev, int* pUpLevTime, DWORD* pMoney);
	void	ClsTeamXp(bool bDetachStatus);	bool	CalcExpAdjust(__int64 i64Exp, struct MK_UPLEV_INFO* pAdjust);	int	CalcLevExpRate(__int64 i64Exp, int nLev);	bool	CalcExpBallAdjust(OBJID idItem, struct MK_UPLEV_INFO* pAdjust);
	void	SendOpenStorageLock();	void	ClearMonsterExpBonus();	void	SendMonsterExpBonus();	void	SendRebornEffect();
	bool	UpdateSpecialStatus(int nStatus, int nSecs, int nPower);	bool	InsertSpecialStatus(int nStatus, int nSecs, int nPower);	bool	QuerySpecialStatusEnd(int nStatus, DWORD* pdwFinish);	bool	DeleteSpecialStatus(int nStatus);
	void	SetMountInfo(OBJID idEudemon, DWORD dwShow, int nMount);
	USHORT	GetCoach()	{ return m_data.m_Info.usCoach; }	USHORT	GetCoachTime()	{ return m_data.m_Info.usCoach_time; }	USHORT	GetCoachDeed()	{ return m_data.m_Info.usCoach_deed; }	USHORT	GetCoachDate()	{ return m_data.m_Info.usCoach_date; }
	int		GetCoachCost();	bool	SpendCoach(int nCoach, bool bSynchro);	void	AwardTutorExp(__int64 i64Exp);
	USHORT	GetDisableFlag()	{ return m_data.m_Info.usDisableFlag; }	OBJID	GetWantedID()	{ return *(OBJID*)(m_data.m_Info.m_Part122 + (0x16C-0x154)); }	OBJID&	PoliceWantedID()	{ return *(OBJID*)(m_data.m_Info.m_Part122 + (0x170-0x154)); }
	void	CancelBusiness();	void	BusinessBindSucc();	bool	IsSubUser();	bool	CheckOutAllCard();	int		GetTaskDigit(int idx);	void	BuySkillUplevTime(OBJID idMagic);	void	SetShortcutKey(int nIdx, const char* lpcszInfo, bool bUpdate);	void	SendShortcutKey();	bool	CanGodTranslate(int* pnMaxTimes, int* pnBattle, int* pnIndex);	void	UseGodTranslate(int nTimes);	void	SetGodTranslatePos(struct MK_GODTRANSLATE_POS pos);	struct MK_GODTRANSLATE_POS*	QueryGodTranslatePos()	{ return (struct MK_GODTRANSLATE_POS*)&m_idGodTranslateMap; }
	void		StandTurnon()								{ ASSERT(!m_bStand); m_tStand.Clear(); m_bStand = true;  }
	void		StandTurnoff()								{ m_tStand.Clear(); if(m_bStand){ m_bStand = false;  }}
	void		StandRestart()								{ StandTurnoff(); m_tStand.Update(); }
	OBJID		GetMapID						();
	SOCKET_ID	GetSocketID			()						{ return m_idSocket; }
	int			GetPk				()				{ return m_data.GetPk(); }
	CItem*		GetItem			(OBJID idItem);
	OBJID		GetTaskItemID	()									{ return m_idTaskItem; }
	OBJID		GetTaskItemActionID()								{ return m_idTaskItemAction; }
	DWORD		GetJoinTeamTime	()									{ return m_dwJoinTeamTime; }
	OBJID		GetWeatherID	()									{ return m_idWeather; }
	void		SetWeatherID	(OBJID id)							{ m_idWeather = id; }
	bool		KickBack		();
	void		StopMine		();
	bool		JumpPosRand	(int nPosX, int nPosY, int nRangeX, int nRangeY, bool bMk5);		void		DestroyBooth	();
	CUserData*	QueryUserData	()									{ return &m_data; }
	class CEudemon*	QueryEudemonByItemID	(OBJID idItem);
	int			GetFatigueState	();
	int			GetMagicFieldAmountLimit	();
	class CFamilyAttr*	QueryFamilyAttr	()								{ return m_pFamilyAttr; }	OBJID	GetFamilyID();	int	GetFamilyMemberRank();
	bool		UseSkillAtk		(OBJID idTarget);
	void		KillTargetHookA	(IRole* pAtker, IRole* pTarget);
	void		KillTargetHookB	(IRole* pAtker, IRole* pTarget);
	MK_DEFENCE_INFO*	QueryDefenceInfo	()							{ return &m_infoDefence; }
	int		ShareDamage(IRole* pAtker, int nDamage, DAMAGE_INFO* pInfo);	class CEudemon* QueryEudemonByID(OBJID idEudemon);	void ProcessMagicLaunch();	bool IsPart61()	{ return m_bUnionMagic != 0; }	bool IsMounted()	{ return m_ucMounted != 0; }	bool Dismount(int nMode);	bool IsPart62();	int GetXpMagicType();	bool IsMate(CUser* pTarget);	bool IsPkAllowed(IRole* pTarget);	void SetCrimeStatus(int nStatus, int nTime);	void GotoJail();	bool IsTrackEnable(OBJID idMap, int x, int y);
	class CEudemon* QueryEudemonByIndex(int nIndex);	class CEudemon* GetEudemonByIndex(int nIndex)	{ return QueryEudemonByIndex(nIndex); }	class CCombineRole* QueryCombineRole();	void SetAttrib(int idxAttr, __int64 i64Data, int nSynchro);	void Reborn(bool bChgPos, bool b2, bool b3);	bool RebornByLife(int nLife);	void OnTargetStatus125(OBJID idTarget);
	void	SetSynchro(bool bSynchro)	{ if(bSynchro) m_tSynchro.Clear(); else m_tSynchro.Startup(SYNCHRO_SECS); }	void AddXp(int nXp);	bool CallPet(OBJID idMonsterType, int x, int y, int nKeepSecs=0);	int FlyMap(OBJID idMap, int nPosX, int nPosY);	CItem* GetItemByType(OBJID idItemType);	bool EraseItem(OBJID idItem, bool bSynchro, bool b3 = true);	CItem* PopItem(OBJID idItem, bool bSynchro, bool bUpdate);	DWORD GetEmoney() { return m_data.m_Info.dwEmoney; }	bool FlyMapRect(OBJID idMap, int x0, int y0, int x1, int y1);	void SetWarReturnPos(OBJID idMap, int x, int y);	bool CalcExpPointAdjust(int nPoint, struct MK_UPLEV_INFO* pInfo, bool b3 = true);	void ApplyUplevInfo(struct MK_UPLEV_INFO* pInfo);	void SetPkMode(int nMode);	void LogSynWarKill();	void LogSynWarBeKill();	int GetSynWarKill();
		BYTE GetProfessionByte()	{ return m_data.m_Info.ucProfession; }	int GetBittenBattleLev();	int GetBiteUserChance(int nPower165, int nAtkLev, int nTarLev);	void BiteUser(CUser* pTarget, int nTimes);	void AwardBiteExp(CUser* pTarget);	void StartEvocatorDelay(int nSecs);	DWORD GetPart5()	{ return m_dwPart5; }	void UseBiteMagic(int nMagicType);	void ProcessNobilityAction();
	virtual bool	IsAgent			()						{ return false; }
	virtual CAgent*	QueryAgent		()						{ ASSERT(!"QueryAgent"); return NULL; }
	virtual DWORD	GetWeightLimit	();	virtual bool	SpendMoney		(DWORD dwMoney, bool bSynchro);	virtual DWORD	GainMoney		(DWORD dwMoney, bool bSynchro);	virtual bool	GainEmoney		(DWORD dwEmoney, bool bSynchro);
	OBJID GetMountedEudemonID() { return m_idMountedEudemon; }	int AwardSourceExp(IRole* pTarget, int nExp, int nSourceType, bool bAward, DWORD dwData);	double CalcSoulByExp(__int64 i64Exp, __int64 i64ExpAdd);	void AddSoulValue(double dSoul);	int GetEudExpAddPercent()	{ return m_dwPart92[3]; }	bool RefreshEudemon(OBJID idEudemonItem);	void ProcessEudemonKiller(IRole* pKiller);	int CalcKillPk(CUser* pKiller);	int AddPk(int nAdd);
	bool TryItem(OBJID idItem, int nPosition, bool bCheckPlunder);	int CalcEudemonSkillExp(class CEudemon* pEudemon);	void AwardEudemonSkillExp(class CEudemon* pEudemon, DWORD dwExp, bool bCheckFatigue);	int SumEudemonUplevTime(class CEudemon* pEudemon, int nFromLev, int nToLev);
	bool SpendItem(CItem* pItem, int nNum = 1, int nPosition = 50, bool bSynchro = true);	bool HasEudRebornItemA();	bool SpendEudRebornItemA();	bool HasEudRebornItemB();	bool SpendEudRebornItemB();	class CTutor* QueryTutor() { return m_pTutor; }	MK_USER_TUTOR_SHARE* QueryTutorShare() { return &m_infoTutorSharePart93; }
	class CBooth*	QueryBooth()	{ return m_pBooth; }	bool AddItem(CItem* pItem, bool bSynchro, bool bUpdate = true, int nFlag = 0);	int GetStatusMaxEnergy();	void SetEnergy(int nEnergy)	{ m_data.m_Info.usEnergy = nEnergy; }	void UpdateMaxLife(bool bSynchro);	int UpdateEvocatorLev(bool bSend, bool bSave);
	DWORD GetVipLevel()	{ return m_dwVipLevel; }	void SetVipLevel(DWORD dwLevel)	{ m_dwVipLevel = dwLevel; }
	void	ClearTaskID		()									{ m_setTaskID.clear(); m_setIterID.clear(); }	void	SetTaskNpcID	(OBJID idNpc)						{ m_idTaskNpc = idNpc; }	bool	TestTask		(CTaskData* pTask);
	OBJID GetBoutTargetID();	int GetBoutType();	int AddSynWarKill(int nAdd);	int AddPkGameKill()	{ return ++m_nPkGameKill; }	int GetPkGameGroup()	{ return m_nPkGameGroup; }	bool CanAddSoulValue();	void IncPart5()	{ ++m_dwPart5; }	class CEudemon* QueryDeadCallOutEudemon();	DWORD GetStatusMask();	bool CheckRelation(IRole* pRole);	int GetEquipAddition(int nType);	bool DelItemPt(OBJID idItem);
	int&	TaskIterator	()									{ return m_nTaskIterator; }	int		PushTaskID			(OBJID idTask)					{ if(idTask!=ID_NONE && m_setTaskID.size() < MAX_MENUTASKSIZE) return m_setTaskID.push_back(idTask), m_setTaskID.size()-1; return INDEX_NONE; }	OBJID	GetTaskID			(int idx)						{ if(idx >= 0 && idx < m_setTaskID.size()) return m_setTaskID[idx]; return ID_NONE; }	void	SetIterID			(int idx)						{ if(idx >= 0 && idx < m_setIterID.size()) m_nTaskIterator = m_setIterID[idx]; }	CTaskDetail*	GetTaskDetail()		{ return m_pTaskDetail; }
	OBJID GetMoutEudemonId()	{ return m_idMountedEudemon; }	void LoadPasswordCardData(DWORD idPassword);	bool AddBattleLevXp(int nBattleLev, int nSecs);	void SetFatigueInfo(int* pData, int nSize);	void SetFatigueState(int* pData, int nSize);	void ResetFatigue(int nOnlineSecs, int nOfflineSecs);
	bool HasGhostExchangeItems();	int GetGhostExchangeItemNeed(int nLev);	int GetGhostGemAmount();	__int64 GetGhostExchangeExp(int nLev);
	IUserStorage*	QueryStorage()							{ return (IUserStorage*)this; }
protected: 
	virtual bool	SendStorageInfo(OBJID idNpc, int nPosition = ITEMPOSITION_STORAGE);
	virtual bool	CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate = true, int nPosition = ITEMPOSITION_STORAGE);
	virtual CItem*	CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE);
	virtual int 	GetStorageCount()						{ IF_OK(m_pStorage) return m_pStorage->GetAmount(); return 1234567890; }
	virtual int		GetWeight(OBJID idItem)					{ IF_OK(m_pStorage) return m_pStorage->GetWeight(idItem); return ERROR_WEIGHT; }
	virtual OBJID	GetItemType(OBJID idItem)				{ IF_OK(m_pStorage) return m_pStorage->GetItemTypeByID(idItem); return ID_NONE; }
	virtual DWORD	GetAmountLimit(OBJID idItem)			{ IF_OK(m_pStorage) return (DWORD)m_pStorage->GetItemByID(idItem); return 0; }
public:
	CUserStorage*	QueryUserStorage()		{ CHECKF(m_pUserStorage); return m_pUserStorage; }
	int			CountCard	(void);	int			CountCard2		(void);	bool		CheckOutCard(void);	bool		CheckOutCard2	(void);	int GetAvailableSynFund();	int			GetChanceUpEpQuality	(int nPosition, bool bSendHint=false);	int			GetChanceUpEpLevel		(int nPosition, bool bSendHint=false);
	OBJID		GetHomeID			()				{ return m_data.GetHomeID(); }	OBJID GetAccountID()	{ return m_data.m_Info.idAccount; }	void	SetTaskItemID	(OBJID idItem)						{ m_idTaskItem = idItem; }
	bool	GetVarData(int idx, int& nData);	const char* GetVarStr(int idx);	int GetPkGameKill()	{ return m_nPkGameKill; }	int GetBusinessRemainDays();
	bool UpLevelOne();	bool BroadcastUpLevel(int nLev);	I64 GainMoneySaved(I64 i64Money, bool bSynchro);	int GetFatigueMinutes();	bool UpdateDonationSort(int nDonation);
	bool AddShadinessMoney(__int64 i64Money, bool bUpdate);	bool SpendShadinessMoney(__int64 i64Money, bool bUpdate);	bool AddShadinessEmoney(DWORD dwEmoney, bool bUpdate);	bool SpendShadinessEmoney(DWORD dwEmoney, bool bUpdate);
	BYTE GetEudBroodPackSize()	{ return m_data.m_Info.ucEud_pack_size; }	bool SetEudBroodPackSize(int nSize);	UCHAR GetType();	char GetAgeType()	{ return m_cAgeType; }
	void SetBusiness(int nBusiness, bool bSynchro);	bool ApplyBusiness();	int QuerySynProffer()	{ if(m_pSyn) return m_pSyn->GetProffer(); return 0; }	bool BindBusiness(bool bSynchro);	DWORD GetBusiness()	{ return m_data.GetBusiness(); }
	int		GetOnlineSeconds();	void	BeBitten(int nBattleLev);	bool	AddBittenPower(int nPower);	bool	RecoverBitten();	int		GetBittenSecs(int nBattleLev);	__int64	GetExpGainedSince(int nOldLev, __int64 i64OldExp);
	CItem*	AwardItem(int nItemType, bool bSynchro, bool bIdentOK, bool bAutoCombine, int nMk);	CItem*	GetTaskItemByType(OBJID idItemType, int nAmount, bool bFlag);	void	GetItemsByType(vector<CItem*>& setItem, OBJID idType, int nPosition);	bool	IsBackPackSpare(int nNum, int nPosition, int nWeight);
	bool	MultiDelItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, bool bFlag);	bool	MultiCheckItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, bool bFlag);	void	ItemLog(CItem* pItem, bool bFlag);	bool	CombineEudemon(OBJID idEudemonItem);
	bool	AttachSpecialStatus(int nStatus, int nSecs, int nPower, int nTimes);
	bool IsElockLocked();	bool UnlockElock(LPCTSTR pszPwd);	bool SetElock(LPCTSTR pszPwd);	bool HasElock();	void ClearElock();
	bool GhostExchgUplev();	OBJID GetTaskNpcID()	{ return m_idTaskNpc; }	bool CheckOutCard2Mul();	bool ActionPart53(int nData1, int nData, bool bFlag, bool bTest);	bool ActionPart54();	bool DirectLottery(int nBoxType, int nColor);
	bool ChkTaskNibble(int idx, int nData);	void AddTaskNibble(int idx, int nData);	void SetTaskNibble(int idx, int nData);	void ClrTaskNibble(int idx);	void SendTaskDataAttrib(int nAttr, int nMode);
	bool ChkTaskBit(int idx);	void SetTaskBit(int idx);	void ClrTaskBit(int idx);	bool ChkTaskDigit(int idx, int nData);	void AddTaskDigit(int idx, int nData);	void SetTaskDigit(int idx, int nData);	void ClrTaskDigit(int idx);
	bool Divorce(void);	bool DoBonus(void);
	OBJID GetRecordMapID();	int GetRecordPosX();	int GetRecordPosY();	bool FlyToMainMap();	bool FlyToRandomPos();
	void SetRecordPos(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate = false);
	void SetFace(DWORD dwFace);	DWORD GetFace()	{ return (m_data.GetLookFace()/10000)%1000; }	void BroadcastFriendsMsg(CNetMsg* pMsg);
	DWORD GetGodStatus()	{ return m_data.m_Info.dwGod_status; }	bool SetGodStatus(DWORD dwStatus, bool bUpdate);	bool AddGodHours(DWORD dwHours);	bool SetMonsterExpBonus(OBJID idMonsterType, int nExtraPercent);	bool HatchBatchPart55(CNpc* pNpc, int nData, DWORD dwData);
	bool SpendMoneySaved(I64 i64Money, bool bSynchro);	int GetWeight();	bool SetVarData(int idx, int nData);	bool SetVarStr(int idx, LPCTSTR szData);
	DWORD	GetEmoney2()	{ return m_data.m_Info.dwEmoney2; }	void	SetMk774Flag(DWORD dwFlag)	{ m_dwPart101 |= dwFlag; }	CUserData*	QueryDataForAction()	{ return &m_data; }	CFriend*	GetFriend(OBJID idFriend);
	bool	CheckItem		(CTaskData* pTask);	bool	ProcessTask		(int idx, LPCTSTR pszAccept);	bool	ProcessClientTask(OBJID idTask, LPCTSTR pszAccept);	void	AddTaskMask		(int idx);	void	ClrTaskMask		(int idx);	bool	ChkTaskMask		(int idx);	bool	AcceptMercenaryTask(OBJID idTask);	bool	CancelMercenaryTask(OBJID idTask);	bool	CompleteMercenaryTask(OBJID idTask, OBJID idItem);	bool	IsMarried		(void);	CItem*	GetTaskItem		(LPCTSTR szItemName, bool bFlag);
	CItemPtr*	GetEquipItemPtr	(int nPosition);
	CItemPtr&	GetEquipItemRef	(int nPosition)						{ CItemPtr* ppEquip = GetEquipItemPtr(nPosition); ASSERT(ppEquip); return *ppEquip; }
	bool CheckSecondPassword();	void CallBackEudemon(OBJID idEudemonItem, int nMk);	bool IsItemFull(OBJID idItemType, int nMk);	bool AddShadinessEmoneyByItem(CItem* pItem);
	int	GetAuctionPackageAmount(OBJID idNpc, int nPosition);	bool	AuctionGoodsBackOff(CItem* pItem, int nPosition, bool bWithUser);
	OBJID	GetSubTradeTargetID()	{ return m_dwPart109; }	void	SetSubTradeTarget(OBJID idTarget);
	CMagic*		QueryMagic()			{ CHECKF(m_pMagic); return m_pMagic; }
	CFreeUnionMagicSet*	QueryFreeUnionMagicSet()	{ CHECKF(m_pFreeUnionMagicSet); return m_pFreeUnionMagicSet; }
	CSkill*		QuerySkill()			{ CHECKF(m_pSkill); return m_pSkill; }
	bool		IsMoreLeaveWord()							{ return m_bHaveLeaveWord; }	void		SetLeaveWord(bool nFlag)					{ m_bHaveLeaveWord = nFlag; }	bool		IsLeaveWordEnable()				{ return m_tLeaveWord.ToNextTime(LEAVEWORD_INTERVAL_MINS*60); }
	CFriend*	GetFriend	(LPCTSTR szName);
	int			GetEudemonAmount	()			{ CHECKF(m_pEudemonPackage); return m_pEudemonPackage->Size(); }
	int			GetCallOutEudemonAmount()		{ CHECKF(m_pEudemonPackage); return m_pEudemonPackage->GetCallOutAmount(); }
	CBroodPackage*		QueryEudBroodPack()		{ CHECKF(m_pEudBroodPack); return m_pEudBroodPack; }
	CEudemonPackage*	QueryEudemonPackage()	{ CHECKF(m_pEudemonPackage); return m_pEudemonPackage; }
	CUserHatchBatchPackage*	QueryHatchBatchPackage()	{ CHECKF(m_pHatchBatchPackage); return m_pHatchBatchPackage; }
	DWORD	GetIPAddress()	{ return m_dwIPAddress; }	class CIpLog*	QueryIpLog()	{ return m_pIpLog; }	class CSuspicion*	QuerySuspicion()	{ return m_pSuspicion; }
	int		CountUsedCard	();	int		CountUsedCard2	();	CUser*	GetMainUser	();	int		GetSubUserAmount	();	CUser*	GetSubUserObjByIndex	(int nIndex);	void	SendMsgToAll	(CNetMsg* pMsg, bool bSelf);
	CSyndicate* GetSyndicate	(void);	void	AddMoney(DWORD dwMoney);	void	AwardSynWarMoney(int nMoney)	{ AddMoney(nMoney); m_nSynWarMoney += nMoney; }	int	GetSynWarMoney()	{ return m_nSynWarMoney; }
	CSynAttr*	QuerySynAttr()			{ CHECKF(m_pSyn); return m_pSyn; }
	int GetPkMode()	{ return m_data.m_Info.ucPkMode; }	void SetBoutInfo(OBJID idMap, int x0, int y0, int x1, int y1, OBJID idTarget, bool bInviter);	bool ClearBoutInfo();	bool GetBoutArea(OBJID& idMap, POINT& pos00, POINT& pos11);
	int			GetFriendAmount	()					{ return m_setFriend.size(); }
	CFriend*	GetFriendByIndex(int idx)			{ CHECKF(idx>=0 && idx<m_setFriend.size()); return m_setFriend[idx]; }
	I64		GetDonaiton()	{ return m_data.GetDonaiton(); }
	int			GetStudentAmount	()					{ return m_setStudent.size(); }
	CTutor*		GetStudentByIndex	(int idx)			{ CHECKF(idx>=0 && idx<m_setStudent.size()); return m_setStudent[idx]; }
	friend class CPKGameMgr;	bool FlyToRandomPos(OBJID idMap);	void SetVipRebornInPkGame(bool bEnable);
	enum { APPLY_NONE=0, APPLY_FRIEND, APPLY_MARRY, APPLY_TRADE, APPLY_TEAMAPPLY, APPLY_TEAMINVIT, APPLY_JOIN_SYN, APPLY_INVITE_JOIN_SYN, APPLY_ALLY_SYN, APPLY_STUDENTAPPLY, APPLY_TEACHERAPPLY, APPLY_JOIN_FAMILY, APPLY_INVITE_FAMILY, };	void SetApply(int nApply, OBJID idTarget) { m_nApply = nApply; m_idApplyTarget = idTarget; }	OBJID FetchApply(int nApply) { if(nApply == m_nApply) { m_nApply = APPLY_NONE; return m_idApplyTarget; } return ID_NONE; }	bool FetchApply(int nApply, OBJID idTarget) { if(nApply == m_nApply && idTarget == m_idApplyTarget) { m_nApply = APPLY_NONE; return true; } return false; }
	friend class CCastle;	CUser*	QueryMateUser();
	void ShareExpToFriend(struct EXPSHARE_INFO* pExpInfo, int nType);	struct EXPSHARE_INFO* QueryExpShareInfo()	{ return (struct EXPSHARE_INFO*)&m_i64XpShareExp; }	void AddTutorShareExp(__int64 i64Exp);	void AddTutorSharePoint(int nPoint);
	bool UpdateSoulValueLev(bool bSend);	DWORD GetMaxSoulValue()	{ return GetMaxEnergy(); }	bool IsProfession(DWORD dwSort)	{ return (m_data.GetProfession() % 1000) / 10 == dwSort; }
	bool UpEquipQuality(OBJID idEquipment, OBJID idGem, bool bFlag);	bool UpEquipSuperAddition(OBJID idEquipment, OBJID idGem, bool bFlag);	bool UpEquipLevel(OBJID idEquipment, OBJID idGem, bool bFlag);
	bool UpEquipAdvancedAddition(OBJID idEquipment, OBJID idGem);	bool EmbedGemToEquip1(OBJID idEquipment, OBJID idGem);	bool EmbedGemToEquip2(OBJID idEquipment, OBJID idGem1, OBJID idGem2);	bool BackOutGemFromEquip(OBJID idEquipment, OBJID idGem1, OBJID idGem2);
	bool BegTrade(int emTradeType, int emPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed);	bool OfferBegTrade(OBJID idMk, OBJID idItem);	bool SellToBegTrade(OBJID idTrade, int emTradeType, OBJID idItem, OBJID idSort, bool bChargeFee);
	bool RegisterTotemEudemon(OBJID idEudemon);	bool UnregisterTotemEudemon(OBJID idEudemon);
	bool IsTired();	bool PickMapItem(OBJID idItem);
	struct BUY_INFO { DWORD dwData00; DWORD dwData04; DWORD dwData08; DWORD dwPart21[4]; DWORD dwData1C; DWORD dwData20; };	struct PAY_INFO { int nKind; DWORD dwPart43; DWORD dwPart32; OBJID idUser; OBJID idData; int nCost; int nPart15; int nPart16; OBJID idEudType; DWORD dwPart46; DWORD dwPart50; };
	bool BuyItem(OBJID idNpc, OBJID idType, BUY_INFO* pBuy, USHORT usFlag);	void SellItem(OBJID idNpc, OBJID idItem);	bool DropItem(OBJID idItem, int x, int y, int nDropType);	bool DropMoney(DWORD dwMoney, int x, int y);
	bool UseItem(OBJID idItem, int nPosition, bool bSynchro);	bool UseItemTo(OBJID idTarget, OBJID idItem);	bool UnEquipItem(int nPosition, bool bSynchro);	bool SplitItem(OBJID idItem, int nNum);	bool CombineItem(OBJID idItem, OBJID idOther);
	bool SaveMoney(DWORD dwMoney, bool bSynchro);	bool DrawMoney(DWORD dwMoney, bool bSynchro);	bool RepairItem(OBJID idItem, int nRepairType, OBJID idOre, bool bSynchro);	bool RepairAll(bool bSynchro);	bool IdentItem(OBJID idItem, bool bSynchro, int nType);
	void UpEquipmentQuality(OBJID idEquipment, OBJID idTreasure);	void UpEquipmentLevel(OBJID idEquipment, OBJID idTreasure);	bool EvolveEudemon(OBJID idItem, int nType, OBJID idNpc);	bool CallOutEudemon(OBJID idItem);	bool Mount(class CEudemon* pEudemon);
	void UseFeedItem(OBJID idItem);	void UseExpBallItem(OBJID idItem);	int GetExpBallUsage();	int GetExpCrystalUsage();	void UseExpCrystalBall(OBJID idItem);	bool UseItemToItem(OBJID idTargetItem, OBJID idItem);
	bool CanPay(PAY_INFO* pInfo, int nCost);	bool Pay(PAY_INFO* pInfo);	CItem* AwardItem(ItemInfoStruct* pInfo, bool bSynchro, bool bAutoCombine, int nFlag);	CItem* GetEquipItem(OBJID idItem);	bool BuyGhostGem(int nBuyNumber);	bool TryGhostExchangeAction();
	friend class CBusiness;
	bool AddFriend(OBJID idFriend, LPCTSTR szFriendName);	bool DelFriend(OBJID idFriend);	int GetMaxFriendAmount(int nVipLevel);	bool IsFriendApplied(OBJID idFriend);	void AddFriendApply(OBJID idFriend);	void DelFriendApply(OBJID idFriend);
	void ProcessOnAttack();	void ProcessAutoAttack();	bool IsMagicAtkCheat(OBJID idTarget, int nTargetX, int nTargetY, DWORD dwTimeStamp);	void DoCheaterPunish(int nData = 0);	bool CheckTimeStamp(DWORD dwTimeStamp)	{ if(dwTimeStamp-m_dwLastTimeStamp>50) { m_dwLastTimeStamp=dwTimeStamp; return true; } return false; }	void ResetEnergyInc()	{ m_tEnergy.Update(); }
	bool Court(OBJID idTarget);	bool Marry(OBJID idTarget);	void Mine(IRole* pRole);	void SetUnionMagic(bool bUnion)	{ m_bUnionMagic = bUnion; }
	BYTE GetTeamStatus()	{ return m_ucTeamStatus; }	BYTE GetTeamMemberAmount()	{ return m_ucTeamMemberAmount; }	BYTE GetFlowerRank(int nType)	{ if(nType == 0) return m_ucRedFlowerRank; if(nType == 1) return m_ucWhiteFlowerRank; return 0; }	BYTE GetFlowerRank2(int nType)	{ if(nType == 0) return m_ucRedFlowerRank2; if(nType == 1) return m_ucWhiteFlowerRank2; return 0; }	DWORD GetMountShow()	{ return (m_dwMountPart103 << 8) + m_ucMountPart104; }	BYTE GetWingLev()	{ return m_ucWingLev; }
	void	SetQuizAward(int nUplevtime, bool bShowAward);	void	ResetQuizNotice();	void	SetQuizAnswered(BYTE ucAnswered)	{ m_ucQuizAnswered = ucAnswered; }	BYTE	GetQuizAnswered()	{ return m_ucQuizAnswered; }	void	SetQuizResult(int nType, int nTotalScore, int nSec, int nSort);	DWORD	GetQuizPoint()	{ return m_data.m_Info.dwQuiz_point; }	void	SetQuizPoint(DWORD dwPoint, bool bUpdate)	{ m_data.SetQuizPoint(dwPoint, bUpdate); }
	DWORD	GetWood()	{ return m_data.m_Info.dwWood; }	bool	SpendWood(DWORD dwWood, bool bSynchro);	bool	SpendStone(DWORD dwStone, bool bSynchro);
	friend class CNewTrainMgr;	bool NewTrainEnter();	void NewTrainLeave();	int FlyNearUser(CUser* pTarget);	bool IsNewTraining() { return m_bNewTraining; }	OBJID GetTrainMagicType() { return m_idNewTrainMagicType; }	OBJID GetTrainTargetId() { return m_idNewTrainNpc; }
	void	SetFlowerRank(int nRank, int nType);	void	SetFlowerRank2(int nRank, int nType);
	UserInfoStruct*	GetInfo	(void)		{return &m_data.m_Info;}	bool	DelItem			(OBJID idItem, bool bSynchro);
	int GetBatchBrooderSize()	{ return m_nBatchBrooderSize; }	BYTE GetSpendEmoneyStatus()	{ return m_ucSpendEmoneyStatus; }	void SetSpendEmoneyStatus(bool bSet)	{ m_ucSpendEmoneyStatus = bSet; }	int GetPart64()	{ return m_nPart64; }	void SetPart64(int nData)	{ m_nPart64 = nData; }
	bool HasItemByType(OBJID idType);	bool SpendItemByType(OBJID idType);
	bool IsItemFull(ItemInfoStruct* pInfo);	CItem* AwardItemByItem(CItem* pItem, bool bSynchro, bool bAutoCombine, int nMk);	bool EraseEquip(int nPosition, bool bSynchro);	bool EquipItem(CItem* pItem, int nPosition, bool bSynchro);	bool ChkUseItem(CItem* pItem, IRole* pTarget);	bool UseItemWithText(OBJID idItem, LPCTSTR szText);	CItem* UnEquipOnly(int nPosition);
	CItem* FindCombineItem(OBJID idType);	CItem* CombineNewItem(CItem* pItem, ItemInfoStruct* pInfo, bool bSynchro);	enum { _TYPE_MAGIC=0, _TYPE_WS=1, _TYPE_FY=2, _TYPE_USE_LIFE=3, _TYPE_USE_MANA=4, _TYPE_USE_SOUL=5, };
	bool BuyHatchBatchByNpc(OBJID idNpc, OBJID idType, BUY_INFO* pBuy);	bool BuyVisItem(class CNpc* pNpc, OBJID idType, BUY_INFO* pBuy);	bool BuyEMoneyItem(class CNpc* pNpc, OBJID idType, BUY_INFO* pBuy);	bool BuyHatchBatch(OBJID idType, BUY_INFO* pBuy);
	OBJID	ChkUpEqQuality	(CItem* pItem, bool bSendHint=false);	OBJID	ChkUpEqLevel	(CItem* pItem, bool bSendHint=false);	bool	GetUpEpQualityInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint=false);	bool	GetUpEpLevelInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint=false);	enum { IDENT_OK = true, NO_COMBINE=false, };
	bool	RandEquipAttrib(CItem* pEquip, int* pAttr, int* pValue);	bool	RandAddHole(CItem* pEquip);
	friend class CUserManager;
	void	CheckOutLostItem(OBJID idItem);	void	SendUnlockingItems();
	void	SetKickTime(int nSecs);
	bool	CreateSquareDeal		(CUser* pTarget);
	ISquareDeal*	QuerySquareDeal	()		{ CHECKF(m_ifaceSquareDeal); m_ifaceSquareDeal->CheckDistance(); return m_ifaceSquareDeal->m_pSquareDeal; }
	bool		IsSquareDealBusy();
	IUserPackage*	QueryPackage()		{ ASSERT(m_pPackage); return m_pPackage; }
	CPackage*	QueryLostItemStorage()	{ ASSERT(m_pLostItemStorage); return m_pLostItemStorage; }
	void		SetDataByte(int index, UCHAR ucData)	{ CHECK(index>=0 && index<26); m_setDataByte[index] = ucData; }
	CBizPartner*	QueryBizPartner()	{ CHECKF(m_pBizPartner); return m_pBizPartner; }
	bool		IsBizPartner(OBJID idPartner)	{ CHECKF(m_pBizPartner); return m_pBizPartner->IsPartner(idPartner); }
	CContactPerson*		QueryContactPerson()	{ CHECKF(m_pContactPerson); return m_pContactPerson; }
	CEudemonOfficial*	QueryEudemonOfficial()	{ CHECKF(m_pEudemonOfficial); return m_pEudemonOfficial; }
	CEudStorageSet*		QueryEudStorageSet()	{ CHECKF(m_pEudStorageSet); return m_pEudStorageSet; }

	CAutoLink<CUser>&	QueryLink	(const CAutoLink<CUser>&)	{ return m_link; }

public:
	class XUserSquareDeal : public IUserSquareDeal
	{
	public:
		virtual bool	Create		(ISquareDeal* pSquareDeal);
		virtual ULONG	Release		();
		virtual CUser*	QueryUser	()					{ return m_pParent; }
		virtual bool	AddItem		(CItem* pItem, int nAmount, int nAllWeight);
		virtual bool	AddMoney	(int nAllMoney);
		virtual bool	AddEmoney	(int nAllEmoney);
		virtual void	ClickOK		();
		XUserSquareDeal() { m_pSquareDeal = NULL; }	void	CheckDistance();	~XUserSquareDeal();
	public:
		ISquareDeal*		m_pSquareDeal;
		CUser*		m_pParent;
	};

protected:
	CStatistic*				m_pStatistic;
	CHungGame*				m_pHungGame;
	CFlowerMgr*				m_pFlowerMgr;
	CBusiness*				m_pBusiness;
	CSynHireAndDismiss*		m_pSynHireAndDismiss;
	DWORD m_dwVipLevel;	DWORD m_dwIPAddress;	CTimeOut m_tBlessLight;	DWORD m_dwElockFailCount;	bool m_bElockLocked;	char m_Part123[3];	DWORD m_dwPart99;	char m_Part124[4];	__int64 m_i64ExpOfferPart96;	__int64 m_i64ExpOfferPart95;	CMyArray<__int64, 4> m_setPart113;	__int64 m_i64KillExpPart87;	__int64 m_i64KillExpPart85;	__int64 m_i64ExpOfferPart88;	CTimeOut m_tDailyEudemon;	void* m_pLevExpData;	char m_Part125[4];	__int64 m_i64XpShareExp;	DWORD m_dwXpSharePoint;	char m_Part126[4];	int m_nMineCount;	CTimeOutMS m_tMine;	CNpc* m_pMineTarget;	CTimeOut m_tSynchro;	DWORD m_tFootPrint;	POINT m_posFootPrint;	auto_long m_bRun;
	CTimeOutMS				m_tStand;
	auto_long				m_bStand;
	CTimeOut				m_tAutoReborn;
	bool					m_bHaveLeaveWord;
	char					m_Part127[3];	CTimeOut m_tLeaveWord;
	CPackage*				m_pStorage;
	CUserStorage*			m_pUserStorage;
	OBJID					m_idPart102;	CTimeOut m_tMount;	CTimeOut m_tSprite;	DWORD m_dwLastJump;	DWORD m_dwMsgCount;	auto_long m_nCheatLevel;	auto_long m_nCheatCount;	auto_long m_maskCheat;	char m_setActionTime[40];	DWORD m_dwLastTimeStamp;	int m_nApply;	OBJID m_idApplyTarget;
	CTeam*					m_pTeam;
	CTimeOut				m_tTeam;	MK_DEFENCE_INFO m_infoDefence;	bool m_bGhost;	bool m_bUpdateWeight;	char m_Part128[2];	int m_nAllWeight;	int m_idxLastArrow;	CTimeOut m_tCheckEquipDurability;	CTimeOut m_tPickCheat;	int m_nPickCheatCount;	DWORD m_dwPart89[4];	CTimeOut m_tRevivePart110;	CTimeOut m_tRevivePart111;	CTimeOut m_tRevivePart112;	int m_nSmallCodeCount;	CTimeOut m_tClientCheck;	CTimeOut m_tProbeReply;	BYTE m_ucAuthCheck;	char m_Part129[3];	int m_nAuthCodeIndex;	CTimeOut m_tAuthCheck;	CTimeOut m_tAuthAnswer;	DWORD m_dwLoginStampPart130;	CTimeOut m_tKick;	vector<OBJID> m_setTaskID;	vector<OBJID> m_setIterID;	OBJID m_idTaskNpc;	OBJID m_idTaskItemAction;	OBJID m_idTaskItem;	bool m_bDebugAction;	char m_Part131[3];	int m_nTaskIterator;
	CMagic*					m_pMagic;
	int						m_nCurrSupermanKills;	int m_nTopSupermanKills;	int m_nSupermanOrder;
	CFreeUnionMagicSet*		m_pFreeUnionMagicSet;
	bool					m_bUnionMagic;	char m_Part132[3];
	CSkill*					m_pSkill;
	CTransformation*		m_pTransformation;
	CTimeOut				m_tTransformation;	CAutoLink<class CMonster> m_pCallPet;	CTimeOut m_tCallPet;	CTaskDetail* m_pTaskDetail;
	CBroodPackage*			m_pEudBroodPack;
	CEudemonPackage*		m_pEudemonPackage;
	CUserHatchBatchPackage*	m_pHatchBatchPackage;
	class CCombineRole*		m_pCombineRole;	std::vector<MK_RELATION_RECORD> m_setFriendRecordPart121;	DWORD m_dwPart90[3];	int m_nDiscountPart91;	DWORD m_dwPart92[4];
	CSynAttr*				m_pSyn;
	CTimeOut				m_tIncRepute;	CTimeOut m_tIncPotential;	class CFamilyAttr* m_pFamilyAttr;	DWORD m_dwTutorLev;	CTimeOut m_tTutorPart115;	CTimeOut m_tTutorPart117;	char m_Part133[4];	MK_USER_TUTOR_SHARE m_infoTutorSharePart93;	CTutorContriData* m_pTutorContriData;	CGrandTutorContriData* m_pGrandTutorContri;	OBJID m_idGrandTutor;	TUTORCONTRI_SET m_setTutorContri;	STUDENTCONTRI_MAP m_mapStudentContri;	char m_mkStudentContriPad[sizeof(STUDENTCONTRI_MAP) < 0x0C ? 0x0C - sizeof(STUDENTCONTRI_MAP) : 4];	FELLOWSTUDENT_SET m_setFellowStudent;	CMyArray<OBJID, 3> m_setTutorExpRecord;	float m_fTutorExpPool;	CJavaObj<CEnemy> m_pEnemy;	class CGameTick* m_pTicker;	OBJID m_idWeather;	CTimeOut m_tEnergy;	class CBooth* m_pBooth;	CTimeOut m_tBooth;	CTimeOut m_tStatusPart118;	CTimeOutMS m_tLogout;	bool m_bLogoutPart97;	char m_Part134[3];	int m_nLogoutMode;
	XUserSquareDeal*		m_ifaceSquareDeal;
	int					m_nStep;
	typedef vector<CFriend*>	FRIEND_SET;
	FRIEND_SET				m_setFriend;
	typedef vector<CTutor*>		TUTOR_SET;
	TUTOR_SET				m_setStudent;
	class CTutor*			m_pTutor;
	IUserPackage*			m_pPackage;
	CPackage*		m_pLostItemStorage;
	CItemPtr				m_pHelmet;
	CItemPtr				m_pNecklace;
	CItemPtr				m_pArmor;
	CItemPtr				m_pWeaponR;
	CItemPtr				m_pWeaponL;
	CItemPtr				m_pRingR;
	CItemPtr				m_pRingL;
	CItemPtr				m_pShoes;
	CItemPtr				m_pMount;
	CItemPtr				m_pSprite;
	CItemPtr				m_pMantle;
	CItemPtr				m_pCoat;
	CTimeOut				m_arrTimeOutForEquipExp[ITEMPOSITION_EQUIPEND-ITEMPOSITION_EQUIPBEGIN];	int m_arrEquipIncExp[ITEMPOSITION_EQUIPEND-ITEMPOSITION_EQUIPBEGIN];	CTimeOut m_tEquipWarGhostExp;	bool m_bIsEnableWarGhostExp;	char m_Part135[3];	CTimeOut m_tTimeOnline;
	CUserData				m_data;
	int						m_nPose;
	int						m_nEmotin;
	DWORD					m_dwXP;	int m_nSynDressArmorType;	Array<int> m_setSlowHealUp2Life;	Array<int> m_setSlowHealUp2Mana;	Array<int> m_setSlowHealUp2Soul;
	DWORD					m_dwPart101;
	CTimeOut				m_tPart116;	DWORD m_dwLastCoolShow;
	IUserWeaponSkillSet*	m_pUserWeaponSkillSet;
	CBattleSystem*			m_pBattleSystem;
	CTimeOutMS				m_tFight;	CTimeOut m_tXp;	CTimeOut m_tPK;	CTimeOutMS m_tSlowHealLife;	CTimeOutMS m_tSlowHealMana;	CTimeOutMS m_tSlowHealSoul;	CTimeOut m_tAutoHealLife;	CTimeOut m_tEquipmentDurability;	CTimeOut m_tAutoHealMaxLife;	int m_nFightRate;
	int						m_nFightPause;
	CAutoLink<CUser>		m_link;
	bool					m_bDelThis;
	char					m_Part136[1];	SOCKET_ID m_idSocket;	CTimeOutMS m_tSecondGate;	CTimeOut m_tMinuteGate;	char m_mapEquipmentsUsed[12];	int m_nTeamXP;	BYTE m_ucTeamStatus;	BYTE m_ucTeamMemberAmount;	char m_Part137[2];	DWORD m_dwJoinTeamTime;	DWORD m_dwTeamShareExp;	OBJID m_idStatus125Target;	CEquipMentForgeTestInfo m_infoForgeTest;	bool m_bXpExtension;	char m_Part138[3];	CTimeOut m_tPractise;	int m_nPractisePoint;	DWORD m_infoExtraExpPart98[3];	CTimeOut m_tExtraExp;	char m_setVarData[0x0C];	char m_setPart94[0x0C];	BYTE m_ucRedFlowerRank;	BYTE m_ucRedFlowerRank2;	BYTE m_ucWhiteFlowerRank;	BYTE m_ucWhiteFlowerRank2;	OBJID m_idBoutMap;	POINT m_posBout00;	POINT m_posBout11;	OBJID m_idBoutTarget;	bool m_bBoutInviter;	char m_Part139[3];	int m_nPart100;	int m_nPkGameKill;	int m_nPkGameLev;	__int64 m_i64PkGameExp;	int m_nPkGameGroup;	DWORD m_dwPkGameDieTime;	DWORD m_dwBusinessStartTime;	int m_nBatchBrooderSize;	BYTE m_ucSpendEmoneyStatus;	char m_Part140[3];	int m_nPart64;	char m_ApplyFriendidArray[0x0C];	int m_nApplyFriendAmount;	OBJID m_idMountedEudemon;	DWORD m_dwMountPart103;	BYTE m_ucMountPart104;	BYTE m_ucMounted;	char m_Part141[2];	DWORD m_dwPasswordCardId;
	UCHAR					m_setDataByte[26];
	BYTE					m_ucPwdCheckPos[3];	BYTE m_ucPwdCancelPos[3];	int m_nPwdCheckType;	int m_nXpMagicType;	int m_nBattleLevXpBonus;	BYTE m_ucMainCastleLev;	char m_Part142[3];
	CBizPartner*			m_pBizPartner;
	CTimeOut				m_tBitten;	bool m_bVipLocalReborn;	char m_Part143[3];	OBJID m_idWarRecordMap;	int m_nWarRecordX;	int m_nWarRecordY;	char m_cAgeType;	char m_Part144[3];	DWORD m_dwFatigueStart;	int m_nFatigueOfflineAdd;	int m_nFatigueOnlineSecs;	int m_nFatigueOfflineSecs;	CTimeOut m_tPart114;	CTimeOut m_tPart107;	int m_nSynWarBeKilled;	int m_nSynWarKill;	int m_nSynWarMoney;	bool m_bQuizShowAward;	char m_Part145[3];	int m_nUplevtimeInQuiz;	int m_nQuizType;	int m_nQuizTotalScore;	int m_nQuizPart105;	int m_nQuizPart106;	BYTE m_ucQuizAnswered;	char m_Part146[3];
	CContactPerson*			m_pContactPerson;
	OBJID					m_idGodTranslateMap;	int m_nGodTranslateX;	int m_nGodTranslateY;	CShortcutKeyData* m_pShortcutKeyData;
	CEudemonOfficial*		m_pEudemonOfficial;
	CTimeOut				m_tEudemonOfficial;
	CControlCenter*			m_pControlCenter;
	CEudStorageSet*			m_pEudStorageSet;
	BYTE m_ucWingLev;	char m_Part147[3];	float m_fSoulValueRest;	DWORD m_dwPart5;	DWORD m_dwEvocatorDelay;	class CIpLog* m_pIpLog;	class CSuspicion* m_pSuspicion;	OBJID m_idNewTrainBackMap;	int m_nNewTrainBackX;	int m_nNewTrainBackY;	bool m_bNewTraining;	char m_Part148[3];	OBJID m_idNewTrainMagicType;	OBJID m_idNewTrainNpc;	CTimeOutMS m_tNewTrain;	BYTE m_ucPart108;
	bool					m_bNewTrain;
	char					m_Part149[2];
	DWORD					m_dwNewTrainStamp;
	DWORD					m_dwPart109;
	vector<SUBUSER_INFO>	m_setSubUser;	vector<SUBUSER_INFO> m_setDelSubUser;	SUBUSER_INFO m_infoMainUser;	bool m_bAllQuit;	char m_Part150[7];

	friend class CUser::XUserSquareDeal;
	MYHEAP_DECLARATION(s_heap)
};

struct MK_UPLEV_INFO { short sUpLev; short sMeteUpLev; double dExpRate; DWORD dwPart3; bool bMete; bool bPart119; __int64 i64Exp; MK_UPLEV_INFO() { sUpLev = 0; sMeteUpLev = 0; dwPart3 = 0; bMete = false; bPart119 = false; i64Exp = 0; dExpRate = 0; } };
void	EmoneyTraceLog(int nType, OBJID idSource, OBJID idTarget, int nNumber);
bool	EmoneyCostLog(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9, DWORD d10);
struct EXPSHARE_INFO { __int64 i64Exp; DWORD dwPoint; };
struct MK_GODTRANSLATE_POS { OBJID idMap; int nPosX; int nPosY; };

#endif
