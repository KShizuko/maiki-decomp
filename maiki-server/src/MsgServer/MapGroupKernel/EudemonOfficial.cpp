#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "EudStorageSet.h"
#include "DynaSort.h"
#include "VariableSet.h"
#include "OfficialType.h"
#include "ItemType.h"
#include "Item.h"
#include "ItemData.h"
#include "GameMap.h"
#include "EudemonOfficial.h"
#include "MsgOfficialEud.h"
CEudemonOfficial::CEudemonOfficial()
{
	m_pOwner	= NULL;
	m_objAttr.Reset();
	m_objJumpData.Reset();
	m_mapRelation.clear();
	m_nPart41	= m_nPart42	= 0;
}
CEudemonOfficial::~CEudemonOfficial()	{}
void CEudemonOfficial::Create(CUser* pOwner)
{
	CHECK(pOwner);

	m_pOwner	= pOwner;
	OBJID idUser = pOwner->GetID();
	m_setEud.clear();
	m_setOfficial.clear();
	m_mapRelation.clear();
	m_objJumpData.usBusinessJumpCount	= (USHORT)VariableSet()->GetCoolDown(m_pOwner->GetID(), 9);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id,item_type,relationship,star_lev,level,mete_lev,name,owner_id,reborn_times,plunder FROM %s WHERE player_id=%u  \t\t\t && (position=%u || position=%u || position=%u || position=%u) order by star_lev desc",
				_TBL_EUDEMON, idUser, ITEMPOSITION_EUDEMON_PACK, ITEMPOSITION_EUDEMON_STORAGE, ITEMPOSITION_EUDEMON_STORAGE_VIP, ITEMPOSITION_EUDEMON_TRUSTEESHIP);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			OBJID idType = pRes->GetInt(1);
			if(!IsOfficialEudType(idType))
				continue;

			EUDOFFICIAL_INFO info;
			info.id				= pRes->GetInt(0);
			info.idType			= idType;
			info.dwRelationship	= pRes->GetInt(2);
			info.nStar			= pRes->GetInt(3);
			info.ucLevel		= pRes->GetInt(4);
			info.ucMeteLev		= pRes->GetInt(5);
			SafeCopy(info.szName, pRes->GetStr(6), _MAX_NAMESIZE);
			info.idOwner		= pRes->GetInt(7);
			info.nRebornTimes	= pRes->GetInt(8);
			info.nPlunder		= pRes->GetInt(9);

			if(m_pOwner->GetLev() <= 100 && (info.dwRelationship & 0x100))
			{
				info.dwRelationship	&= ~0x100;
				m_mapRelation.insert(RELATION_MAP::value_type(info.id, info.dwRelationship));
			}

			int nOfficial = GetOfficialType(info.dwRelationship);
			m_setEud.push_back(info);
			if(nOfficial >= OFFICIALEUD_TYPE_EXP && nOfficial < OFFICIALEUD_TYPE_LAST)
			{
				DynaSortMgr()->UpdateOfficial(m_pOwner, info.id, true);
				m_setOfficial.push_back(info);
				ApplyOfficial(&info, GetOfficialTypeId(nOfficial, idType));
				if(nOfficial == OFFICIALEUD_TYPE_2)
				{
					m_objJumpData.usRegionJumpCount	= m_objJumpData.usRegionMax;
					SynchroJumpCount();
				}
			}
		}
	}

	for(RELATION_MAP::iterator it = m_mapRelation.begin(); it != m_mapRelation.end(); it++)
	{
		sprintf(szSQL, "UPDATE %s SET relationship=%u WHERE id=%u LIMIT 1", _TBL_EUDEMON, it->second, it->first);
		Database()->ExecuteSQL(szSQL, false);
	}
	m_mapRelation.clear();
}

EUDOFFICIAL_INFO* CEudemonOfficial::FindEud(OBJID idEudemon)
{
	for(UINT i = 0; i < m_setEud.size(); i++)
	{
		if(m_setEud[i].id == idEudemon)
			return &m_setEud[i];
	}
	return NULL;
}

int CEudemonOfficial::GetOfficialMask(int nType)
{
	switch(nType)
	{
	case OFFICIALEUD_TYPE_EXP:	return 0x10;
	case OFFICIALEUD_TYPE_2:	return 0x20;
	case OFFICIALEUD_TYPE_3:	return 0x40;
	case OFFICIALEUD_TYPE_4:	return 0x80;
	case OFFICIALEUD_TYPE_5:	return 0x100;
	case OFFICIALEUD_TYPE_6:	return 0x200;
	case OFFICIALEUD_TYPE_7:	return 0x400;
	case OFFICIALEUD_TYPE_8:	return 0x800;
	case OFFICIALEUD_TYPE_9:	return 0x1000;
	case OFFICIALEUD_TYPE_10:	return 0x2000;
	case OFFICIALEUD_TYPE_11:	return 0x4000;
	}
	return 0;
}

void CEudemonOfficial::SetEudRelationship(OBJID idEudemon, DWORD dwRelationship)
{
	for(EUD_SET::iterator it = m_setEud.begin(); it != m_setEud.end(); it++)
	{
		if(it->id == idEudemon)
		{
			it->dwRelationship	= dwRelationship;
			return;
		}
	}
}

