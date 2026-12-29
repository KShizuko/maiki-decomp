#if !defined(AFX_TEAM_H__096C275F_D6F9_40F1_8B39_471D69EBA7CC__INCLUDED_)
#define AFX_TEAM_H__096C275F_D6F9_40F1_8B39_471D69EBA7CC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include <windows.h>
#include "Myheap.h"
#include "TimeOut.h"
#include "AutoLinkSet.h"
#include <vector>
#include <algorithm>
using namespace std;

#define		_MAX_TEAMAMOUNT			5
const int	_RANGE_EXPSHARE			= 32;
const int	_RANGE_TEAM_STATUS		= 12;
const int	MAX_TEAM_EXP_TIMES		= 360;
const int	MIN_TEAM_XP_LEVEL		= 0;
const int	MAX_TEAM_XP_LEVEL		= 3;

enum {
	CHANGETEAM_ADD=1,
	CHANGETEAM_DEL,
	CHANGETEAM_DISMISS,
	CHANGETEAM_INFO,
	CHANGETEAM_FLY,		CHANGETEAM_CHGLEADER,		CHANGETEAM_PROMOTELEADER,
};

struct TeamInfoStruct{
	OBJID	id;
	OBJID	idLeader;
	OBJID	setMember[_MAX_TEAMAMOUNT];
	bool	bCloseMoney;
	bool	bCloseItem;		bool	bCloseEudemonAccess;	bool	bCloseEquipAccess;	bool	bCloseAutoInvite;
};

class CNetMsg;	class IRole;	class CUser;	class CEudemon;
#pragma pack(push, 4)

class CTeam
{
public:
	CTeam(PROCESS_ID idProcess);

public:
	static	CTeam*		CreateNew		(PROCESS_ID idProcess, OBJID m_idTeam, OBJID idLeader);
	static	CTeam*		CreateNew		(PROCESS_ID idProcess, TeamInfoStruct* pInfo);
	virtual void	ReleaseByOwner()	{ delete this; }
	virtual void	OnMemberLogout		(OBJID idMember);
	virtual OBJID	GetID()				{ return m_id; }
	virtual void	GetInfo(TeamInfoStruct* pInfo);
	virtual void	Destroy				();

public:
	virtual bool	AddMember			(OBJID idMember, bool bForce);
	virtual bool	DelMember			(OBJID idMember, bool bQuiet);
	virtual bool	Dismiss				(OBJID idLeader);

	virtual void	Open				();
	virtual void	Close				();
	virtual BOOL	IsClosed			()			{ return m_fClosed; }
	virtual void	OpenMoney			();
	virtual void	CloseMoney			();
	virtual BOOL	IsCloseMoney		()			{ return m_bCloseMoney; }
	virtual void	SetCloseMoney		(bool flag)	{ m_bCloseMoney = flag; }
	virtual void	OpenItem			();
	virtual void	CloseItem			();
	virtual BOOL	IsCloseItem			()			{ return m_bCloseItem; }
	virtual void	SetCloseItem		(bool flag)	{ m_bCloseItem = flag; }
	virtual void	OpenGemAccess		();
	virtual void	CloseGemAccess		();
	virtual BOOL	IsCloseGemAccess	()			{ return m_bCloseGemAccess; }
	virtual void	SetCloseGemAccess	(bool flag)	{ m_bCloseGemAccess = flag; }
	virtual void	OpenEudemonAccess	();
	virtual void	CloseEudemonAccess	();
	virtual BOOL	IsCloseEudemonAccess()			{ return m_bCloseEudemonAccess; }
	virtual void	SetCloseEudemonAccess(bool flag)	{ m_bCloseEudemonAccess = flag; }
	virtual void	OpenEquipAccess		();
	virtual void	CloseEquipAccess	();
	virtual BOOL	IsCloseEquipAccess	()			{ return m_bCloseEquipAccess; }
	virtual void	SetCloseEquipAccess	(bool flag)	{ m_bCloseEquipAccess = flag; }
	virtual void	OpenAutoInvite		();
	virtual void	CloseAutoInvite		();
	virtual BOOL	IsCloseAutoInvite	()			{ return m_bCloseAutoInvite; }
	virtual void	SetCloseAutoInvite	(bool flag)	{ m_bCloseAutoInvite = flag; }

	virtual OBJID	GetMemberByIndex	(int nIndex);
	virtual CUser*	GetMember			(int nIndex)	{ return m_setMember.GetObjByIndex(nIndex); }
	virtual int		GetMemberAmount		()				{ return m_setMember.Size(); }

	virtual bool	IsTeamMember		(OBJID idMember);
	virtual bool	IsTeamWithNewbie	(OBJID idKiller, IRole* pTarget);
	virtual bool	IsTeamWithTutor		(OBJID idKiller, IRole* pTarget);

