#if !defined(MK_SUSPICION_H)
#define MK_SUSPICION_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "AutoLink.h"
#include "Myheap.h"
#include "SuspicionPunishSet.h"
#include <vector>

enum SUSEVENTDATA
{
	SUSEVENTDATA_ID_=0,
	SUSEVENTDATA_UserID,
	SUSEVENTDATA_TargetID,
	SUSEVENTDATA_Suspicion,
	SUSEVENTDATA_Msg,
	SUSEVENTDATA_EndTime,
};
char	szSusEventTable[];
typedef	CGameData<SUSEVENTDATA, szSusEventTable, szID>	CSusEventData;

enum PUNISHSTATUSDATA
{
	PUNISHSTATUS_ID_=0,
	PUNISHSTATUS_OwnerType,
	PUNISHSTATUS_OwnerID,
	PUNISHSTATUS_PunishStatus,
	PUNISHSTATUS_EndTime,
};
char	szPunishStatusTable[];
typedef	CGameData<PUNISHSTATUSDATA, szPunishStatusTable, szID>	CPunishStatusData;

enum
{
	SUSPICION_NONE			= 0,
	SUSPICION_IP			= 1,
	SUSPICION_TRADE_IP		= 2,
	SUSPICION_TRADE_SUM		= 3,
	SUSPICION_TRADE_GIVER	= 4,
	SUSPICION_ITEM_A		= 5,
	SUSPICION_ITEM_B		= 6,
	SUSPICION_PARTNER		= 7,
	SUSPICION_ACTION2		= 8,
	SUSPICION_EMONEY		= 9,
	SUSPICION_TRADE_EMONEY	= 10,
	SUSPICION_SUSPECT_IP	= 11,
	SUSPICION_LIMIT			= 12,
};

struct SUS_EVENT_INFO
{
	OBJID	idUser;
	OBJID	idTarget;
	USHORT	usType;
	char	szMsg[256];
	DWORD	dwEndTime;
	SUS_EVENT_INFO()			{ memset(this, 0, sizeof(*this)); }
};

class CUser;
struct SUSPICION_PUNISH_INFO;
class CSuspicion
{
public:
	CSuspicion();
	virtual ~CSuspicion();
	void	Release()			{ delete this; }

public:
	bool	Create				(CUser* pUser);
	void	OnTimer				();
	bool	AddSuspicion		(OBJID idUser, OBJID idTarget, int nType, DWORD dwSeconds, LPCTSTR lpcszMsg);
	bool	HasEvent			(int nType, OBJID idTarget);
	bool	CheckTradeSum		(OBJID idTarget, DWORD* pSum);
	void	CollectTypes		(CSusPunishSet::SUS_SET& setSus);
	bool	FillPunishInfo		(CSusPunishData* pPunishData, SUSPICION_PUNISH_INFO* pOutInfo);
	bool	AddPunishStatus		(int nPunishStatus, DWORD dwSeconds, bool bSend);
	DWORD	GetStatusMask		();

protected:
	bool	LoadSusEvent		();
	bool	LoadPunishStatus	();
	void	ReleaseEvents		();
	void	ReleaseStatus		();
	bool	AddSusEvent			(CSusEventData* pEvent);
	CSusEventData*	TakeEvent	(int nType, OBJID idTarget);
	CSusEventData*	FindEvent	(int nType, OBJID idTarget);
	CPunishStatusData*	TakeStatus	(int nPunishStatus);
	CPunishStatusData*	FindStatus	(int nPunishStatus);
	void	CheckStatus			(CPunishStatusData* pStatus);
	void	CheckAllStatus		();
	bool	IsSendStatus		(int nPunishStatus);
	void	ClearOverdueEvents	();
	void	ClearOverdueStatus	(bool bSend);

protected:
	typedef std::vector<CSusEventData*>		EVENT_SET;
	typedef std::vector<CPunishStatusData*>	STATUS_SET;
	CAutoLink<CUser>	m_pOwner;
	int					m_nTimerSecs;
	int					m_nTimerStamp;
	EVENT_SET			m_setEvent;
	STATUS_SET			m_setStatus;
	SUS_EVENT_INFO*		m_pIpEvent;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
