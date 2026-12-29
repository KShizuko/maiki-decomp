#if !defined(MK_BEGTRADEMGR_H)
#define MK_BEGTRADEMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "GameConfig.h"
#include "TimeOut.h"
#include <vector>
#include <map>

enum TRADEDATA
{
	TRADE_ID = 0,
	TRADE_Type,
	TRADE_Sort,
	TRADE_PlayerID,
	TRADE_NeedData,
	TRADE_Price,
	TRADE_PriceType,
	TRADE_PublishDate,
	TRADE_AutoFinish,
};
char	szTradeTable[];
typedef	CGameData<TRADEDATA, szTradeTable, szID>	CTradeData;

enum FINISHTYPEDATA
{
	FINISHTYPE_ID = 0,
	FINISHTYPE_EudType,
	FINISHTYPE_AutoTradeType,
	FINISHTYPE_AttrType,
	FINISHTYPE_AttrTypeCoe,
};
char	szTradeAutoFinishTypeTable[];
typedef	CGameData<FINISHTYPEDATA, szTradeAutoFinishTypeTable, szID>	CFinishType;

enum { BTTYPE_BEGIN = 10, BTTYPE_END = 27 };

struct BEGTRADEINFO
{
	DWORD		dwUnused0;
	OBJID		idTrade;
	int			nType;
	OBJID		idSort;
	int			nNeedData;
	DWORD		dwUnused14;
	DWORD		dwUnused18;
};

class CUser;
class CItem;
class IDatabase;
class CAutoTradeMgr;

class CTradeList
{
public:
	CTradeList(int nType, OBJID idSort, bool bOwner)	{ m_bOwner = bOwner; m_idSort = idSort; m_nType = nType; }
	~CTradeList()		{ if(m_bOwner) { for(TRADE_SET::iterator it = m_setData.begin(); it != m_setData.end(); it++) { if(*it) (*it)->Release(); } } m_setData.clear(); }

public:
	bool		Add			(CTradeData* pData);
	bool		Insert		(CTradeData* pData);
	CTradeData*	Remove		(OBJID idTrade);
	CTradeData*	PopFront	();
	CTradeData*	Find		(OBJID idTrade);
	CTradeData*	GetByIndex	(int nIndex);
	CTradeData*	PickBest	(OBJID idVendor, int nMatchData);
	int			GetAmount	()					{ return m_setData.size(); }
	OBJID		GetSort		()					{ return m_idSort; }

protected:
	bool		m_bOwner;
	int			m_nType;
	OBJID		m_idSort;
	typedef	std::vector<CTradeData*>	TRADE_SET;
	TRADE_SET	m_setData;
};

class CTradeSortSet
{
public:
	CTradeSortSet();
	~CTradeSortSet();

public:
	void		Clear		();
	bool		AddData		(CTradeData* pData);
	bool		DelData		(OBJID idTrade, int emTradeType, OBJID idSort);
	void		SendList	(CUser* pUser, int nPageNo, int nType, OBJID idSort);

protected:
	typedef	std::map<OBJID, CTradeList*>	SORT_SET;
	SORT_SET	m_setSort[2];
};

