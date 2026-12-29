#if !defined(MK_DYNASORT_H)
#define MK_DYNASORT_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include <map>
#include <vector>

enum DYNARANKDATA
{
	DYNARANKDATA_ID = 0,
	DYNARANKDATA_TYPE,
	DYNARANKDATA_VALUE,
	DYNARANKDATA_OBJID,
	DYNARANKDATA_DATASTR,
	DYNARANKDATA_USERID,
	DYNARANKDATA_USERNAME,
	DYNARANKDATA_EUDCARDID,
};
char	szDynaRankTable[];
typedef	CGameData<DYNARANKDATA, szDynaRankTable, szID>		CDynaRankData;

const int	DSTYPE_EUD_STAR				= 40;
const int	DSTYPE_EUD_OFFICIAL			= 60;
const int	DSTYPE_SUPERIOR				= 3000000;
const int	MAX_SUPERIOR_DATA_ARRAY		= 5;
const int	DYNASORT_STARLEV_LIMIT		= 11000;

struct SORT_DATA
{
	OBJID	id;
	int		nType;
	int		nValue;
	OBJID	idObj;
	char	szData[_MAX_NAMESIZE];
	OBJID	idUser;
	char	szUserName[_MAX_NAMESIZE];
	BYTE	bInsert;
	BYTE	bUpdate;
};
struct SORT_BLOCK
{
	int			nSize;
	int			nCursor;
	SORT_DATA	setData[1];
};

class CUser;
class CEudemon;
class CNetMsg;
class CDynaSort
{
public:
	CDynaSort()			{}
public:
	virtual bool		Create			(IDatabase* pDb, int nType, int nAmount);
	virtual SORT_DATA*	AddToSort		(OBJID idObj, int nValue, int* pnRank);
	virtual void		RemoveByObj		(OBJID idObj);
	virtual int			GetIndexByObj	(OBJID idObj);
	virtual int			GetIndexByUser	(OBJID idUser);
	virtual OBJID		GetObjByIndex	(int nIndex, OBJID* pidUser);
	virtual int			GetValueByIndex	(int nIndex);
	virtual int			GetValueByUser	(OBJID idUser);
	virtual int			GetAmount		()		{ return GetCount(); }
	virtual void		SaveAll			();
	virtual void		AppendPage		(CNetMsg* pMsg, int nRank, int nPageNo);
	virtual void		Release			()		{ delete this; }
	virtual ~CDynaSort();

protected:
	SORT_DATA*	DoAddToSort		(OBJID idObj, int nValue, int* pnRank);
	int			GetCount		()
	{
		int nAmount = m_setData.size();
		for(int i = nAmount - 1; i >= 0; i--)
		{
			if(m_setData[i] && m_setData[i]->idObj != ID_NONE)
				break;
			nAmount--;
		}
		return nAmount;
	}

protected:
	IDatabase*		m_pDb;
	typedef std::vector<SORT_DATA*>		DATA_SET;
	DATA_SET		m_setData;
	int				m_nType;
	int				m_nAmount;
};

class CDynaSortMgr
{
public:
	CDynaSortMgr()		{ m_nPart3 = 0; m_nLastBroadcast = 0; }
	~CDynaSortMgr();	void	Release()	{ delete this; }

public:
	bool		Create				();
	void		SaveAll				();
	bool		UpdateEudemon		(CEudemon* pEudemon);
	bool		UpdateEudemonType	(CEudemon* pEudemon, int nSub);
	bool		UpdateOfficial		(CUser* pUser, OBJID idEudemon, bool bNoChart);
	void		DelOfficial			(CUser* pUser, OBJID idEudemon, int nPost);
	int			GetEudRank			(OBJID idEudemon, DWORD dwItemType, int nSub);
	int			GetEudRankPoint		(OBJID idEudemon, DWORD dwItemType, int nSub);
	static int	RankToValue			(int nRank);
	void		GetSuperiorData		(int* pnData1, int* pnData2);
	void		SetSuperior			(CUser* pUser);
	void		SendSuperiorSort	(CUser* pUser);
	CDynaSort*	QuerySort			(int nType)		{ return m_setSort[nType]; }
	void		QueryList			(CUser* pUser, OBJID idEudemon, int nSubType, int nPageNo);

protected:
	void		ClearDirty			();
	bool		FillTypes			(std::vector<int>& setType, CEudemon* pEudemon);
	int			GetEudSortValue		(CEudemon* pEudemon, int nType);
	int			CalcTypeId			(DWORD dwItemType, int nSub);
	bool		IsValidType			(int nType);

protected:
	typedef std::map<int, CDynaSort*>	SORT_SET;
	SORT_SET		m_setSort;
	DWORD			m_dwPart21;
	int				m_nPart3;
	int				m_nLastBroadcast;
	int				m_nSuperiorData1;
	int				m_nSuperiorData2;
};

#endif
