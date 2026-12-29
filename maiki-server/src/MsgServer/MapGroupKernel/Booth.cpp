#include "windows.h"
#include "Booth.h"
#include "User.h"
#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgItem.h"
#include "MsgItemInfoEx.h"
#include "MsgNpcInfoEx.h"
#include "MsgNpcInfo.h"
#include "MsgNpc.h"
#include "Npc.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "GameConfig.h"
#include "GameMap.h"
#include "MapManager.h"
#include "RoleManager.h"
#include "UserPackage.h"
const int	BOOTH_SIZE		= 18;
const int	BOOTH_LOOK		= 407;

MYHEAP_IMPLEMENTATION(CBooth,s_heap)
CBooth::CBooth()
{
	m_id			= ID_NONE;
	m_pMap			= NULL;
	m_bEnterMap		= false;
	m_bPart9		= false;	m_dwPart10	= ID_NONE;
	m_szCryOut[0]	= 0;
}

CBooth::~CBooth()
{
	for(int i = 0; i < m_setGoods.size(); i++)
	{
		if(m_pUser)
		{
			CItem* pItem = m_pUser->GetItem(m_setGoods[i].idItem);
			if(pItem)
				pItem->m_bPart11	= 0;
		}
	}

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(m_dwPart10);
	IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		pNpc->m_idBoothUser	= ID_NONE;

	if(m_pMap)
	{
		LeaveMap();
	}

	if(m_id != ID_NONE)
		MapManager()->RecycleDynaNpcID(m_id);
}

CBooth*	CBooth::CreateNew(PROCESS_ID idProcess, CUser* pUser, int nPosX, int nPosY, int nDir, OBJID idPart10)
{
	CBooth* pBooth = new CBooth;
	if(pBooth)
	{
		if(pBooth->Create(idProcess, pUser, nPosX, nPosY, nDir, idPart10))
			return pBooth;
		else
			delete pBooth;
	}

	return NULL;
}

bool CBooth::Create(PROCESS_ID idProcess, CUser* pUser, int nPosX, int nPosY, int nDir, OBJID idPart10)
{
	CHECKF(pUser);
	m_pUser		= pUser;
	m_idProcess	= idProcess;
	m_dwPart10	= idPart10;

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(idPart10);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	pNpc->m_idBoothUser	= pUser->GetID();
	m_bPart9	= (pNpc->GetType() == 33);

	m_pMap		= m_pUser->GetMap();
	CHECKF(m_pMap);
	m_id		= MapManager()->SpawnNewNpcID();

	EnterMap(nPosX, nPosY, nDir);

	return true;
}

void CBooth::SendShow(IRole* pRole)
{
	OBJID idType0 = ID_NONE;
	OBJID idType1 = ID_NONE;
	if(m_setGoods.size() > 0)
		idType0 = m_setGoods[0].nType;
	if(m_setGoods.size() > 1)
		idType1 = m_setGoods[1].nType;

	int nBoothType = m_bPart9 ? 34 : _BOOTH_NPC;
	CMsgNpcInfoEx	msg;
	IF_OK(msg.Create(GetID(), idType0, idType1, nBoothType, NPCSORT_NONE, (BOOTH_LOOK/10)*10 + m_nDir, GetPosX(), GetPosY(), 0, 0, m_pUser->GetName()))
		pRole->SendMsg(&msg);

	if(strlen(m_szCryOut))
	{
		CMsgTalk msg;
		IF_OK_ (msg.Create(m_pUser->GetName(), "ALL", m_szCryOut, NULL, 0xffffff, _TXTATR_CRYOUT))
			pRole->SendMsg(&msg);
	}
}