void CEudemonOfficial::UpdateEud(EUDOFFICIAL_INFO info)
{
	EraseEud(info.id);
	m_setEud.push_back(info);
}

OBJID CEudemonOfficial::EraseEud(OBJID idEudemon)
{
	for(EUD_SET::iterator it = m_setEud.begin(); it != m_setEud.end(); it++)
	{
		if(it->id == idEudemon)
		{
			OBJID id = it->id;
			m_setEud.erase(it);
			return id;
		}
	}
	return ID_NONE;
}
bool CEudemonOfficial::SendEudList(int nOfficial, int nPage)
{
	CHECKF(m_pOwner);
	if(nOfficial < OFFICIALEUD_TYPE_EXP || nOfficial >= OFFICIALEUD_TYPE_LAST)
		return false;

	CMsgOfficialEud	msg;
	IF_NOT(msg.Create(MSG_OFFICIALEUD_QUERY_EUD_LIST, nOfficial))
		return false;

	int nCount	= 0;
	int nMatch	= 0;
	int nFrom	= nPage*5 - 5;
	int nAmount	= m_setEud.size();
	for(int i = 0; i < nAmount; i++)
	{
		MSG_PACKAGE_EUD_INFO	info;
		memset(&info, 0, sizeof(info));
		info.id				= m_setEud[i].id;
		info.dwPart43			= m_setEud[i].idType;
		info.idOwner		= m_setEud[i].idOwner;
		info.dwOfficialType	= GetOfficialTypeId(GetOfficialType(m_setEud[i].dwRelationship), m_setEud[i].idType);
		info.ucShowStar		= 0;
		if(m_setEud[i].nRebornTimes > 0 || m_setEud[i].idType % 10 > 0)
		{
			info.ucShowStar	= 1;
			info.nStar		= m_setEud[i].nStar;
		}
		else
			info.nStar		= 0;
		info.ucLevel		= m_setEud[i].ucLevel;
		SafeCopy(info.szName, m_setEud[i].szName, _MAX_NAMESIZE);

		CItemTypeData* pType = ItemType()->QueryItemType(m_setEud[i].idType);
		if(pType)
		{
			int nType = pType->GetInt((ITEMTYPEDATA)(nOfficial + 38));
			if(nType && CanAppoint(m_setEud[i].id, nOfficial, nType, &m_setEud[i]))
			{
				nMatch++;
				if(nMatch > nFrom)
				{
					nCount++;
					IF_NOT(msg.Append(&info))
						return false;
				}
			}
		}
		if(nCount >= 5)
			break;
	}
	m_pOwner->SendMsg(&msg);
	return true;
}

EUDOFFICIAL_INFO* CEudemonOfficial::IsRankEnable(int nType)
{
	if(nType < OFFICIALEUD_TYPE_EXP || nType >= OFFICIALEUD_TYPE_LAST)
		return NULL;

	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].dwRelationship & GetOfficialMask(nType))
			return &m_setOfficial[i];
	}
	return NULL;
}

EUDOFFICIAL_INFO* CEudemonOfficial::FindOfficial(OBJID idEudemon)
{
	if(!idEudemon)
		return NULL;

	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
			return &m_setOfficial[i];
	}
	return NULL;
}

EUDOFFICIAL_INFO* CEudemonOfficial::FindOfficial2(OBJID idEudemon)
{
	if(!idEudemon)
		return NULL;

	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
			return &m_setOfficial[i];
	}
	return NULL;
}

bool CEudemonOfficial::IsOfficialEudType(OBJID idType)
{
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	if(pType)
	{
		for(int i = 0; i < 11; i++)
		{
			if(pType->GetInt((ITEMTYPEDATA)(39 + i)))
				return true;
		}
	}
	return false;
}

bool CEudemonOfficial::IsOfficialRank(int nType)
{
	return IsRankEnable(nType) != NULL;
}

void CEudemonOfficial::EraseOfficial(OBJID idEudemon)
{
	for(EUD_SET::iterator it = m_setOfficial.begin(); it != m_setOfficial.end(); it++)
	{
		if(it->id == idEudemon)
		{
			m_setOfficial.erase(it);
			return;
		}
	}
}

void CEudemonOfficial::AddOfficial(EUDOFFICIAL_INFO* pInfo)
{
	if(!pInfo)
		return;

	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == pInfo->id)
			return;
	}
	m_setOfficial.push_back(*pInfo);
}

