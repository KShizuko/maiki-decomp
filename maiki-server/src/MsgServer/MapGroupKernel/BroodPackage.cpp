#include "AllMsg.h"
#include "BroodPackage.h"
#include "MapGroup.h"
#include "User.h"
#include "Item.h"
#include "UserPackage.h"
#include "MsgEudPackage.h"
#include "EudemonInfo.h"
#include "Eudemon.h"
#include "UserManager.h"
#include "UserStatusSave.h"

MYHEAP_IMPLEMENTATION(CBroodPackage,s_heap)
CBroodPackage::CBroodPackage()		{ m_nType = 0; m_setItem = NULL; m_pOwner = NULL; m_ucMsgType = 0; m_bPart13 = false; m_nSize = 0; }
CBroodPackage::~CBroodPackage()
{
	SAFE_RELEASE(m_setItem);
}
bool CBroodPackage::Create(CUser* pUser, int nType, int nSize, IDatabase* pDb, IRecordset* pRes)
{
	CHECKF(pUser);
	CHECKF(nType == _STORE_EUD_BROOD_PACKAGE);
	CHECKF(nSize <= PACKAGE_LIMIT);

	m_nType		= nType;
	m_nSize		= nSize;
	m_pOwner	= pUser;
	pUser->GetID();
	pUser->GetID();
	m_ucMsgType	= MSGPACKAGE_TYPE_EUD_BROOD_PACKAGE;

	if(m_setItem)
		m_setItem->Release();
	m_setItem	= CItemSet::CreateNew(true);
	CHECKF(m_setItem);

	if(!pRes)
		return true;
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		if(i >= m_nSize)
			break;
		CItem* pItem = CItem::CreateNew();
		IF_OK(pItem)
		{
			if(pItem->CreateByEudemonRes(pRes))
			{
				IF_OK(pItem->IsEudemonEgg() || pItem->IsEudemon())
				{
					if(pItem->IsEudemonEgg() && pItem->GetInt(ITEMDATA_AVAILABLETIME) != 0)
					{
						int nSecs = UserManager()->QueryUserStatusSave()->GetEggTime(pUser->GetID(), pItem->GetID());
						pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND) - __max(nSecs, 0), false);
					}
					m_setItem->AddObj(pItem);
				}
			}
			else
			{
				pItem->ReleaseByOwner();
			}
		}
	}
	return true;
}
int CBroodPackage::GetHatchLeftTime(CItem* pEgg, int nHatchSecs)
{
	CHECKF(pEgg);
	if(!pEgg->IsEudemonEgg())
		return 0;

	int nLeft = pEgg->GetInt(ITEMDATA_AVAILABLETIME) + (nHatchSecs - (int)::TimeGet(TIME_SECOND));
	return nLeft > 0 ? nLeft : 0;
}
bool CBroodPackage::CheckIn(CItem* pItem, bool bUpdate)
{
	CHECKF(pItem && m_pOwner);
	if(GetAmount() >= GetPackageSize())
		return false;
	if(!pItem->IsEudemonEgg())
		return false;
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
	info.nRemainSecs	= GetHatchLeftTime(pItem, 3600);
	info.dwRelationship	= eud.GetData(EUDEMONDATA_RELATIONSHIP);
	CMsgEudPackage	msg;
	CHECKF(msg.Create(MSGPACKAGE_CHECKIN, m_pOwner->GetID(), &info, 1, m_ucMsgType));
	m_pOwner->SendMsg(&msg);
	DEBUG_CATCH("CPackage::CheckIn ERROR!")
	return true;
}
CItem* CBroodPackage::CheckOut(OBJID idItem, bool bUpdate)
{
	CHECKF(m_nType == _STORE_EUD_BROOD_PACKAGE);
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
void CBroodPackage::HatchEggs(bool bForce, int nSpeedUpMinutes)
{
	CHECK(m_pOwner);

	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(!pItem || !pItem->IsEudemonEgg())
			continue;
		if(!bForce)
		{
			int nSpeedUpSecs = nSpeedUpMinutes * 60;
			if((DWORD)GetHatchLeftTime(pItem, 3600) > (DWORD)nSpeedUpSecs)
			{
				if((DWORD)nSpeedUpMinutes > 0)
					pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND) - nSpeedUpSecs, false);
				continue;
			}
		}
		CEudemon::Hatch(m_pOwner, pItem, true);
	}
}
bool CBroodPackage::SendInfo(int nSpeedUpMinutes)
{
	CHECKF(m_pOwner);
	CHECKF(m_nType == _STORE_EUD_BROOD_PACKAGE);
	HatchEggs(false, nSpeedUpMinutes);
	int nCount	= 0;
	int nAction	= MSGPACKAGE_QUERYLIST;
	EUDPACKAGE_RECORD	buf[PACKAGE_LIMIT];
	for(int i = 0; i < m_setItem->GetAmount(); i++)
	{
		CItem* pItem = m_setItem->GetObjByIndex(i);
		if(!pItem || nCount >= PACKAGE_LIMIT)
			break;
		memset(&buf[nCount], 0, sizeof(buf[nCount]));
		::FillEudPackageRecord(&buf[nCount], pItem, 3600, false);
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
	return true;
}
CItem* CBroodPackage::GetItemByID(OBJID idItem)
{
	return m_setItem->GetObj(idItem);
}
int CBroodPackage::GetAmount()
{
	return m_setItem->GetAmount();
}
CItem* CBroodPackage::GetItemByIndex(int nIndex)
{
	if(nIndex >= 0 && nIndex < m_setItem->GetAmount())
		return m_setItem->GetObjByIndex(nIndex);
	return NULL;
}
void CBroodPackage::Part14()
{
}
bool CBroodPackage::SetPackageSize(int nSize)
{
	if(nSize >= 0 && nSize <= 6)
	{
		m_nSize	= nSize;
		return true;
	}
	return false;
}
