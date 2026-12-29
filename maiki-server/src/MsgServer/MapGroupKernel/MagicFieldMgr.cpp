#include "MagicFieldMgr.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "MapManager.h"
#include "GameMap.h"
#include "Syndicate.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "Team.h"
#include "NetStringPacker.h"
#include "MsgName.h"
#include "MsgMagicFieldList.h"
int CFieldConvert::ToRangeType(int nType)
{
	switch(nType)
	{
	case MAGICFIELD_SYN:
	case MAGICFIELD_FAMILY:
	case MAGICFIELD_TEAM:
	case MAGICFIELD_MAP:
		return FIELD_RANGE_MAP;
	case MAGICFIELD_REGION:
		return FIELD_RANGE_REGION;
	}
	return FIELD_RANGE_NONE;
}

int CFieldConvert::IsValidType(int nType)
{
	if(nType >= MAGICFIELD_SYN && nType <= MAGICFIELD_MAP)
		return 1;
	return 0;
}

int CFieldConvert::ToOwnerType(int nType)
{
	switch(nType)
	{
	case MAGICFIELD_SYN:
		return FIELD_OWNER_SYN;
	case MAGICFIELD_FAMILY:
		return FIELD_OWNER_FAMILY;
	case MAGICFIELD_TEAM:
		return FIELD_OWNER_TEAM;
	case MAGICFIELD_REGION:
	case MAGICFIELD_MAP:
		return FIELD_OWNER_ALL;
	}
	return FIELD_OWNER_NONE;
}

MYHEAP_IMPLEMENTATION(CMagicFieldMgr,s_heap)
CMagicFieldMgr::CMagicFieldMgr()
{
	m_idNextField	= 0;
}

CMagicFieldMgr::~CMagicFieldMgr()
{
	ClearAll();
}

bool CMagicFieldMgr::Create()
{
	m_tTimer.Startup(1);
	return true;
}

bool CMagicFieldMgr::AddField(OBJID idUser, USHORT usFieldType, USHORT usMagicType, int nSecs, int nPosX, int nPosY, int nPower)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	CHECKF(pUser);

	if(!CanCreateField(pUser, usFieldType))
		return false;

	MK_MAGICFIELD_INFO* pInfo = new MK_MAGICFIELD_INFO;
	CHECKF(pInfo);

	memset(pInfo, 0, sizeof(MK_MAGICFIELD_INFO));
	pInfo->idMap		= pUser->GetMapID();
	pInfo->usFieldType	= usFieldType;
	pInfo->usMagicType	= usMagicType;
	pInfo->nSecs		= nSecs;
	pInfo->nPosX		= nPosX;
	pInfo->nPosY		= nPosY;
	pInfo->idOwner		= idUser;
	pInfo->nLevel		= pUser->GetLevTotal(1);
	pInfo->nPower		= nPower;
	SafeCopy(pInfo->szOwnerName, pUser->GetName(), 16);

	int nOwnerType = CFieldConvert::ToOwnerType(pInfo->usFieldType);
	if(nOwnerType == FIELD_OWNER_SYN)
	{
		CSyndicate* pSyn = pUser->GetSyndicate();
		IF_OK(pSyn)
		{
			pInfo->idGroup	= pSyn->GetID();
			SafeCopy(pInfo->szGroupName, pSyn->GetStr(SYNDATA_NAME), 16);
		}
	}
	else if(nOwnerType == FIELD_OWNER_FAMILY)
	{
		CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
		IF_OK(pFamily)
		{
			pInfo->idGroup	= pFamily->GetID();
			SafeCopy(pInfo->szGroupName, pFamily->GetName(), 16);
		}
	}

	if(!CheckAdd(pInfo))
	{
		delete pInfo;
		return false;
	}

	bool bRet = false;
	if(CFieldConvert::ToRangeType(usFieldType) == FIELD_RANGE_MAP)
		bRet = InsertField(m_mapMapField, pInfo);
	else if(CFieldConvert::ToRangeType(usFieldType) == FIELD_RANGE_REGION)
		bRet = InsertField(m_mapRegionField, pInfo);

	if(bRet)
	{
		pInfo->idField	= m_idNextField++;
		BroadcastField(pInfo, 0);
		return bRet;
	}

	delete pInfo;
	return bRet;
}

