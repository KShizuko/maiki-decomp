#include "AllMsg.h"
#include "MapItem.h"
#include "MapGroup.h"
#include "ItemData.h"
#include "MsgMapItem.h"
#include "CounterMgr.h"
#include "GameMap.h"
MYHEAP_IMPLEMENTATION(CMapItem,s_heap)
CMapItem::CMapItem()
{
	SetObjType(OBJ_MAPITEM);
	memset(&m_Info, 0, sizeof(m_Info));

	m_pItem = NULL;
	m_pMap = NULL;
}

CMapItem::~CMapItem()
{
	if (m_pItem)
	{
		OBJID idType = m_Info.idType;
		if ((CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON_EGG)
			|| (CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON))
		{
			if (CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON)
			{
				CEudemonData* pEudemon = m_pItem->QueryEudemonData();
				if (pEudemon)
					CounterMgr()->EudStarDownAll(pEudemon->GetInt(EUDEMONDATA_ITEM_TYPE), pEudemon->GetInt(EUDEMONDATA_STAR_LEV)/100);
			}
			m_pItem->DeleteRecord();
		}
		else
			m_pItem->DeleteToCache();
		SAFE_RELEASE(m_pItem);
	}

	if (m_pMap)
	{
		m_pMap->LeaveRoom(QueryMapThing());

		CMsgMapItem	msg;
		if(msg.Create(MSGMAPITEM_DELETE, this))
			m_pMap->BroadcastBlockMsg(QueryMapThing(), &msg);
	}
}

bool CMapItem::Create(OBJID idNewMapItem, CGameMap* pMap, POINT pos, OBJID idType, OBJID idOwner, int nMagic2, int nMagic3, bool bUnIdent, int nUserLuck)
{
	CHECKF(pMap);
	CHECKF(idType != ID_NONE);

	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	if(!pType)
	{
		DataLogSave("Monster drop error: wrong item_type[%u]!", idType);
		return false;
	}

	m_tAlive.SetInterval(MAPITEM_MONSTER_ALIVESECS);
	m_tAlive.Update();
	m_pMap		= pMap;
	m_nPosX		= pos.x;
	m_nPosY		= pos.y;

	memset(&m_Info, 0, sizeof(m_Info));
	m_id			= idNewMapItem;
	m_Info.id			= ID_NONE;
	m_Info.idType		= pType->GetKey();
	m_Info.idOwner		= ID_NONE;
	m_Info.idPlayer		= idOwner;
	m_Info.nAmount		= pType->GetInt(ITEMTYPEDATA_AMOUNT);
	m_Info.nAmountLimit		= pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT);

	if(m_Info.nAmount > 1)
	{
		int nRate = 50 - nUserLuck;
		if (::RandGet(100) < nRate)
			m_Info.nAmount = m_Info.nAmount * (::RandGet(15) + 20) / 100;
		else
			m_Info.nAmount = m_Info.nAmount * (::RandGet(15) + 35) / 100;
		m_Info.nAmount = ::CutTrail(1, m_Info.nAmount);
	}

	m_Info.nIdent		= pType->GetInt(ITEMTYPEDATA_IDENT);
	m_Info.nPosition	= ITEMPOSITION_GROUND;
	if (CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_SPRITE)
	{
		int nGrowth			= pType->GetInt(ITEMTYPEDATA_GROWTH_ORIGINAL) + ::RandGet(41) - 20;
		if ((idType/1000)%10 == _SPRITE_ADDITION_SOUL)
			nGrowth			= __min(MAX_SOUL_SPRITE_GROWTH, nGrowth);
		else
			nGrowth			= __min(MAX_SPRITE_GROWTH, nGrowth);
		nGrowth			= __max(0, nGrowth);
		m_Info.nData	= nGrowth;
	}
	else
		m_Info.nData	= 0;

	m_Info.nGem1		= pType->GetInt(ITEMTYPEDATA_GEM1);
	m_Info.nGem2		= pType->GetInt(ITEMTYPEDATA_GEM2);
	m_Info.nMagic1		= pType->GetInt(ITEMTYPEDATA_MAGIC1);

	if (nMagic2)
		m_Info.nMagic2	= nMagic2;
	else
		m_Info.nMagic2	= pType->GetInt(ITEMTYPEDATA_MAGIC2);

	if (nMagic3)
		m_Info.nMagic3	= nMagic3;
	else
		m_Info.nMagic3	= pType->GetInt(ITEMTYPEDATA_MAGIC3);

	if (bUnIdent)
		m_Info.nIdent	|= _ITEM_STATUS_NOT_IDENT;

	if(idOwner != ID_NONE)
	{
		m_tPriv.SetInterval(MAPITEM_PRIV_SECS);
		m_tPriv.Update();
	}

	m_pMap->EnterRoom(QueryMapThing());

	BroadcastShow();

	return true;
}

bool CMapItem::Create(OBJID idNewMapItem, CGameMap* pMap, POINT pos, ItemInfoStruct* pInfo, OBJID idOwner)
{
	CHECKF(pMap);
	CHECKF(pInfo);

	int nAliveSecs = CalcAliveSecs(pInfo->idType);
	m_tAlive.SetInterval(nAliveSecs);
	m_tAlive.Update();
	if(nAliveSecs > 240)
		ASSERT(!"MapItem::Create nAliveSecs");
	m_pMap		= pMap;
	m_nPosX		= pos.x;
	m_nPosY		= pos.y;

	memcpy(&m_Info, pInfo, sizeof(m_Info));
	m_id			= idNewMapItem;
	m_Info.idOwner		= ID_NONE;
	m_Info.idPlayer		= idOwner;
	m_Info.nPosition	= ITEMPOSITION_GROUND;
	::SafeCopy(m_Info.szName, pInfo->szName, _MAX_NAMESIZE);

	if(idOwner != ID_NONE)
	{
		m_tPriv.SetInterval(MAPITEM_PRIV_SECS);
		m_tPriv.Update();
	}

	m_pMap->EnterRoom(QueryMapThing());

	BroadcastShow();

	return true;
}

