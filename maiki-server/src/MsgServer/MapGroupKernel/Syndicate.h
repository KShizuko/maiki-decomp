#if !defined(AFX_SYNDICATE_H__78C1D98F_7DA8_482D_9819_22AD24402CB6__INCLUDED_)
#define AFX_SYNDICATE_H__78C1D98F_7DA8_482D_9819_22AD24402CB6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "NetWorkDef.h"
#include "protocol.h"
#include "GameData.h"
#include "GameObj.h"
#include <vector>
using namespace std;

const int	SYN_MONEY_BASELINE		= 0;

enum {
		SYNFUNC_DEMISE=1,
		SYNFUNC_SETTENET,
		SYNFUNC_SETLEADERTITLE,
		SYNFUNC_SETMEMBERTITLE,
		SYNFUNC_ADDDATA,
		SYNFUNC_SETDATA,
		SYNFUNC_PRESENT,
		SYNFUNC_ADD_MEMBER,
		SYNFUNC_DEL_MEMBER,
		SYNFUNC_UP_LEVEL,
		SYNFUNC_SETSYNNAME, SYNFUNC_SETMEMBERRANK, SYNFUNC_GAINBADGE,
};

const int	MAX_SYNENEMYSIZE		= 5;
const int	MAX_SYNALLYSIZE			= 5;
enum SYNDATA{
		SYNDATA_ID=0,

		SYNDATA_NAME=1,
		SYNDATA_TENET,
		SYNDATA_ANNOUNCE,
		SYNDATA_MEMBERTITLE,
		SYNDATA_LEADERID,
		SYNDATA_LEADERNAME,
		SYNDATA_MONEY,
		SYNDATA_FEALTY,
		SYNDATA_DEL_FLAG,
		SYNDATA_AMOUNT,
		SYNDATA_ENEMY0,
		SYNDATA_ENEMY1,
		SYNDATA_ENEMY2,
		SYNDATA_ENEMY3,
		SYNDATA_ENEMY4,
		SYNDATA_ALLY0,
		SYNDATA_ALLY1,
		SYNDATA_ALLY2,
		SYNDATA_ALLY3,
		SYNDATA_ALLY4,
		SYNDATA_RANK,
		SYNDATA_SAINT,
		SYNDATA_MANTLE_FALG,
		SYNDATA_DISMISS_TIME,
		SYNDATA_REPUTE,
		SYNDATA_PUBLISHTIME,
		SYNDATA_SYMBOL,
		SYNDATA_INDEXCODE,
		SYNDATA_KICKOUTMEMBERTIME1,
		SYNDATA_KICKOUTMEMBERTIME2,
		SYNDATA_KICKOUTMEMBERTIME3,
		SYNDATA_TOTEM_POLE,
		SYNDATA_COACH_USER0,
		SYNDATA_COACH_USER1,
		SYNDATA_COACH_USER2,
		SYNDATA_COACH_USER3,
		SYNDATA_COACH_USER4,
		SYNDATA_COACH_USER5,
		SYNDATA_COACH_USER6,
		SYNDATA_COACH_USER7,
		SYNDATA_COACH_USER8,
		SYNDATA_COACH_DATE,
		SYNDATA_EMONEY,
};
char	szSynTable[];
typedef	CGameData<SYNDATA, szSynTable, szID>	CSynBase;

const int   DISMISSSYN_MONEY_LIMIT  = 100000;
const int	DISMISSSYN_AMOUNT_LIMIT	= 20;
const int   DISMISSSYN_TIME_LIMIT   = 24*60*60;