bool CEudemonOfficial::SendOfficialList()
{
	CHECKF(m_pOwner);

	CMsgOfficialEud	msg;
	IF_NOT(msg.Create(MSG_OFFICIALEUD_QUERY_OFFICIAL_LIST))
		return false;

	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		MSG_PACKAGE_EUD_INFO	info;
		info.id				= m_setOfficial[i].id;
		info.dwPart43			= m_setOfficial[i].idType;
		info.idOwner		= m_setOfficial[i].idOwner;
		int nOfficial		= GetOfficialType(m_setOfficial[i].dwRelationship);
		info.dwOfficialType	= GetOfficialTypeId(nOfficial, m_setOfficial[i].idType);
		info.ucShowStar		= 0;
		if(m_setEud[i].nRebornTimes > 0 || m_setOfficial[i].idType % 10 > 0)
		{
			info.ucShowStar	= 1;
			info.nStar		= m_setOfficial[i].nStar;
		}
		else
			info.nStar		= 0;
		info.ucLevel		= m_setOfficial[i].ucLevel;
		SafeCopy(info.szName, m_setOfficial[i].szName, _MAX_NAMESIZE);
		info.nSort			= 0;
		CDynaSort* pSort = DynaSortMgr()->QuerySort(OFFICIALEUD_SORT_BASE + 100*nOfficial);
		if(pSort)
			info.nSort	= pSort->GetIndexByObj(info.id) + 1;
		RefreshType8(nOfficial);
		RefreshType9(nOfficial);
		RefreshType11(nOfficial);
		IF_NOT(msg.Append(&info))
			return false;
	}
	m_pOwner->SendMsg(&msg);
	return true;
}

bool CEudemonOfficial::Appoint(OBJID idEudemon, int nOfficial)
{
	CHECKF(m_pOwner);

	EUDOFFICIAL_INFO* pEudInfo = FindEud(idEudemon);
	if(!pEudInfo)
		return false;

	CItemTypeData* pType = ItemType()->QueryItemType(pEudInfo->idType);
	if(!pType)
		return false;

	int nType = pType->GetInt((ITEMTYPEDATA)(nOfficial + 38));
	if(!nType)
		return false;

	DismissAll(idEudemon);
	if(!CanAppoint(idEudemon, nOfficial, nType, pEudInfo))
		return false;
	if(GetOfficialTypeIdByEud(idEudemon) == nType)
		return false;

	EUDOFFICIAL_INFO* pOfficial = NULL;
	int nLoop = 0;
	while((pOfficial = IsRankEnable(nOfficial)) != NULL)
	{
		DEAD_LOOP_BREAK(nLoop, 300)
		DismissAll(pOfficial->id);
	}

	DWORD dwMask = GetOfficialMask(nOfficial);
	DWORD dwRelationship = 0;
	CEudemon* pEudemon = m_pOwner->QueryEudemonByID(idEudemon);
	if(pEudemon)
	{
		pEudemon->SetRelationBits(dwMask, false);
		dwRelationship	= pEudemon->GetInt(0x68);
	}
	else
	{
		dwRelationship	= pEudInfo->dwRelationship | dwMask;
		SaveRelationship(idEudemon, dwRelationship);
	}
	pEudInfo->dwRelationship	= dwRelationship;
	SetEudRelationship(idEudemon, dwRelationship);
	AddOfficial(pEudInfo);
	ApplyOfficial(pEudInfo, nType);
	if(nOfficial == OFFICIALEUD_TYPE_2)
	{
		m_objJumpData.usRegionJumpCount	= m_objJumpData.usRegionMax;
		SynchroJumpCount();
	}
	DynaSortMgr()->UpdateOfficial(m_pOwner, idEudemon, false);

	int nSort = 0;
	CDynaSort* pSort = DynaSortMgr()->QuerySort(OFFICIALEUD_SORT_BASE + 100*nOfficial);
	if(pSort)
		nSort	= pSort->GetIndexByObj(idEudemon) + 1;

	CMsgOfficialEud	msgAppoint;
	IF_OK(msgAppoint.CreateA(MSG_OFFICIALEUD_APPOINT, idEudemon, nType, nSort))
		m_pOwner->SendMsg(&msgAppoint);
	RefreshType8(nOfficial);
	RefreshType9(nOfficial);
	RefreshType11(nOfficial);
	return true;
}
bool CEudemonOfficial::DismissAll(OBJID idEudemon)
{
	CHECKF(m_pOwner);

	EUDOFFICIAL_INFO* pInfo = FindOfficial(idEudemon);
	if(!pInfo)
		return false;

	DWORD dwRelationship = pInfo->dwRelationship;
	bool bType11 = false;
	CItem* pItem = m_pOwner->QueryEudStorageSet()->QueryItem(idEudemon, 0);
	CEudemonData* pData = NULL;
	if(pItem && (pData = pItem->QueryEudemonData()) != NULL)
		dwRelationship	= pData->GetInt(EUDEMONDATA_RELATIONSHIP);

	for(int i = 0; i < 11; i++)
	{
		int nOfficial = GetOfficialType(dwRelationship);
		if(nOfficial >= OFFICIALEUD_TYPE_EXP && nOfficial < OFFICIALEUD_TYPE_LAST)
		{
			DWORD dwMask = GetOfficialMask(nOfficial);
			ResetOfficialAttr(nOfficial);
			DynaSortMgr()->DelOfficial(m_pOwner, idEudemon, nOfficial);
			CMsgOfficialEud	msgDismiss;
			IF_OK(msgDismiss.CreateA(MSG_OFFICIALEUD_DISMISS, idEudemon, nOfficial))
				m_pOwner->SendMsg(&msgDismiss);
			RefreshType8(nOfficial);
			RefreshType9(nOfficial);
			if(nOfficial == OFFICIALEUD_TYPE_11)
				bType11	= true;
			dwRelationship	&= ~dwMask;
		}
	}

	SetEudRelationship(idEudemon, dwRelationship);
	CEudemon* pEudemon = m_pOwner->QueryEudemonByID(idEudemon);
	if(pEudemon)
		pEudemon->SetInt(0x68, dwRelationship, false);
	else
		SaveRelationship(idEudemon, dwRelationship);
	EraseOfficial(idEudemon);
	if(bType11)
		RefreshType11(OFFICIALEUD_TYPE_11);
	return true;
}