bool CMapItem::CreateByItem(OBJID idNewMapItem, CGameMap* pMap, const POINT& pos, CItem* pItem, OBJID idOwner)
{
	CHECKF(pMap);
	CHECKF(pItem);

	pItem->SetInt(ITEMDATA_OWNERID, ID_NONE, true);
	pItem->GetInfo(&m_Info);

	int nAliveSecs = CalcAliveSecs(m_Info.idType);
	m_tAlive.SetInterval(nAliveSecs);
	m_tAlive.Update();
	if(nAliveSecs > 240)
		ASSERT(!"MapItem::Create nAliveSecs");
	m_pMap		= pMap;
	m_nPosX		= pos.x;
	m_nPosY		= pos.y;

	m_id			= idNewMapItem;
	m_pItem			= pItem;
	m_Info.idOwner		= ID_NONE;
	m_Info.idPlayer		= idOwner;
	m_Info.nPosition	= ITEMPOSITION_GROUND;

	if(idOwner != ID_NONE)
	{
		m_tPriv.SetInterval(MAPITEM_PRIV_SECS);
		m_tPriv.Update();
	}

	m_pMap->EnterRoom(QueryMapThing());

	BroadcastShow();

	return true;
}

bool CMapItem::CreateMoney(OBJID idNewMapItem, CGameMap* pMap, POINT pos, DWORD dwMoney, OBJID idOwner )
{
	CHECKF(pMap);
	CHECKF(idNewMapItem);
	int nAliveSecs = dwMoney/25 + 30;
	if(nAliveSecs >= MAPITEM_USERMAX_ALIVESECS)
		nAliveSecs = MAPITEM_USERMAX_ALIVESECS;

	m_tAlive.SetInterval(nAliveSecs);
	m_tAlive.Update();
	if(nAliveSecs > 240)
		ASSERT(!"MapItem::Create nAliveSecs");
	m_pMap		= pMap;
	m_nPosX		= pos.x;
	m_nPosY		= pos.y;

	OBJID idType = ID_NONE;
	if(dwMoney <= SMALLHEAPMONEY_LIMIT)
		idType	= SMALLHEAPMONEY_TYPE;
	else if(dwMoney <= MIDDLEHEAPMONEY_LIMIT)
		idType	= MIDDLEHEAPMONEY_TYPE;
	else if(dwMoney <= BIGHEAPMONEY_LIMIT)
		idType	= BIGHEAPMONEY_TYPE;
	else if(dwMoney <= SMALLHEAPGOLD_LIMIT)
		idType	= SMALLHEAPGOLD_TYPE;
	else if(dwMoney <= MIDDLEHEAPGOLD_LIMIT)
		idType	= MIDDLEHEAPGOLD_TYPE;
	else
		idType	= BIGHEAPGOLD_TYPE;

	memset(&m_Info, 0, sizeof(m_Info));
	m_id			= idNewMapItem;
	m_Info.id			= ID_NONE;
	m_Info.idType		= idType;
	m_Info.idOwner		= ID_NONE;
	m_Info.idPlayer		= idOwner;
	m_Info.nAmount		= dwMoney;
	m_Info.nAmountLimit		= 0xFFFFFFFF;
	m_Info.nIdent		= 0;
	m_Info.nPosition	= ITEMPOSITION_GROUND;
	m_Info.nData		= 0;
	m_Info.nGem1		= 0;
	m_Info.nGem2		= 0;
	m_Info.nMagic1		= 0;
	m_Info.nMagic2		= 0;
	m_Info.nMagic3		= 0;

	if(idOwner != ID_NONE)
	{
		m_tPriv.SetInterval(MAPITEM_PRIV_SECS);
		m_tPriv.Update();
	}

	m_pMap->EnterRoom(QueryMapThing());

	BroadcastShow();

	return true;
}

void CMapItem::SendShow(IRole* pRole)
{
	CHECK(m_pMap);

	CMsgMapItem	msg;
	if(msg.Create(MSGMAPITEM_CREATE, this))
		pRole->SendMsg(&msg);
}

void CMapItem::BroadcastShow()
{
	CHECK(m_pMap);

	CMsgMapItem	msg;
	if(msg.Create(MSGMAPITEM_CREATE, this))
		m_pMap->BroadcastBlockMsg(QueryMapThing(), &msg);
}

bool CMapItem::IsNonsuchItem()
{
	if(m_pItem && m_pItem->IsNonsuchItem())
		return true;
	if(CItem::IsNonsuchType(m_Info.idType))
		return true;

	int nGem1 = m_Info.nGem1 % 10;
	int nGem2 = m_Info.nGem2 % 10;
	if(CItem::IsType(m_Info.idType, ITEMTYPE_weapon) || CItem::IsType(m_Info.idType, ITEMTYPE_finery) || CItem::IsShield(m_Info.idType))
	{
		if(nGem1 || nGem2)
			return true;
	}
	return m_Info.nMagic3 >= 7;
}

int CMapItem::CalcAliveSecs(OBJID idType)
{
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	if(!pType)
		return MAPITEM_USERMAX_ALIVESECS;

	int nAliveSecs = pType->GetInt(ITEMTYPEDATA_PRICE)/500 + 30;
	if(nAliveSecs < MAPITEM_USERMAX_ALIVESECS)
		return nAliveSecs;
	return MAPITEM_USERMAX_ALIVESECS;
}
