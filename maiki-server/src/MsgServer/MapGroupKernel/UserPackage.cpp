#include "AllMsg.h"
#include "MsgItemInfo.h"
#include "UserPackage.h"
#include "User.h"
#include "MapGroup.h"
#include "UserEudPackage.h"
#include "I_MDatabase.h"
extern I_MemDb*	g_pMemDb;

static CMyArray<int, _MAX_PACK_TYPE>	_MAX_PACK_SIZES(_MAX_PACK_SIZES_INIT, _MAX_PACK_TYPE);
MYHEAP_IMPLEMENTATION(CUserPackage, s_heap)

CUserPackage::CUserPackage()
{
	m_pOwner	= NULL;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		m_setItem[i] = CItemSet::CreateNew(true);
		if (!m_setItem[i])
		{
			::LogSave("error create UserPackage, CItemSet::CreateNew failed.");
		}
	}
}

CUserPackage::~CUserPackage()
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		if (m_setItem[i])
			SAFE_RELEASE (m_setItem[i]);
	}
}

bool CUserPackage::Create(CUser* pUser, IDatabase* pDb)
{
	CHECKF(pUser);
	CHECKF(pDb);

	ClearAll();

	m_pOwner = pUser;

	IRecordset*	pRes = g_pMemDb->GetRecordset(pUser->GetID(), 6);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CItemPtr	pItem = CItem::CreateNew();
			if(pItem)
			{
				if(pItem->CreateByRes(pRes))
				{
					AddItem(pItem, false);
				}
				else
				{
					LOGERROR("Player[%s] can't load item[%u]", m_pOwner->GetName(), pItem->GetID());
					pItem->ReleaseByOwner();
				}
			}

			pRes->MoveNext();
		}
	}
	IRecordset*	pRes2 = g_pMemDb->GetRecordset(pUser->GetID(), 10);
	if(pRes2)
	{
		for(int i = 0; i < pRes2->RecordCount(); i++)
		{
			CItemPtr	pItem = CItem::CreateNew();
			if(pItem)
			{
				if(pItem->CreateByEudemonRes(pRes2))
				{
					AddItem(pItem, false);
				}
				else
				{
					LOGERROR("Player[%s] can't load item[%u]", m_pOwner->GetName(), pItem->GetID());
					pItem->ReleaseByOwner();
				}
			}

			pRes2->MoveNext();
		}
	}
	if(pRes2)
		pRes2->Release();
	if(pRes)
		pRes->Release();
	return true;
}

bool CUserPackage::AddItem(CItem* pItem, bool bUpdate )
{
	CHECKF(pItem);
	CHECKF(m_pOwner);

	int nPosition = GetItemPosition(pItem);
	if (IsPackFull(nPosition))
		return false;

	int nPackType = GetPackType(nPosition);
	if (nPackType < 0)
		return false;

	if (pItem->GetInt(ITEMDATA_POSITION) != nPosition)
	{
		pItem->SetInt(ITEMDATA_POSITION, nPosition, true);
	}

	if (m_setItem[nPackType]->AddObj(pItem))
	{
		if(bUpdate)
			pItem->SaveInfo();

		return true;
	}
	return false;
}

bool CUserPackage::DelItem(OBJID idItem)
{
	CHECKF(m_pOwner);
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		CItemPtr pItem = m_setItem[i]->GetObj(idItem);
		if (pItem && CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_eudemon))
			m_pOwner->QueryEudemonPackage()->DelEudemonByItemID(pItem->GetID());
		if (m_setItem[i]->DelObj(idItem))
			return true;
	}
	return false;
}

CItem* CUserPackage::GetItem(OBJID idItem)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		CItemPtr pItem = m_setItem[i]->GetObj(idItem);
		if (pItem)
			return pItem;
	}
	return NULL;
}

CItem* CUserPackage::GetItemByType(OBJID idType)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && pItem->GetInt(ITEMDATA_TYPE) == idType)
				return pItem;
		}
	}
	return NULL;
}

void CUserPackage::GetItemsByType(std::vector<CItem*>& setItem, OBJID idType, int nPosition)
{
	setItem.clear();
	int nPackType = GetPackType(nPosition);
	if (nPackType < 0)
		return;

	int nSize = m_setItem[nPackType]->GetAmount();
	for (int j=0; j<nSize; j++)
	{
		CItemPtr pItem = m_setItem[nPackType]->GetObjByIndex(j);
		if (pItem && pItem->GetInt(ITEMDATA_TYPE) == idType)
			setItem.push_back(pItem);
	}
}