#include <map>
#include "MyArray.h"
class CTotemGroup;	class CEudemon;	class CUser;	class CMsgName;	const int MEMBERLIST_SIZE = 8;	const int POST_PRO_LOWEST_SIZE = 11;
struct SYNMEMBER_INFO { OBJID idUser; char szName[_MAX_NAMESIZE]; char szMate[_MAX_NAMESIZE]; int nRank; OBJID idAssistant; DWORD dwEmployTime; OBJID idMaster; int nLevel; LPCTSTR GetName() { return szName; } OBJID GetUserID() { return idUser; } int GetRank() { return nRank; } void Create(OBJID idUser, LPCTSTR szName, LPCTSTR szMate, int nRank, OBJID idAssistant, OBJID idMaster, int nLevel, DWORD dwEmployTime); };
struct SYNMEMBER_LOAD { OBJID idUser; char szName[_MAX_NAMESIZE]; int nRank; OBJID idAssistant; OBJID idMaster; int nExploit; int nMoney; int nTrain; int nFlower; int nFlowerW; DWORD dwEmployTime; BYTE ucSex; int nEmoney; };
struct MK_STRLESS { bool operator()(const char* a, const char* b) const { return strcmp(a, b) < 0; } };
class CSynMemberSet { public: bool Add(SYNMEMBER_INFO* pObj); void Del(OBJID idUser); SYNMEMBER_INFO* GetById(OBJID idUser); SYNMEMBER_INFO* GetByName(LPCTSTR szName); SYNMEMBER_INFO* GetByIndex(int nIndex); int GetAmount() { return m_setObj.size(); } protected: typedef std::map<int, SYNMEMBER_INFO*> ID_INDEX; typedef std::map<const char*, SYNMEMBER_INFO*, MK_STRLESS> STR_INDEX; std::vector<SYNMEMBER_INFO*> m_setObj; ID_INDEX m_idIndex; STR_INDEX m_strIndex; };
struct HENCHMAN_INFO { OBJID idMaster; char szName[_MAX_NAMESIZE]; int nLevel; };
class CSynPostDistribute;
class CSynProfferSortMgr;
class ISynModify
{
public:
	virtual bool	Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, OBJID idBackSyn, bool bSave=true)		PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetTenet(LPCTSTR szTenet, bool bSave=true)													PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave=true)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetMemberTitle(int nMemberTitle, bool bSave=true)											PURE_VIRTUAL_FUNCTION_0
	virtual bool	AddData(SYNDATA idx, int nData, bool bSave, bool bSynchro)								PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetData(SYNDATA idx, int nData, bool bSave=true)											PURE_VIRTUAL_FUNCTION_0
	virtual bool	PresentMoney(OBJID idSyn, int nMoney, bool bSave=true)										PURE_VIRTUAL_FUNCTION_0
	virtual bool	SetSynName(LPCTSTR szSynName, bool bSave=true)												PURE_VIRTUAL_FUNCTION_0
	virtual bool	GainBadge(int nData, int nUnused2, int nCost, int nUnused4, LPCTSTR szBadge, bool bSave)	PURE_VIRTUAL_FUNCTION_0
};

