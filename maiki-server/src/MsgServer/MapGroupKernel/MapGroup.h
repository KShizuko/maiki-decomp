#if !defined(AFX_MAPGROUP_H__70A5EB1D_66D5_4DF0_BE98_F7E3498FFC72__INCLUDED_)
#define AFX_MAPGROUP_H__70A5EB1D_66D5_4DF0_BE98_F7E3498FFC72__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma	warning(disable:4786)
#include "define.h"
class CNetMsg;
class IDatabase;
class IRecordset;
class IMessagePort; class I_MemDb;
class CEventPack;
struct UserInfoStruct;
struct REMOTE_CALL0;
struct CreateSyndicateInfo;
struct SynFuncInfo0;
#include "User.h"

#include <vector>
using namespace std;

#include "TimeOut.h"
class IRoleManager;	class CUserManager;	typedef CUserManager IUserManager;	class INpcManager;	class CSynManager;	class CLeaveWord;	class CGameAction;	class CMercenaryTask;
class CAnnounce;	class CMessagePublish;	class CAdvertManager;	class CBout;	class CPKGameMgr;	class CFamilyFightMgr;	class CDonationDynaSortMgr;
class COnlineEudemonMgr;	class CRemoteBoothMgr;	class CBoothMgr;	class CSynWarMgr;	class CItemType;	class CDropRuleMap;	class CItemAddition;
class CAuthCoder;	class CConfigSet;	class CLevExpSet;	class CLotteryDataSet;	class CEudAuxRbnRqrDataSet;	class CShopPriceDataSet;
class CBusinessBankDataSet;	class CBusinessDataSet;	class CDropRuleDataSet;	class CEudemonRbnRqrSet;
class CDisdainDataSet;
class CEudemonPrizeSet;	class CEudDmgDataSet;	class CBattleLimitSet;	class CTutorTypeSet;	class CStudentTypeSet;
class CCharmSortMgr;	class CSkillType;	class CBegTradeMgr;	class CFamilyMgr;	class CBeautyBeastManager;	class CCastleMgr;
class CCastleLandPointMgr;	class CMerge;	class CTotemTypeDataSet;	class CQuizManager;	class CQuizDataSet;	class CEmoneyTrace;
class CCastleBuildTypeSet;	class CLuaScript;	class CCastleLevReqSet;	class CMagicFieldMgr;	class CDynaSortMgr;	class CTutorexpManager;
class CPresentExpBall;	class CDataInterim;	class COfficialType;	class CLostItemMgr;	class CStatis;	class CCounterMgr;	class CPKBonusDataSet;
class CSoulValueLevSet;	class CNewTrainMgr;	class CVirtualTime;	class CAdNpcSet;	class CIPAddrSet;	class CSquareDealSub;	class CSusPunishSet;
class CSusPunishTypeSet;	class CSuspicionMgr;	class CPkItemDataSet;	class CPKItemDataDetail;	class CPKItemMgr;	class CVarDataSet;	class CStrChecker;
#include "EudemonGradeDataSet.h"
#include "EudemonRbnTypeSet.h"
#include "GeneratorDataSet.h"
#include "TalentGainSet.h"
#include "TalentTypeSet.h"
#include "BonusPointTypeSet.h"
#include "EudExchgData.h"
#include "CollectRuleSet.h"
extern int g_timerTrigger[3];
class IIntraMsg
{
public:

	virtual bool	SendClientMsg		(SOCKET_ID idSocket, CNetMsg* pMsg)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendNpcMsg			(OBJID idNpc, CNetMsg* pMsg)							PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendClientMsgList	(void* pInfo)											PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendAllClientMsg	(void* pInfo)											PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendBroadcastMsg	(CNetMsg* pNetMsg)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	TransmitMsg			(CNetMsg* pNetMsg, SOCKET_ID idSocket, OBJID idNpc)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg, LPCTSTR szName)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg, OBJID idUser)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	TransmitWorldMsg	(SOCKET_ID idSocket,CNetMsg* pMsg)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetNpcProcessID		(OBJID idNpc, bool bAddNew)								PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendSocketUserInfo	(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendObjInfo			(PROCESS_ID idProcess, OBJID idUser, INFO_ID nInfoMsgID, void* pInfo, int nSize)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	ChangeMapGroup		(PROCESS_ID idProcess, OBJID idUser, OBJID idMap, int nPosX, int nPosY)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	PrintText			(LPCTSTR szText)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	CloseSocket			(SOCKET_ID idSocket, DWORD nType, const char* pszDesc)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendCloseKernel		(int nPort, SOCKET_ID idSocket, int nReason, const char* pszText)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	CloseMapGroup		(SOCKET_ID idGmSocket)									PURE_VIRTUAL_FUNCTION_0
	virtual bool	ChangeTeam			(int nAction, OBJID idTeam, OBJID idUser, int nData=0)				PURE_VIRTUAL_FUNCTION_0
	virtual void	RemoteCall			(REMOTE_CALL0* pInfo,bool bSendToLocal=false)									PURE_VIRTUAL_FUNCTION
	virtual void	LevelUp				(OBJID idUser, int nLevel)								PURE_VIRTUAL_FUNCTION
	virtual void	QueryFee			(OBJID idAccount, int nType)							PURE_VIRTUAL_FUNCTION
	virtual void	ModifyNpc			(OBJID idNpc, LPCTSTR szField, LPCTSTR szData)			PURE_VIRTUAL_FUNCTION
	virtual void	DelTransNpc			(OBJID idMaster, bool bBroadcast=true)					PURE_VIRTUAL_FUNCTION
	virtual void	ChangeCode			(SOCKET_ID idSocket, DWORD dwCode)						PURE_VIRTUAL_FUNCTION
	virtual void	SendRpc				(const CEventPack& pPack)								PURE_VIRTUAL_FUNCTION
	virtual void	LoginBan			(OBJID idAccount, int nSecs)							PURE_VIRTUAL_FUNCTION
	virtual void	UserCreated			(OBJID idUser)											PURE_VIRTUAL_FUNCTION
};

class IDataDefault
{
public:
	virtual IRecordset*		GetMagicData()													PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetUserWeaponSkill()											PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetGameItemData()												PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetUserData()													PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetGameMapData()												PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetSynData()													PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetSynAttrData()												PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetPetData()													PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetDynaNpc()													PURE_VIRTUAL_FUNCTION_0
	virtual IRecordset*		GetDynaMap()													PURE_VIRTUAL_FUNCTION_0
};
class ISynMessage
{
public:
	virtual bool	CreateSyndicate		(const CreateSyndicateInfo* pInfo)					PURE_VIRTUAL_FUNCTION_0
	virtual bool	DestroySyndicate	(OBJID idSyn, OBJID idTarget = ID_NONE)				PURE_VIRTUAL_FUNCTION_0
	virtual bool	CombineSyndicate	(OBJID idSyn, OBJID idTarget)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	ChangeSyndicate		(const SynFuncInfo0* pFuncInfo)						PURE_VIRTUAL_FUNCTION_0
	virtual void	SetMapSynID			(OBJID idMap, OBJID idSyn)							PURE_VIRTUAL_FUNCTION
};

class ISocket;
class IDatabase;
class IMessagePort;
class CMapGroup : IIntraMsg, IDataDefault, ISynMessage
{
public:
	CMapGroup();
	virtual ~CMapGroup() {}
	PROCESS_ID		GetID() { return m_idProcess; }
	int		GetMapGroup()	{ return m_idProcess-MSGPORT_MAPGROUP_FIRST; }

