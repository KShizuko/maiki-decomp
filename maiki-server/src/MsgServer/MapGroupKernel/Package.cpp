#include "AllMsg.h"
#include "Package.h"
#include "User.h"
#include "MsgPackage.h"
#include "UserPackage.h"
#include "EudemonOfficial.h"
static bool FillPackageItemInfo(CItem* pItem, MsgPackageItemInfo* pInfo);
MYHEAP_IMPLEMENTATION(CPackage,s_heap)
CPackage::CPackage()
{
	m_nType		= _STORE_NONE;
	m_setItem	= NULL;
}

CPackage::~CPackage()
{
	if(m_setItem)
		m_setItem->Release();
}

bool CPackage::Create(int nType, OBJID idOwner, OBJID idPlayer, IDatabase* pDb)
{
	CHECKF(nType != _STORE_NONE);
	if(nType == m_nType && idOwner == m_idOwner && idPlayer == m_idPlayer)
		return true;

	m_nType		= nType;
	m_idOwner	= idOwner;
	m_idPlayer	= idPlayer;

	switch (m_nType)
	{
	case ITEMPOSITION_STORAGE:
		m_ucMsgType	= MSGPACKAGE_TYPE_STORAGE;
		break;
	case ITEMPOSITION_TRUNK:
		m_ucMsgType	= MSGPACKAGE_TYPE_TRUNK;
		break;
	case ITEMPOSITION_CHEST:
		m_ucMsgType	= MSGPACKAGE_TYPE_CHEST;
		break;
	case ITEMPOSITION_AUCTION_SYS_STORAGE:
	case ITEMPOSITION_AUCTION_STORAGE:
		m_ucMsgType    = MSGPACKAGE_TYPE_AUCTION_STORAGE;
		break;
	case ITEMPOSITION_USERLOSTITEM_STORAGE:
		m_ucMsgType    = MSGPACKAGE_TYPE_USERLOSTITEM;
		break;
	default:
		m_ucMsgType = MSGPACKAGE_TYPE_NONE;
		break;
	};

	if(m_setItem)
		m_setItem->Release();
	m_setItem	= CItemSet::CreateNew(true);
	CHECKF(m_setItem);

	int	nPosition = m_nType;
	SQLBUF	szSQL;
	SQLBUF	szSQL2;
	bool	bEudemon	= false;
	if(m_ucMsgType == MSGPACKAGE_TYPE_AUCTION_STORAGE)
	{
		if(idPlayer == 0)
		{
			sprintf(szSQL,"SELECT * FROM %s WHERE owner_id=%u && position=%d", _TBL_ITEM, idOwner, nPosition );
			sprintf(szSQL2,"SELECT * FROM %s WHERE owner_id=%u && position=%d", _TBL_EUDEMON, idOwner, nPosition);
		}
		else
		{
			sprintf(szSQL,"SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u LIMIT 6",_TBL_ITEM, idOwner, nPosition, idPlayer);
			sprintf(szSQL2,"SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u LIMIT 6",_TBL_EUDEMON, idOwner, nPosition, idPlayer);
		}
		bEudemon	= true;
	}
	else if(m_ucMsgType == MSGPACKAGE_TYPE_USERLOSTITEM)
	{
		sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u LIMIT %d", _TBL_ITEM, idOwner, nPosition, idPlayer, 25);
		sprintf(szSQL2, "SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u LIMIT %d", _TBL_EUDEMON, idOwner, nPosition, idPlayer, 25);
		bEudemon	= true;
	}
	else
		sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u  LIMIT %d", _TBL_ITEM, idOwner, nPosition, idPlayer, 100);
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++,pRes->MoveNext())
		{
			CItem* pItem = CItem::CreateNew();
			ASSERT(pItem);
			if(!pItem)
				continue;

			if(pItem->CreateByRes(pRes))
			{
				m_setItem->AddObj(pItem);
			}
			else
				pItem->ReleaseByOwner();
		}
		pRes->Release();
	}
	if(bEudemon)
	{
		IRecordset* pRes2 = pDb->CreateNewRecordset(szSQL2, true);
		if(pRes2)
		{
			for(int i = 0; i < pRes2->RecordCount(); i++,pRes2->MoveNext())
			{
				CItem* pItem = CItem::CreateNew();
				IF_OK(pItem)
				{
					if(pItem->CreateByEudemonRes(pRes2))
						m_setItem->AddObj(pItem);
					else
						pItem->Release();
				}
			}
		}
	}

	return true;
}