bool CBooth::AddItem(OBJID idItem, int nMoney, int nEmoney)
{
	CHECKF(idItem != ID_NONE && (nMoney > 0 || nEmoney > 0));
	if(m_setGoods.size() >= BOOTH_SIZE)
	{
		m_pUser->SendSysMsg("Your booth is full. No more items.");
		return false;
	}

	if(m_pUser->GetStatusMask() & 6)
		return false;
	if(!m_pUser->CheckSecondPassword())
		return false;

	CItem* pItem = m_pUser->GetItem(idItem);
	if(!pItem)
		return false;

	if(m_pUser && m_pUser->QueryUserData()->GetBusiness() != 0xFF && m_pUser->QueryPackage()->IsBestEquip(pItem))
		return false;

	if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind29) || !pItem->IsExchangeEnable() || pItem->TestStatus(3))
	{
		m_pUser->SendSysMsg("This item cannot be put on a booth.");
		return false;
	}
	if(pItem->IsPlunder())
		return false;
	if(pItem->IsLocked())
		return false;
	if (pItem->IsEudemon())
	{
		CEudemon* pEudemon = m_pUser->QueryEudemonByItemID(pItem->GetID());
		if(!pEudemon)
			return false;
		if(!pEudemon->IsHaveOperatorAble(3))
			return false;
		if(m_pUser->IsMounted() && m_pUser->GetMountedEudemonID() == pEudemon->GetID())
			m_pUser->Dismount(0);
	}
	if (pItem->IsEudemon())
	{
		m_pUser->CallBackEudemon(pItem->GetID(), 1);
		m_pUser->RefreshEudemon(pItem->GetID());
	}

	GOODS_ST	info;
	info.idItem		= idItem;
	info.nType		= pItem->GetInt(ITEMDATA_TYPE);
	info.nMoney		= nMoney;
	info.nEmoney	= nEmoney;

	for(int i = 0; i < m_setGoods.size(); i++)
	{
		if(m_setGoods[i].idItem == idItem)
			return false;
	}

	m_setGoods.push_back(info);
	pItem->m_bPart11	= 1;

	return true;
}

bool CBooth::GetCost(OBJID idItem, int& nMoney, int& nEmoney)
{
	for(int i = 0; i < m_setGoods.size(); i++)
	{
		if(m_setGoods[i].idItem == idItem)
		{
			nMoney	= m_setGoods[i].nMoney;
			nEmoney	= m_setGoods[i].nEmoney;
			return true;
		}
	}

	nEmoney	= 0;
	nMoney	= 0;
	return false;
}

bool CBooth::DelItem(OBJID idItem, USHORT usDelItemWay)
{
	bool ret = false;
	for(int i = 0; i < m_setGoods.size(); i++)
	{
		if(m_setGoods[i].idItem == idItem)
		{
			m_setGoods.erase(m_setGoods.begin() + i);
			ret = true;
			if(m_pUser)
			{
				CItem* pItem = m_pUser->GetItem(idItem);
				if(pItem)
					pItem->m_bPart11	= 0;
			}
			break;
		}
	}

	bool bRemote = (usDelItemWay == 2 || usDelItemWay == 3);
	CMsgItem	msg;
	IF_OK(msg.Create2(idItem, (bRemote ? ITEMACT_BOOTH_DEL_REMOTE:ITEMACT_BOOTH_DEL), (bRemote ? GetBoothNum():GetID()), usDelItemWay))
		m_pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	return ret;
}