class CSyndicate : public CGameObj, ISynModify
{
protected:
	CSyndicate();
	virtual ~CSyndicate();
public:
	static CSyndicate* CreateNew() { ASSERT(!"CSyndicate::CreateNew()"); return NULL; }
	static CSyndicate* CreateNew(PROCESS_ID idProcess)	{ CSyndicate* ptr=new CSyndicate; if(ptr) ptr->m_idProcess=idProcess; return ptr; }
	virtual ULONG	ReleaseByOwner()				{ delete this; return 0; }
	bool	Create(IRecordset* pRes);
	bool	Create(const CreateSyndicateInfo* pInfo);
	ISynModify*		QueryModify()	{ return (ISynModify*)&m_obj; }
	bool			ChangeSyndicate(const SynFuncInfo0* pFuncInfo);

public:
	OBJID	GetID()							{ return m_idSyn; }
	virtual bool	Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, bool bSave);
	bool	DestroySyndicate();
	bool	Init(int nSize = 30);
	void	SaveInfo();
	void	CheckSynRelation();
	bool	IsMember(OBJID idUser);
	bool	AddMember(OBJID idUser, LPCTSTR szName, int nRank, OBJID idAssistant, OBJID idMaster, LPCTSTR szMate, int nLevel, bool bSynchro);
	bool	SetMemberRankRaw(OBJID idUser, int nRank, int nLine);
	bool	AddMemberInfo(OBJID idUser, LPCTSTR szName, int nRank, OBJID idAssistant, OBJID idMaster, LPCTSTR szMate, int nLevel, DWORD dwEmployTime);
	int		GetMemberAmountByRank(int nRank);
	void	ClearAssistantOf(OBJID idAssistant);
	bool	DelMemberByName(LPCTSTR szName, bool bSynchro, bool bDeleteRecord);
	bool	DelMember(OBJID idUser, bool bSynchro, bool bDeleteRecord);
	bool	SetMemberRank(OBJID idUser, int nRank, int nLine, bool bSynchro);
	bool	SetMemberAssistant(OBJID idUser, OBJID idAssistant);	void SetMemberMate(OBJID idUser, LPCTSTR szMate);	void ClrMemberMate(OBJID idUser);	void ClrMemberMateByName(LPCTSTR szName);
	OBJID	GetMemberAssistant(OBJID idUser);
	SYNMEMBER_INFO*	FindMemberByAssistant(OBJID idAssistant);
	bool	SendMemberList(CUser* pUser, int idxLast, bool bOnlineFirst, int nType);
	int		AppendOnlineMember(CMsgName& msg, int idx, int nType);
	int		AppendOfflineMember(CMsgName& msg, int idx, int nCount, int nType);
	void	AddMoney(__int64 i64Add, bool bSave);
	void	SetEmoney(DWORD dwEmoney, bool bSave);
	void	AddEmoney(int nAdd, bool bSave);
	void	BroadcastSynTalk(LPCTSTR szMsg, CUser* pExcludeSender, int nAttribute);
	void	SendSynRelationInfo(CUser* pUser);
	void	SendInfoToClientEx(CUser* pUser);
	CTotemGroup*	QueryTotemGroup()		{ return m_pTotemGroup; }
	CSynMemberSet*	QueryMemberSet()		{ return &m_setMember; }
	bool	CanKickout(int nCount);
	int		GetLevel();
	void	DelMemberRecord(OBJID idUser, bool bDelete);
	bool	UpdateMemberRank(OBJID idUser, int nRank);
	bool	UpdateMemberAssistant(OBJID idUser, OBJID idAssistant);
	bool	UpdateMemberMaster(OBJID idUser, OBJID idMaster);
	bool	ClearHenchmenMaster(OBJID idMaster);
	bool	UpdateMemberEmployTime(OBJID idUser, DWORD dwTime);
	void	UpdateMateAndAssistant(OBJID idAssistant, LPCTSTR szMate, int nRank, bool bSend);
	int		GetLevelTier();
	int		GetPostMaxAmount(int nRank);
	bool	CanAppoint(int nOwnRank, int nTargetRank);
	bool	CanDismiss(int nOwnRank, int nTargetRank);
	bool	CanDo(int nOwnRank, int nTargetRank, int nType);
	int		AddDailyProfferLimited(OBJID idUser, int nData, int nType);
	bool	AddDailyProffer(OBJID idUser, int nData, int nType);
	int		GetDailyProffer(OBJID idUser, int nType);
	void	ClearDailyProffer();
	bool	InitTotemGroup();
	void	RemoveTotemOfUser(OBJID idUser);
	int		GetRankOfBattle(int nAmount);
	int		GetTotemSharePercent(int nRank);
	DWORD	GetTotemShare(int nRank);
	int		GetUserShare(OBJID idUser);
	bool	OpenPole(int nTypeID);
	bool	OpenPoleByUser(CUser* pUser, int nTypeID);
	__int64	GetTotemPole64();
	bool	SetTotemPole64(__int64 i64Pole, bool bUpdate);
	bool	Register(CUser* pUser, OBJID idEudemon);
	bool	Unregister(CUser* pUser, OBJID idEudemon, bool bByOther);
	bool	OnEudemonChange(CEudemon* pEudemon);
	bool	IsEudemonRegistered(CEudemon* pEudemon);
	bool	CheckRegister(CUser* pUser, OBJID idEudemon, bool bQuery);
	bool	CheckRegister(CUser* pUser, CEudemon* pEudemon, bool bQuery);
	void	BattleAdd(CUser* pUser, int nTypeID, int nAdd);
	void	ExpireTotemAdds();
	bool	CanHaveAssistant(int nRank);
	bool	IsOfficialRank(int nRank);
	bool	IsHenchmanRank(int nRank);
	bool	SendProfferSort(CUser* pReceive, int nType, BYTE nPage, bool bSnoop);
	bool	RemoveProffer(OBJID idUser);
	void	ChangeMemberTitle(int nMemberTitle, bool bUpdate, bool bSend);
	bool	SetLeader(OBJID idLeader, LPCTSTR szName, bool bUpdate);
	void	SynchroMember(OBJID idUser);
	void	DistributeAtLoad(const std::vector<SYNMEMBER_LOAD>& setLoad);
	static int	GetPostIndex(int nRank, int nSub);
	void	SetPostLowest(OBJID idUser, int nRank, int nValue, int nSub);
	void	SendPostLowest(CUser* pTarget);
	int		GetHenchmanLimit(int nRank);
	bool	IsLeaderRank(int nRank);
	void	AddHenchman(OBJID idHench, int nLevel, LPCTSTR szName, OBJID idMaster);
	void	DelHenchman(OBJID idHench);
	bool	DismissHenchmenOf(OBJID idMaster, bool bSend);
	void	SendSynAttr(OBJID idUser);
	void	RebuildHenchmen();
	void	OnRankChanged(OBJID idUser, int nOldRank, int nNewRank);
	void	ReRankHenchmen(OBJID idMaster, int nRank, bool bSend);
	int		CountHenchmen(OBJID idMaster);
	void	SendHenchmanInfo(CUser* pUser, OBJID idMaster);
	bool	IsSavedRank(int nRank);
	bool	SetRankIfChanged(int nNew, int nOld);
	void	SendSynLevelInfo(CUser* pUser);
	void	SendRankInfo(CUser* pUser);
	void	SendOfficerList(CUser* pUser, int nRank, bool bFlag);
	bool	IsAboveMember(int nRank);
	void	SetOfficerRank(OBJID idUser, int nRank);
	int		GetOfficerCount();
	int		GetProfferRank(int nType, OBJID idUser);
	int		GetCoachLimit();
	int		GetCoachRoom();
	void	AddCoach(CUser* pUser, bool bSend);
	int		GetInt(SYNDATA idx)				{ CHECKF(m_pData); return m_pData->GetInt(idx); }
	LPCTSTR	GetStr(SYNDATA idx)				{ CHECKF(m_pData); return m_pData->GetStr(idx); }
	void	SetInt(SYNDATA idx, int nData, bool bUpdate=false)	{ CHECK(m_pData); m_pData->SetInt(idx, nData); if(bUpdate) m_pData->Update(); }
	__int64	GetInt64(SYNDATA idx)			{ CHECKF(m_pData); return m_pData->GetInt64(idx); }
	void	SetMoney(__int64 i64Money, bool bUpdate)	{ ::SysLogSave("syn_money", "syn_id:%u money:%I64d", GetID(), i64Money); CHECK(m_pData); m_pData->SetInt64(SYNDATA_MONEY, i64Money); if(bUpdate) m_pData->Update(); }
	void	BroadcastSynMsg(CNetMsg* pMsg, CUser* pExcludeSender=NULL);
	void	BroadcastSubSynMsg(SOCKET_ID idSocket, OBJID idNpc, LPCTSTR szMsg, CUser* pExcludeSender=NULL, LPCTSTR pszEmotion=NULL, DWORD dwColor=0xffffff, int nAttribute=_TXTATR_SYNDICATE);
	LPCTSTR	GetFealtyName();
	bool	IsNearSyn(OBJID idSyn);
	CSyndicate*		GetMasterSyn();
	bool	IsFriendly(OBJID idSyn, BOOL bNest=true);
	bool	IsHostile(OBJID idSyn, BOOL bNest=true);
	bool	IsNeutral(OBJID idSyn);
	bool	IsWhiteSynMapOwner();
	bool	IsBlackSynMapOwner();
	int		GetMemberAmount()				{ return m_setMember.GetAmount(); }
	bool    AutoDismissSyn();
