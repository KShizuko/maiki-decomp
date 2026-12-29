#include "AllMsg.h"
#include "UserHatchBatchPackage.h"
#include "MapGroup.h"
#include "User.h"
#include "Item.h"
#include "GameConfig.h"

MYHEAP_IMPLEMENTATION(CUserHatchBatchPackage,s_heap)

CUserHatchBatchPackage::CUserHatchBatchPackage()
{
	m_nType		= 0;
	m_setItem	= NULL;
	m_pOwner	= NULL;
	m_bNotified	= false;
}

CUserHatchBatchPackage::~CUserHatchBatchPackage()
{
	SAFE_RELEASE(m_setItem);
}
bool CUserHatchBatchPackage::Create(CUser* pUser, int nType, int nMaxAmount, IDatabase* pDb, IRecordset* pRes)
{
	CHECKF(pUser);
	CHECKF(nType == _STORE_USERHATCHBATCHPACKAGE);

	m_nType		= nType;
	m_pOwner	= pUser;
	pUser->GetID();
	pUser->GetID();
	m_ucMsgType	= 120;

	if(m_setItem)
		m_setItem->Release();
	m_setItem	= CItemSet::CreateNew(true);
	CHECKF(m_setItem);

	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			if(i >= nMaxAmount)
				break;
			CItem* pItem = CItem::CreateNew();
			IF_OK(pItem)
			{
				if(pItem->CreateByEudemonRes(pRes))
				{
					IF_OK(pItem->IsEudemonEgg() || pItem->IsEudemon())
						m_setItem->AddObj(pItem);
				}
				else
				{
					pItem->ReleaseByOwner();
				}
			}
		}
	}
	return true;
}

#include "UserPackage.h"
#include "MsgEudPackage.h"
#include "EudemonInfo.h"
#include "BegTradeMgr.h"
#include "Eudemon.h"
bool CUserHatchBatchPackage::CheckIn(CItem* pItem, bool bUpdate)
{
	CHECKF(pItem && m_pOwner && m_setItem);
	if(GetAmount() >= GetLimit())
		return false;
	if(!pItem->IsEudemonEgg())
		return false;
	int nHatchTime = GetHatchTime();
	DEBUG_TRY
	pItem->SetInt(ITEMDATA_OWNERID, m_pOwner->GetID(), false);
	pItem->SetInt(ITEMDATA_PLAYERID, m_pOwner->GetID(), false);
	pItem->SetInt(ITEMDATA_POSITION, m_nType, bUpdate);
	m_setItem->AddObj(pItem);
	EUDPACKAGE_RECORD	info;
	memset(&info, 0, sizeof(info));
	CEudemonInfo	eud(pItem);
	info.idItem			= pItem->GetID();
	info.idType			= pItem->GetInt(ITEMDATA_TYPE);
	info.nRemainSecs	= GetRemainTime(pItem, nHatchTime);
	info.dwRelationship	= eud.GetData(EUDEMONDATA_RELATIONSHIP);
	CMsgEudPackage	msg;
	CHECKF(msg.Create(MSGPACKAGE_CHECKIN, m_pOwner->GetID(), &info, 1, m_ucMsgType));
	m_pOwner->SendMsg(&msg);
	DEBUG_CATCH("CPackage::CheckIn ERROR!")
	return true;
}
CItem* CUserHatchBatchPackage::CheckOut(OBJID idItem, bool bUpdate)
{
	CHECKF(m_nType == _STORE_USERHATCHBATCHPACKAGE && m_setItem);
	CItem* pItem = m_setItem->GetObj(idItem);
	if(!pItem)
		return NULL;
	pItem->SetInt(ITEMDATA_OWNERID, m_pOwner->GetID(), false);
	pItem->SetInt(ITEMDATA_PLAYERID, m_pOwner->GetID(), false);
	pItem->SetInt(ITEMDATA_POSITION, m_pOwner->QueryPackage()->GetItemPosition(pItem), bUpdate);
	m_setItem->PopObj(idItem);
	CMsgEudPackage	msg;
	CHECKF(msg.Create(MSGPACKAGE_CHECKOUT, m_pOwner->GetID(), idItem, m_ucMsgType));
	m_pOwner->SendMsg(&msg);
	return pItem;
}
bool CUserHatchBatchPackage::SendInfo()
{
	CHECKF(m_pOwner && m_setItem);
	CHECKF(m_nType == _STORE_USERHATCHBATCHPACKAGE);
	ProcessHatch(false);
	int nCount	= 0;
	int nAction	= MSGPACKAGE_QUERYLIST;
	int nAmount	= m_setItem->GetAmount();
	if(nAmount >= 40)
		nAmount	= 40;
	int nHatchTime	= GetHatchTime();
	EUDPACKAGE_RECORD	buf[PACKAGE_LIMIT];
	for(int i = 0; i < nAmount; i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(!pItem || nCount >= PACKAGE_LIMIT)
			break;
		::FillEudPackageRecord(&buf[nCount], pItem, nHatchTime, false);
		nCount++;
		if(nCount >= 10)
		{
			CMsgEudPackage	msg;
			CHECKF(msg.Create(nAction, m_pOwner->GetID(), buf, nCount, m_ucMsgType));
			m_pOwner->SendMsg(&msg);
			nCount	= 0;
			nAction	= MSGPACKAGE_QUERYLIST2;
		}
	}
	if(nCount > 0)
	{
		CMsgEudPackage	msg;
		CHECKF(msg.Create(nAction, m_pOwner->GetID(), buf, nCount, m_ucMsgType));
		m_pOwner->SendMsg(&msg);
	}
	for(int i = 0; i < nAmount; i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(!pItem || nCount >= PACKAGE_LIMIT)
			continue;
		if(pItem->IsEudemon())
		{
			CEudemonInfo	eud(pItem);
			if((eud.GetData(EUDEMONDATA_RELATIONSHIP) & 0x0D) == 0)
				BegTradeMgr()->OfferEudemon(m_pOwner, pItem, true, false, true);
		}
	}
	return true;
}
int CUserHatchBatchPackage::GetLimit()
{
	CHECKF(m_pOwner);
	int nLimit = 0;
	if(m_pOwner->GetVipLevel() >= 4)
		nLimit	= 40;
	else if(m_pOwner->GetLev() >= 100)
		nLimit	= 30;
	else if((m_pOwner->GetVipLevel() >= 1 && m_pOwner->GetVipLevel() <= 3) || (m_pOwner->GetLev() >= 80 && m_pOwner->GetLev() <= 99))
		nLimit	= 25;
	else if(m_pOwner->GetLev() >= 50 && m_pOwner->GetLev() <= 79)
		nLimit	= 15;
	nLimit	+= m_pOwner->QueryUserData()->GetExtraHatchSize();
	if(nLimit > 40)
		nLimit	= 40;
	return nLimit;
}