bool CPackage::Create(int nType, OBJID idOwner, OBJID idPlayer, IRecordset* pRes)
{
	CHECKF(nType == ITEMPOSITION_STORAGE);
	CHECKF(m_setItem == NULL);
	if(nType == m_nType && idOwner == m_idOwner && idPlayer == m_idPlayer)
		return true;

	m_nType		= nType;
	m_idOwner	= idOwner;
	m_idPlayer	= idPlayer;
	m_ucMsgType	= MSGPACKAGE_TYPE_STORAGE;

	m_setItem	= CItemSet::CreateNew(true);
	CHECKF(m_setItem);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++,pRes->MoveNext())
		{
			CItem* pItem = CItem::CreateNew();
			IF_OK(pItem)
			{
				if(pItem->CreateByRes(pRes))
					m_setItem->AddObj(pItem);
				else
					pItem->ReleaseByOwner();
			}
		}
	}
	return true;
}

CItem* CPackage::AuctionGoodsBackOff(OBJID idOwner,OBJID idItem, bool bUpdate )
{
	CHECKF(idOwner != NULL);
	CHECKF(m_nType != _STORE_NONE);

	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return false;
	pItem->SetInt(ITEMDATA_OWNERID, idOwner, UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_PLAYERID, idOwner, UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_AUCTION_STORAGE, bUpdate);
	m_setItem->PopObj(idItem);
	return pItem;
}

bool CPackage::CheckIn(CUser* pUser, CItem* pItem, bool bUpdate )
{
	DEBUG_TRY
	CHECKF(m_nType != _STORE_NONE);
	CHECKF(pUser);
	CHECKF(pItem);

	if(m_nType == ITEMPOSITION_CHEST && !pItem->IsExchangeEnable())
	{
		return false;
	}

	int		nPosition = m_nType;
	OBJID	idPlayer = (IsPlayerPackage() ? pUser->GetID() : ID_NONE);
	pItem->SetInt(ITEMDATA_OWNERID, m_idOwner, UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_PLAYERID, idPlayer, UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_POSITION, nPosition, bUpdate);
	m_setItem->AddObj(pItem);

	MsgPackageItemInfo	info;
	FillPackageItemInfo(pItem, &info);

	CMsgPackage msg;
	CHECKF(msg.Create(MSGPACKAGE_CHECKIN, m_idOwner, &info, 1, m_ucMsgType, idPlayer));
	pUser->SendMsg(&msg);
	DEBUG_CATCH("CPackage::CheckIn ERROR!")

	int	nItemType	= pItem->GetInt(ITEMDATA_TYPE);
	if(CItem::IsEudemon(nItemType))
		pUser->QueryEudemonOfficial()->ChangePackage(pItem->GetID(), m_idOwner);
	return true;
}
CItem*	CPackage::CheckOut(OBJID idItem)
{
	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return false;
	m_setItem->PopObj(idItem);
	return pItem;
}
CItem* CPackage::CheckOut(CUser* pUser, OBJID idItem, bool bUpdate)
{
	CHECKF(m_nType != _STORE_NONE);

	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return false;

	pItem->SetInt(ITEMDATA_OWNERID, pUser->GetID(), UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_PLAYERID, pUser->GetID(), UPDATE_FALSE);
	pItem->SetInt(ITEMDATA_POSITION, pUser->QueryPackage()->GetItemPosition(pItem), bUpdate);
	m_setItem->PopObj(idItem);

	CMsgPackage msg;
	CHECKF(msg.Create(MSGPACKAGE_CHECKOUT, m_idOwner, idItem, m_ucMsgType, pUser->GetID()));
	pUser->SendMsg(&msg);
	return pItem;
}
bool CPackage::SendInfo(CUser* pUser)
{
	CHECKF(m_nType != _STORE_NONE);
	CHECKF(pUser);

	int nAction = MSGPACKAGE_QUERYLIST;
	MsgPackageItemInfo	buf[PACKAGE_LIMIT];
	int		nCount = 0;
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		CHECKF(nCount < PACKAGE_LIMIT);
		if(pItem)
		{
			FillPackageItemInfo(pItem, &buf[nCount]);

			++nCount;

			const int	ITEMS_PER_PAGE	= 10;
			if (nCount >= ITEMS_PER_PAGE)
			{
				CMsgPackage msg;
				CHECKF(msg.Create(nAction, m_idOwner, buf, nCount, m_ucMsgType, m_idPlayer));
				pUser->SendMsg(&msg);
				nCount = 0;
				nAction = MSGPACKAGE_QUERYLIST2;
			}
		}
	}

	if (nCount > 0)
	{
		CMsgPackage msg;
		CHECKF(msg.Create(nAction, m_idOwner, buf, nCount, m_ucMsgType, m_idPlayer));
		pUser->SendMsg(&msg);
	}
	return true;
}

