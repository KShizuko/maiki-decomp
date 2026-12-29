#include "Item.h"
#include "TxtMsgSet.h"
#include "Shop.h"
#include "GameMsg.h"
#include "ShopData.h"
#include "3DGameMap.h"
#include "GameDataSet.h"
#include "Hero.h"
#include "GamePlayerSet.h"

const char szShopInfoFile[]		="ini/Shop.ini";

CShop	g_objShop;
CShopData CShop::s_ShopData;
CShop::CShop()
{
	m_dequeItem.clear();
	m_bActive = false;
}

CShop::~CShop()
{
	this->Close();
}

DWORD	CShop::GetItemAmount()
{
	if(!m_bActive)
		return 0;
	return m_dequeItem.size();
}
CItem*	CShop::GetItem(DWORD dwIndex)
{
	if(!m_bActive)
		return NULL;
	DWORD dwAmount = m_dequeItem.size();
	if(dwIndex >= dwAmount)
		return NULL;
	return m_dequeItem[dwIndex];
}
BOOL	CShop::Open(OBJID idNpc)
{
	if(m_bActive)
		this->Close();

	if(idNpc == ID_NONE)
	{
		OBJID idShopIdError = 100084;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idShopIdError));
		return false;
	}

  	if(s_ShopData.GetItemList(idNpc, m_dequeItem, m_szName, m_nShopType))
	{
		m_bActive	= true;
		m_idNpc		= idNpc;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idNpc);
		if(pPlayer)
		{
			CMyPos posPlayer;
			pPlayer->GetPos(posPlayer.x, posPlayer.y);
			CMyPos posHero;
			g_objHero.GetPos(posHero.x, posHero.y);
			int nDir = g_objGameMap.GetDirection(posPlayer.x, posPlayer.y, posHero.x, posHero.y);
			pPlayer->m_pIRoleView->SetVariable(_VAR_DIRECT_DIR, nDir);
		}

		return true;
	}
	else
		return false;
}
void	CShop::Close()
{
	if(!m_bActive)
	{
		OBJID idOpenShopFirst = 100083;
		return;
	}
	m_bActive = false;
	this->ClearItem();
}
void	CShop::ClearItem()
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		SAFE_DELETE(pItem);
	}
	m_dequeItem.clear();
}
char*	CShop::GetShopName()
{
	if(!m_bActive)
		return NULL;
	return m_szName;
}
OBJID	CShop::GetShopID()
{
	if(!m_bActive)
		return ID_NONE;
	return m_idNpc;
}
int		CShop::GetShopType()
{
	if(!m_bActive)
		return _SHOP_NONE;
	return m_nShopType;
}
CItem*	CShop::GetItemByTypeID(OBJID idType)
{
	if(!m_bActive)
		return NULL;
	DWORD dwAmount = m_dequeItem.size();
	for(DWORD i = 0; i < dwAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetTypeID() == idType)
			return pItem;
	}
	return NULL;
}
void	CShop::SetShopType(int nType)
{
	if(nType == 0)
	{
		m_bActive	= false;
		m_nShopType	= 0;
		return;
	}
	m_bActive	= true;
	m_nShopType	= nType;
}
void InsertComma(char* pszNum)
{
	char szTemp[256];
	int nLen = strlen(pszNum);
	if (nLen <= 3)
		return;
	int i = 0;
	int nCount = 0;
	while (nLen > 0)
	{
		if (nCount < 3)
		{
			szTemp[i++] = pszNum[nLen - 1];
			nLen--;
			nCount++;
		}
		else
		{
			szTemp[i++] = ',';
			nCount = 0;
		}
	}
	szTemp[i] = 0;
	char* pszRev = _strdup(szTemp);
	strcpy(pszNum, _strrev(pszRev));
	free(pszRev);
}
void RemoveChar(char* pszNum, char cDel)
{
	char szTemp[256];
	int i = 0;
	for (char* p = pszNum; *p != 0; p++)
	{
		if (*p != cDel)
			szTemp[i++] = *p;
	}
	szTemp[i] = 0;
	strcpy(pszNum, szTemp);
}
void SplitText(const std::string& strText, std::vector<std::string>& setLine)
{
	char szText[4086] = "";
	strcpy(szText, strText.c_str());
	char* p = szText;
	DWORD nPos = 1;
	char szLine[1024 + 1] = "";
	int i = 0;
	char* q = szText + 1;
	int nSkip = 0;
	while (true)
	{
		if (--nSkip > 0)
		{
			p++; q++; nPos++;
			continue;
		}
		if (*p == '\\' && *q == 'b')
		{
			szLine[i] = 0;
			setLine.push_back(std::string(szLine));
			p++; q++; nPos++;
			i = 0;
			nSkip = 2;
			continue;
		}
		if (*p == 0 || nPos > 1024)
			break;
		szLine[i++] = *p;
		p++; q++; nPos++;
	}
	szLine[i] = 0;
	setLine.push_back(std::string(szLine));
}
