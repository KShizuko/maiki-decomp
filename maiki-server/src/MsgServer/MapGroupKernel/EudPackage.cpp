#include "AllMsg.h"
#include "EudPackage.h"
#include "MapGroup.h"
#include "User.h"
#include "Item.h"
#include "UserPackage.h"
#include "MsgEudPackage.h"
#include "BroodPackage.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "GameLogicFunc.h"
#include "UserManager.h"

MYHEAP_IMPLEMENTATION(CEudPackage,s_heap)
CEudPackage::CEudPackage(int nSize)		{ m_nType = _STORE_NONE; m_nSize = nSize; m_setItem = NULL; m_idOwner = ID_NONE; m_idPlayer = ID_NONE; m_ucMsgType = 0; }
CEudPackage::~CEudPackage()
{
	if(m_setItem)
		m_setItem->Release();
}
bool CEudPackage::Create(int nType, OBJID idOwner, OBJID idPlayer, IDatabase* pDb)
{
	CHECKF(nType ==_STORE_EUDEMONBROODER || nType == _STORE_EUDEMONITEM || nType == _STORE_EUDEMONITEM_VIP || nType == _STORE_EUDBATCHBROOD_PACKAGE || nType == _STORE_EUDEMONBROODER_VIP || nType == _STORE_EUDTRUSTEESHIP);

	if(nType == m_nType && idOwner == m_idOwner && idPlayer == m_idPlayer)
		return true;

	m_nType		= nType;
	m_idOwner	= idOwner;
	m_idPlayer	= idPlayer;
	m_ucMsgType	= 0;
	if(nType == _STORE_EUDEMONBROODER)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_BROODER;
	else if(nType == _STORE_EUDEMONITEM)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_STORAGE;
	else if(nType == _STORE_EUDEMONBROODER_VIP)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_BROODER_VIP;
	else if(nType == _STORE_EUDTRUSTEESHIP)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP;
	else if(nType == _STORE_EUDBATCHBROOD_PACKAGE)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_BATCHBROODER;
	else if(nType == _STORE_EUDEMONITEM_VIP)
		m_ucMsgType	= MSGPACKAGE_TYPE_EUDEMON_STORAGE_VIP;

	if(m_setItem)
		m_setItem->Release();
	m_setItem	= CItemSet::CreateNew(true);
	CHECKF(m_setItem);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && player_id=%u && position=%d  LIMIT %d", _TBL_EUDEMON, idOwner, idPlayer, m_nType, PACKAGE_LIMIT);
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CItem* pItem = CItem::CreateNew();
			IF_OK(pItem)
			{
				if(pItem->CreateByEudemonRes(pRes))
					m_setItem->AddObj(pItem);
				else
					pItem->ReleaseByOwner();
			}
			pRes->MoveNext();
		}
	}

	CUser* pUser = UserManager()->GetUser(idPlayer);
	if(pUser)
	{
		CMsgEudPackage	msg;
		IF_OK(msg.Create(MSGPACKAGE_PACKAGE_SIZE, m_idOwner, NULL, 0, m_ucMsgType, this->GetPackageSize()))
			pUser->SendMsg(&msg);
	}
	if(pRes)
		pRes->Release();
	return true;
}
bool CEudPackage::CheckIn(CUser* pUser, CItem* pItem, bool bUpdate)
{
	CHECKF(m_nType != _STORE_NONE);
	CHECKF(pUser && pItem);
	if(!pItem->IsEudemon() && !pItem->IsEudemonEgg())
		return false;

	int nPosition	= m_nType;
	OBJID idPlayer	= IsPlayerPackage() ? pUser->GetID() : ID_NONE;
	pItem->SetInt(ITEMDATA_OWNERID, m_idOwner, false);
	pItem->SetInt(ITEMDATA_PLAYERID, idPlayer, false);
	pItem->SetInt(ITEMDATA_POSITION, nPosition, bUpdate);
	m_setItem->AddObj(pItem);
	EUDPACKAGE_RECORD	info;
	FillRecord(&info, pItem, pUser);
	CMsgEudPackage	msg;
	IF_OK(msg.Create(MSGPACKAGE_CHECKIN, m_idOwner, &info, 1, m_ucMsgType, this->GetPackageSize(), pItem->GetInt(ITEMDATA_PLAYERID)))
		pUser->SendMsg(&msg);
	pUser->QueryEudemonOfficial()->ChangePackage(pItem->GetID(), m_idOwner);
	return true;
}
CItem* CEudPackage::CheckOut(CUser* pUser, OBJID idItem, bool bUpdate)
{
	CHECKF(m_nType != _STORE_NONE);
	CHECKF(pUser);
	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return NULL;

	pItem->SetInt(ITEMDATA_OWNERID, pUser->GetID(), false);
	pItem->SetInt(ITEMDATA_PLAYERID, pUser->GetID(), false);
	pItem->SetInt(ITEMDATA_POSITION, pUser->QueryPackage()->GetItemPosition(pItem), bUpdate);
	m_setItem->PopObj(idItem);
	CMsgEudPackage	msg;
	IF_OK(msg.Create(MSGPACKAGE_CHECKOUT, m_idOwner, idItem, m_ucMsgType, this->GetPackageSize(), pItem->GetInt(ITEMDATA_PLAYERID)))
		pUser->SendMsg(&msg);
	return pItem;
}
bool CEudPackage::SendInfo(CUser* pUser)
{
	CHECKF(m_nType != _STORE_NONE);
	CHECKF(pUser);

	int nAction		= MSGPACKAGE_QUERYLIST;
	::TimeGet(TIME_SECOND);
	int nHatchSecs	= ::GetHatchSecs(pUser, m_nType);
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		IF_OK(pItem)
		{
			if(pItem->IsEudemonEgg()
					&& (m_nType == _STORE_EUDEMONBROODER || m_nType == _STORE_EUDEMONBROODER_VIP || m_nType == _STORE_EUDBATCHBROOD_PACKAGE)
					&& CBroodPackage::GetHatchLeftTime(pItem, nHatchSecs) == 0)
				CEudemon::Hatch(pUser, pItem, true);
		}
	}
	bool bFull		= (m_nType == _STORE_EUDBATCHBROOD_PACKAGE || m_nType == _STORE_EUDTRUSTEESHIP);
	EUDPACKAGE_RECORD	info[PACKAGE_LIMIT];
	int nCount		= 0;
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(!pItem || nCount >= PACKAGE_LIMIT)
			break;
		if(!::FillEudPackageRecord(&info[nCount], pItem, nHatchSecs, bFull))
		{
			ASSERT(!"EudPackage item is not eud type.");
			memset(&info[nCount], 0, sizeof(info[nCount]));
		}
		nCount++;
		if(nCount >= 10)
		{
			CMsgEudPackage	msg;
			IF_OK(msg.Create(nAction, m_idOwner, info, nCount, m_ucMsgType, this->GetPackageSize(), pItem->GetInt(ITEMDATA_PLAYERID)))
				pUser->SendMsg(&msg);
			nCount	= 0;
			nAction	= MSGPACKAGE_QUERYLIST2;
		}
	}
	CMsgEudPackage	msg;
	IF_OK(msg.Create(nAction, m_idOwner, info, nCount, m_ucMsgType, this->GetPackageSize(), m_idPlayer))
		pUser->SendMsg(&msg);
	return true;
}
CItem* CEudPackage::GetItemByID(OBJID idItem)
{
	return m_setItem->GetObj(idItem);
}
CItem* CEudPackage::GetItemByIndex(int nIndex)
{
	if(nIndex < 0 && nIndex >= m_setItem->GetAmount())
		return NULL;
	return m_setItem->GetObjByIndex(nIndex);
}
bool CEudPackage::FillRecord(EUDPACKAGE_RECORD* pInfo, CItem* pItem, CUser* pUser)
{
	bool bFull = (m_nType == _STORE_EUDBATCHBROOD_PACKAGE || m_nType == _STORE_EUDTRUSTEESHIP);
	return ::FillEudPackageRecord(pInfo, pItem, ::GetHatchSecs(pUser, m_nType), bFull);
}