int CEudemonOfficial::GetOfficialBonusTotal()
{
	return GetJumpWordSum() + GetOfficialCount();
}

bool CEudemonOfficial::SaveRelationship(OBJID idEudemon, DWORD dwRelationship)
{
	if(!idEudemon || !m_pOwner)
		return false;

	CEudStorageSet* pEudStorageSet = m_pOwner->QueryEudStorageSet();
	CHECKF(pEudStorageSet);

	CItem* pItem = pEudStorageSet->GetItem(idEudemon, 0);
	CEudemonData* pData = NULL;
	if(pItem && (pData = pItem->QueryEudemonData()) != NULL)
	{
		pData->SetInt(EUDEMONDATA_RELATIONSHIP, dwRelationship);
		pData->Update();
		return true;
	}

	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET relationship=%u WHERE id=%u LIMIT 1", _TBL_EUDEMON, dwRelationship, idEudemon);
	Database()->ExecuteSQL(szSQL, false);
	return true;
}

bool CEudemonOfficial::CanAppoint(OBJID idEudemon, int nOfficial, int nType, EUDOFFICIAL_INFO* pEudInfo)
{
	CHECKF(pEudInfo);
	CHECKF(m_pOwner);
	CHECKF(idEudemon != ID_NONE && nOfficial >= OFFICIALEUD_TYPE_EXP && nOfficial < OFFICIALEUD_TYPE_LAST);

	if(pEudInfo->nStar >= 11000)
		return false;
	if(pEudInfo->ucLevel > m_pOwner->GetLev() + 9)
		return false;
	COfficialTypeData* pData = OfficialType()->GetFirst(nType);
	if(!pData)
		return false;

	int nNobility	= m_pOwner->GetNobilityRank();
	int nLev		= m_pOwner->GetLev();
	if(pEudInfo->nRebornTimes <= 0 && pEudInfo->idType % 10 == 0)
		return false;
	if(pEudInfo->nPlunder)
	{
		if(::MonthDayDiff(::DateStamp() % 10000, pEudInfo->nPlunder) <= 3)
			return false;
		pEudInfo->nPlunder	= 0;
	}

	switch(nOfficial)
	{
	case OFFICIALEUD_TYPE_EXP:
		{
			if(nLev < 20)
				return false;
			UCHAR ucLev = __max(pEudInfo->ucLevel, pEudInfo->ucMeteLev);
			int nReqLev = pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
			if(nReqLev < 100)
				return ucLev >= nReqLev;
			return pEudInfo->nStar >= nReqLev;
		}
	case OFFICIALEUD_TYPE_2:
		{
			UCHAR ucLev = __max(pEudInfo->ucLevel, pEudInfo->ucMeteLev);
			int nKind = pData->GetInt(OFFICIALTYPEDATA_TYPE);
			if(nLev < 30)
				return false;
			if(nKind == 20)
				return ucLev >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
			if(nKind < 21)
				return false;
			return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
		}
	case OFFICIALEUD_TYPE_3:
		if(nLev < 70 || nNobility <= 0 || nNobility > 7)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_4:
		if(nLev < 80 || nNobility <= 0 || nNobility > 6)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_5:
		if(nLev <= 100 || nNobility <= 0 || nNobility > 5)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_6:
		if(nLev < 90)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_7:
	case OFFICIALEUD_TYPE_9:
		if(nLev < 90)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_8:
		if(nLev < 105)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	case OFFICIALEUD_TYPE_10:
	case OFFICIALEUD_TYPE_11:
		if(nLev < 20 || (m_pOwner->GetProfessionByte() % 1000) / 10 != 3)
			return false;
		return pEudInfo->nStar >= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	}
	return false;
}

int CEudemonOfficial::GetOfficialType(DWORD dwRelationship)
{
	if(dwRelationship & 0x10)
		return OFFICIALEUD_TYPE_EXP;
	if(dwRelationship & 0x20)
		return OFFICIALEUD_TYPE_2;
	if(dwRelationship & 0x40)
		return OFFICIALEUD_TYPE_3;
	if(dwRelationship & 0x80)
		return OFFICIALEUD_TYPE_4;
	if(dwRelationship & 0x100)
		return OFFICIALEUD_TYPE_5;
	if(dwRelationship & 0x200)
		return OFFICIALEUD_TYPE_6;
	if(dwRelationship & 0x400)
		return OFFICIALEUD_TYPE_7;
	if(dwRelationship & 0x800)
		return OFFICIALEUD_TYPE_8;
	if(dwRelationship & 0x1000)
		return OFFICIALEUD_TYPE_9;
	if(dwRelationship & 0x2000)
		return OFFICIALEUD_TYPE_10;
	if(dwRelationship & 0x4000)
		return OFFICIALEUD_TYPE_11;
	return 0;
}