bool CMagicFieldMgr::CheckAdd(MK_MAGICFIELD_INFO* pNewInfo)
{
	CHECKF(pNewInfo);

	if(CFieldConvert::ToRangeType(pNewInfo->usFieldType) == FIELD_RANGE_MAP)
		return CheckAddMapField(pNewInfo);
	else if(CFieldConvert::ToRangeType(pNewInfo->usFieldType) == FIELD_RANGE_REGION)
		return CheckAddRegionField(pNewInfo);

	return false;
}

bool CMagicFieldMgr::CheckAddMapField(MK_MAGICFIELD_INFO* pNewInfo)
{
	CHECKF(pNewInfo);

	CGameMap* pMap = MapManager()->QueryMap(pNewInfo->idMap, false);
	CHECKF(pMap);
	if((pMap->GetType() & 0x4000000) != 0)
		return false;

	CUser* pUser = UserManager()->GetUser(pNewInfo->idOwner);
	CHECKF(pUser);

	int nMaxAmount = pUser->GetMagicFieldAmountLimit();
	if(CountUserFields(pNewInfo->idMap, pNewInfo->idOwner) >= nMaxAmount)
		return false;

	FIELD_MAP::iterator iter = m_mapMapField.find(pNewInfo->idMap);
	if(iter == m_mapMapField.end())
		return true;
	FIELD_SET& setField = iter->second;
	if(setField.size() == 0)
		return true;

	int nAmount = setField.size();
	int i = nAmount - 1;
	for(; i >= 0; i--)
	{
		MK_MAGICFIELD_INFO* pInfo = setField[i];
		if(pInfo && pInfo->usFieldType == pNewInfo->usFieldType)
		{
			if(pInfo->nLevel >= pNewInfo->nLevel)
			{
				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_FAILD, pInfo->usMagicType))
					pUser->SendMsg(&msg);
				return false;
			}

			if(ReplaceField(pInfo, pNewInfo))
				setField.erase(setField.begin() + i);
			return true;
		}
	}

	if(nAmount < 3)
		return true;

	MK_MAGICFIELD_INFO* pInfo = setField[nAmount - 1];
	if(!pInfo)
		return false;
	if(pNewInfo->nLevel > pInfo->nLevel)
	{
		if(ReplaceField(pInfo, pNewInfo))
		{
			setField.erase(setField.begin());
		}
		return true;
	}

	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_FAILD, pInfo->usMagicType))
		pUser->SendMsg(&msg);
	return false;
}