protected:
	bool    CheckDismissTime();
	bool    CheckDismissSyn();     
	void	BroadcastLocalSynMsg(CNetMsg* pMsg, CUser* pExcludeSender=NULL);

public:
	void	SendInfoToClient(CUser* pUser);
	void	SetNewSubName(LPCTSTR szName);
	
	bool	ClearAllySyn(CSyndicate* pTargetSyn);
	bool	ClearEnemySyn(CSyndicate* pTargetSyn);

public:
	CAutoLink<CSyndicate>&	QueryLink	()					{ return m_link; }
protected:	OBJID	m_idSyn;
	CAutoLink<CSyndicate>	m_link;

public:
	void	AddSynWarScore(OBJID idNpc, int nScore);
	int		GetSynWarScore(OBJID idNpc);
	void	ClearSynWarScore(OBJID idNpc);
protected:
	struct	SynWarInfo{
		OBJID	idNpc;
		int		nScore;
	};
	typedef	vector<SynWarInfo>	SYNWAR_SET;
	SYNWAR_SET		m_setSynWarScore;
public:
	virtual bool	AddData(SYNDATA idx, int nData, bool bSave, bool bSynchro);
	virtual bool	Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, OBJID idBackSyn, bool bSave)	{ ASSERT(!"not support"); return false; }
	virtual bool	SetTenet(LPCTSTR szTenet, bool bSave);
	virtual bool	SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave);
	virtual bool	SetMemberTitle(int nMemberTitle, bool bSave);
	virtual bool	SetData(SYNDATA idx, int nData, bool bSave);
	virtual bool	PresentMoney(OBJID idSyn, int nMoney, bool bSave);
	virtual bool	SetSynName(LPCTSTR szSynName, bool bSave);
	virtual bool	GainBadge(int nData, int nUnused2, int nCost, int nUnused4, LPCTSTR szBadge, bool bSave);
