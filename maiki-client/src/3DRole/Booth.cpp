#include "Booth.h"
#include "AllMsg.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "gamedataset.h"
#include "Hero.h"
#include "GameMsg.h"

#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

CBooth::CBooth()
{
	m_idNpc = ID_NONE;
	memset(m_szName, 0, sizeof(m_szName));
}

CBooth::~CBooth()
{
	this->Close();
}
DWORD	CBooth::GetItemAmount()
{
	return m_dequeItem.size();
}
CItem*	CBooth::GetItemByIndex(int nIndex)
{
	int nAmount = m_dequeItem.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_dequeItem[nIndex];
}
CItem*	CBooth::GetItem(OBJID idItem)
{
	for(DEQUE_ITEM::iterator it = m_dequeItem.begin(); it != m_dequeItem.end(); it ++)
	{
		if((*it)->GetID() == idItem)
			return *it;
	}
	return NULL;
}
BOOL	CBooth::Open(OBJID idBooth)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idBooth);
	if(!pPlayer)
		return false;
	this->Close();
	if(pPlayer->GetRoleType() == 0x22)
		g_objHero.QueryRole0x22(idBooth);
	CMsgItem msg;
	if(msg.Create(idBooth, idBooth, ITEMACT_BOOTH_QUERY))
	{
		msg.Send();
		m_idNpc = idBooth;
		OBJID idStr = 100124;
		_snprintf(m_szName, 31, "%s%s", pPlayer->GetName(), GameDataSetQuery()->GetStr(idStr));
		return true;
	}
	return false;
}
void	CBooth::Close()
{
	if(m_idNpc == ID_NONE)
		return;
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
		SAFE_DELETE(m_dequeItem[i]);
	m_dequeItem.clear();
	strcpy(m_szName, "");
	m_idNpc = ID_NONE;
 
	::PostCmd(CMD_FLASH_BOOTH_ITEM);
}
void	CBooth::AddItem(CItem* pItem)
{
	if(!pItem)
		return;
		
	this->DelItem(pItem->GetID());
	m_dequeItem.push_back(pItem);
	::PostCmd(CMD_FLASH_BOOTH_ITEM);
}
void	CBooth::DelItem(OBJID idItem)
{
	int nAmount = m_dequeItem.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetID() == idItem)
		{
			SAFE_DELETE(pItem);
			m_dequeItem.erase(m_dequeItem.begin()+i);
			::PostCmd(CMD_FLASH_BOOTH_ITEM);
			return;
		}
	}
}
void	CBooth::BuyItem(OBJID idItem, BYTE ucBooth2)
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetID() == idItem)
		{
			if(pItem->GetBoothSellEmoneyPrice() > 0 && g_objHero.GetEmoney() < pItem->GetBoothSellEmoneyPrice())
			{
				OBJID idStr = 140501;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
				return;
			}
			if(pItem->GetBoothSellPrice() > 0 && g_objHero.GetMoney() < pItem->GetBoothSellPrice())
			{
				OBJID idStr = 100075;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
				return;
			}
			if(pItem->GetBoothSellEmoneyPrice() > 0 && g_objHero.m_dwData62CC == 1)
			{
				::PostCmd(CMD_NORMAL + 1002, 0);
				return;
			}
			int nAction = ITEMACT_BOOTH_BUY;
			if(ucBooth2 == 1)
				nAction = ITEMACT_116;
			CMsgItem msg;
			if(ucBooth2 == 1)
			{
				DWORD dwPrice = pItem->GetBoothSellEmoneyPrice();
				int nEmoney = 1;
				if(!(dwPrice > 0))
				{
					nEmoney = 0;
					dwPrice = pItem->GetBoothSellPrice();
				}
				msg.CreatePos(idItem, dwPrice, (USHORT)nEmoney, (USHORT)m_idNpc, (USHORT)nAction);
			}
			else
				msg.Create(idItem, m_idNpc, nAction);
			msg.Send();
			return;	
		}
	}
	OBJID idStr = 100044;
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
}
