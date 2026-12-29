#if !defined(AFX_SHOPDATA_H__45ED140A_2659_4F82_BA24_D28F6495A364__INCLUDED_)
#define AFX_SHOPDATA_H__45ED140A_2659_4F82_BA24_D28F6495A364__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "BaseFunc.h"
const int _MAX_ITEMTYPE_AMOUNT_OF_SHOP = 256;
typedef struct
{
	OBJID	idShop;
	int		nType;
	char	szName[_MAX_NAMESIZE];
	DWORD	dwItemAmount;
	OBJID*	pidItem;
}ShopDataInfo;

typedef struct
{
	OBJID	idType;
	char	szType[64];
	char	szData44[64];
	char	szData84[64];
	char	szDataC4[64];
	char	szData104[0xC0];
}ShopRecommendInfo;
const OBJID ID_SHOP_RECOMMEND = 1207;

#include <deque>
#include <vector>
using namespace std;
typedef deque<ShopDataInfo* >  DEQUE_SHOPDATA;
typedef vector<ShopRecommendInfo* >  VECTOR_SHOPRECOMMEND;

#include "Item.h"
class CShopData
{
public:
	CShopData();
	virtual ~CShopData();

private:
	DEQUE_SHOPDATA m_setShopData;
	VECTOR_SHOPRECOMMEND m_setRecommend;
	friend struct ShopDataProbe;
private:
	void Create();
	void Destroy();
public:
	BOOL GetItemList(OBJID idShop, DEQUE_ITEM& setItem, char* pszName, int& nType);
	ShopRecommendInfo* GetRecommendInfo(int nIndex);
	int GetRecommendAmount(int nType);
};

extern CShopData g_objShopData;

#endif
