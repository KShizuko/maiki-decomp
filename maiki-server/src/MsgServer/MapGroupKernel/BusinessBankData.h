#if !defined(MK_BUSINESSBANKDATA_H)
#define MK_BUSINESSBANKDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum SHOPPRICEDATA
{
	SHOPPRICEDATA_ID_=0,
	SHOPPRICEDATA_PROVINCE_ID,
	SHOPPRICEDATA_PRICE,
	SHOPPRICEDATA_BANK,
};
char	szShopPriceTable[];
typedef	CGameData<SHOPPRICEDATA, szShopPriceTable, szID>	CShopPriceData;

enum BANKDATA
{
	BANKDATA_ID_=0,
	BANKDATA_PROVINCE_ID,
	BANKDATA_BANK,
};
char	szBankTable[];
typedef	CGameData<BANKDATA, szBankTable, szID>	CBankData;

enum BUSINESSDATA
{
	BUSINESSDATA_ID_=0,
	BUSINESSDATA_TYPE,
	BUSINESSDATA_AMOUNT,
	BUSINESSDATA_PRICE,
	BUSINESSDATA_SENDFLAG,
	BUSINESSDATA_USER_ID,
	BUSINESSDATA_TIME,
};
char	szBusinessTable[];
typedef	CGameData<BUSINESSDATA, szBusinessTable, szID>	CBusinessData;

struct BUSINESSINFO
{
	DWORD	dwPart1;
	int		nType;
	int		nAmount;
	int		nPrice;
	BYTE	ucSendFlag;
	OBJID	idUser;
	int		nTime;
};

class IDatabase;
class CShopPriceDataSet
{
public:
	CShopPriceDataSet();
	virtual ~CShopPriceDataSet();
	ULONG	Release()					{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	CShopPriceData*	QueryPrice	(int idProvince, unsigned __int64 u64Bank);

protected:
	typedef std::map<OBJID, CShopPriceData*>	MAP_DATA;
	MAP_DATA	m_map;
};

class CBusinessBankDataSet
{
public:
	CBusinessBankDataSet();
	virtual ~CBusinessBankDataSet();
	ULONG	Release()					{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	CBankData*	QueryBank	(OBJID idProvince);
	void	SaveAll		();

protected:
	typedef std::map<OBJID, CBankData*>	MAP_DATA;
	MAP_DATA	m_map;
};

class CBusinessDataSet
{
public:
	CBusinessDataSet();
	virtual ~CBusinessDataSet();
	ULONG	Release()					{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	CBusinessData*	QueryBusiness	(OBJID idUser, int nType);
	CBusinessData*	QueryBusiness	(OBJID idUser, int nType, bool bSend);
	CBusinessData*	QuerySending	(OBJID idUser);
	CBusinessData*	AddBusiness		(const BUSINESSINFO* pInfo);
	bool	DeleteBusiness	(OBJID idUser, int nType);

protected:
	typedef std::map<OBJID, CBusinessData*>	MAP_DATA;
	MAP_DATA	m_map;
	IDatabase*	m_pDb;
};

#endif