int CPackage::GetItemType(int index)
{
	CHECKF(m_nType != _STORE_NONE);

	if(index >= 0 && index < m_setItem->GetAmount())
	{
		CItem* pItem = m_setItem->GetObjByIndex(index);
		if(pItem)
			return  pItem->GetInt(ITEMDATA_TYPE);
	}

	return ID_NONE;
}

int CPackage::GetWeight(OBJID idItem)
{
	CHECKF(m_nType != _STORE_NONE);

	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return ERROR_WEIGHT;

	return pItem->GetWeight();
}

OBJID CPackage::GetItemTypeByID(OBJID idItem)
{
	CHECKF(m_nType != _STORE_NONE);

	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return ID_NONE;

	return pItem->GetInt(ITEMDATA_TYPE);
}

static bool FillPackageItemInfo(CItem* pItem, MsgPackageItemInfo* pInfo)
{
	CHECKF(pItem && pInfo);
	memset(pInfo, 0, sizeof(MsgPackageItemInfo));

	pInfo->idItem			= pItem->GetID();
	pInfo->idItemType		= pItem->GetInt(ITEMDATA_TYPE);
	pInfo->usAmount			= pItem->GetInt(ITEMDATA_AMOUNT);
	pInfo->usAmountLimit	= pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
	pInfo->ucIdent			= pItem->GetInt(ITEMDATA_IDENT);
	pInfo->ucGem1			= pItem->GetInt(ITEMDATA_GEM1);
	pInfo->ucGem2			= pItem->GetInt(ITEMDATA_GEM2);
	pInfo->ucMagic1			= pItem->GetInt(ITEMDATA_MAGIC1);
	pInfo->ucMagic2			= pItem->GetInt(ITEMDATA_MAGIC2);
	pInfo->ucMagic3			= pItem->GetInt(ITEMDATA_MAGIC3);
	pInfo->nData			= pItem->GetInt(ITEMDATA_DATA);
	pInfo->dwLocked			= pItem->GetInt(ITEMDATA_LOCKED);
	pInfo->dwWarGhostExp	= pItem->GetInt(ITEMDATA_WARGHOSTEXP);
	pInfo->dwGemAtkType		= pItem->GetInt(ITEMDATA_GEMTYPE);
	pInfo->dwAvailableTime	= pItem->GetInt(ITEMDATA_AVAILABLETIME);
	pInfo->ucEudemonAttack1	= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK1);
	pInfo->ucEudemonAttack2	= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK2);
	pInfo->ucEudemonAttack3	= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK3);
	pInfo->ucEudemonAttack4	= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK4);
	pInfo->ucSpecialEffect	= pItem->GetInt(ITEMDATA_SPECIAL_EFFECT);
	pInfo->ucStatus			= pItem->GetStatus();
	::SafeCopy(pInfo->szForgeName, pItem->GetStr(ITEMDATA_FORGENAME), _MAX_NAMESIZE);
	::SafeCopy(pInfo->szName, pItem->GetStr(ITEMDATA_NAME), _MAX_NAMESIZE);
	if(pItem->GetInt(ITEMDATA_IDENT) & 1)
	{
		pInfo->ucIdent		= 1;
		DWORD	idType		= pInfo->idItemType;
		if(CItem::IsType(idType, ITEMTYPE_equipment))
			idType	= idType / 10 * 10 % 10000000;
		else if(CItem::IsType(idType, ITEMTYPE_spell))
			idType	= idType / 100 * 100 % 10000000;
		pInfo->idItemType	= idType;
	}
	if(pItem->IsPlunder())
		pInfo->ucIdent	|= 0x40;
	return true;
}

MYHEAP_IMPLEMENTATION(CUserStorage,s_heap)
CUserStorage::~CUserStorage()
{
	SAFE_RELEASE(m_pPackage);
}

bool CUserStorage::Create(CUser* pUser, IRecordset* pRes)
{
	CHECKF(!m_pPackage);
	CHECKF(pUser);

	m_pUser		= pUser;
	m_pPackage	= CPackage::CreateNew();
	CHECKF(m_pPackage);

	return m_pPackage->Create(ITEMPOSITION_STORAGE, 1005, pUser->GetID(), pRes);
}