bool CMagicFieldMgr::CheckAddRegionField(MK_MAGICFIELD_INFO* pNewInfo)
{
	CHECKF(pNewInfo);

	CGameMap* pMap = MapManager()->QueryMap(pNewInfo->idMap, false);
	CHECKF(pMap);
	if((pMap->GetType() & 0x4000000) != 0)
		return false;
	if(pMap->IsNearRegionType(0x400000, pNewInfo->nPosX, pNewInfo->nPosY))
		return false;

	CUser* pUser = UserManager()->GetUser(pNewInfo->idOwner);
	CHECKF(pUser);

	int nMaxAmount = pUser->GetMagicFieldAmountLimit();
	if(CountUserFields(pNewInfo->idMap, pNewInfo->idOwner) >= nMaxAmount)
		return false;

	FIELD_MAP::iterator iter = m_mapRegionField.find(pNewInfo->idMap);
	if(iter == m_mapRegionField.end())
		return true;
	FIELD_SET& setField = iter->second;
	int nAmount = setField.size();
	if(nAmount == 0)
		return true;

	if(CountOverlap(pNewInfo, false) > 0)
	{
		bool bRet = false;
		for(int i = nAmount - 1; i >= 0; i--)
		{
			MK_MAGICFIELD_INFO* pTmp = setField[i];
			if(pTmp && pTmp->usFieldType == pNewInfo->usFieldType && IsOverlap(pNewInfo, pTmp))
			{
				bRet = IsPrior(pNewInfo, pTmp);
				if(bRet)
				{
					if(ReplaceField(pTmp, pNewInfo))
						setField.erase(setField.begin() + i);
					return bRet;
				}

				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_FAILD, pTmp->usMagicType))
					pUser->SendMsg(&msg);
				return bRet;
			}
		}
		return bRet;
	}

	if(CountOverlap(pNewInfo, true) >= 3)
	{
		bool bRet = false;
		for(int i = nAmount - 1; i >= 0; i--)
		{
			MK_MAGICFIELD_INFO* pTmp = setField[i];
			if(pTmp && IsOverlap(pNewInfo, pTmp))
			{
				bRet = IsPrior(pNewInfo, pTmp);
				if(bRet)
				{
					if(ReplaceField(pTmp, pNewInfo))
						setField.erase(setField.begin() + i);
					return bRet;
				}

				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_FAILD, pTmp->usMagicType))
					pUser->SendMsg(&msg);
				return bRet;
			}
		}
		return bRet;
	}

	if(nAmount < 30)
		return true;

	bool bRet = false;
	MK_MAGICFIELD_INFO* pTmp = setField[nAmount - 1];
	if(!pTmp)
		return bRet;
	bRet = IsPrior(pNewInfo, pTmp);
	if(bRet)
	{
		if(ReplaceField(pTmp, pNewInfo))
			setField.erase(setField.begin() + (nAmount - 1));
		return bRet;
	}

	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_FAILD, 0))
		pUser->SendMsg(&msg);
	return bRet;
}

bool CMagicFieldMgr::IsPrior(MK_MAGICFIELD_INFO* pNewInfo, MK_MAGICFIELD_INFO* pOldInfo)
{
	CHECKF(pNewInfo);
	CHECKF(pOldInfo);

	if(pNewInfo->nLevel > pOldInfo->nLevel)
		return true;
	if(pNewInfo->nLevel != pOldInfo->nLevel)
		return false;

	CUser* pNewUser	= UserManager()->GetUser(pNewInfo->idOwner);
	CUser* pOldUser	= UserManager()->GetUser(pOldInfo->idOwner);
	if(!pNewUser)
		return false;
	if(!pOldUser)
		return true;
	return pNewUser->GetLev() > pOldUser->GetLev();
}

void CMagicFieldMgr::OnUserEnterMap(CUser* pUser)
{
	CHECK(pUser);

	CGameMap* pMap = pUser->GetMap();
	CHECK(pMap);
	if((pMap->GetType() & 0x4000000) == 0)
		SendFieldsToUser(pUser, pUser->GetMapID());
}

void CMagicFieldMgr::OnTimer()
{
	if(m_tTimer.IsActive() && m_tTimer.ToNextTime())
	{
		ProcessTimeOutAll();
		DecTimeAll();
	}
}

bool CMagicFieldMgr::InsertField(FIELD_MAP& mapField, MK_MAGICFIELD_INFO* pInfo)
{
	CHECKF(pInfo);

	FIELD_MAP::iterator iter = mapField.find(pInfo->idMap);
	if(iter == mapField.end())
	{
		mapField.insert(FIELD_MAP::value_type(pInfo->idMap, FIELD_SET()));
		iter = mapField.find(pInfo->idMap);
	}

	return InsertSorted(iter->second, pInfo);
}

bool CMagicFieldMgr::InsertSorted(FIELD_SET& setField, MK_MAGICFIELD_INFO* pInfo)
{
	CHECKF(pInfo);

	int i = 0;
	for(; i < setField.size(); i++)
	{
		MK_MAGICFIELD_INFO* pTmp = setField[i];
		if(pTmp && pInfo->nLevel > pTmp->nLevel)
			break;
	}
	setField.insert(setField.begin() + i, pInfo);
	return true;
}

