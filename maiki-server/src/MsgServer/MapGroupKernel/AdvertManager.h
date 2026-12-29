#if !defined(MK_ADVERTMANAGER_H)
#define MK_ADVERTMANAGER_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "TimeOut.h"
#include <list>

enum ADVERTDATA
{
	ADVERT_Id = 0,
	ADVERT_Type,
	ADVERT_NextId,
	ADVERT_UserId,
	ADVERT_UserName,
	ADVERT_CreateTime,
	ADVERT_Addition,
	ADVERT_Words,
};
char	szAdvertQueueTable[];
typedef	CGameData<ADVERTDATA, szAdvertQueueTable, szID>		CAdvertData;

const int	MK_ADVERT_TYPE_AMOUNT	= 3;
const int	_MAX_ADVERT_SIZE		= 81;
const int	ADVERT_SHOW_SECS		= 600;
const int	ADVERT_PER_PAGE			= 10;
const int	ADVERT_PART0_LAST		= 5;

struct MK_ADVERT_SHOW
{
	OBJID	id;
	int		nType;
	DWORD	dwIndex;
	OBJID	idUser;
	char	szName[_MAX_NAMESIZE];
	DWORD	dwAddition;
	char	szWords[0x54];
};

class IDatabase;
class CUser;
class CAdvertManager
{
public:
	CAdvertManager();
	virtual ~CAdvertManager();	void	Release()	{ delete this; }

public:
	bool	Create		(IDatabase* pDb, PROCESS_ID idProcess);
	bool	OnTimer		();
	bool	Publish		(CUser* pUser, int nType, LPCTSTR szWords);
	int		MoveUp		(int nType, OBJID idAdvert, int nStep);
	void	SendList	(CUser* pUser, int nType, int nPageNo, int nBoard);
	void	SendMyList	(CUser* pUser, int nType, int nPageNo);
	void	SendListAt	(CUser* pUser, int nType, OBJID idAdvert);
	bool	IsValidType	(int nType, CUser* pUser = NULL);

protected:
	bool	ShowAdvert	(MK_ADVERT_SHOW* pAdvert);
	bool	ShowNext	(int nType);

protected:
	typedef std::list<CAdvertData*>		ADVERT_SET;
	ADVERT_SET		m_setAdvert[MK_ADVERT_TYPE_AMOUNT];
	CTimeOut		m_tm[MK_ADVERT_TYPE_AMOUNT];
	PROCESS_ID		m_idProcess;
	MK_ADVERT_SHOW	m_advert[MK_ADVERT_TYPE_AMOUNT];
	OBJID			m_idLastAdvert;
};

#endif
