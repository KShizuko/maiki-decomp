#include "BoothManager.h"
#include "AllMsg.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
const int _ITEMACT_BOOTH_ADD_EMONEY = 52;
#include "BoothMask.h"

CBoothManager::CBoothManager()
{
	m_idData04 = ID_NONE;
	m_idNpc = ID_NONE;
	m_bActive = false;
	memset(m_szCryOut, 0, sizeof(m_szCryOut));
	m_pData248 = BoothRecordQuery();
}

CBoothManager::~CBoothManager()
{
	this->ClearItem();
	m_pData248->Release();
}

DWORD	CBoothManager::GetItemAmount()
{
	return m_dequeItem.size();
}
CItem*	CBoothManager::GetItemByIndex(int nIndex)
{
	int nAmount = m_dequeItem.size();
	if(nIndex >= nAmount || nIndex < 0)
		return NULL;
	return m_dequeItem[nIndex];
}
CItem*	CBoothManager::GetItem(OBJID idItem)
{
	for(DEQUE_ITEM::iterator it = m_dequeItem.begin(); it != m_dequeItem.end(); it ++)
	{
		if((*it)->GetID() == idItem)
			return *it;
	}
	return NULL;
}
BOOL	CBoothManager::Open(OBJID idBooth, DWORD dwData)
{
	if (g_objHero.IsMoving())
		return false;

	if(idBooth == ID_NONE)
	{
		int nAmount = m_dequeItem.size();
		int i = 0;
		for(i = 0; i < nAmount; i ++)
		{
			CItem* pItem = m_dequeItem[i];
			g_objHero.AddItem(pItem, true);
		}
		m_idNpc = ID_NONE;
		this->SetActive(false);
		CMyPos posHero, posSooth;
		g_objHero.GetPos(posHero);
		g_objHero.SetDir(0);
		int nDir = g_objHero.GetDir();
		posSooth.x = posHero.x + _DELTA_X[nDir];
		posSooth.y = posHero.y + _DELTA_Y[nDir];

		CMsgAction msg;
		if(msg.Create(g_objHero.GetID(), posSooth.x, posSooth.y, nDir, actionCreateBooth, posSooth.x, posSooth.y, g_objHero.m_dwData1680))
			msg.Send();
	}
	else
	{
		int nAmount = m_dequeItem.size();
		for(int i = 0; i < nAmount; i ++)
		{
			CItem* pItem = m_dequeItem[i];
			g_objHero.AddItem(pItem, true);
		}
		m_idNpc = idBooth;
		DWORD dwTime = ::TimeGet();
		m_dwData210 = dwTime;
		m_dwData214 = dwTime;
		this->SetActive(true);
		g_objHero.Emotion(_ACTION_SITDOWN);
		::PostCmd(CMD_ACTION_OPENBOOTH);
	}
	return true;
}
DWORD	CBoothManager::GetOpenTime()
{
	if(m_idNpc)
		m_dwData214 = ::TimeGet();
	return m_dwData214 - m_dwData210;
}
void	CBoothManager::Close()
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		g_objHero.AddItem(pItem, true);
		::PostCmd(CMD_FLASH_BOOTHMANAGER_ITEM);
		::PostCmd(CMD_FLASHITEM);
	}
	m_dequeItem.clear();
	m_idNpc = ID_NONE;
	m_idData04 = ID_NONE;
	m_dwData214 = ::TimeGet();
	this->SetActive(false);
}
void	CBoothManager::SendDestroy()
{
	CMsgAction msg;
	if(msg.Create(g_objHero.GetID(), 0, 0, 0, actionDestroyBooth))
		msg.Send();
}
void	CBoothManager::AddItem(OBJID idItem, DWORD dwBoothPrice, BOOL bMsg, BOOL bEmoney)
{
	if(!bMsg)
	{
		CItem* pItem = g_objHero.GetItem(idItem);
		if(pItem)
		{
			m_dequeItem.push_back(pItem);
			if ((char)bEmoney == 0)
			{
				pItem->SetBoothSellPrice(dwBoothPrice);
				pItem->SetBoothSellEmoneyPrice(0);
			}
			else
			{
				pItem->SetBoothSellEmoneyPrice(dwBoothPrice);
				pItem->SetBoothSellPrice(0);
			}
			m_pData248->AddRecord(pItem->GetID(), pItem->GetTypeID(), dwBoothPrice, pItem->GetAddition(), (char)bEmoney == 0);
		}
		g_objHero.DelItem(idItem, false);
		::PostCmd(CMD_FLASH_BOOTHMANAGER_ITEM);
		::PostCmd(CMD_FLASHITEM);
	}
	else
	{
		CItem* pItem = g_objHero.GetItem(idItem);
		if(!pItem || pItem->IsMonopolyItem())
			return;
		if(dwBoothPrice == 0)
			return;
		if(g_objHero.m_dwData62CC == 1)
		{
			::PostCmd(CMD_NORMAL + 1002, 0);
			return;
		}
		CMsgItem msg;
		msg.Create(idItem, dwBoothPrice, (char)bEmoney ? _ITEMACT_BOOTH_ADD_EMONEY : ITEMACT_BOOTH_ADD);
		msg.Send();
	}
}
void	CBoothManager::DelItem(OBJID idItem, int nType)
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetID() == idItem)
		{
			if (nType == 0 || nType == 2)
				m_pData248->DelRecord(idItem);
			else
				m_pData248->SellRecord(idItem, nType == 1);
			g_objHero.AddItem(pItem, false);
			m_dequeItem.erase(m_dequeItem.begin()+i);
			::PostCmd(CMD_FLASH_BOOTHMANAGER_ITEM);
			::PostCmd(CMD_FLASHITEM);
			return;
		}
	}
}
void	CBoothManager::SendDelItem(OBJID idItem, BOOL bBooth2)
{
	if(bBooth2)
	{
		CMsgItem msg;
		if(msg.Create(idItem, m_idNpc, ITEMACT_117))
			msg.Send();
	}
	else
	{
		CMsgItem msg;
		if(msg.Create(idItem, m_idNpc, ITEMACT_BOOTH_DEL))
			msg.Send();
	}
}
void	CBoothManager::SetCryOut(char* pszStr)
{
	if(pszStr && strlen(pszStr)<= 128)
	{
		strcpy(m_szCryOut, pszStr);
		CMsgTalk msg;
		if(msg.Create((char*)g_objHero.GetName(), "大家", pszStr, NULL, 0xffffff, _TXTATR_CRYOUT, _TXT_NORMAL, 0))
			msg.Send();
		g_objHero.SetCryOut(pszStr, -1);
	}
}
BOOL	CBoothManager::ClearItem()
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		SAFE_DELETE(pItem);
	}
	m_dequeItem.clear();
	return true;
}