void CMagicFieldMgr::DelFieldByUser(CUser* pOwnerUser, int nReason, IRole* pRole)
{
	CHECK(pOwnerUser);

	CGameMap* pMap = pOwnerUser->GetMap();
	CHECK(pMap);
	if((pMap->GetType() & 0x4000000) != 0)
		return;

	FIELD_SET	setDel;
	OBJID		idUser	= pOwnerUser->GetID();
	OBJID		idMap	= pMap->GetID();
	CollectUserFields(idUser, idMap, nReason, m_mapMapField, setDel);
	CollectUserFields(idUser, idMap, nReason, m_mapRegionField, setDel);
	int nAmount = setDel.size();
	if(nAmount <= 0)
		return;

	switch(nReason)
	{
	case 0:
	case 1:
	case 2:
		{
			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_CHGMAP, pOwnerUser->GetID()))
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg, NULL);
		}
		break;
	case 3:
		{
			CMsgName msg;
			BOOL bSucc = msg.Create(NAMEACT_MAGIC_FIELD_DIE, pRole ? pRole->GetName() : "", pOwnerUser->GetID());
			IF_OK(bSucc)
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg, NULL);
		}
		break;
	case 4:
		{
			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_LEAVE_SYN, pOwnerUser->GetID()))
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg, NULL);
		}
		break;
	case 5:
		{
			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_LEAVE_FAMILY, pOwnerUser->GetID()))
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg, NULL);
		}
		break;
	case 6:
		{
			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_MAGIC_FIELD_LEAVE_TEAM, pOwnerUser->GetID()))
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg, NULL);
		}
		break;
	}

	SendFieldList(idMap, setDel, NULL, true);
	for(int i = 0; i < nAmount; i++)
	{
		if(setDel[i])
			delete setDel[i];
	}
	setDel.clear();
}

void CMagicFieldMgr::CollectUserFields(OBJID idOwner, OBJID idMap, int nReason, FIELD_MAP& mapField, FIELD_SET& setOut)
{
	CHECK(idOwner);

	FIELD_MAP::iterator iter = mapField.find(idMap);
	if(iter == mapField.end())
		return;

	FIELD_SET& setField = iter->second;
	for(FIELD_SET::iterator it = setField.begin(); it != setField.end(); )
	{
		MK_MAGICFIELD_INFO* pInfo = *it;
		if(pInfo && pInfo->idOwner == idOwner)
		{
			int nOwnerType = CFieldConvert::ToOwnerType(pInfo->usFieldType);
			if(nReason == 0 || nReason == 1 || nReason == 2 || nReason == 3
					|| (nReason == 4 && nOwnerType == FIELD_OWNER_SYN)
					|| (nReason == 5 && nOwnerType == FIELD_OWNER_FAMILY)
					|| (nReason == 6 && nOwnerType == FIELD_OWNER_TEAM))
			{
				setOut.push_back(pInfo);
				it = setField.erase(it);
				continue;
			}
		}
		it++;
	}
}

void CMagicFieldMgr::ClearAll()
{
	ClearMap(m_mapMapField);
	ClearMap(m_mapRegionField);
}

void CMagicFieldMgr::ClearMap(FIELD_MAP& mapField)
{
	for(FIELD_MAP::iterator iter = mapField.begin(); iter != mapField.end(); iter++)
	{
		FIELD_SET& setField = iter->second;
		for(int i = 0; i < setField.size(); i++)
		{
			if(setField[i])
				delete setField[i];
		}
		setField.clear();
	}
	mapField.clear();
}

void CMagicFieldMgr::ProcessTimeOutAll()
{
	ProcessTimeOut(m_mapMapField);
	ProcessTimeOut(m_mapRegionField);
}

