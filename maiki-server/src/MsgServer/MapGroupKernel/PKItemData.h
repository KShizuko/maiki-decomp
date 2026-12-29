#if !defined(MK_PKITEMDATA_H)
#define MK_PKITEMDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "Myheap.h"
#include "I_GameObjSet.h"
#include <vector>

enum PKITEMDATA
{
	PKITEMDATA_ID_=0,
	PKITEMDATA_ITEM_ID,
	PKITEMDATA_TARGET_ID,
	PKITEMDATA_TARGET_NAME,
	PKITEMDATA_HUNTER_ID,
	PKITEMDATA_HUNTER_NAME,
	PKITEMDATA_MANHUNT_TIME,
	PKITEMDATA_BONUS,
};
char	szPkItemTable[];
typedef	CGameData<PKITEMDATA, szPkItemTable, szID>	CPkItemData;

struct PKITEMINFO
{
	DWORD	dwPart1;
	OBJID	idItem;
	OBJID	idTarget;
	char	szTargetName[_MAX_NAMESIZE];
	OBJID	idHunter;
	char	szHunterName[_MAX_NAMESIZE];
	DWORD	dwManhuntTime;
	int		nBonus;
};

class IDatabase;
class CPkItemDataSet
{
public:
	CPkItemDataSet();
	virtual ~CPkItemDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create	(IDatabase* pDb);
	CPkItemData*	GetData			(OBJID id);
	int		GetAmount		();
	CPkItemData*	GetDataByIndex	(int idx);
	CPkItemData*	QueryData		(OBJID id);
	bool	IsHunter		(OBJID idHunter);
	bool	IsTarget		(OBJID idTarget);
	bool	SetTargetFlag	(OBJID idTarget, DWORD dwFlag, bool bUpdate);
	CPkItemData*	AddData			(const PKITEMINFO* pInfo);
	void	DeleteData		(OBJID id);

protected:
	typedef std::vector<CPkItemData*>	PKITEM_SET;
	PKITEM_SET	m_setData;
	IDatabase*	m_pDb;
};

class CItem;
class CPKItemDataDetail
{
public:
	CPKItemDataDetail();
	virtual ~CPKItemDataDetail();
	static CPKItemDataDetail*	CreateNew()	{ return new CPKItemDataDetail; }
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create	(IDatabase* pDb);
	CItem*	GetItem	(OBJID idItem);
	bool	AddItem	(CItem* pItem, bool bUpdate);
	CItem*	PopItem	(OBJID idItem);
	bool	DelItem	(OBJID idItem);

protected:
	IDatabase*			m_pDb;
	IGameObjSet<CItem>*	m_setItem;
	OBJID				m_idOwner;

	MYHEAP_DECLARATION(s_heap)
};

#endif
