#if !defined(MK_LOSTITEMMGR_H)
#define MK_LOSTITEMMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "TimeOut.h"
#include <map>

enum GMPWDATA
{
	GMPWDATA_ID = 0,
	GMPWDATA_GMACCOUNT,
	GMPWDATA_PASSWORD,
	GMPWDATA_TIMESTAMP,
	GMPWDATA_CASENUM,
};
char	szGmPwTable[];
typedef	CGameData<GMPWDATA, szGmPwTable, szID>		CGmPwData;

const int	GIVEBACK_TYPE_ITEM		= 1;
const int	GIVEBACK_TYPE_EUDEMON	= 2;
const int	GIVEBACK_TYPE_EMONEY	= 3;
const int	GIVEBACK_TYPE_MONEY		= 4;
struct GIVEBACK_INFO { OBJID idCN; USHORT usType; int nData; OBJID idFrom; OBJID idTarget; char szTargetName[_MAX_NAMESIZE]; };

class CUser;
class CItem;
class CLostItemMgr
{
public:
	CLostItemMgr();
	~CLostItemMgr();	void	Release()	{ delete this; }

public:
	bool	Create		();
	void	OnTimer		();
	void	LogUserOpt	(CUser* pUser, CItem* pItem);
	void	RequestPwd	(CUser* pUser);
	bool	CheckPwd	(CUser* pUser, LPCTSTR lpcszPwd);	bool	GiveBack	(CUser* pUser, GIVEBACK_INFO* pInfo);

protected:
	void	ReleaseGmPw		();
	void	CheckTimeOut	();
	bool	LoadGmPw		(CUser* pUser);	void	SendPwdMsg	(CUser* pUser);
	bool	DoGiveBack		(CUser* pUser, GIVEBACK_INFO* pInfo);
	bool	GiveBackItem	(CUser* pUser, GIVEBACK_INFO* pInfo);	bool	GiveBackEudemon	(CUser* pUser, GIVEBACK_INFO* pInfo);
	bool	GiveBackEmoney	(CUser* pUser, GIVEBACK_INFO* pInfo);	bool	GiveBackMoney	(CUser* pUser, GIVEBACK_INFO* pInfo);
	void	EndAuctionItem	(OBJID idUser, OBJID idItem);	void	ReleaseNpcEudemon	(OBJID idUser);
	void	LogGmOpt		(CUser* pGm, GIVEBACK_INFO* pInfo, OBJID idItem, OBJID idType);

protected:
	typedef	std::map<OBJID, CGmPwData*>	GMPW_MAP;
	typedef	std::map<OBJID, DWORD>		OPERATE_MAP;
	GMPW_MAP		m_mapGmPw;
	OPERATE_MAP		m_mapOperate;
	OPERATE_MAP		m_mapPwdCheck;
	CTimeOut		m_tTimer;
	DWORD			m_mkSet2C[3];
};

#endif