void CMagicFieldMgr::DecTimeAll()
{
	DecTime(m_mapMapField);
	DecTime(m_mapRegionField);
}

void CMagicFieldMgr::ProcessTimeOut(FIELD_MAP& mapField)
{
	for(FIELD_MAP::iterator iter = mapField.begin(); iter != mapField.end(); iter++)
	{
		FIELD_SET	setDel;
		OBJID		idMap		= iter->first;
		FIELD_SET&	setField	= iter->second;
		for(FIELD_SET::iterator it = setField.begin(); it != setField.end(); )
		{
			MK_MAGICFIELD_INFO* pInfo = *it;
			if(!pInfo)
			{
				it = setField.erase(it);
				continue;
			}

			if(pInfo->nSecs > 0)
			{
				CUser* pUser = UserManager()->GetUser(pInfo->idOwner);
				if(pUser)
				{
					if(CFieldConvert::ToRangeType(pInfo->usFieldType) != FIELD_RANGE_REGION || IsInField(pInfo, pUser->GetPosX(), pUser->GetPosY()))
					{
						it++;
						continue;
					}

					CMsgName msg;
					IF_OK(msg.Create(NAMEACT_MAGIC_FIELD_OUT_OF, pInfo->szOwnerName, pInfo->usMagicType))
						UserManager()->BroadcastMapMsg(pInfo->idMap, &msg, NULL);
				}
			}

			setDel.push_back(pInfo);
			it = setField.erase(it);
		}

		int nAmount = setDel.size();
		if(nAmount > 0)
		{
			SendFieldList(idMap, setDel, NULL, true);
			for(int i = 0; i < nAmount; i++)
			{
				if(setDel[i])
					delete setDel[i];
			}
			setDel.clear();
		}
	}
}

void CMagicFieldMgr::DecTime(FIELD_MAP& mapField)
{
	for(FIELD_MAP::iterator iter = mapField.begin(); iter != mapField.end(); iter++)
	{
		FIELD_SET& setField = iter->second;
		for(int i = 0; i < setField.size(); i++)
		{
			MK_MAGICFIELD_INFO* pInfo = setField[i];
			if(pInfo && pInfo->nSecs > 0)
				pInfo->nSecs--;
		}
	}
}

int CMagicFieldMgr::CountUserFields(OBJID idMap, OBJID idOwner)
{
	return CountUserFieldsInMap(m_mapMapField, idMap, idOwner) + CountUserFieldsInMap(m_mapRegionField, idMap, idOwner);
}

int CMagicFieldMgr::CountUserFieldsInMap(FIELD_MAP& mapField, OBJID idMap, OBJID idOwner)
{
	int nCount = 0;
	FIELD_MAP::iterator iter = mapField.find(idMap);
	if(iter == mapField.end())
		return nCount;

	FIELD_SET& setField = iter->second;
	for(int i = 0; i < setField.size(); i++)
	{
		if(setField[i]->idOwner == idOwner)
			nCount++;
	}
	return nCount;
}

int CMagicFieldMgr::CountOverlap(MK_MAGICFIELD_INFO* pInfo, bool bAnyType)
{
	CHECKF(pInfo);
	CHECKF(FIELD_RANGE_REGION == CFieldConvert::ToRangeType(pInfo->usFieldType));

	FIELD_MAP::iterator iter = m_mapRegionField.find(pInfo->idMap);
	if(iter == m_mapRegionField.end())
		return 0;

	int nCount = 0;
	FIELD_SET& setField = iter->second;
	for(int i = 0; i < setField.size(); i++)
	{
		MK_MAGICFIELD_INFO* pTmp = setField[i];
		if(pTmp && (bAnyType || pInfo->usFieldType == pTmp->usFieldType) && IsOverlap(pInfo, pTmp))
			nCount++;
	}
	return nCount;
}

