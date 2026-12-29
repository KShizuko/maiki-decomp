#include "hero.H"
#include "gamemsg.H"
#include "allmsg.H"
#include "GamePlayerSet.h"
#include "3DGamemap.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
static BOOL IsEudemonPackage(CPackage& objPackage)
{
	return objPackage.GetType() == PACKAGE_EUDEMON_BROODER || objPackage.GetType() == PACKAGE_EUDEMON_STORAGE
			|| objPackage.GetType() == 0x6E || objPackage.GetType() == 0x50 || objPackage.GetType() == 0x5A
			|| objPackage.GetType() == 0x78;
}
void CHero::OpenPackage(OBJID idPackage, int nType, int nAmount, BOOL bForce)
{
	const int _MAX_ITEM_AMOUNT = 20;
	int nMaxAmount = _MAX_ITEM_AMOUNT;
	if(g_objGameMap.IsRegionFlag80())
		nMaxAmount = 40;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPackage);
	if(pPlayer)
	{
		CMyPos posPlayer;
		pPlayer->GetPos(posPlayer.x, posPlayer.y);
		CMyPos posHero;
		this->GetPos(posHero.x, posHero.y);
		int nDir = g_objGameMap.GetDirection(posPlayer.x, posPlayer.y, posHero.x, posHero.y);
		pPlayer->m_pIRoleView->SetVariable(_VAR_DIRECT_DIR, nDir);
	}
	else if(this->GetData1C64() == 0 && !bForce)
	{
		if(nType != 0x78)
		{
			g_objHero.QueryPackage();
			return;
		}
	}
	if(nType == PACKAGE_STORAGE)
		nMaxAmount = 100;
	else if(nType == 0x5A)
		nMaxAmount = 4;
	else if(nType == PACKAGE_EUDEMON_BROODER)
	{
		if(RoleDataQueryEx()->GetVip(8) == g_objHero.GetData1C60())
			nType = 0x50;
	}
	m_objPackage.SetType(nType);
	if(nAmount != -1)
		nMaxAmount = nAmount;
	m_objPackage.SetMaxItemAmount(nMaxAmount);
	m_objPackage.Reset();
	m_objPackage.SetId(idPackage);
	g_objHero.QueryPackage();
}
int	CHero::GetPackageMaxItemAmount()
{
	return m_objPackage.GetMaxItemAmount();
}
int CHero::GetPackageItemAmount()
{
	return m_objPackage.GetItemAmount();
}
CItem* CHero::GetPackageItem(OBJID idItem)
{
	return m_objPackage.GetItem(idItem);
}
CItem* CHero::GetPackageItemByIndex(int nIndex)
{
	return m_objPackage.GetItemByIndex(nIndex);
}
void CHero::AddPackageItem(CItem* pItem)
{
	if(pItem)
	{
		m_objPackage.AddItem(pItem);
		if(m_objPackage.GetType() == 0x78)
		{
			CItem* pSource = m_objPackage3.GetItem(pItem->GetID());
			if(pSource && pSource->GetData0AC() != 0)
			{
				pItem->SetData0AC(pSource->GetData0AC());
				pItem->SetData2C4(pSource->GetData2C4());
				pItem->SetData2B8(pSource->GetData2B8() / 100 % 100 * 100 + pSource->GetData2B8() % 100);
				pItem->SetData2BC(pSource->GetData2BC() / 100 % 100 * 100 + pSource->GetData2BC() % 100);
				pItem->SetData2C0(pSource->GetData2C0() / 100 % 100 * 100 + pSource->GetData2C0() % 100);
				pItem->SetData2D6(4, pSource->GetData2D6(4));
				pItem->SetData2D6(0, pSource->GetData2D6(0));
				pItem->SetData2D6(1, pSource->GetData2D6(1));
				pItem->SetData2D6(2, pSource->GetData2D6(2));
				pItem->SetData2D6(3, pSource->GetData2D6(3));
				pItem->SetData2D6(5, pSource->GetData2D6(5));
				pItem->SetData2D6(6, pSource->GetData2D6(6));
				pItem->SetTypeLuck(pSource->GetTypeLuck());
			}
		}
	}
}
void CHero::SendEudPackageAction5(DWORD dwData)
{
	if(m_objPackage.GetType() != 0x5A)
		return;
	CMsgEudPackage msg;
	OBJID idPackage = m_objPackage.GetId();
	int nType = m_objPackage.GetType();
	if(msg.Create(5, (UCHAR)nType, idPackage, dwData, 0))
		msg.Send();
}
void CHero::SendEudPackageAction4(DWORD dwData, DWORD dwData0A)
{
	if(m_objPackage.GetType() != 0x5A)
		return;
	CMsgEudPackage msg;
	OBJID idPackage = m_objPackage.GetId();
	int nType = m_objPackage.GetType();
	if(msg.Create(4, (UCHAR)nType, idPackage, dwData, dwData0A))
		msg.Send();
}
void CHero::QueryPackage()
{
	if(IsEudemonPackage(m_objPackage) || m_objPackage.GetType() == 0x83)
	{
		CMsgEudPackage msg;
		OBJID idPackage = m_objPackage.GetId();
		int nType = m_objPackage.GetType();
		if(msg.Create(0, (UCHAR)nType, idPackage, 0))
			msg.Send();
		return;
	}
	if(m_objPackage.GetType() == 0)
		return;
	CMsgPackage msg;
	OBJID idPackage = m_objPackage.GetId();
	int nType = m_objPackage.GetType();
	if(msg.Create(MSGPACKAGE_QUERYLIST, nType, idPackage, ID_NONE))
		msg.Send();
}
void CHero::CheckInItem(OBJID idItem)
{
	CItem* pItem = this->GetItem(idItem);
	if(!pItem)
		return;
	if(pItem->IsMonopolyItem())
		return;
	if(IsEudemonPackage(m_objPackage))
	{
		int nAmount = m_objPackage.GetItemAmount();
		if(this->GetPackageMaxItemAmount() <= nAmount)
			return;
		CMsgEudPackage msg;
		OBJID idPackage = m_objPackage.GetId();
		int nType = m_objPackage.GetType();
		if(msg.Create(MSGPACKAGE_CHECKIN, (UCHAR)nType, idPackage, idItem))
			msg.Send();
	}
	else if((pItem->GetTypeID() % 10000000) / 10000 != 107 && (pItem->GetTypeID() % 10000000) / 10000 != 108
			&& m_objPackage.GetType() != 0)
	{
		CMsgPackage msg;
		OBJID idPackage = m_objPackage.GetId();
		int nType = m_objPackage.GetType();
		if(msg.Create(MSGPACKAGE_CHECKIN, nType, idPackage, idItem))
			msg.Send();
	}

	::PostCmd(CMD_FLASHPACKAGEITEM);
}
void CHero::CheckOutItem(OBJID idItem)
{
	CItem* pItem = m_objPackage.GetItem(idItem);
	if(!pItem)
		return;

	if(g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}

	if(IsEudemonPackage(m_objPackage))
	{
		CMsgEudPackage msg;
		OBJID idPackage = m_objPackage.GetId();
		int nType = m_objPackage.GetType();
		if(msg.Create(MSGPACKAGE_CHECKOUT, (UCHAR)nType, idPackage, idItem))
			msg.Send();
	}
	else if(m_objPackage.GetType() != 0)
	{
		CMsgPackage msg;
		OBJID idPackage = m_objPackage.GetId();
		int nType = m_objPackage.GetType();
		if(msg.Create(MSGPACKAGE_CHECKOUT, nType, idPackage, idItem))
			msg.Send();
	}

	::PostCmd(CMD_FLASHPACKAGEITEM);
}
void CHero::ResetPackage()
{
	m_objPackage.Reset();
}
void CHero::DelPackageItem(OBJID idItem)
{
	m_objPackage.DelItem(idItem);
	::PostCmd(CMD_NORMAL + 905, 0);
}
int CHero::GetPackage2ItemAmount()
{
	return m_objPackage2.GetItemAmount();
}
CItem* CHero::GetPackage2ItemByIndex(int nIndex)
{
	return m_objPackage2.GetItemByIndex(nIndex);
}
void CHero::CheckInItem2(OBJID idItem)
{
	CItem* pItem = this->GetItem(idItem);
	if(!pItem)
		return;
	if(pItem->IsMonopolyItem())
		return;
	if((int)m_dwData4CD4 <= m_objPackage2.GetItemAmount())
		return;
	CMsgEudPackage msg;
	OBJID idPackage = m_objPackage2.GetId();
	int nType = m_objPackage2.GetType();
	if(msg.Create(MSGPACKAGE_CHECKIN, (UCHAR)nType, idPackage, idItem))
		msg.Send();
	::PostCmd(CMD_FLASHPACKAGEITEM);
}
void CHero::CheckOutItem2(OBJID idItem)
{
	CItem* pItem = m_objPackage2.GetItem(idItem);
	if(!pItem)
		return;
	CMsgEudPackage msg;
	OBJID idPackage = m_objPackage2.GetId();
	int nType = m_objPackage2.GetType();
	if(msg.Create(MSGPACKAGE_CHECKOUT, (UCHAR)nType, idPackage, idItem))
		msg.Send();
	::PostCmd(CMD_FLASHPACKAGEITEM);
}
static int GetItemTimeLeft(CItem* pItem)
{
	return (int)(pItem->GetAvailabeTime() - (::TimeGet() - pItem->GetData2A4()) / 1000);
}
static int GetItemTimeLeftAtLeast0(CItem* pItem)
{
	if(GetItemTimeLeft(pItem) < 0)
		return 0;
	return GetItemTimeLeft(pItem);
}
void CHero::ProcessPackage2Time()
{
	if(m_objPackage2.GetItemAmount() <= 0)
		return;
	int nAmount = m_objPackage2.GetItemAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CItem* pItem = m_objPackage2.GetItemByIndex(i);
		if(!pItem)
			continue;
		if(GetItemTimeLeft(pItem) < 0 || (DWORD)GetItemTimeLeft(pItem) <= 10)
		{
			if(GetItemTimeLeft(pItem) >= 0 && GetItemTimeLeft(pItem) != 0
					&& pItem->GetData320() != (DWORD)GetItemTimeLeftAtLeast0(pItem))
			{
				char szMsg[256] = "";
				char szTime[64] = "";
				sprintf(szTime, "%d", GetItemTimeLeftAtLeast0(pItem));
				sprintf(szMsg, GameDataSetQuery()->GetStr(100180), pItem->GetMonsterName(), szTime);
				g_objGameMsg.AddMsg(szMsg);
				pItem->SetData320(GetItemTimeLeftAtLeast0(pItem));
			}
		}
		if(GetItemTimeLeft(pItem) < 0 || (DWORD)GetItemTimeLeft(pItem) <= 1)
		{
			if(pItem->GetData320() != (DWORD)GetItemTimeLeftAtLeast0(pItem))
			{
				char szMsg[256] = "";
				sprintf(szMsg, GameDataSetQuery()->GetStr(100181), pItem->GetMonsterName());
				g_objGameMsg.AddMsg(szMsg);
				pItem->SetData320(GetItemTimeLeftAtLeast0(pItem));
				::PostCmd(CMD_NORMAL + 177);
			}
		}
		if((GetItemTimeLeft(pItem) < 0 || GetItemTimeLeft(pItem) == 0) && pItem->GetData324() == 0)
			g_objHero.OpenPackage2(g_objHero.GetID(), 0x46);
	}
}
