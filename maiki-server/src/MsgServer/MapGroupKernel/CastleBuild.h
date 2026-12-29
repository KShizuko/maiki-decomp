#if !defined(MK_CASTLEBUILD_H)
#define MK_CASTLEBUILD_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <vector>

enum CASTLEBUILDDATA
{
	CASTLEBUILDDATA_ID_=0,
	CASTLEBUILDDATA_CASTLEID,
	CASTLEBUILDDATA_BUILD0,
	CASTLEBUILDDATA_BUILD21	= CASTLEBUILDDATA_BUILD0 + 21,
};
char	szBuildingTable[];
typedef	CGameData<CASTLEBUILDDATA, szBuildingTable, szID>	CCastleBuildData;

const int	CASTLEBUILD_DIGITS		= 9;
const OBJID	CASTLEBUILD_TYPE_BASE	= 110000;
class CUser;
class CCastleBuild
{
public:
	CCastleBuild();
	~CCastleBuild();
	void	Release()						{ delete this; }
public:
	bool	CreateByRes(IRecordset* pRes);
	bool	CreateByCastleId(OBJID idCastle);
	void	SetInt(int idx, int nData, bool bUpdate);
	bool	HasBuild(OBJID idBuildType);	bool	UpLevBuildByUser(CUser* pUser, OBJID idCurBuildType);	void	SendInfo(CUser* pUser);
	void	GetBuildTypes(std::vector<OBJID>* pSet);
	void	InitBuilding(int nOldBuildingAmount, int nNewBuildingAmount);
public:
	int		GetInt(int idx)					{ CHECKF(m_pData); return m_pData->GetInt((CASTLEBUILDDATA)idx); }
protected:
	CCastleBuildData*	m_pData;
};

#endif