int CEudemonOfficial::GetJumpWordSum()
{
	return m_objAttr.usPart15 + m_objAttr.usPart44 + m_objAttr.usPart4;
}

int CEudemonOfficial::GetOfficialCount()
{
	int nCount = 0;
	for(UINT i = 0; i < m_setOfficial.size(); i++)
	{
		int nOfficial = GetOfficialType(m_setOfficial[i].dwRelationship);
		if(nOfficial != OFFICIALEUD_TYPE_10 && nOfficial != OFFICIALEUD_TYPE_11)
			nCount++;
	}
	return nCount;
}

void CEudemonOfficial::ApplyOfficial(EUDOFFICIAL_INFO* pEudInfo, int nTypeId)
{
	CHECK(pEudInfo);

	int nOfficial = GetOfficialType(pEudInfo->dwRelationship);
	ResetOfficialAttr(nOfficial);
	switch(nOfficial)
	{
	case OFFICIALEUD_TYPE_EXP:
		{
			COfficialTypeData* pData = NULL;
			if(pEudInfo->nStar < 100)
				pData = OfficialType()->GetData(nTypeId, (pEudInfo->ucLevel >= 100) ? 99 : pEudInfo->ucLevel);
			else
				pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar, 100);
			if(pData)
			{
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), pData->GetInt(OFFICIALTYPEDATA_DATA1), pData->GetInt(OFFICIALTYPEDATA_DATA2), pData->GetInt(OFFICIALTYPEDATA_DATA3));
				return;
			}
			pData = OfficialType()->GetFirst(nTypeId);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), pData->GetInt(OFFICIALTYPEDATA_DATA1), pData->GetInt(OFFICIALTYPEDATA_DATA2), pData->GetInt(OFFICIALTYPEDATA_DATA3));
		}
		break;
	case OFFICIALEUD_TYPE_2:
		{
			int nLev = (nTypeId == 20) ? pEudInfo->ucLevel : pEudInfo->nStar;
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, nLev);
			if(!pData)
				break;
			m_objJumpData.usType	= nTypeId;
			m_objJumpData.usData0	= pData->GetInt(OFFICIALTYPEDATA_DATA0);
			if(nTypeId > 20)
			{
				m_objJumpData.usBusinessMax	= pData->GetInt(OFFICIALTYPEDATA_DATA1);
				if(pData->GetInt(OFFICIALTYPEDATA_DATA2))
					m_objJumpData.usRegionMax	= pData->GetInt(OFFICIALTYPEDATA_DATA3);
			}
		}
		break;
	case OFFICIALEUD_TYPE_3:
	case OFFICIALEUD_TYPE_4:
	case OFFICIALEUD_TYPE_5:
	case OFFICIALEUD_TYPE_6:
	case OFFICIALEUD_TYPE_7:
		{
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), 0, 0, 0);
		}
		break;
	case OFFICIALEUD_TYPE_8:
		{
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), 0, 0, 0);
		}
		break;
	case OFFICIALEUD_TYPE_9:
		{
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), 0, 0, 0);
		}
		break;
	case OFFICIALEUD_TYPE_10:
		{
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), pData->GetInt(OFFICIALTYPEDATA_DATA1), pData->GetInt(OFFICIALTYPEDATA_DATA2), pData->GetInt(OFFICIALTYPEDATA_DATA3));
		}
		break;
	case OFFICIALEUD_TYPE_11:
		{
			COfficialTypeData* pData = OfficialType()->GetData(nTypeId, pEudInfo->nStar);
			if(pData)
				SetOfficialAttr(nOfficial, pData->GetInt(OFFICIALTYPEDATA_DATA0), pData->GetInt(OFFICIALTYPEDATA_DATA1), pData->GetInt(OFFICIALTYPEDATA_DATA2), pData->GetInt(OFFICIALTYPEDATA_DATA3));
		}
		break;
	}
}

void CEudemonOfficial::SetOfficialAttr(int nOfficial, int nData0, int nData1, int nData2, int nData3)
{
	switch(nOfficial)
	{
	case OFFICIALEUD_TYPE_EXP:
		m_objAttr.nPart33	= nData0;
		m_objAttr.nPart16	= nData1;
		m_objAttr.nPart45	= nData2;
		m_objAttr.nPart46	= nData3;
		break;
	case OFFICIALEUD_TYPE_3:
		m_objAttr.usPart4	= nData0;
		break;
	case OFFICIALEUD_TYPE_4:
		m_objAttr.usPart44	= nData0;
		break;
	case OFFICIALEUD_TYPE_5:
		m_objAttr.usPart15	= nData0;
		break;
	case OFFICIALEUD_TYPE_6:
		m_objAttr.nPart43	= nData0;
		break;
	case OFFICIALEUD_TYPE_7:
		m_objAttr.nPart32	= nData0;
		break;
	case OFFICIALEUD_TYPE_8:
		m_objAttr.nPart21	= nData0;
		break;
	case OFFICIALEUD_TYPE_9:
		m_objAttr.nPart3	= nData0;
		break;
	case OFFICIALEUD_TYPE_10:
		m_objAttr.nPart14	= nData0;
		m_objAttr.nPart47	= nData1;
		m_objAttr.nPart48	= nData2;
		m_objAttr.nPart39	= nData3;
		break;
	case OFFICIALEUD_TYPE_11:
		m_objAttr.nPart49	= nData1;
		m_objAttr.nPart50	= nData1;
		m_objAttr.nPart51	= nData0;
		m_objAttr.nPart52	= nData3;
		m_nPart41			= nData2;
		m_nPart42			= nData3;
		break;
	}
}