bool CBooth::BuyItem(CUser* pTarget, OBJID idItem, bool bRemote)
{
	CHECKF(pTarget && idItem != ID_NONE);

	if(pTarget->GetID() == GetID())
		return false;

	int nMoney = 0, nEmoney = 0;
	if(!GetCost(idItem, nMoney, nEmoney))
		return false;

	if(nEmoney > 0)
	{
		if(m_pUser->GetStatusMask() & 6)
			return false;
		if(pTarget->GetStatusMask() & 6)
			return false;
		if(!pTarget->CheckSecondPassword())
			return false;
		if(pTarget->GetEmoney() < nEmoney)
			return false;
	}
	else if(nMoney > 0)
	{
		if(pTarget->GetMoney() < nMoney)
			return false;
	}

	CItem* pItem = m_pUser->GetItem(idItem);
	if(!pItem)
	{
		pTarget->SendSysMsg(STR_TRADE_FAIL);
		return false;
	}

	if(pTarget->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
	{
		pTarget->SendSysMsg(STR_BAG_FULL);
		return false;
	}

	if((DWORD)nMoney > _MAX_MONEYLIMIT - m_pUser->GetMoney())
	{
		m_pUser->SendMessageBox("Selling %s failed. You are not allowed to carry more than 4 billion gold.", pItem->GetTypeName());
		pTarget->SendSysMsg("%s's purse is full. This trade cannot be made.", m_pUser->GetName());
		return false;
	}

	CHECKF(nMoney > 0 || nEmoney > 0);

	if((CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
			&& !pTarget->IsBizPartner(m_pUser->GetID()))
	{
		if(pItem->GetInt(ITEMDATA_REQ_LEVEL) - (int)pTarget->GetLev() > 30 && pTarget->GetLev() < 70)
		{
			pTarget->SendMessageBox("You can't buy equipment 30 levels above you, unless from your business partner.");
			return false;
		}
	}
	CEudemon* pEudemon = NULL;
	if(pItem->IsEudemon() && (pEudemon = m_pUser->QueryEudemonByItemID(idItem)) && !pTarget->IsBizPartner(m_pUser->GetID()))
	{
		if(pEudemon->GetStarLevel() >= 20 && pTarget->GetLev() < 70)
		{
			pTarget->SendMessageBox("Below level %d you can't buy %d-star eudemons, unless from your business partner.", 70, pEudemon->GetStarLevel());
			return false;
		}
	}

	DEBUG_TRY
	int nValue = pItem->GetItemValue();
	if(nValue >= 1000 && nValue >= (int)(CConfigSet::GetValueTypeRate(nMoney) + nEmoney) * 5)
		pItem->SetPlunder(true, false);
	DEBUG_CATCH("Booth plunder")

	if(m_pUser && pItem && pItem->IsEudemon())
		m_pUser->QueryEudemonOfficial()->DelEudemon(pItem->GetID());

	USHORT usDelItemWay = bRemote ? 3 : 1;
	DEBUG_TRY
	ASSERT(DelItem(idItem,usDelItemWay));
	pItem->WarGhostLevelReset();
	ASSERT(m_pUser->PopItem(idItem, SYNCHRO_TRUE, UPDATE_TRUE));
	ASSERT(pTarget->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE));
	pItem->m_bPart11	= 0;
	m_pUser->AddShadinessEmoneyByItem(pItem);

	if(nMoney > 0)
	{
		ASSERT(pTarget->SpendMoney(nMoney, SYNCHRO_TRUE));
		ASSERT(m_pUser->GainMoney(nMoney, SYNCHRO_TRUE));
		pTarget->SendSysMsg("You spent %u gold buying from %s: %s.", nMoney, m_pUser->GetName(), pItem->GetTypeName());
		m_pUser->SendSysMsg(bRemote ? "%s spent %d gold at your remote booth to buy your %s." : "%s spent %u gold to buy your %s.", pTarget->GetName(), nMoney, pItem->GetTypeName());
	}

	if(nEmoney > 0)
	{
		ASSERT(pTarget->AddAttrib(_USERATTRIB_EMONEY, -1 * nEmoney, SYNCHRO_TRUE));
		ASSERT(m_pUser->AddAttrib(_USERATTRIB_EMONEY, nEmoney, SYNCHRO_TRUE));
		pTarget->SendSysMsg("You spent %u EP buying from %s: %s.", nEmoney, m_pUser->GetName(), pItem->GetTypeName());
		m_pUser->SendSysMsg(bRemote ? "%s spent %d EP at your remote booth to buy your %s." : "%s spent %u EP to buy your %s.", pTarget->GetName(), nEmoney, pItem->GetTypeName());
		::EmoneyTraceLog(3, pTarget->GetID(), m_pUser->GetID(), nEmoney);
	}

	m_pUser->SaveInfo();
	pTarget->SaveInfo();

	if (pItem->IsNonsuchItem())
	{
		::MyLogSave("gmlog/booth_item", "%s(%u) sell item:[id=%u, type=%u], dur=%d, max_dur=%d to %s(%u) cost money[%d] cost emoney[%d]",
				m_pUser->GetName(),
				m_pUser->GetID(),
				pItem->GetID(),
				pItem->GetInt(ITEMDATA_TYPE),
				pItem->GetInt(ITEMDATA_AMOUNT),
				pItem->GetInt(ITEMDATA_AMOUNTLIMIT),
				pTarget->GetName(),
				pTarget->GetID(),
				nMoney,
				nEmoney);
	}

	if(pItem)
	{
		if(pItem->IsEudemon())
		{
			CEudemon* pEudemon = pTarget->QueryEudemonByItemID(pItem->GetID());
			if(pEudemon)
				pEudemon->AutoBindSoulContract();
		}
		else
			pTarget->ItemLog(pItem, true);
	}
	DEBUG_CATCH("CBooth::BuyItem()")

	return true;
}

void CBooth::SendGoods(CUser* pTarget)
{
	CHECK(pTarget);

	vector<OBJID>	setDel;
	for(int i = 0; i < m_setGoods.size(); i++)
	{
		OBJID	idItem	= m_setGoods[i].idItem;
		int		nMoney	= m_setGoods[i].nMoney;
		int		nEmoney	= m_setGoods[i].nEmoney;
		CItem* pItem = m_pUser->GetItem(idItem);
		if(pItem)
		{
			CMsgItemInfoEx	msg;
			if(nEmoney > 0)
			{
				IF_OK(msg.Create(pItem, GetID(), nEmoney, ITEMINFOEX_BOOTH_EMONEY))
					pTarget->SendMsg(&msg);
			}
			else
			{
				IF_OK(msg.Create(pItem, GetID(), nMoney, ITEMINFOEX_BOOTH))
					pTarget->SendMsg(&msg);
			}
		}
		else
		{
			setDel.push_back(idItem);
		}

		CEudemon* pEudemon = m_pUser->QueryEudemonByItemID(idItem);
		if(pEudemon)
		{
			pEudemon->SendAllAttrib(pTarget, 3, false);
			pEudemon->SendChartInfo(pTarget, false);
		}
	}

	for(int j = setDel.size() - 1; j >= 0; j--)
		DelItem(setDel[j], 0);

	CMsgName	msgName;
	if(msgName.Create(127, pTarget->GetName(), 0))
		m_pUser->SendMsg(&msgName);
}

void CBooth::SendGoodsRemote(CUser* pTarget, bool bShowName)
{
	CHECK(pTarget);
	CHECK(m_pUser);

	CMsgName	msgName;
	IF_OK(msgName.Create( NAMEACT_REMOTE_BOOTH_OWNER_NAME, m_pUser->GetName(), this->GetBoothNum() ))
		pTarget->SendMsg(&msgName);

	vector<OBJID>	setDel;
	for(int i = 0; i < m_setGoods.size(); i++)
	{
		OBJID	idItem	= m_setGoods[i].idItem;
		int		nMoney	= m_setGoods[i].nMoney;
		int		nEmoney	= m_setGoods[i].nEmoney;
		CItem* pItem = m_pUser->GetItem(idItem);
		if(pItem)
		{
			CMsgItemInfoEx	msg;
			if(nEmoney > 0)
			{
				IF_OK(msg.Create(pItem, GetBoothNum(), nEmoney, ITEMINFOEX_BOOTH_REMOTE_EMONEY))
					pTarget->SendMsg(&msg);
			}
			else
			{
				IF_OK(msg.Create(pItem, GetBoothNum(), nMoney, ITEMINFOEX_BOOTH_REMOTE))
					pTarget->SendMsg(&msg);
			}
		}
		else
		{
			setDel.push_back(idItem);
		}

		CEudemon* pEudemon = m_pUser->QueryEudemonByItemID(idItem);
		if(pEudemon)
		{
			pEudemon->SendAllAttrib(pTarget, 14, false);
			pEudemon->SendChartInfo(pTarget, false);
		}
	}

	for(int j = setDel.size() - 1; j >= 0; j--)
		DelItem(setDel[j], 2);

	if(m_pUser->GetID() != pTarget->GetID() && bShowName)
	{
		CMsgName	msg;
		if(msg.Create(127, pTarget->GetName(), 1))
			m_pUser->SendMsg(&msg);
	}
}

void CBooth::EnterMap(int nPosX, int nPosY, int nDir)
{
	if(m_bEnterMap)
		return ;

	void* pTemp;
	if(m_pUser->GetMap()->QueryObjInPos(nPosX, nPosY, OBJ_BOOTH, IPP_OF(pTemp)))
		return ;

	m_nPosX		= nPosX;
	m_nPosY		= nPosY;
	m_nDir		= nDir;
	m_pMap->EnterRoom(QueryMapThing());

	CMsgNpcInfo	msg;

	int nBoothType = m_bPart9 ? 34 : _BOOTH_NPC;
	IF_OK(msg.Create(GetID(), nBoothType, NPCSORT_NONE, (BOOTH_LOOK/10)*10 + m_nDir, GetPosX(), GetPosY(), 0, 0, m_pUser->GetName(), this->GetBoothNum()))
		m_pMap->BroadcastBlockMsg(QueryMapThing(), &msg);
	if(strlen(m_szCryOut))
	{
		CMsgTalk msg;
		IF_OK_ (msg.Create(m_pUser->GetName(), ALLUSERS_NAME, m_szCryOut, NULL, 0xffffff, _TXTATR_CRYOUT))
			m_pMap->BroadcastBlockMsg(QueryMapThing(), &msg);
	}

	m_bEnterMap	= true;
}

void CBooth::LeaveMap()
{
	if(!m_bEnterMap)
		return ;

	CMsgNpc	msg;
	IF_OK(msg.Create(EVENT_LEAVEMAP, GetID(), 0, m_pUser->GetID()))
		m_pMap->BroadcastBlockMsg(QueryMapThing(), &msg);

	m_pMap->LeaveRoom(QueryMapThing());

	m_bEnterMap	= false;
}

void CBooth::SendBusInfo(CUser* pUser)
{
	CHECK(pUser);

	CNpc* pNpc = NULL;
	IRole* pRole = NULL;
	if(m_dwPart10 && (pRole = RoleManager()->QueryRole(m_dwPart10)) && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetType() == 33)
		pNpc->SendBusInfo(pUser);
}

int CBooth::GetBoothNum()
{
	if(!m_dwPart10)
		return -1;

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(m_dwPart10);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return 0;

	return pNpc->GetInt(NPCDATA_DATA0);
}
