#if !defined(AFX_SYNATTR_H__7205A42E_F451_4A87_9BBD_37397D6578E2__INCLUDED_)
#define AFX_SYNATTR_H__7205A42E_F451_4A87_9BBD_37397D6578E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "user.h"
#include "I_RoleDef.h"
#include "Myheap.h"
#include "AutoLink.h"
#include "Syndicate.h"

#define	DEFAULT_TENET				""
#define	DEFAULT_LEADERTITLE			STR_SYNDICATE_LEADER
#define	DEFAULT_MEMBERTITLE			STR_SYNDICATE_MEMBER
#define TIMEONLINE_FIRSTJOIN		10*60
const int	DEFAULT_PROFFER			= 0;
const int	CHANGELEADER_DAYS		= 30;
const int	CHANGELEADER_MONEY		= 100000;
const int	SYNMONEY_LIMIT			= 2000000000;
const int	SYNPROFFER_LIMIT		= 1000000000;
const int	MAX_ASSISTANTSIZE		= 5;
const int	SYN_MEMBER_LIMIT		= 800;

const int	MONEY_PER_MEMBER		= 10000;
const int	MONEY_PER_MEMBER_OUT	= 30000;
const int	MONEY_KICKOUT			= 20000;

const int	REPUTE_PER_MEMBER		= 1000;
const int	REPUTE_PER_MEMBER_OUT	= 3000;
const int	REPUTE_KICKOUT			= 1000;

struct SynAttrInfoStruct
{
	OBJID		id;
	OBJID		idSyn;
	USHORT		usMantle;
	USHORT		usRankShow;
	USHORT		usRank;
	int 		nProffer;
	int			nProfferInc;
	int			nTitle;
	UCHAR		ucLevel;
};

enum SYNATTRDATA
{
	SYNATTRDATA_ID=0,
	SYNATTRDATA_SYNID=1,
	SYNATTRDATA_RANK,
	SYNATTRDATA_PROFFER,
	SYNATTRDATA_TIMEONLINE,
	SYNATTRDATA_TIMEDETECTED,
	SYNATTRDATA_PROFFERINC,
	SYNATTRDATA_MEMBERLEVEL,
	SYNATTRDATA_TITLE,
	SYNATTRDATA_ASSISTANT_ID,
	SYNATTRDATA_PROFFER_EXPLOIT,
	SYNATTRDATA_PROFFER_TRAIN,
	SYNATTRDATA_PROFFER_EUDEMON,
	SYNATTRDATA_EMPLOYTIME,
	SYNATTRDATA_MASTER_ID,
	SYNATTRDATA_FLOWER,
	SYNATTRDATA_FLOWER_W,
	SYNATTRDATA_PROFFER_EMONEY,
};
char	szSynAttrTable[];
typedef	CGameData<SYNATTRDATA, szSynAttrTable, szID>		CSynAttrData;

const int	RANK_Leader			= 1000;
const int	RANK_SecondLeader	= 990;
const int	RANK_Normal			= 200;
class CSynUserEudSortMgr;