void CEudemonOfficial::ResetOfficialAttr(int nOfficial)
{
	if(nOfficial == OFFICIALEUD_TYPE_2)
	{
		m_objJumpData.usRegionMax		= 0;
		m_objJumpData.usBusinessMax		= 0;
		m_objJumpData.usData0			= 0;
		m_objJumpData.usType			= 0;
		m_objJumpData.usRegionJumpCount	= 0;
		return;
	}
	SetOfficialAttr(nOfficial, 0, 0, 0, 0);
}

void CEudemonOfficial::ClearRegionJumpCount(bool bSynchro)
{
	m_objJumpData.usRegionJumpCount	= 0;
	if(bSynchro)
		SynchroJumpCount();
}

void CEudemonOfficial::ClearBusinessJumpCount(bool bSynchro)
{
	m_objJumpData.usBusinessJumpCount	= 0;
	if(bSynchro)
		SynchroJumpCount();
}

void CEudemonOfficial::AddJumpCount(bool bSynchro)
{
	CHECK(m_pOwner);

	if(m_pOwner->QueryStatus(157) && m_objJumpData.usBusinessMax <= 1000)
		m_objJumpData.usBusinessJumpCount++;

	CGameMap* pMap = m_pOwner->GetMap();
	if(pMap && ((pMap->GetType() & 0x1490) || pMap->IsInRegionType(0xA0, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
			&& m_objJumpData.usRegionMax <= 1000)
		m_objJumpData.usRegionJumpCount++;

	if(bSynchro)
		SynchroJumpCount();
}

bool CEudemonOfficial::CanJump(int x, int y)
{
	CHECKF(m_pOwner);

	if(m_objJumpData.usType < 20 || m_objJumpData.usType > 29)
		return false;

	CGameMap* pMap = m_pOwner->GetMap();
	CHECKF(pMap);

	if(m_pOwner->QueryBooth())
		return false;
	if(pMap->IsInRegionType(0x80, x, y) && !pMap->IsInRegionType(0x80, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
		return false;

	if(m_objJumpData.usType == 20)
	{
		if(m_pOwner->QueryStatus(157))
			return false;
		if(pMap->GetType() & 0x1490)
			return false;
		if(pMap->IsInRegionType(0xA0, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
			return false;
	}

	if(m_pOwner->QueryStatus(157))
	{
		if(m_objJumpData.usBusinessMax == 0 || m_objJumpData.usBusinessJumpCount >= m_objJumpData.usBusinessMax)
			return false;
	}
	if((pMap->GetType() & 0x1490) || pMap->IsInRegionType(0xA0, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
	{
		if(m_objJumpData.usRegionMax == 0 || m_objJumpData.usRegionJumpCount >= m_objJumpData.usRegionMax)
			return false;
	}
	return true;
}

void CEudemonOfficial::SynchroJumpCount()
{
	CHECK(m_pOwner);

	CMsgName	msg;
	IF_OK(msg.CreateHead2(NAMEACT_SYNCHRO_JUMP_COUNT, m_objJumpData.usBusinessJumpCount, m_objJumpData.usRegionJumpCount))
		m_pOwner->SendMsg(&msg);
}

int CEudemonOfficial::GetOfficialTypeId(int nOfficial, OBJID idType)
{
	if(nOfficial >= OFFICIALEUD_TYPE_EXP && nOfficial < OFFICIALEUD_TYPE_LAST)
	{
		CItemTypeData* pType = ItemType()->QueryItemType(idType);
		if(pType)
			return pType->GetInt((ITEMTYPEDATA)(nOfficial + 38));
	}
	return 0;
}

int CEudemonOfficial::GetOfficialTypeIdByEud(OBJID idEudemon)
{
	int nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
			return GetOfficialTypeId(GetOfficialType(m_setOfficial[i].dwRelationship), m_setOfficial[i].idType);
	}
	return 0;
}

void CEudemonOfficial::AddEudemon(CEudemon* pEudemon)
{
	if(!pEudemon || FindEud(pEudemon->GetID()))
		return;

	EUDOFFICIAL_INFO info;
	info.id				= pEudemon->GetID();
	info.idType			= pEudemon->GetItemType();
	info.dwRelationship	= pEudemon->GetInt(0x68);
	info.ucLevel		= (UCHAR)pEudemon->GetLev();
	info.nRebornTimes	= pEudemon->GetInt(0x80);
	info.nStar			= pEudemon->GetInt(0x70);
	info.nPlunder		= pEudemon->GetInt(0x91);
	info.ucMeteLev		= pEudemon->GetInt(0x8A);
	SafeCopy(info.szName, pEudemon->GetName(), _MAX_NAMESIZE);
	if(IsOfficialEudType(pEudemon->GetItemType()))
		UpdateEud(info);
	if(pEudemon->GetInt(0x68) & OFFICIALEUD_MASK_ALL)
		AddOfficial(&info);
}
void CEudemonOfficial::DelEudemon(OBJID idEudemon)
{
	CHECK(m_pOwner);

	if(EraseEud(idEudemon))
	{
		CMsgOfficialEud	msgDelEud;
		IF_OK(msgDelEud.CreateA(MSG_OFFICIALEUD_DEL_FROM_EUDLIST, idEudemon))	m_pOwner->SendMsg(&msgDelEud);
	}

	EUDOFFICIAL_INFO* pInfo = FindOfficial2(idEudemon);
	if(!pInfo)
		return;

	OBJID idEud		= pInfo->id;
	int nOfficial	= GetOfficialType(pInfo->dwRelationship);
	DWORD dwMask	= GetOfficialMask(nOfficial);
	SetOfficialAttr(GetOfficialType(pInfo->dwRelationship), 0, 0, 0, 0);
	CEudemon* pEudemon = m_pOwner->QueryEudemonByID(idEud);
	if(pEudemon)
	{
		pEudemon->ClearRelationBits(dwMask, 0);
		pEudemon->GetInt(0x68);
	}
	else
	{
		SaveRelationship(idEud, pInfo->dwRelationship & ~dwMask);
	}
	EraseOfficial(idEud);
	CMsgOfficialEud	msgDelOfficial;
	IF_OK(msgDelOfficial.CreateA(MSG_OFFICIALEUD_DEL_FROM_OFFICIALLIST, idEudemon))	m_pOwner->SendMsg(&msgDelOfficial);
	RefreshType8(nOfficial);
	RefreshType9(nOfficial);
	RefreshType11(nOfficial);
}

void CEudemonOfficial::ChangePackage(OBJID idEudemon, OBJID idOwner)
{
	CHECK(m_pOwner);

	int nAmount = m_setEud.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setEud[i].id == idEudemon)
		{
			m_setEud[i].idOwner	= idOwner;
			MSG_PACKAGE_EUD_INFO	info;
			memset(&info, 0, sizeof(info));
			info.id				= m_setEud[i].id;
			info.dwPart43			= m_setEud[i].idType;
			info.idOwner		= m_setEud[i].idOwner;
			info.dwOfficialType	= GetOfficialTypeId(GetOfficialType(m_setEud[i].dwRelationship), m_setEud[i].idType);
			info.ucShowStar		= 0;
			if(m_setEud[i].nRebornTimes > 0 || m_setEud[i].idType % 10 > 0)
			{
				info.ucShowStar	= 1;
				info.nStar		= m_setEud[i].nStar;
			}
			else
				info.nStar		= 0;
			info.ucLevel		= m_setEud[i].ucLevel;

			CMsgOfficialEud	msg;
			IF_OK(msg.CreateB(MSG_OFFICIALEUD_CHANGE_PACKAGE, &info))	m_pOwner->SendMsg(&msg);
			break;
		}
	}

	nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
		{
			m_setOfficial[i].idOwner	= idOwner;
			return;
		}
	}
}

void CEudemonOfficial::SetEudName(OBJID idEudemon, LPCTSTR szName)
{
	if(!szName)
		return;

	int nAmount = m_setEud.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setEud[i].id == idEudemon)
		{
			SafeCopy(m_setEud[i].szName, szName, _MAX_NAMESIZE);
			break;
		}
	}

	nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
		{
			SafeCopy(m_setOfficial[i].szName, szName, _MAX_NAMESIZE);
			return;
		}
	}
}

void CEudemonOfficial::UpdateEudemon(CEudemon* pEudemon)
{
	CHECK(m_pOwner);
	if(!pEudemon)
		return;

	int nAmount = m_setEud.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setEud[i].id == pEudemon->GetID())
		{
			m_setEud[i].idType			= pEudemon->GetInt(0x8C);
			m_setEud[i].nRebornTimes	= pEudemon->GetInt(0x80);
			m_setEud[i].idOwner			= pEudemon->GetOwnerID();
			m_setEud[i].dwRelationship	= pEudemon->GetInt(0x68);
			m_setEud[i].nStar			= pEudemon->GetInt(0x70);
			m_setEud[i].nPlunder		= pEudemon->GetInt(0x91);
			m_setEud[i].ucLevel			= (UCHAR)pEudemon->GetLev();
			m_setEud[i].ucMeteLev		= pEudemon->GetInt(0x8A);
			SafeCopy(m_setEud[i].szName, pEudemon->GetName(), _MAX_NAMESIZE);
			break;
		}
	}

	nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == pEudemon->GetID())
		{
			m_setOfficial[i].idType			= pEudemon->GetInt(0x8C);
			m_setOfficial[i].nRebornTimes	= pEudemon->GetInt(0x80);
			m_setOfficial[i].idOwner		= pEudemon->GetOwnerID();
			m_setOfficial[i].dwRelationship	= pEudemon->GetInt(0x68);
			m_setOfficial[i].nStar			= pEudemon->GetInt(0x70);
			m_setOfficial[i].nPlunder		= pEudemon->GetInt(0x91);
			m_setOfficial[i].ucLevel		= (UCHAR)pEudemon->GetLev();
			m_setOfficial[i].ucMeteLev		= pEudemon->GetInt(0x8A);
			SafeCopy(m_setOfficial[i].szName, pEudemon->GetName(), _MAX_NAMESIZE);
			int nOfficial = GetOfficialType(m_setOfficial[i].dwRelationship);
			ApplyOfficial(&m_setOfficial[i], GetOfficialTypeId(nOfficial, m_setOfficial[i].idType));
			RefreshType8(nOfficial);
			RefreshType9(nOfficial);
			break;
		}
	}

	if(pEudemon->GetLev() > m_pOwner->GetLev() + 9 && DismissAll(pEudemon->GetID()))
	{
		CMsgOfficialEud	msg;
		IF_OK(msg.CreateA(MSG_OFFICIALEUD_DELOFFICIAL_BYMETE, pEudemon->GetID()))	m_pOwner->SendMsg(&msg);
	}
}

