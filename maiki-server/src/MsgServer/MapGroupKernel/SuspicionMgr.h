#if !defined(MK_SUSPICIONMGR_H)
#define MK_SUSPICIONMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "Myheap.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>
#include <vector>

enum GMCHECKPUNISHDATA
{
	GMCHECKPUNISHDATA_ID_=0,
	GMCHECKPUNISHDATA_TYPE,
	GMCHECKPUNISHDATA_USER_ID,
	GMCHECKPUNISHDATA_USER_NAME,
	GMCHECKPUNISHDATA_PUNISH_RESULT,
	GMCHECKPUNISHDATA_SUSPICION1,
	GMCHECKPUNISHDATA_MSG1,
};
char	szGmCheckPunishTable[];
typedef	CGameData<GMCHECKPUNISHDATA, szGmCheckPunishTable, szID>	CGmCheckPunishData;

enum SUSPICIONLOGDATA
{
	SUSPICIONLOGDATA_ID_=0,
	SUSPICIONLOGDATA_SERVER_ID,
	SUSPICIONLOGDATA_ACCOUNT_ID,
	SUSPICIONLOGDATA_USER_ID,
	SUSPICIONLOGDATA_USER_NAME,
	SUSPICIONLOGDATA_PUNISH_RESULT,
	SUSPICIONLOGDATA_SUSPICION1,
	SUSPICIONLOGDATA_MSG1,
	SUSPICIONLOGDATA_LOG_TIME	= 22,
	SUSPICIONLOGDATA_CHECK_GM,
};
char	szSuspicionLogTable[];
typedef	CGameData<SUSPICIONLOGDATA, szSuspicionLogTable, szID>	CSuspicionLogData;

const int	SUSPICION_PUNISH_PAIRS	= 8;
struct SUSPICION_PUNISH_INFO
{
	OBJID	idAccount;
	OBJID	idUser;
	char	szName[_MAX_NAMESIZE];
	int		nPunishResult;
	struct { USHORT usType; char szMsg[256]; }	setSus[SUSPICION_PUNISH_PAIRS];
};

class CUser;
class CSuspicion;
class CSuspicionMgr
{
public:
	CSuspicionMgr();
	virtual ~CSuspicionMgr();	void	Release()	{ delete this; }

public:
	bool	Create		();
	void	OnTimer		();
	void	OnUserLogin			(CUser* pUser);
	void	AddIpSuspicion		(CUser* pUser, DWORD dwData);
	void	CheckTrade			(CUser* pUser1, int nValue1, CUser* pUser2, int nValue2, bool bFlag);
	void	AddAction2Suspicion	(CUser* pUser);
	void	CheckItemAction109	(CUser* pUser, DWORD dwData);
	void	CheckItemAction121	(CUser* pUser, DWORD dwData);
	void	CheckPartner		(CUser* pUser1, CUser* pUser2);
	void	KickOut				(CUser* pUser, bool bNow);

protected:
	bool	IsEmoneySuspect		(CUser* pUser);
	bool	Punish				(CSuspicion* pSuspicion);
	bool	SaveCheckPunish		(SUSPICION_PUNISH_INFO* pInfo, int nType);
	void	SaveCheckPunishLog	(SUSPICION_PUNISH_INFO* pInfo, LPCTSTR pszCheckerName);
	void	ClearGmCheck		();

protected:
	typedef std::map<OBJID, CGmCheckPunishData*>	GMCHECK_SET;
	GMCHECK_SET				m_mapGmCheck;
	typedef std::map<DWORD, DWORD>					SUSPECTIP_SET;
	SUSPECTIP_SET			m_mapSuspectIP;
	std::vector<OBJID>		m_setKickOut;
	int						m_nKickInterval;
	int						m_nKickStamp;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