int CUserPackage::GetAmountByPosition(int nPosition)
{
	int nPackType = GetPackType(nPosition);
	if (nPackType < 0)
		return -1;

	int nCount = 0;
	int nSize = m_setItem[nPackType]->GetAmount();
	for (int j=nSize-1; j>=0; j--)
	{
		if (m_setItem[nPackType]->GetObjByIndex(j))
			++nCount;
	}
	return nCount;
}

CItem* CUserPackage::GetItemByIndex(int nPosition, int nIndex)
{
	int nPackType = GetPackType(nPosition);
	if (nPackType < 0)
		return NULL;

	if (nIndex < 0 || nIndex >= m_setItem[nPackType]->GetAmount())
		return NULL;

	return m_setItem[nPackType]->GetObjByIndex(nIndex);
}

bool CUserPackage::IsPackFull(int nPosition)
{
	return (!IsPackSpare(1, nPosition));
}

void CUserPackage::ClearAll()
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		DEBUG_TRY
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem)
			{
				m_setItem[i]->DelObj(pItem->GetID());
			}
			else
				::LogSave("CGameObjSet::GetObjByIndex return NULL in CUserPackage::ClearAll");
		}
		DEBUG_CATCH("catch error in CUserPackage::ClearAll")
	}
}

void CUserPackage::SaveAllInfo()
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem)
				pItem->SaveInfo();
		}
	}
}

void CUserPackage::SendAllItemInfo(CUser* pTarget, int nPosition)
{
	CUser* pUser = m_pOwner;
	if (pTarget)
		pUser = pTarget;
	if (!pUser)
		return;

	int nPackType = nPosition - ITEMPOSITION_PACK_BEGIN;
	if (nPackType >= _MAX_PACK_TYPE)
		return;
	if (nPackType < 0)
		return;

	int nSize = m_setItem[nPackType]->GetAmount();
	for (int j=0; j<nSize; j++)
	{
		CItemPtr pItem = m_setItem[nPackType]->GetObjByIndex(j);
		if (pItem)
		{
			CMsgItemInfo	msg;
			if(msg.Create(pItem, ITEMINFO_QUERY_OTHER, m_pOwner->GetID(), 0))
				pUser->SendMsg(&msg);
		}
	}
}

void CUserPackage::SendAllItemInfo()
{
	if (!m_pOwner)
		return;

	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=0; j<nSize; j++)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem)
			{
				CMsgItemInfo	msg;
				if(msg.Create(pItem, ITEMINFO_ADDITEM, ID_NONE, 0))
					m_pOwner->SendMsg(&msg);
			}
		}
	}
}

CItem* CUserPackage::GetTaskItem(LPCTSTR szItemName, bool bCheckStatus)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && strcmp(pItem->GetStr(ITEMDATA_NAME), szItemName) == 0
					&& (!bCheckStatus || !pItem->TestStatus(3)))
				return pItem;
		}
	}
	return NULL;
}

CItem* CUserPackage::GetTaskItemByType(OBJID idType, int nAmount, bool bCheckStatus)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && pItem->GetInt(ITEMDATA_TYPE) == idType && (!nAmount || pItem->GetInt(ITEMDATA_AMOUNT) >= nAmount)
					&& (!bCheckStatus || !pItem->TestStatus(3)))
				return pItem;
		}
	}
	return NULL;
}

CItem* CUserPackage::FindSpaceTransSpell()
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && pItem->IsTransSpell() && pItem->GetInt(ITEMDATA_DATA) == 0)
				return pItem;
		}
	}
	return NULL;
}

CItem* CUserPackage::PopItem(OBJID idItem)
{
	CHECKF(m_pOwner);
	if (ID_NONE == idItem)
		return NULL;

	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		CItemPtr pItem = m_setItem[i]->PopObj(idItem);
		if (pItem)
		{
			if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_eudemon))
				m_pOwner->QueryEudemonPackage()->DelEudemonByItemID(pItem->GetID());
			return pItem;
		}
	}
	return NULL;
}

bool CUserPackage::IsPackFull(CItem* pItem)
{
	CHECKF(pItem);

	return IsPackFull(GetItemPosition(pItem));
}

