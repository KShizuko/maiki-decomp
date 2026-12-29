#if !defined(MK_CASTLE_H)
#define MK_CASTLE_H
#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "GameObjSet.h"
#include "CastleItem.h"

enum CASTLEDATA
{
	CASTLEDATA_ID_=0,	CASTLEDATA_Name,	CASTLEDATA_MAPID,	CASTLEDATA_TYPE,	CASTLEDATA_OWNERID,
	CASTLEDATA_PORTAL0_X,	CASTLEDATA_PORTAL0_Y,	CASTLEDATA_Level,
	CASTLEDATA_LINK_MAP,	CASTLEDATA_LINK_X,	CASTLEDATA_LINK_Y,	CASTLEDATA_DEL_FLAG,
	CASTLEDATA_EUD_TOTAL_STAR,	CASTLEDATA_POPULATION,	CASTLEDATA_COUNT_TIME,	CASTLEDATA_MAX_POPULATION,
	CASTLEDATA_MAX_FOOD,	CASTLEDATA_HAPPINESS,	CASTLEDATA_FOOD,	CASTLEDATA_BUILD_OPER_TIMES,
};
char	szCastleTable[];
typedef	CGameData<CASTLEDATA, szCastleTable, szID>	CCastleData;
const int	CASTLE_MAIN		= 0;
struct CASTLE_INFO
{
	OBJID	id;
	char	szName[_MAX_NAMESIZE];
	OBJID	idMap;
	int		nType;
	OBJID	idOwner;
	int		nPortal0X;
	int		nPortal0Y;
	int		nLevel;
	OBJID	idLinkMap;
	int		nLinkX;
	int		nLinkY;
	int		nEudTotalStar;
	int		nPopulation;
	int		nCountTime;
	int		nMaxPopulation;
	int		nMaxFood;
	int		nHappiness;
	int		nFood;
};
struct CASTLE_EFFECT
{
	int		nMaxFood;
	int		nHappiness;
	int		nMaxPopulation;
};
class CCastleBuild;	class CUser;	class CGameMap;	enum { OPERATE_Begin = 0, OPERATE_PLACE = 1, OPERATE_REMOVE, OPERATE_MOVE, OPERATE_TURN, OPERATE_End };
class CCastle
{
public:
	CCastle();
	~CCastle();
	void	Release()						{ delete this; }
public:
	int		GetInt(CASTLEDATA idx)			{ CHECKF(m_pData); return m_pData->GetInt(idx); }

	LPCTSTR	GetStr(CASTLEDATA idx)			{ CHECKF(m_pData); return m_pData->GetStr(idx); }

	OBJID	GetID()							{ CHECKF(m_pData); return m_pData->GetID(); }
	OBJID	GetOwnerID()					{ CHECKF(m_pData); return m_pData->GetInt(CASTLEDATA_OWNERID); }
public:
	bool	CreateByRes(IRecordset* pRes);
	bool	CreateByInfo(CASTLE_INFO* pInfo);
	void	SendInfo(CUser* pUser, int nRelation);
	void	SendBuildInfo(CUser* pUser);	void	SendItemList(CUser* pUser, int nPage);
	void	SetInt(int idx, int nData, bool bUpdate);
	bool	SetStr(int idx, LPCTSTR pszStr, int nSize, bool bUpdate);
	friend class CCastleMgr;	friend class CMsgCastle;	friend class CMsgAction2;	int		GetUserAmount(bool bIncludeOwner);
	void	BuildingAction(CUser* pUser, int nType, OBJID idTarget);	CCastleItem*	PlaceItem(CUser* pUser, OBJID idItem, USHORT usPosX, USHORT usPosY, USHORT usDir);	bool	RemoveItem(CUser* pUser, OBJID idItem);	bool	MoveItem(CUser* pUser, OBJID idItem, USHORT usPosX, USHORT usPosY, USHORT usDir);	bool	TurnItem(CUser* pUser, OBJID idItem, USHORT usDir);	bool	CheckOperate(CUser* pOperator, USHORT usOperType);	bool	IsInCastle(CUser* pUser);	int		GetItemAmount();	int		GetMaxItemAmount();	bool	UplevCastle(CUser* pUser);	void	SetCastleNpcLev(int nLev);	void	SendAttrib(CUser* pUser, DWORD dwFlags);
	void	KickOut(bool bOwner, bool bNotify);
	void	CalcBuildEffect(CASTLE_EFFECT* pInfo);
	bool	UpdateBuildEffect(DWORD* pdwFlags);
	bool	CreateCopyMap();
	void	EraseCopyMap();
	void	SetCopyMap(CGameMap* pMap);
	void	ClearCopyMap();
	bool	Enter(CUser* pUser);
	int		GetMainCastleLev();
	bool	IsCastleType(int nType)			{ CHECKF(m_pData); return m_pData->GetInt(CASTLEDATA_TYPE) == nType; }
protected:
	typedef	IGameObjSet<CCastleItem>	ICastleItemSet;
	typedef	CGameObjSet<CCastleItem>	CCastleItemSet;
	CCastleBuild*		m_pBuild;
	ICastleItemSet*		m_setItem;
	CCastleData*		m_pData;
	OBJID				m_idCopyMap;
	OBJID				m_idCopyMapDoc;
};

#endif