class CBegTradeMgr
{
public:
	CBegTradeMgr();
	virtual ~CBegTradeMgr();	void	Release()	{ delete this; }

public:
	bool		Create			(IDatabase* pDb);
	bool		OnTimer			();
	bool		TryBegTrade		(CUser* pVendee, int emTradeType, int emPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed);
	bool		CreateBegTrade	(CUser* pVendee, int emTradeType, int emPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed);
	bool		OfferEudemon	(CUser* pVendor, CItem* pItem, bool bAttrB, bool bAlwaysReply, bool bNoStateCheck);
	CTradeData*	PickBestTrade	(CUser* pVendor, CItem* pEudItemToSell, int nTypeBegin, int nTypeEnd);
	bool		TryTrade		(CUser* pVendor, CItem* pItem, OBJID idTrade, int emTradeType, OBJID idSort, CTradeData* pData, bool bChargeFee);
	bool		Trade			(CUser* pVendor, CItem* pItem, OBJID idTrade, int emTradeType, OBJID idSort, DWORD* pPrice, int* pPriceType, bool bChargeFee);
	void		SendTradeList	(CUser* pUser, int nPageNo, int nType, OBJID idSort);
	bool		ModifyBegTrade	(CUser* pVendee, BEGTRADEINFO* pBegTradeInfo);
	bool		CancelBegTrade	(CUser* pVendee, BEGTRADEINFO* pBegTradeInfo);
	CTradeData*	DetachTrade		(CTradeData* pData);
	bool		DeleteTrade		(CTradeData* pData);
	DWORD		CalcAutoFinishTime(CTradeData* pData);
	void		ScanAutoTrade	();
	void		SendAutoTradeEnable(CUser* pUser);
	bool		IsAutoTradeEnable()		{ return m_bAutoTradeEnable; }

public:
	static bool	CheckTradeType	(int nType)			{ return nType >= 0 && nType < 2; }
	static bool	CheckPriceType	(int nType)			{ return nType >= 0 && nType < 2; }
	static bool	CheckDataType	(int nDataType);
	static int	GetEudemonAttrValue	(CItem* pItem, int nDataType, bool bStar);
	static bool	SetEudemonAttrValue	(CItem* pItem, int nDataType, int nValue, bool bUpdate);

protected:
	void		ClearTrade		();
	void		ClearPlayer		();
	bool		AddData			(CTradeData* pData, bool bLoad);
	bool		AddToPlayer		(CTradeData* pData);

public:
	PROCESS_ID		m_idProcess;

protected:
	typedef	std::map<OBJID, CTradeList*>	TRADE_MAP;
	TRADE_MAP		m_setTrade[2];
	typedef	std::map<OBJID, CTradeSortSet*>	PLAYER_MAP;
	PLAYER_MAP		m_setPlayer;
	CAutoTradeMgr*	m_pAutoTradeMgr;
	CTimeOut		m_tAutoTrade;
	bool			m_bAutoTradeEnable;
};

class CAutoTradeMgr
{
public:
	CAutoTradeMgr();
	virtual ~CAutoTradeMgr();

public:
	bool		Create			(IDatabase* pDb);
	bool		OnTimer			();
	bool		AddPending		(CTradeData* pData);
	bool		RemovePending	(OBJID idTrade, int nTradeType, OBJID idSort);
	CTradeData*	PopPending		(int nTradeType, OBJID idSort);
	bool		StartProcess	();
	bool		ResetPending	();
	bool		TradeProcess	();
	int			CalcCostHour	(OBJID idSort, int nNeed, DWORD dwPrice, int nPriceType);
	bool		CalcAward		(OBJID idSort, int nNeed, int& nAward);

protected:
	void		ClearFinishType	();
	void		ClearPending	();
	int			CalcFinishKey	(DWORD dwEudType, int nAutoTradeType, int nAttrType);
	CFinishType*	FindFinishType	(int nAttrType);
	int			CalcAwardFactor	(int nAward);
	int			CalcGradeFactor	(int nGrade);
	int			CalcHour		(int nAward);
	bool		GetGrade		(OBJID idSort, int& nGrade);
	bool		GetEudItemAttrB	(OBJID idSort, int& nAttrB);
	DWORD		CalcCostBase	(int nAward, int nGrade);
	DWORD		CalcCost		(int nAward, int nGrade, int nCoe);
	int			CalcPercent		(int nData, int nBase);
	bool		AdjustAttrData	(OBJID idSort, int nNeed, int& nValue);
	bool		IsRbnAttr		(OBJID idSort);
	bool		CheckConfigLimit(OBJID idSort, int nAward);
	CItem*		GainEudemonItem	(CTradeData* pData, CFinishType* pType);
	void		InitTradeConfig	();

protected:
	typedef	std::map<int, CFinishType*>		FINISH_MAP;
	FINISH_MAP		m_setFinishType;
	typedef	std::map<OBJID, CTradeList*>	PENDING_MAP;
	PENDING_MAP		m_setPending[2];
	CTimeOut		m_tProcess;
	DWORD			m_nPending;
	typedef	std::map<int, CConfigData*>		CONFIG_MAP;
	CONFIG_MAP		m_setConfig;
};

#endif