	bool	Create(PROCESS_ID idProcess, ISocket* pSocket, IDatabase* pDb, I_MemDb* pMemDb, IMessagePort* pMsgPort);
	void	Destroy();
	void	OnTimer(time_t tCurr);
	bool	Startup();
	void	ProcessEvent(void);
	int				GetMapGroupAmount();
	IRoleManager*	GetRoleManager()	{ ASSERT(m_pRoleManager); return m_pRoleManager; }
	IUserManager*	GetUserManager()	{ ASSERT(m_pUserManager); return m_pUserManager; }
	INpcManager*	GetNpcManager()		{ ASSERT(m_pNpcManager); return m_pNpcManager; }
	IDatabase*		GetDatabase()		{ ASSERT(m_pDb); return m_pDb; }
	CSynManager*	GetSynManager()		{ ASSERT(m_pSynManager); return m_pSynManager; }
	IIntraMsg*		QueryIntraMsg()		{ return (IIntraMsg*)this; }
	IDataDefault*	QueryDataDefault()	{ return (IDataDefault*)this; }
	ISynMessage*	QuerySynMessage()	{ return (ISynMessage*)this; }
	CLeaveWord*		GetLeaveWord()		{ ASSERT(m_pLeaveWord); return m_pLeaveWord; }
	CGameAction*	GetGameAction()		{ ASSERT(m_pGameAction); return m_pGameAction; }
	CMercenaryTask*	GetMercenaryTask()	{ ASSERT(m_pMercenaryTask); return m_pMercenaryTask; }
	IMessagePort*	QueryMsgPort()		{ CHECKF(m_pMsgPort); return m_pMsgPort; }
    CAnnounce*      GetAnnounce()          { CHECKF(m_pAnnounce);return m_pAnnounce;}
	CAdvertManager*		GetAdvertManager()		{ CHECKF(m_pAdvertManager); return m_pAdvertManager; }
	CBout*				GetBout()				{ CHECKF(m_pBout); return m_pBout; }
	CPKGameMgr*			GetPKGameMgr()			{ CHECKF(m_pPKGameMgr); return m_pPKGameMgr; }
	CFamilyFightMgr*	GetFamilyFightMgr()		{ CHECKF(m_pFamilyFightMgr); return m_pFamilyFightMgr; }
	CDonationDynaSortMgr*	GetDonationSortMgr()	{ CHECKF(m_pDonationSortMgr); return m_pDonationSortMgr; }
	COnlineEudemonMgr*	GetOnlineEudemonMgr()	{ CHECKF(m_pOnlineEudemonMgr); return m_pOnlineEudemonMgr; }
	CRemoteBoothMgr*	GetRemoteBoothMgr()		{ CHECKF(m_pRemoteBoothMgr); return m_pRemoteBoothMgr; }
	CBoothMgr*			GetBoothMgr()			{ CHECKF(m_pBoothMgr); return m_pBoothMgr; }
	CSynWarMgr*			GetSynWarMgr()			{ CHECKF(m_pSynWarMgr); return m_pSynWarMgr; }

protected:

	virtual bool	SendClientMsg		(SOCKET_ID idSocket, CNetMsg* pMsg);
	virtual bool	SendNpcMsg			(OBJID idNpc, CNetMsg* pMsg);
	virtual bool	SendClientMsgList	(void* pInfo);
	virtual bool	SendAllClientMsg	(void* pInfo);
	virtual bool	SendBroadcastMsg	(CNetMsg* pNetMsg);
	virtual bool	TransmitMsg			(CNetMsg* pNetMsg, SOCKET_ID idSocket, OBJID idNpc);
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg);
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg, LPCTSTR szName);
	virtual bool	TransmitWorldMsg	(CNetMsg* pNetMsg, OBJID idUser);
	virtual bool	TransmitWorldMsg	(SOCKET_ID idSocket,CNetMsg* pMsg);

	virtual bool	SendSocketUserInfo	(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo);
	virtual bool	SendObjInfo			(PROCESS_ID idProcess, OBJID idUser, INFO_ID nInfoMsgID, void* pInfo, int nSize);
	virtual bool	SetNpcProcessID		(OBJID idNpc, bool bAddNew);
	virtual bool	ChangeMapGroup		(PROCESS_ID idProcess, OBJID idUser, OBJID idMap, int nPosX, int nPosY);
	virtual bool	PrintText			(LPCTSTR szText);
	virtual bool	CloseSocket			(SOCKET_ID idSocket, DWORD nType, const char* pszDesc);
	virtual bool	SendCloseKernel		(int nPort, SOCKET_ID idSocket, int nReason, const char* pszText);
	virtual bool	CloseMapGroup		(SOCKET_ID idGmSocket);
	virtual bool	ChangeTeam			(int nAction, OBJID idTeam, OBJID idUser, int nData);
	virtual void	RemoteCall			(REMOTE_CALL0* pInfo,bool bSendToLocal=false);
	virtual void	LevelUp				(OBJID idUser, int nLevel);
	virtual void	QueryFee			(OBJID idAccount, int nType);
	virtual void	ModifyNpc			(OBJID idNpc, LPCTSTR szField, LPCTSTR szData);
	virtual void	DelTransNpc			(OBJID idMaster, bool bBroadcast=true);
	virtual void	ChangeCode			(SOCKET_ID idSocket, DWORD dwCode);
	virtual void	SendRpc				(const CEventPack& pPack);
	virtual void	LoginBan			(OBJID idAccount, int nSecs);
	virtual void	UserCreated			(OBJID idUser);