bool CMagicFieldMgr::IsOverlap(MK_MAGICFIELD_INFO* pInfoA, MK_MAGICFIELD_INFO* pInfoB)
{
	CHECKF(pInfoA);
	CHECKF(pInfoB);

	RECT rcA, rcB;
	MakeViewRect(pInfoA->nPosX, pInfoA->nPosY, &rcA);
	MakeViewRect(pInfoB->nPosX, pInfoB->nPosY, &rcB);
	return IsRectIntersect(&rcA, &rcB, NULL);
}

bool CMagicFieldMgr::IsInField(MK_MAGICFIELD_INFO* pInfo, int nPosX, int nPosY)
{
	CHECKF(pInfo);

	RECT rc;
	MakeViewRect(pInfo->nPosX, pInfo->nPosY, &rc);
	return nPosX >= rc.left && nPosX <= rc.right && nPosY >= rc.top && nPosY <= rc.bottom;
}

void CMagicFieldMgr::BroadcastField(MK_MAGICFIELD_INFO* pInfo, int nAction)
{
	CHECK(pInfo);

	CMsgMagicFieldList msg;
	switch(nAction)
	{
	case 0:
		IF_OK(msg.Create(actionMgcFieldNew, pInfo))
			UserManager()->BroadcastMapMsg(pInfo->idMap, &msg, NULL);
		break;
	case 1:
		IF_OK(msg.Create(actionMgcFieldAdd, pInfo))
			UserManager()->BroadcastMapMsg(pInfo->idMap, &msg, NULL);
		break;
	case 2:
		IF_OK(msg.Create(actionMgcFieldDel, pInfo))
			UserManager()->BroadcastMapMsg(pInfo->idMap, &msg, NULL);
		break;
	}
}

void CMagicFieldMgr::SendFieldsToUser(CUser* pUser, OBJID idMap)
{
	CHECK(pUser);

	FIELD_SET setField;
	FIELD_MAP::iterator it = m_mapMapField.find(idMap);
	if(it != m_mapMapField.end() && it->second.size() != 0)
		setField.insert(setField.begin(), it->second.begin(), it->second.end());
	it = m_mapRegionField.find(idMap);
	if(it != m_mapRegionField.end() && it->second.size() != 0)
		setField.insert(setField.end(), it->second.begin(), it->second.end());
	if(setField.size() != 0)
		SendFieldList(idMap, setField, pUser, false);
}

void CMagicFieldMgr::SendFieldList(OBJID idMap, FIELD_SET& setField, CUser* pUser, bool bDel)
{
	if(setField.size() == 0)
		return;

	BYTE btAction = bDel ? actionMgcFieldDel : actionMgcFieldAdd;
	CMsgMagicFieldList msg;
	IF_NOT(msg.CreateHead(btAction))
		return;

	int nCount = 0;
	for(int i = 0; i < setField.size(); i++)
	{
		if(nCount >= 12)
		{
			if(pUser)
				pUser->SendMsg(&msg);
			else
				UserManager()->BroadcastMapMsg(idMap, &msg, NULL);
			IF_NOT(msg.CreateHead(btAction))
				break;
			nCount = 0;
		}
		MK_MAGICFIELD_INFO* pInfo = setField[i];
		IF_NOT(msg.AppendMember(pInfo))
			break;
		nCount++;
	}
	if(pUser)
		pUser->SendMsg(&msg);
	else
		UserManager()->BroadcastMapMsg(idMap, &msg, NULL);
}

bool CMagicFieldMgr::ReplaceField(MK_MAGICFIELD_INFO* pEraseInfo, MK_MAGICFIELD_INFO* pNewInfo)
{
	CHECKF(pEraseInfo);
	CHECKF(pNewInfo);

	CUser* pUser = UserManager()->GetUser(pEraseInfo->idOwner);
	IF_OK(pUser)
	{
		CMsgName msg;
		IF_OK(msg.CreateHead2(NAMEACT_MAGIC_FIELD_REPLACE, pEraseInfo->usMagicType, pNewInfo->usMagicType))
		{
			char szBuf[1024];
			sprintf(szBuf, "%d %s", pNewInfo->nLevel, pNewInfo->szOwnerName);
			IF_OK(msg.AppendStr( szBuf ))
				pUser->SendMsg(&msg);
		}
	}

	BroadcastField(pEraseInfo, 2);
	delete pEraseInfo;
	return true;
}