bool CUserPackage::IsPackFull(OBJID idItemType, int nWeight)
{
	CHECKF(idItemType);

	return IsPackFull(GetItemPositionByType(idItemType));
}

bool CUserPackage::IsPackSpare(int nNum, int nPosition)
{
	if (nPosition < ITEMPOSITION_PACK_BEGIN || nPosition >= ITEMPOSITION_PACK_END)
	{
		char szStack[1024];
		LOGERROR("CUserPackage::IsPackSpare: position[%d].%s", nPosition, ::DumpCallStack(6, szStack, NULL));
		return false;
	}

	int nPackType = GetPackType(nPosition);
	if (nPackType == -1)
		return false;

	if (m_setItem[nPackType]->GetAmount() + nNum > _MAX_PACK_SIZES[nPackType])
		return false;

	return true;
}

int CUserPackage::GetItemPosition(CItem* pItem)
{
	CHECKF(pItem);

	return GetItemPositionByType(pItem->GetInt(ITEMDATA_TYPE));
}

int CUserPackage::GetItemPositionByType(OBJID idItemType)
{
	CHECKF (idItemType != ID_NONE);

	if (CItem::IsEudemon(idItemType))
		return ITEMPOSITION_EUDEMON_PACK;
	else if (CItem::IsEudemonEgg(idItemType))
		return ITEMPOSITION_EUDEMONEGG_PACK;
	else if (CItem::IsType(idItemType, ITEMTYPE_kind32))
		return ITEMPOSITION_FACE_PACK;

	return ITEMPOSITION_BACKPACK;
}

CItem* CUserPackage::FindCombineItem(OBJID idType)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && (pItem->GetInt(ITEMDATA_TYPE) == idType && pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT)))
				return pItem;
		}
	}
	return NULL;
}

int CUserPackage::GetWeight()
{
	int nAllWeight = 0;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem)
				nAllWeight += pItem->GetWeight();
		}
	}
	return nAllWeight;

}

int CUserPackage::GetAmount()
{
	int nCount = 0;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem)
				++nCount;
		}
	}
	return nCount;

}

int CUserPackage::MultiGetItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, OBJID* pId, int nSize, bool bCheckStatus)
{
	CHECKF(pId);

	int nCount = 0;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nAmount = m_setItem[i]->GetAmount();
		for (int j=nAmount-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem
					&& pItem->GetInt(ITEMDATA_TYPE) >= idTypeFirst
					&& pItem->GetInt(ITEMDATA_TYPE) <= idTypeLast
					&& (!bCheckStatus || !pItem->TestStatus(3)))
			{
				IF_OK(nCount < nSize)
				{
					pId[nCount++] = pItem->GetID();
					if (nCount >= nNum)
						return nCount;
				}
				else
					return nCount;
			}
		}
	}
	return nCount;
}

bool CUserPackage::MultiCheckItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, bool bCheckStatus)
{
	int nCount = 0;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nAmount = m_setItem[i]->GetAmount();
		for (int j=nAmount-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem
					&& pItem->GetInt(ITEMDATA_TYPE) >= idTypeFirst
					&& pItem->GetInt(ITEMDATA_TYPE) <= idTypeLast
					&& (!bCheckStatus || !pItem->TestStatus(3)))
			{
				if (++nCount >= nNum)
					return true;
			}
		}
	}
	return false;
}

int CUserPackage::RandDropItem(int nMapType, int nChance)
{
	CHECKF(m_pOwner);

	const int	DROP_ITEM_PACK_TYPES	= ITEMPOSITION_GHOSTGEM_PACK - ITEMPOSITION_PACK_BEGIN + 1;

	int nDropNum = 0;
	for (int i=0; i<DROP_ITEM_PACK_TYPES; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && !pItem->IsNeverDropWhenDead() && !pItem->IsLocked() && ::RandGet(100) < nChance)
			{
				switch (nMapType)
				{
				case _MAP_NONE:
					break;
				case _MAP_PKFIELD:
				case _MAP_SYN:
					if (!pItem->IsEatEnable() && !pItem->IsArmor())
						continue;
					break;
				case _MAP_PRISON:
					break;
				}

				POINT	pos;
				pos.x	= m_pOwner->GetPosX();
				pos.y	= m_pOwner->GetPosY();
				if (m_pOwner->GetMap()->FindDropItemCell(USERDROPITEM_RANGE, &pos))
				{
					if (m_pOwner->DropItem(pItem->GetID(), pos.x, pos.y, 0))
						++nDropNum;
				}
			}
		}
	}

	return nDropNum;
}