protected:
	CTimeOut		m_tmEvent;
	CTimeOut		m_tmHourly;
	PROCESS_ID		m_idProcess;
	ISocket*		m_pSocket;
	IDatabase*		m_pDb;
	IMessagePort*	m_pMsgPort;
	IRoleManager*		m_pRoleManager;
	IUserManager*		m_pUserManager;
	INpcManager*		m_pNpcManager;
	CSynManager*		m_pSynManager;
	CLeaveWord*			m_pLeaveWord;
	CGameAction*		m_pGameAction;
	CMercenaryTask*		m_pMercenaryTask;
	CAnnounce*			m_pAnnounce;
	CMessagePublish*	m_pMessagePublish;
	CAdvertManager*		m_pAdvertManager;
	CBout*				m_pBout;
	CPKGameMgr*			m_pPKGameMgr;
	CFamilyFightMgr*	m_pFamilyFightMgr;
	CDonationDynaSortMgr*	m_pDonationSortMgr;
	COnlineEudemonMgr*	m_pOnlineEudemonMgr;
	CRemoteBoothMgr*	m_pRemoteBoothMgr;
	CBoothMgr*			m_pBoothMgr;
	CSynWarMgr*			m_pSynWarMgr;

	IRecordset*		GetMagicData()			{ ASSERT(m_pMagicDataDefault); return m_pMagicDataDefault; }
	IRecordset*		GetUserWeaponSkill()	{ ASSERT(m_pUserWeaponSkillDefault); return m_pUserWeaponSkillDefault; }
	IRecordset*		GetGameItemData()		{ ASSERT(m_pGameItemDataDefault); return m_pGameItemDataDefault; }
	IRecordset*		GetUserData()			{ ASSERT(m_pUserDataDefault); return m_pUserDataDefault; }
	IRecordset*		GetGameMapData()		{ ASSERT(m_pGameMapDataDefault); return m_pGameMapDataDefault; }
	IRecordset*		GetSynData()			{ ASSERT(m_pSynDataDefault); return m_pSynDataDefault; }
	IRecordset*		GetSynAttrData()		{ ASSERT(m_pSynAttrDataDefault); return m_pSynAttrDataDefault; }
	IRecordset*		GetPetData()			{ ASSERT(m_pPetDataDefault); return m_pPetDataDefault; }
	IRecordset*		GetDynaNpc()			{ ASSERT(m_pDynaNpcDataDefault); return m_pDynaNpcDataDefault; }
	IRecordset*		GetDynaMap()			{ ASSERT(m_pDynaMapDataDefault); return m_pDynaMapDataDefault; }
protected:
	IRecordset*			m_pMagicDataDefault;
	IRecordset*			m_pUserWeaponSkillDefault;
	IRecordset*			m_pGameItemDataDefault;
	IRecordset*			m_pUserDataDefault;
	IRecordset*			m_pGameMapDataDefault;
	IRecordset*			m_pSynDataDefault;
	IRecordset*			m_pSynAttrDataDefault;
	IRecordset*			m_pPetDataDefault;
	IRecordset*			m_pDynaNpcDataDefault;
	IRecordset*			m_pDynaMapDataDefault;
	IRecordset*			m_pEudemonDataDefault;
protected:
	virtual bool	CreateSyndicate		(const CreateSyndicateInfo* pInfo);
	virtual bool	DestroySyndicate	(OBJID idSyn, OBJID idTarget = ID_NONE);
	virtual bool	CombineSyndicate	(OBJID idSyn, OBJID idTarget);
	virtual bool	ChangeSyndicate		(const SynFuncInfo0* pFuncInfo);
	virtual void	SetMapSynID			(OBJID idMap, OBJID idSyn);

public:
	static void	AddMapGroup(PROCESS_ID idProcess) 
			{ if(idProcess>=m_setMapGroup.size())m_setMapGroup.resize(idProcess+1); }
	static int	IsValidMapGroupProcessID(PROCESS_ID idProcess)
			{ return idProcess >= MSGPORT_MAPGROUP_FIRST && idProcess < m_setMapGroup.size(); }
	static BOOL	CheckTime(const DWORD dwType, const char* pszParam);