void CEudemonOfficial::SetEudStarAndReborn(OBJID idEudemon, int nStar, int nReborn)
{
	CHECK(m_pOwner);

	int nAmount = m_setEud.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setEud[i].id == idEudemon)
		{
			m_setEud[i].nRebornTimes	= nReborn;
			m_setEud[i].nStar			= nStar;
			break;
		}
	}

	nAmount = m_setOfficial.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setOfficial[i].id == idEudemon)
		{
			m_setOfficial[i].nRebornTimes	= nReborn;
			m_setOfficial[i].nStar			= nStar;
			int nOfficial = GetOfficialType(m_setOfficial[i].dwRelationship);
			ApplyOfficial(&m_setOfficial[i], GetOfficialTypeId(nOfficial, m_setOfficial[i].idType));
			RefreshType8(nOfficial);
			RefreshType9(nOfficial);
			return;
		}
	}
}

int CEudemonOfficial::GetOfficialMax()
{
	CHECKF(m_pOwner);

	int nLev		= m_pOwner->GetLev();
	int nNobility	= m_pOwner->GetNobilityRank();
	int nAmount		= 0;
	if(nLev >= 20)
		nAmount++;
	if(nLev >= 30)
		nAmount++;
	if(nLev >= 70 && nNobility > 0 && nNobility <= 7)
		nAmount++;
	if(nLev >= 80 && nNobility > 0 && nNobility <= 6)
		nAmount++;
	if(nLev >= 101 && nNobility > 0 && nNobility <= 5)
		nAmount++;
	if(nLev >= 90)
		nAmount	+= 2;
	if(nLev >= 105)
		nAmount++;
	if(nLev >= 90)
		nAmount++;
	if(nLev >= 20 && (m_pOwner->GetProfessionByte() % 1000) / 10 == 3)
		nAmount	+= 2;
	return nAmount;
}