int CUserPackage::RandDropItem(int nDropNum)
{
	CHECKF(m_pOwner);

	const int	DROP_ITEM_PACK_TYPES	= ITEMPOSITION_GHOSTGEM_PACK - ITEMPOSITION_PACK_BEGIN + 1;
	int nRealDropNum = 0;

	std::vector<OBJID>	setItems;
	for (int i=0; i<DROP_ITEM_PACK_TYPES; i++)
	{
		for (int j=0; j<m_setItem[i]->GetAmount(); j++)
		{
			CItem* pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && !pItem->IsNeverDropWhenDead() && !pItem->IsLocked())
				setItems.push_back(pItem->GetID());
		}
	}

	int nTotalItemCount = setItems.size();
	{
		for (int i=0; i<__min(nDropNum, nTotalItemCount); i++)
		{
			IF_NOT (!setItems.empty())
				break;

			int nIdx = ::RandGet(setItems.size());
			OBJID idItem = setItems[nIdx];
			setItems.erase(setItems.begin()+nIdx);

			CItem* pItem = this->GetItem(idItem);
			if (pItem)
			{
				POINT	pos;
				pos.x	= m_pOwner->GetPosX();
				pos.y	= m_pOwner->GetPosY();
				if (m_pOwner->GetMap()->FindDropItemCell(USERDROPITEM_RANGE, &pos))
				{
					if (m_pOwner->DropItem(pItem->GetID(), pos.x, pos.y, 0))
						++nRealDropNum;
				}
				else
					break;
			}

		}
	}

	return nRealDropNum;
}

void CUserPackage::SendAllObjInfo(CMapGroup* pMapGroup, PROCESS_ID idProcess)
{
	CHECK(pMapGroup);
	CHECK(m_pOwner);

	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if(pItem)
			{
				ItemInfoStruct info;
				pItem->GetInfo(&info);
				pMapGroup->QueryIntraMsg()->SendObjInfo(idProcess, m_pOwner->GetID(), INFO_ITEM, &info, sizeof(info));
			}
		}
	}
}

bool CUserPackage::IsPackFull(int nAmount, CItem* setItems[])
{
	CMyArray<int, _MAX_PACK_TYPE>	setPositionCount;

	for (int i=0; i<nAmount; i++)
	{
		DEBUG_TRY
		CItem* pItem = setItems[i];
		IF_OK (pItem)
		{	int nPosition = GetItemPosition(pItem);
			if (nPosition >= 0 && nPosition < _MAX_PACK_TYPE) ++setPositionCount[nPosition]; else ::log_assert("IF_NOT", "nPos>=0 && nPos<SIZE", "..\\..\\common\\MyArray.h", 31);
		}
		DEBUG_CATCH("CUserPackage::IsPackFull(nAmount, setItems)")
	}
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		if (setPositionCount[i] && !IsPackSpare(setPositionCount[i], i+ITEMPOSITION_PACK_BEGIN))
			return false;
	}
	return true;
}

CItem* CUserPackage::GetWPGBadge()
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && CItem::IsWPGBadge(pItem->GetInt(ITEMDATA_TYPE)))
				return pItem;
		}
	}
	return NULL;
}

bool CUserPackage::CheckWPGBadge(OBJID idItemType)
{
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		int nSize = m_setItem[i]->GetAmount();
		for (int j=nSize-1; j>=0; j--)
		{
			CItemPtr pItem = m_setItem[i]->GetObjByIndex(j);
			if (pItem && CItem::IsWPGBadge(pItem->GetInt(ITEMDATA_TYPE)))
			{
				if (idItemType && pItem->GetInt(ITEMDATA_TYPE) == idItemType && pItem->GetInt(ITEMDATA_AMOUNT) == 1)
				{
					idItemType	= ID_NONE;
					continue;
				}
				return false;
			}
		}
	}
	return true;
}