private:
	typedef	vector<CMapGroup>	MAPGROUP_SET;
	static MAPGROUP_SET		m_setMapGroup;
	friend CMapGroup*	MapGroup(PROCESS_ID idProcess);

public:

};

#define		PID	m_idProcess
extern CMapGroup*	MapGroup(PROCESS_ID idProcess);
inline CMapGroup*	MapGroup(PROCESS_ID idProcess){ CHECKF(CMapGroup::IsValidMapGroupProcessID(idProcess)); return &CMapGroup::m_setMapGroup[idProcess]; }

#define	GameDataDefault()	(::MapGroup(PID)->QueryDataDefault())
inline IDatabase*		_Database(PROCESS_ID PID)			{ return ::MapGroup(PID)->GetDatabase(); }
#define MercenaryTask()		(::MapGroup(PID)->GetMercenaryTask())
#define	NpcManager()		(::MapGroup(PID)->GetNpcManager())
inline CLeaveWord*		LeaveWord()				{ extern CLeaveWord* g_pLeaveWord; CHECKF(g_pLeaveWord); return g_pLeaveWord; }
inline IDatabase*		Database()				{ extern IDatabase* g_pDb; return g_pDb; }
inline IUserManager*	UserManager()			{ extern IUserManager* g_pUserManager; return g_pUserManager; }
inline class IMapManager*	MapManager()			{ extern class IMapManager* g_pMapManager; return g_pMapManager; }
inline CGameAction*		GameAction()			{ extern CGameAction* g_pGameAction; return g_pGameAction; }
inline class IRoleManager*	RoleManager()			{ extern class IRoleManager* g_pRoleManager; return g_pRoleManager; }
inline CSynManager*		SynManager()			{ extern CSynManager* g_pSynManager; return g_pSynManager; }
inline OBJID			GetServerID()			{ extern DWORD	g_dwServerID; return g_dwServerID; }
inline CMessagePublish*	MessagePublish()		{ extern CMessagePublish* g_pMessagePublish; return g_pMessagePublish; }
void				SetAdWatchUser(class CUser* pUser);
inline CItemType*		ItemType()				{ extern CItemType* g_pItemType; CHECKF(g_pItemType); return g_pItemType; }
inline CAuthCoder*		AuthCoder()				{ extern CAuthCoder* g_pAuthCoder; CHECKF(g_pAuthCoder); return g_pAuthCoder; }
inline CDropRuleMap*	DropRuleMap()			{ extern CDropRuleMap* g_pDropRuleMap; CHECKF(g_pDropRuleMap); return g_pDropRuleMap; }