public:
	int GetMoney();

private:
	CSynBase*	m_pData;

protected:
	PROCESS_ID		m_idProcess;
	MYHEAP_DECLARATION(s_heap)
protected:
	class	XSynModify : public ISynModify
	{
	public:
		virtual bool	Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, OBJID idBackSyn, bool bSave);
		virtual bool	SetTenet(LPCTSTR szTenet, bool bSave);
		virtual bool	SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave);
		virtual bool	SetMemberTitle(int nMemberTitle, bool bSave);
		virtual bool	AddData(SYNDATA idx, int nData, bool bSave, bool bSynchro);
		virtual bool	SetData(SYNDATA idx, int nData, bool bSave);
		virtual bool	PresentMoney(OBJID idSyn, int nMoney, bool bSave);
		virtual bool	SetSynName(LPCTSTR szSynName, bool bSave);	virtual bool	GainBadge(int nData, int nUnused2, int nCost, int nUnused4, LPCTSTR szBadge, bool bSave);
	protected:
		CSyndicate*		This()		{ return m_pOwner; }
		CSyndicate*		m_pOwner;
		friend class CSyndicate;
	} m_obj;
public:
	void	SynchroInfo(bool bBrief);

	OBJID	GetMasterSynID();
	bool	FallLevel();
	bool	IsFallLevel();
	bool	IsSubSubSyn();
	bool	IsSubSyn();
	int		GetSubSubSynNum();
	OBJID	GetLeaderID()					{ CHECKF(m_pData); return m_pData->GetInt(SYNDATA_LEADERID); }
	int		GetMemberTitle()				{ CHECKF(m_pData); return m_pData->GetInt(SYNDATA_MEMBERTITLE); }
	bool	IfCanCreateSubSubSyn();
	bool	IsMasterSyn()				{ return (GetInt(SYNDATA_FEALTY) == ID_NONE); }
	bool	AllotBonusForMember(CUserPtr pUser,DWORD dwBonus);
	bool	ApplyKickoutMember(CUserPtr pLeader,CUserPtr pTarget);
	int		GetSubSynNum();
	void	ClearCoaches(bool bSend);
	void	SendCoachList(CUser* pUser);
	bool	IsCoach(OBJID idUser);
	CSynPostDistribute*	QuerySynPostDistribute()	{ CHECKF(m_pSynPostDistribute); return m_pSynPostDistribute; }
	CSynProfferSortMgr*	QuerySynProfferSortMgr()	{ CHECKF(m_pSynProfferSortMgr); return m_pSynProfferSortMgr; }
protected:
	typedef	std::map<OBJID, int>			DAILY_SET;
	typedef	std::map<OBJID, HENCHMAN_INFO>	HENCHMAN_SET;
	typedef	std::map<OBJID, int>			OFFICER_SET;
	CSynMemberSet			m_setMember;
	CSynPostDistribute*		m_pSynPostDistribute;
	CTotemGroup*			m_pTotemGroup;
	USHORT					m_usLevelChange;
	DAILY_SET				m_setDailyProffer;
	CSynProfferSortMgr*		m_pSynProfferSortMgr;
	CMyArray<int, POST_PRO_LOWEST_SIZE+1>	m_setPostLowest;
	HENCHMAN_SET			m_setHenchman;
	OFFICER_SET				m_setOfficer;
public:
	friend class CSyndicate::XSynModify;
};

#endif
