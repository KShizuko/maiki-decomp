#if !defined(MK_CASTLEITEM_H)
#define MK_CASTLEITEM_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"

enum CASTLEITEMDATA
{
	CASTLEITEMDATA_ID_=0,
	CASTLEITEMDATA_MAPID,
	CASTLEITEMDATA_BUILDTYPE,
	CASTLEITEMDATA_POSX,
	CASTLEITEMDATA_POSY,
	CASTLEITEMDATA_JOINDATE,
	CASTLEITEMDATA_LIFE,
};
char	szCastleItemTable[];
typedef	CGameData<CASTLEITEMDATA, szCastleItemTable, szID>	CGameCastleItemData;

typedef struct { OBJID id; OBJID idMap; USHORT usBuildType; USHORT usPosX; USHORT usPosY; USHORT usJoinDate; UCHAR ucLife; } CastleItemInfo_t;
class CUser;
class CCastleItem
{
public:
	CCastleItem();
	~CCastleItem();
	void	Release()						{ delete this; }
public:
	bool	CreateByRes(IRecordset* pRes);
	bool	CreateByInfo(const CastleItemInfo_t* pInfo);	bool	DeleteRecord();	void	SetInt(CASTLEITEMDATA idx, int nData, bool bUpdate);	bool	GetInfo(CastleItemInfo_t* pOutInfo);	void	SendInfo(CUser* pUser, USHORT usOperType);
public:
	int		GetInt(CASTLEITEMDATA idx)		{ CHECKF(m_pData); return m_pData->GetInt(idx); }
	void	ReleaseByOwner()				{ delete this; }

	OBJID	GetID()							{ CHECKF(m_pData); return m_pData->GetID(); }

	UINT	GetBuildKind()					{ CHECKF(m_pData); return (UINT)m_pData->GetInt(CASTLEITEMDATA_BUILDTYPE) / 10000; }
protected:
	CGameCastleItemData*	m_pData;
};

#endif