inline ITaskSet*		TaskSet()				{ extern ITaskSet* g_setTask; CHECKF(g_setTask); return g_setTask; }
inline IActionSet*		ActionSet()				{ extern IActionSet* g_setAction; CHECKF(g_setAction); return g_setAction; }
inline IAddPointSet*	AddPointSet()			{ extern IAddPointSet* g_setAddPoint; CHECKF(g_setAddPoint); return g_setAddPoint; }
inline IMagicTypeSet*	MagicTypeSet()			{ extern IMagicTypeSet* g_setMagicType; CHECKF(g_setMagicType); return g_setMagicType; }
inline IMagicTypeSet*	AutoMagicTypeSet()		{ extern IMagicTypeSet* g_setAutoMagicType; CHECKF(g_setAutoMagicType); return g_setAutoMagicType; }
inline IMagicTrackSet*	MagicTrackSet()			{ extern IMagicTrackSet* g_setMagicTrack; CHECKF(g_setMagicTrack); return g_setMagicTrack; }
inline ITrapTypeSet*	TrapTypeSet()			{ extern ITrapTypeSet* g_setTrapType; CHECKF(g_setTrapType); return g_setTrapType; }
inline IMonsterTypeSet*	MonsterType()			{ extern IMonsterTypeSet* g_setMonsterType; CHECKF(g_setMonsterType); return g_setMonsterType; }
inline IRebirthSet*		RebirthSet()			{ extern IRebirthSet* g_setRebirth; CHECKF(g_setRebirth); return g_setRebirth; }
inline CItemAddition*	ItemAddition()			{ extern CItemAddition* g_pItemAddition; CHECKF(g_pItemAddition); return g_pItemAddition; }
inline CConfigSet*	ConfigSet()		{ extern CConfigSet* g_pConfigSet; CHECKF(g_pConfigSet); return g_pConfigSet; }
inline CLevExpSet*	LevExpSet()		{ extern CLevExpSet* g_pLevExpSet; CHECKF(g_pLevExpSet); return g_pLevExpSet; }
inline CLotteryDataSet*	LotteryDataSet()		{ extern CLotteryDataSet* g_pLotteryDataSet; CHECKF(g_pLotteryDataSet); return g_pLotteryDataSet; }
inline CEudAuxRbnRqrDataSet*	EudAuxRbnRqrDataSet()		{ extern CEudAuxRbnRqrDataSet* g_pEudAuxRbnRqrDataSet; CHECKF(g_pEudAuxRbnRqrDataSet); return g_pEudAuxRbnRqrDataSet; }
inline CShopPriceDataSet*	ShopPriceDataSet()		{ extern CShopPriceDataSet* g_pShopPriceDataSet; CHECKF(g_pShopPriceDataSet); return g_pShopPriceDataSet; }
inline CBusinessBankDataSet*	BusinessBankDataSet()		{ extern CBusinessBankDataSet* g_pBusinessBankDataSet; CHECKF(g_pBusinessBankDataSet); return g_pBusinessBankDataSet; }
inline CBusinessDataSet*	BusinessDataSet()		{ extern CBusinessDataSet* g_pBusinessDataSet; CHECKF(g_pBusinessDataSet); return g_pBusinessDataSet; }
inline CDropRuleDataSet*	DropRuleDataSet()		{ extern CDropRuleDataSet* g_pDropRuleDataSet; CHECKF(g_pDropRuleDataSet); return g_pDropRuleDataSet; }
inline IEudemonGradeDataSet*	EudemonGradeDataSet()		{ extern IEudemonGradeDataSet* g_pEudemonGradeDataSet; CHECKF(g_pEudemonGradeDataSet); return g_pEudemonGradeDataSet; }
inline CEudemonRbnRqrSet*	EudemonRbnRqrSet()		{ extern CEudemonRbnRqrSet* g_pEudemonRbnRqrSet; CHECKF(g_pEudemonRbnRqrSet); return g_pEudemonRbnRqrSet; }
inline IEudemonRbnTypeSet*	EudemonRbnTypeSet()		{ extern IEudemonRbnTypeSet* g_pEudemonRbnTypeSet; CHECKF(g_pEudemonRbnTypeSet); return g_pEudemonRbnTypeSet; }
inline CDisdainDataSet*	DisdainDataSet()		{ extern CDisdainDataSet* g_pDisdainDataSet; CHECKF(g_pDisdainDataSet); return g_pDisdainDataSet; }
inline IGeneratorDataSet*	GeneratorDataSet()		{ extern IGeneratorDataSet* g_pGeneratorDataSet; CHECKF(g_pGeneratorDataSet); return g_pGeneratorDataSet; }
inline CTalentGainSet*	TalentGainSet()		{ extern CTalentGainSet* g_pTalentGainSet; CHECKF(g_pTalentGainSet); return g_pTalentGainSet; }
inline ITalentTypeSet*	TalentTypeSet()		{ extern ITalentTypeSet* g_pTalentTypeSet; CHECKF(g_pTalentTypeSet); return g_pTalentTypeSet; }
inline CBonusPointTypeSet*	BonusPointTypeSet()		{ extern CBonusPointTypeSet* g_pBonusPointTypeSet; CHECKF(g_pBonusPointTypeSet); return g_pBonusPointTypeSet; }
inline CEudemonPrizeSet*	EudemonPrizeSet()		{ extern CEudemonPrizeSet* g_pEudemonPrizeSet; CHECKF(g_pEudemonPrizeSet); return g_pEudemonPrizeSet; }
inline CEudExchgDataSet*	EudExchgDataSet()		{ extern CEudExchgDataSet* g_pEudExchgDataSet; CHECKF(g_pEudExchgDataSet); return g_pEudExchgDataSet; }
inline CEudDmgDataSet*	EudDmgDataSet()		{ extern CEudDmgDataSet* g_pEudDmgDataSet; CHECKF(g_pEudDmgDataSet); return g_pEudDmgDataSet; }
inline CBattleLimitSet*	BattleLimitSet()		{ extern CBattleLimitSet* g_pBattleLimitSet; CHECKF(g_pBattleLimitSet); return g_pBattleLimitSet; }
inline CTutorTypeSet*	TutorTypeSet()		{ extern CTutorTypeSet* g_pTutorTypeSet; CHECKF(g_pTutorTypeSet); return g_pTutorTypeSet; }
inline CStudentTypeSet*	StudentTypeSet()		{ extern CStudentTypeSet* g_pStudentTypeSet; CHECKF(g_pStudentTypeSet); return g_pStudentTypeSet; }
inline CCharmSortMgr*	CharmSortMgr()		{ extern CCharmSortMgr* g_pCharmSortMgr; CHECKF(g_pCharmSortMgr); return g_pCharmSortMgr; }
inline CSkillType*	SkillType()		{ extern CSkillType* g_pSkillType; CHECKF(g_pSkillType); return g_pSkillType; }		inline CSkillType*	SkillTypeSet()	{ return SkillType(); }
inline CCollectRuleSet*	CollectRuleSet()		{ extern CCollectRuleSet* g_pCollectRuleSet; CHECKF(g_pCollectRuleSet); return g_pCollectRuleSet; }
inline CBegTradeMgr*	BegTradeMgr()		{ extern CBegTradeMgr* g_pBegTradeMgr; CHECKF(g_pBegTradeMgr); return g_pBegTradeMgr; }		inline CBegTradeMgr*	BegTradeManager()	{ return BegTradeMgr(); }
inline CFamilyMgr*	FamilyMgr()		{ extern CFamilyMgr* g_pFamilyMgr; CHECKF(g_pFamilyMgr); return g_pFamilyMgr; }
inline CBeautyBeastManager*	BeautyBeastMgr()		{ extern CBeautyBeastManager* g_pBeautyBeastMgr; CHECKF(g_pBeautyBeastMgr); return g_pBeautyBeastMgr; }
inline CCastleMgr*	CastleMgr()		{ extern CCastleMgr* g_pCastleMgr; CHECKF(g_pCastleMgr); return g_pCastleMgr; }
inline CCastleLandPointMgr*	CastleLandPointMgr()		{ extern CCastleLandPointMgr* g_pCastleLandPointMgr; CHECKF(g_pCastleLandPointMgr); return g_pCastleLandPointMgr; }
inline CMerge*	Merge()		{ extern CMerge* g_pMerge; CHECKF(g_pMerge); return g_pMerge; }
inline CTotemTypeDataSet*	TotemTypeDataSet()		{ extern CTotemTypeDataSet* g_pTotemTypeDataSet; CHECKF(g_pTotemTypeDataSet); return g_pTotemTypeDataSet; }
inline CQuizManager*	QuizManager()		{ extern CQuizManager* g_pQuizManager; CHECKF(g_pQuizManager); return g_pQuizManager; }
inline CQuizDataSet*	QuizDataSet()		{ extern CQuizDataSet* g_pQuizDataSet; CHECKF(g_pQuizDataSet); return g_pQuizDataSet; }
inline CEmoneyTrace*	EmoneyTrace()		{ extern CEmoneyTrace* g_pEmoneyTrace; CHECKF(g_pEmoneyTrace); return g_pEmoneyTrace; }
inline CCastleBuildTypeSet*	CastleBuildTypeSet()		{ extern CCastleBuildTypeSet* g_pCastleBuildTypeSet; CHECKF(g_pCastleBuildTypeSet); return g_pCastleBuildTypeSet; }
inline CLuaScript*	LuaScript()		{ extern CLuaScript* g_pLuaScript; CHECKF(g_pLuaScript); return g_pLuaScript; }
inline CCastleLevReqSet*	CastleLevReqSet()		{ extern CCastleLevReqSet* g_pCastleLevReqSet; CHECKF(g_pCastleLevReqSet); return g_pCastleLevReqSet; }
inline CMagicFieldMgr*	MgcFieldMgr()		{ extern CMagicFieldMgr* g_pMgcFieldMgr; CHECKF(g_pMgcFieldMgr); return g_pMgcFieldMgr; }
inline CDynaSortMgr*	DynaSortMgr()		{ extern CDynaSortMgr* g_pDynaSortMgr; CHECKF(g_pDynaSortMgr); return g_pDynaSortMgr; }
inline CTutorexpManager*	TutorexpManager()		{ extern CTutorexpManager* g_pTutorexpManager; CHECKF(g_pTutorexpManager); return g_pTutorexpManager; }
inline CPresentExpBall*	PresentExpBall()		{ extern CPresentExpBall* g_pPresentExpBall; CHECKF(g_pPresentExpBall); return g_pPresentExpBall; }
inline CDataInterim*	DataInterim()		{ extern CDataInterim* g_pDataInterim; CHECKF(g_pDataInterim); return g_pDataInterim; }
inline COfficialType*	OfficialType()		{ extern COfficialType* g_pOfficialType; CHECKF(g_pOfficialType); return g_pOfficialType; }
inline CLostItemMgr*	LostItemMgr()		{ extern CLostItemMgr* g_pLostItemMgr; CHECKF(g_pLostItemMgr); return g_pLostItemMgr; }
class CStatis { public: DWORD m_dwPart1; DWORD m_dwPart2; DWORD m_dwPart11; };	inline CStatis*	Statis()		{ extern CStatis* g_pStatis; CHECKF(g_pStatis); return g_pStatis; }
inline CCounterMgr*	CounterMgr()		{ extern CCounterMgr* g_pCounterMgr; CHECKF(g_pCounterMgr); return g_pCounterMgr; }
inline CPKBonusDataSet*	PKBonusDataSet()		{ extern CPKBonusDataSet* g_pPKBonusDataSet; CHECKF(g_pPKBonusDataSet); return g_pPKBonusDataSet; }
inline CSoulValueLevSet*	SoulValueLevSet()		{ extern CSoulValueLevSet* g_pSoulValueLevSet; CHECKF(g_pSoulValueLevSet); return g_pSoulValueLevSet; }
inline CNewTrainMgr*	NewTrainMgr()		{ extern CNewTrainMgr* g_pNewTrainMgr; CHECKF(g_pNewTrainMgr); return g_pNewTrainMgr; }
inline CVirtualTime*	VirtualTime()		{ extern CVirtualTime* g_pVirtualTime; CHECKF(g_pVirtualTime); return g_pVirtualTime; }
inline CAdNpcSet*	AdNpcSet()		{ extern CAdNpcSet* g_pAdNpcSet; CHECKF(g_pAdNpcSet); return g_pAdNpcSet; }
inline CIPAddrSet*	IPAddrSet()		{ extern CIPAddrSet* g_pIPAddrSet; CHECKF(g_pIPAddrSet); return g_pIPAddrSet; }
inline CSquareDealSub*	SquareDealSub()		{ extern CSquareDealSub* g_pSquareDealSub; CHECKF(g_pSquareDealSub); return g_pSquareDealSub; }
inline CSusPunishSet*	SusPunishSet()		{ extern CSusPunishSet* g_pSusPunishSet; CHECKF(g_pSusPunishSet); return g_pSusPunishSet; }
inline CSusPunishTypeSet*	SusPunishTypeSet()		{ extern CSusPunishTypeSet* g_pSusPunishTypeSet; CHECKF(g_pSusPunishTypeSet); return g_pSusPunishTypeSet; }
inline CSuspicionMgr*	SuspicionMgr()		{ extern CSuspicionMgr* g_pSuspicionMgr; CHECKF(g_pSuspicionMgr); return g_pSuspicionMgr; }
inline CPkItemDataSet*	PkItemDataSet()		{ extern CPkItemDataSet* g_pPkItemDataSet; CHECKF(g_pPkItemDataSet); return g_pPkItemDataSet; }
inline CPKItemDataDetail*	PKItemDataDetail()		{ extern CPKItemDataDetail* g_pPKItemDataDetail; CHECKF(g_pPKItemDataDetail); return g_pPKItemDataDetail; }
inline CPKItemMgr*	PKItemMgr()		{ extern CPKItemMgr* g_pPKItemMgr; CHECKF(g_pPKItemMgr); return g_pPKItemMgr; }
inline CVarDataSet*	VarDataSet()		{ extern CVarDataSet* g_pVarDataSet; CHECKF(g_pVarDataSet); return g_pVarDataSet; }
inline CStrChecker*	StrChecker()		{ extern CStrChecker* g_pStrChecker; CHECKF(g_pStrChecker); return g_pStrChecker; }

#define	g_db			(*Database())
#define	g_UserManager	(*UserManager())

#endif