class CSynAttr
{
protected:
	CSynAttr();
	virtual ~CSynAttr();

public:
	static CSynAttr* CreateNew(PROCESS_ID idProcess, CUser* pUser);
	ULONG	ReleaseByOwner()						{ delete this; return 0; }

public:
	bool	Create(IRecordset* pRes);
	bool	SendInfoToClient(bool bBrief);

public:
	bool	SaveInfo();
	bool	GetInfo(SynAttrInfoStruct* pInfo);
	bool	AppendSynAttr(SynAttrInfoStruct* pInfo);

public:
	OBJID	GetSynID()								{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_SYNID); return ID_NONE; }
	int		GetInt(SYNATTRDATA idx)					{ CHECKF(m_pData); ASSERT(idx!=SYNATTRDATA_SYNID); return m_pData->GetInt(idx); }
	DWORD	GetSynRankShow		();
	LPCTSTR	GetRankTitle(int nRank = 0);
	int		GetProffer(void)	const				{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFER); return 0; }
	int		GetProfferInc(void)	const				{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFERINC); return 0; }
	int		GetProfferMoney()						{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFER); return 0; }
	int		GetProfferExploit()						{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFER_EXPLOIT); return 0; }
	int		GetProfferTrain()						{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFER_TRAIN); return 0; }
	int		GetRedFlower()							{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_FLOWER); return 0; }	void	SetRedFlower(int nData)		{ if(m_pData) m_pData->SetInt(SYNATTRDATA_FLOWER, nData); }
	int		GetWhiteFlower()						{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_FLOWER_W); return 0; }	void	SetWhiteFlower(int nData)	{ if(m_pData) m_pData->SetInt(SYNATTRDATA_FLOWER_W, nData); }
	int		GetProfferEMoney()						{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_PROFFER_EMONEY); return 0; }
	void	SetProfferMoney(int nData)				{ if(m_pData) m_pData->SetInt(SYNATTRDATA_PROFFER, nData); }
	void	SetProfferExploit(int nData)			{ if(m_pData) m_pData->SetInt(SYNATTRDATA_PROFFER_EXPLOIT, nData); }
	void	SetProfferTrain(int nData)				{ if(m_pData) m_pData->SetInt(SYNATTRDATA_PROFFER_TRAIN, nData); }
	void	SetProfferEMoney(int nData)				{ if(m_pData) m_pData->SetInt(SYNATTRDATA_PROFFER_EMONEY, nData); }
	int		GetProfferTotal();
	DWORD	GetEudProffer();
	void	SetProfferEudemon(int nData)				{ if(m_pData) m_pData->SetInt(SYNATTRDATA_PROFFER_EUDEMON, nData); }
public:
	bool	CreateSyndicate(LPCTSTR szName, int nMoney);
	bool	JoinSyn(OBJID idSyn, int nRank, int nProffer, bool bKeepRank);
	bool	AddMemberList(OBJID idSyn, LPCTSTR szName, int nLevel, int nRank);
	bool	LeaveSyn(bool bKickout, bool bDeleteRecord, bool bSynchro, bool bKeepLeader);
	int		GetEmployTime()							{ CHECKF(m_pData); return m_pData->GetInt(SYNATTRDATA_EMPLOYTIME); }
	void	SetEmployTime(int nData)				{ CHECK(m_pData); m_pData->SetInt(SYNATTRDATA_EMPLOYTIME, nData); }
	void	SetAssistantName(LPCTSTR szName)		{ SafeCopy(m_szAssistant, szName, _MAX_NAMESIZE); }
	bool	DelMemberList(OBJID idOldSyn, LPCTSTR szName, bool bNotLeader);
	bool	DonateMoney(int nMoney);
	bool	DonateEMoney(int nEMoney);
	bool	SetRank(int nRank, bool bLeader = false);
	bool	SetIdRank(OBJID idSyn, int nRank, bool bSynchro=true);
	bool	AddProffer(int nData);
	int		AddExploitProffer(int nData);
	bool	AddTrainProffer(DWORD nExp);
	void	UpLevel(int nLevel);
	void	SetProffer(int nProffer);
	bool	SendProfferAttrib(WORD nType, CUser* pTarget);
	void	ResetProffer(bool bUpdate);
public:
	void	SynchroInfo(BOOL bAnnounce=false);
protected:

public:
	int		GetSynRank();
	int		GetRankPower();
	void	IncTimeOnline(unsigned short usTimeInc);

	unsigned int GetTimeOnline()					{ if(m_pData) return m_pData->GetInt(SYNATTRDATA_TIMEONLINE); return ID_NONE; }

	CSyndicate* QuerySyndicate();	CSynUserEudSortMgr*	QuerySynUserEudSortMgr()	{ return m_pSynUserEudSortMgr; }
	bool	KickoutMember(LPCTSTR szTarget);
	void	SetAssistant(OBJID idAssistant);
	OBJID	GetAssistant();
	LPCTSTR	GetAssistantName();

protected:
	char			m_szAssistant[16];
	CSynAttrData*	m_pData;
	int m_nProfferInc;
protected:
	PROCESS_ID		m_idProcess;
	CAutoLink<CUser>	m_pUser;
	CAutoLink<CSyndicate>	m_linkSyn;
	CSynUserEudSortMgr*	m_pSynUserEudSortMgr;

protected:
	MYHEAP_DECLARATION(s_heap)
};

#endif