int CUserHatchBatchPackage::GetAmount()
{
	CHECKF(m_setItem);
	return m_setItem->GetAmount();
}
void CUserHatchBatchPackage::OpenHatchShip()
{
	CHECK(m_pOwner);

	int nSize	= GetLimit();
	int nAmount	= GetAmount();
	if(nAmount > nSize)
		nSize	= nAmount;
	CMsgAction	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), 0, 0, 0, actionOpenEudBatchHatchShip, nSize))
		m_pOwner->SendMsg(&msg);
}

CItem* CUserHatchBatchPackage::GetItemByID(OBJID idItem)		{
	CHECKF(m_setItem);
	return m_setItem->GetObj(idItem);	}
CItem* CUserHatchBatchPackage::GetItemByIndex(int nIndex)
{
	CHECKF(m_setItem);
	int nAmount = m_setItem->GetAmount();	if(nAmount > 0 && nIndex >= 0 && nIndex < nAmount)	return m_setItem->GetObjByIndex(nIndex);
	return NULL;	}
bool CUserHatchBatchPackage::HasHatched()
{
	CHECKF(m_pOwner && m_setItem);

	int nHatchTime = GetHatchTime();
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(pItem && pItem->IsEudemonEgg() && GetRemainTime(pItem, nHatchTime) <= 0)
			return true;
	}
	return false;
}

void CUserHatchBatchPackage::ProcessHatch(bool bForce)
{
	m_bNotified	= false;
	CHECK(m_pOwner && m_setItem);
	int nHatchTime = GetHatchTime();
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(pItem && pItem->IsEudemonEgg() && (bForce || GetRemainTime(pItem, nHatchTime) <= 0))
			CEudemon::Hatch(m_pOwner, pItem, true);
	}
}
int CUserHatchBatchPackage::GetHatchTime()
{
	CHECKF(m_pOwner);

	int nHatchTime = 43200;
	CConfigData* pConfig = ConfigSet()->QueryConfig(3100 + m_pOwner->GetVipLevel());
	if(pConfig)
		nHatchTime	= pConfig->GetInt(CONFIGDATA_DATA1);
	return nHatchTime;
}

int CUserHatchBatchPackage::GetRemainTime(CItem* pEgg, int nHatchTime)
{
	CHECKF(pEgg);
	if(!pEgg->IsEudemonEgg())
		return 0;

	int nRemain = nHatchTime - (int)::TimeGet(TIME_SECOND) + pEgg->GetInt(ITEMDATA_AVAILABLETIME);
	return nRemain > 0 ? nRemain : 0;
}

void CUserHatchBatchPackage::CheckHatchNotify(int nArg)
{
	if(!m_bNotified && HasHatched() && m_pOwner)
	{
		m_bNotified	= true;
		CMsgName	msgStatus;
		IF_OK(msgStatus.CreateHead(NAMEACT_TELL_EUDHATCH, 1))
			m_pOwner->SendMsg(&msgStatus);
	}
}