	virtual void	SetLeader			(OBJID idLeader);
	virtual OBJID	GetLeader			()			{ return m_idLeader; }
	virtual void	AttachMemberStatus	(int nStatus, int nPower, int nSecs, int nTimes, OBJID idExclude);
	virtual void	AdjustMemberStatus	(int nOldAmount, int nNewAmount);
	virtual int		ShareDamage			(int nDamage, OBJID idExclude);
	virtual void	BroadcastTeamMsg	(CNetMsg* pMsg, CUser* pSender=NULL);
	virtual void	BroadcastMemberLife	(CUser* pMember, bool bMaxLife=false);
	virtual void	BroadcastMemberMana	(CUser* pMember, bool bMaxMana=false);
	virtual void	BroadcastMemberLev	(CUser* pMember);
	virtual void	BroadcastMemberPos	(CUser* pMember);
	virtual void	BroadcastTeamMsgInLeaderMap	(CNetMsg* pMsg, CUser* pExclude);
	virtual void	BroadcastTeamXPMsg	(CNetMsg* pMsg, CUser* pExclude);
	virtual void	BroadcastTeamXPSysMsg	(LPCTSTR szMsg, CUser* pExclude);
	virtual void	BroadcastTeamSysMsg	(CUser* pExclude, LPCTSTR szFormat, ...);
public:
	virtual void	AddMemberOnly		(OBJID idMember);
	virtual void	DelMemberOnly		(OBJID idMember);
	virtual void	StartTeamXP			(OBJID idUser);
	virtual void	OnTimerTeamXP		(OBJID idLeader);
	virtual void	StopTeamXP			(OBJID idLeader);
	virtual void	SetTeamXPPercent	(OBJID idLeader, int nPercent);
	virtual int		GetTeamXPLevel		()				{ return m_nTeamXPLevel; }
	virtual void	AddTeamXPUseCount	();
	virtual void	ClrTeamXPUseCount	()				{ m_nTeamXPUseCount = 0; }
	virtual int		GetTeamXPUseCount	()				{ return m_nTeamXPUseCount; }
	virtual void	SyncTeamXPInfo		();
	virtual bool	JoinTeamXP			(OBJID idUser);
	virtual void	AddTeamXPMember		(OBJID idUser);
	virtual bool	LeaveTeamXP			(OBJID idUser);
	virtual void	DelTeamXPMember		(OBJID idUser);
	virtual void	ClrTeamXPMember		();
	virtual bool	IsTeamXPMember		(OBJID idUser);
	virtual bool	ShareTeamXPExp		(OBJID idUser, int nExp);
	virtual bool	ShareTeamXPMoney	(OBJID idPicker, int nMoney, bool bSynchro);
	virtual void	SetTeamXPUseLevel	(int nLevel)	{ IF_OK(m_nTeamXPUseLevel>=MIN_TEAM_XP_LEVEL && m_nTeamXPUseLevel<=MAX_TEAM_XP_LEVEL) m_nTeamXPUseLevel = nLevel; }
	virtual int		GetTeamXPUseLevel	()				{ return m_nTeamXPUseLevel; }
	virtual void	TeamXPNormalMemberChangeMap	(OBJID idLeader);
	virtual void	TeamNormalMemberChangeMap	(OBJID idLeader);
	virtual OBJID	GetTeamXPMemberByIndex	(int nIndex);
	virtual void	AddTeamXPKillMonster	(OBJID idLeader);
	virtual void	ClrTeamXPKillMonsterAmount	()			{ m_nTeamXPKillMonsterAmount = 0; }
	virtual int		GetTeamXPKillMonsterAmount	()			{ return m_nTeamXPKillMonsterAmount; }
	virtual DWORD	GetMsgTeamXpStampTimes	()				{ return m_nMsgTeamXpStampTimes; }
	virtual bool	CheckTeamXPMemberPos	(OBJID idUser, int nDir, int nPosX, int nPosY);
	virtual int		GetTeamXPMemberIndex	(OBJID idUser);
	virtual int		GetTeamXPMemberAmount	()				{ return m_TeamShapeSetIdUser.size(); }
	virtual void	TeamXPLevelUp		();
	virtual void	EmptySlot87			();
	virtual DWORD	GetCreateTime		()				{ return m_tCreate; }	DWORD GetTeamCreateTime() { return GetCreateTime(); }
	virtual int		GetProfitShareStatues	();
	virtual void	SendProfitShareStatus	(CUser* pMember);
	virtual void	ChangeLeader		(OBJID idNewLeader);
	virtual void	PromoteLeader		(OBJID idNewLeader);
	virtual void	CopyTeamXPInfo		(CTeam* pTeam);
	virtual int		GetTeamXPNewLevel	()				{ return m_nTeamXPNewLevel; }
	virtual void	SetTeamXPNewLevel	(int nLevel)	{ m_nTeamXPNewLevel = nLevel; }
	virtual void	SetTeamXPLevel		(int nLevel)	{ m_nTeamXPLevel = nLevel; }
	virtual int		QueryTeamXPUseCount	()				{ return m_nTeamXPUseCount; }
	virtual void	SetTeamXPUseCount	(int nCount)	{ m_nTeamXPUseCount = nCount; }
	virtual void	SetTeamXPKillMonsterAmount	(int nAmount)	{ m_nTeamXPKillMonsterAmount = nAmount; }
	virtual void	SetMsgTeamXpStampTimes	(DWORD dwStamp)	{ m_nMsgTeamXpStampTimes = dwStamp; }
	virtual void	JoinShareXp			(OBJID idUser);
	virtual void	EndShareXp			(OBJID idUser);
	virtual void	IncPersonXpVal		();
	virtual void	AwardXpShareExp		(IRole* pAtker, IRole* pTarget, int nExp);
	virtual void	AwardXpShareKill	(IRole* pAtker, IRole* pTarget, CUser* pUser);
	virtual void	AwardEudemonXpShareKill	(IRole* pAtker, IRole* pTarget, CEudemon* pEudemon);
	virtual bool	IsShareXpMember		(CUser* pUser);
	virtual int		GetMinXpAddValue	();
	virtual void	AddXpShareExpTotal	(__int64 i64Exp);
	virtual void	OnBurstXp			(CUser* pUser);
	virtual void	OnBurstXpEnd		(CUser* pUser);
	virtual void	UpdateLeaderDistance	(CUser* pMember);
	virtual void	UpdateMemberDistance	(CUser* pMember);
	virtual void	OnTimer				(CUser* pUser);
	virtual void	EmptySlot115		();
	virtual void	EmptySlot116		();
	virtual void	CalcFamilyShareBattle	();
	virtual void	SendQueryTeamInfo	(CUser* pUser);
	virtual void	SendQueryMemberList	(CUser* pUser);
	virtual ~CTeam();

public:
	static bool	InitTeamXP			(PROCESS_ID idProcess);
	void	AverageXpVal		();
	bool	IsAllBurstEnd		();
	bool	IsXpFullMark		(CUser* pUser);
	bool	IsInBurst			(CUser* pUser);
	bool	IsXpWait			(CUser* pUser);
	void	SetXpFullMark		(CUser* pUser);
	void	DebugXpShare		(LPCTSTR szFunc);
	void	SendXpExpShareInfo	();
	void	AwardEudemonShareExp	(CUser* pUser, IRole* pTarget, int nExp);
	void	AwardEudemonShareKill	(CUser* pUser, IRole* pAtker, IRole* pTarget, int nExp);
	static int	GetXpShareConfigType	(int nDistance);
	void	ResetXpShareExpTotal	();
	void	SendTeamPos			();
	int		GetShareDef			(CUser* pUser);
	int		GetShareMagicDef	(CUser* pUser);
	int		GetShareBattle		(CUser* pUser);
	void	CalcXpShareDef		();

public:
	static int		m_nTeamXPMagicType;
	static char		m_szTeamXPMagicName[16];

private:
	virtual bool	Create		(OBJID idLeader);
	virtual void	Init				();
	virtual bool	IsXpShareInRange	(OBJID idUser);

protected:
	CAutoLinkSet<CUser>			m_setMember;
	CTimeOut					m_tPart80;
	CTimeOut					m_tSendTeamPos;
	bool						m_bNearLeader;
	CTimeOut					m_tXpShare;
	char						m_mkPad34[4];
	__int64						m_i64XpShareExpTotal;
	typedef	vector<OBJID>		USERIDSET;
	USERIDSET					m_setIdUser;
	USERIDSET					m_TeamShapeSetIdUser;

private:
	OBJID						m_id;
	OBJID						m_idLeader;
	PROCESS_ID					m_idProcess;
	bool						m_fClosed;
	bool						m_bCloseMoney;
	bool						m_bCloseItem;
	bool						m_bCloseGemAccess;
	bool						m_bCloseEudemonAccess;
	bool						m_bCloseEquipAccess;
	bool						m_bCloseAutoInvite;

	CTimeOut					m_tGuidingTime;
	int							m_nTeamXPUseCount;
	int							m_nTeamXPLevel;
	int							m_nTeamXPNewLevel;
	int							m_nTeamXPUseLevel;
	int							m_nTeamXPPercent;
	CTimeOut					m_tTeamXPStep;
	CTimeOut					m_tTeamXPHold;
	int							m_nChangMapCounts;
	int							m_nTeamXPKillMonsterAmount;
	DWORD						m_nMsgTeamXpStampTimes;
	DWORD						m_tCreate;

protected:
	MYHEAP_DECLARATION(s_heap)
};
#pragma pack(pop)

#endif