OBJID CUserPackage::RandGetItem()
{
	CHECKF(m_pOwner);

	int nRealDropNum = 0;
	int nItemCount = this->GetAmount();
	if (nItemCount <= 0)
		return ID_NONE;

	typedef std::vector<int>	PACKTYPE_SET;
	PACKTYPE_SET	setPackType;
	for (int i=0; i<_MAX_PACK_TYPE; i++)
	{
		if (m_setItem[i]->GetAmount() > 0)
			setPackType.push_back(i);
	}

	int nPackType = setPackType[::RandGet(setPackType.size())];
	int nAmount = m_setItem[nPackType]->GetAmount();
	if (nAmount > 0)
	{
		int nIndex = ::RandGet(nAmount);
		CItemPtr pItem = m_setItem[nPackType]->GetObjByIndex(nIndex);
		if (pItem)
			return pItem->GetID();
	}

	return ID_NONE;
}

bool CUserPackage::IsBestEquip(CItem* pItem)
{
	if (!pItem)
		return false;
	if (pItem->IsNeedIdent())
		return false;
	if (!m_pOwner)
		return false;
	if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind47))
		return false;
	DWORD dwProfSort = m_pOwner->GetProfessionSort();
	if (dwProfSort != (pItem->GetInt(ITEMDATA_REQ_PROF) % 1000) / 10)
		return false;

	bool bEquipped = false;
	for (int nPos = ITEMPOSITION_EQUIPBEGIN; nPos < ITEMPOSITION_EQUIPEND; nPos++)
	{
		CItemPtr& pEquip = m_pOwner->GetEquipItemRef(nPos);
		if (pEquip && pEquip->GetID() == pItem->GetID())
			bEquipped = true;
	}
	if (!bEquipped && !m_setItem[0]->GetObj(pItem->GetID()))
		return false;

	int nValue = pItem->GetItemValue();
	if (nValue <= 0)
		return false;

	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
	bool bWeapon = CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon);
	int nSort = CItem::GetItemSort(idType);
	int nType = CItem::GetItemType(idType);
	if (nSort != 1 && nSort != 4)
		return false;

	int nBetter = 0, nSame = 0, nSameMarked = 0;
	int nAmount = m_setItem[0]->GetAmount();
	for (int j = 0; j < nAmount; j++)
	{
		CItemPtr pOther = m_setItem[0]->GetObjByIndex(j);
		if (!pOther)
			continue;
		if ((pOther->GetInt(ITEMDATA_REQ_PROF) % 1000) / 10 != dwProfSort)
			continue;
		if (bWeapon && !CItem::IsType(pOther->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
			continue;
		OBJID idOtherType = pOther->GetInt(ITEMDATA_TYPE);
		if (!bWeapon && (CItem::GetItemSort(idOtherType) != nSort || CItem::GetItemType(idOtherType) != nType))
			continue;

		bool bMarked = pOther->IsMarked();
		if (pOther->GetID() != pItem->GetID() && pOther->GetItemValue() > nValue && !bMarked)
			++nBetter;
		else if (pOther->GetItemValue() == nValue)
		{
			++nSame;
			if (bMarked)
				++nSameMarked;
		}
	}
	if (!bEquipped)
	{
		for (int nPos = ITEMPOSITION_EQUIPBEGIN; nPos < ITEMPOSITION_EQUIPEND; nPos++)
		{
			CItemPtr& pOther = m_pOwner->GetEquipItemRef(nPos);
			if (!pOther)
				continue;
			if ((pOther->GetInt(ITEMDATA_REQ_PROF) % 1000) / 10 != dwProfSort)
				continue;
			if (bWeapon && !CItem::IsType(pOther->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
				continue;
			OBJID idOtherType = pOther->GetInt(ITEMDATA_TYPE);
			if (!bWeapon && (CItem::GetItemSort(idOtherType) != nSort || CItem::GetItemType(idOtherType) != nType))
				continue;

			bool bMarked = pOther->IsMarked();
			if (pItem->GetID() != pOther->GetID() && pOther->GetItemValue() > nValue && !bMarked)
				++nBetter;
			else if (pOther->GetItemValue() == nValue)
			{
				++nSame;
				if (bMarked)
					++nSameMarked;
			}
		}
	}

	if (nBetter > 0)
		return false;
	bool bMarked = pItem->IsMarked();
	if (nSame > 1)
	{
		if (nSame - nSameMarked == 1)
			return !bMarked;
		if (nSame - nSameMarked > 1)
			return false;
	}
	return true;
}