int CEudemonOfficial::GetOfficialSortRank(OBJID idEudemon)
{
	CHECKF(m_pOwner);

	EUDOFFICIAL_INFO* pInfo = FindOfficial(idEudemon);
	if(!pInfo)
		return 0;

	int nType = OFFICIALEUD_SORT_BASE + 100*GetOfficialType(pInfo->dwRelationship);
	CDynaSort* pSort = DynaSortMgr()->QuerySort(nType);
	if(!pSort)
		return 0;
	return pSort->GetIndexByObj(idEudemon) + 1;
}

void CEudemonOfficial::RefreshType8(int nOfficial)
{
	if(nOfficial != OFFICIALEUD_TYPE_8 || !m_pOwner)
		return;

	int nEnergy		= m_pOwner->GetInfoWord14A();
	int nMaxEnergy	= m_pOwner->GetStatusMaxEnergy();
	if(nEnergy > nMaxEnergy)
	{
		nEnergy	= nMaxEnergy;
		m_pOwner->SetEnergy(nMaxEnergy);
	}
	m_pOwner->SetAttrib(_USERATTRIB_ENERGY, nEnergy, SYNCHRO_TRUE);
	m_pOwner->SetAttrib(_USERATTRIB_MAXENERGY, nMaxEnergy, SYNCHRO_TRUE);
}

void CEudemonOfficial::RefreshType9(int nOfficial)
{
	CHECK(m_pOwner);
	if(nOfficial != OFFICIALEUD_TYPE_9)
		return;

	m_pOwner->UpdateMaxLife(true);
	CEudemonPackage* pPackage = m_pOwner->QueryEudemonPackage();
	if(!pPackage)
		return;
	for(int i = 0; i < pPackage->Size(); i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon && (pEudemon->IsPart12() || pEudemon->IsShowAsOwner()))
			pEudemon->SyncLife(1);
	}
}

void CEudemonOfficial::RefreshType11(int nOfficial)
{
	CHECK(m_pOwner);
	if(nOfficial == OFFICIALEUD_TYPE_11)
		m_pOwner->UpdateEvocatorLev(1, 1);
}