int CMagicFieldMgr::GetFieldEffect(CUser* pUser)
{
	CHECKF(pUser);

	int nNegative = 0;
	int nPositive = 0;
	SumMapFields(pUser, &nNegative, &nPositive);
	SumRegionFields(pUser, &nNegative, &nPositive);
	return nPositive - nNegative;
}

void CMagicFieldMgr::SumMapFields(CUser* pUser, int* pNegative, int* pPositive)
{
	CHECK(pUser);

	FIELD_MAP::iterator iter = m_mapMapField.find(pUser->GetMapID());
	if(iter == m_mapMapField.end())
		return;

	FIELD_SET& setField = iter->second;
	for(int i = 0; i < setField.size(); i++)
	{
		MK_MAGICFIELD_INFO* pInfo = setField[i];
		if(!pInfo || pInfo->nSecs <= 0 || CFieldConvert::IsValidType(pInfo->usFieldType) != 1 || !IsFieldMember(pUser, pInfo))
			continue;

		if(pInfo->nPower >= 0)
			*pPositive	= __max(*pPositive, pInfo->nPower);
		else
			*pNegative	= __max(*pNegative, abs(pInfo->nPower));
	}
}

void CMagicFieldMgr::SumRegionFields(CUser* pUser, int* pNegative, int* pPositive)
{
	CHECK(pUser);

	FIELD_MAP::iterator iter = m_mapRegionField.find(pUser->GetMapID());
	if(iter == m_mapRegionField.end())
		return;

	FIELD_SET& setField = iter->second;
	for(int i = 0; i < setField.size(); i++)
	{
		MK_MAGICFIELD_INFO* pInfo = setField[i];
		if(!pInfo || pInfo->nSecs <= 0 || CFieldConvert::IsValidType(pInfo->usFieldType) != 1 || !IsFieldMember(pUser, pInfo)
				|| !IsInField(pInfo, pUser->GetPosX(), pUser->GetPosY()))
			continue;

		if(pInfo->nPower >= 0)
			*pPositive	= __max(*pPositive, pInfo->nPower);
		else
			*pNegative	= __max(*pNegative, abs(pInfo->nPower));
	}
}

bool CMagicFieldMgr::IsFieldMember(CUser* pUser, MK_MAGICFIELD_INFO* pInfo)
{
	CHECKF(pUser && pInfo);

	switch(CFieldConvert::ToOwnerType(pInfo->usFieldType))
	{
	case FIELD_OWNER_ALL:
		return true;
	case FIELD_OWNER_SYN:
		{
			OBJID idSyn = pUser->GetSynID();
			if(idSyn != ID_NONE && idSyn == pInfo->idGroup)
				return true;
		}
		break;
	case FIELD_OWNER_FAMILY:
		{
			OBJID idFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->GetFamilyID() : ID_NONE;
			if(idFamily != ID_NONE && idFamily == pInfo->idGroup)
				return true;
		}
		break;
	case FIELD_OWNER_TEAM:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(pTeam && pTeam->IsTeamMember(pInfo->idOwner))
				return true;
		}
		break;
	}

	return false;
}

bool CMagicFieldMgr::CanCreateField(CUser* pUser, USHORT usFieldType)
{
	CHECKF(pUser);

	switch(CFieldConvert::ToOwnerType(usFieldType))
	{
	case FIELD_OWNER_ALL:
		return true;
	case FIELD_OWNER_SYN:
		if(pUser->GetSyndicate())
			return true;
		break;
	case FIELD_OWNER_FAMILY:
		if(pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->QueryFamily())
			return true;
		break;
	case FIELD_OWNER_TEAM:
		if(pUser->GetTeam())
			return true;
		break;
	}

	return false;
}
