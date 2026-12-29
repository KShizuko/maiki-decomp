#include "ShopData.h"
#include "GameMsg.h"

CShopData g_objShopData;

CShopData::CShopData()
{
	m_setShopData.clear();
	this->Create();
}

CShopData::~CShopData()
{
	this->Destroy();
}

BOOL CShopData::GetItemList(OBJID idShop, DEQUE_ITEM& setItem, char* pszName, int& nType)
{
	if(idShop == ID_NONE)
	{
		g_objGameMsg.AddMsg("GetItemList ERROR ID=ID_NONE！");
		return false;
	}
	int nAmount = setItem.size();
	int i = 0;
	for(i = nAmount-1; i >= 0; i --)
	{
		CItem* pItem = setItem[i];
		SAFE_DELETE(pItem);
	}
	setItem.clear();

	ShopDataInfo* pInfo = NULL;
	nAmount = m_setShopData.size();
	for(i = 0; i < nAmount; i++)
	{
		ShopDataInfo* pMyInfo = m_setShopData[i];
		if(pMyInfo && pMyInfo->idShop == idShop)
		{
			pInfo = pMyInfo;
			break;
		}
	}

	if(!pInfo)
	{
		char szMsg[256];
		sprintf(szMsg, "Cannot found Shop，ID=%u！", idShop);
		g_objGameMsg.AddMsg(szMsg);
		return false;
	}
	nType = pInfo->nType;
	strcpy(pszName, pInfo->szName);
	for(i = 0; i < pInfo->dwItemAmount; i++)
	{
		OBJID* pCurrentId = pInfo->pidItem+i;
		CItem* pItem = new (std::nothrow) CItem;
		MYASSERT(pItem);
		if(!pItem->Create(96120059, *pCurrentId))
		{
			char szMsg[256];
			sprintf(szMsg, "create item for shop error，IdType=%u！", *pCurrentId);
			g_objGameMsg.AddMsg(szMsg);
			SAFE_DELETE(pItem);
			return false;
		}
		setItem.push_back(pItem);
	}
	return true;
}

void CShopData::Create()
{
	char szShopFile[]="ini/Shop.dat";
	FILE* fp = fopen(szShopFile, "rb");
	if(!fp)
	{
		char szMsg[256];
		sprintf(szMsg, "open shop file %s error！", szShopFile);
		g_objGameMsg.AddMsg(szMsg);
		return;
	}
	
	DWORD dwAmount;

	fread(&dwAmount, sizeof(DWORD), 1, fp);

	for(DWORD i = 0; i < dwAmount; i ++)
	{
		ShopDataInfo* pInfo = new (std::nothrow) ShopDataInfo;
		MYASSERT(pInfo);
		fread(&pInfo->idShop, sizeof(OBJID), 1, fp);
		fread(pInfo->szName, sizeof(char), _MAX_NAMESIZE, fp);
		fread(&pInfo->nType, sizeof(int), 1, fp);
		fread(&pInfo->dwItemAmount, sizeof(DWORD), 1, fp);
		if(pInfo->idShop == ID_SHOP_RECOMMEND)
		{
			pInfo->pidItem = new OBJID[pInfo->dwItemAmount];
			for(DWORD j = 0; j < pInfo->dwItemAmount; j++)
			{
				ShopRecommendInfo* pRecommend = new ShopRecommendInfo;
				fread(pRecommend, sizeof(ShopRecommendInfo), 1, fp);
				m_setRecommend.push_back(pRecommend);
				pInfo->pidItem[j] = pRecommend->idType;
			}
			m_setShopData.push_back(pInfo);
		}
		else
		{
			pInfo->pidItem = new OBJID[pInfo->dwItemAmount];
			fread(pInfo->pidItem, sizeof(OBJID), pInfo->dwItemAmount, fp);
			m_setShopData.push_back(pInfo);
		}
	}

	fclose(fp);
}

void CShopData::Destroy()
{
	int nAmount = m_setShopData.size();
	for(int i = 0; i < nAmount; i++)
	{
		ShopDataInfo* pInfo = m_setShopData[i];
		if(pInfo->pidItem)
			delete[] pInfo->pidItem;
		pInfo->pidItem = NULL;
		if(pInfo)
			delete pInfo;
	}
	m_setShopData.clear();
	nAmount = m_setRecommend.size();
	for(int j = 0; j < nAmount; j++)
	{
		ShopRecommendInfo* pRecommend = m_setRecommend[j];
		if(pRecommend)
			delete pRecommend;
	}
	m_setRecommend.clear();
}

ShopRecommendInfo* CShopData::GetRecommendInfo(int nIndex)
{
	if(nIndex < 0 || (UINT)nIndex >= m_setRecommend.size())
		return NULL;
	return m_setRecommend[nIndex];
}

int CShopData::GetRecommendAmount(int nType)
{
	char szType[64] = "";
	if(nType == 0)
		strcpy(szType, "equipment");
	else if(nType == 1)
		strcpy(szType, "egg");
	else if(nType == 2)
		strcpy(szType, "item");

	int nAmount = 0;
	for(UINT i = 0; i < m_setRecommend.size(); i++)
	{
		ShopRecommendInfo* pInfo = m_setRecommend[i];
		if(nType == 3)
		{
			if(_stricmp(pInfo->szType, "recommend") != 0)
				nAmount++;
		}
		else if(_stricmp(pInfo->szType, szType) == 0 && _stricmp(pInfo->szType, "recommend") != 0)
			nAmount++;
	}
	return nAmount;
}
