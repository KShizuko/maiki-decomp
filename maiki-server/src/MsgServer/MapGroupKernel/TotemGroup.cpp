#include "AllMsg.h"
#include "TotemGroup.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "SynAttr.h"
#include "SynProfferSort.h"
#include "SynPostDistribute.h"
#include "TotemTypeDataSet.h"
#include "ItemType.h"
#include "Item.h"
#include "ItemData.h"
#include "Eudemon.h"
#include "EudStorageSet.h"
#include "DynaSort.h"
#include "MsgDataArray.h"
#include "MsgSynTotemList.h"
char	szTotemAddTable[]	= "cq_totem_add";
#include "MsgTotemPreview.h"
MYHEAP_IMPLEMENTATION(CTotemGroup,s_heap)

static unsigned __int64	s_i64TypeMask[TOTEM_POLE_AMOUNT];
static unsigned __int64	s_i64EnableMask	= 0;

static void InitMaskTable()
{
	if(s_i64TypeMask[0])
		return;
	for(int i = 0; i < TOTEM_POLE_AMOUNT; i++)
		s_i64TypeMask[i]	= (unsigned __int64)1 << i;
}

CTotemGroup::CTotemGroup()
{
	m_nBattleTotal	= 0;
	m_dwPart2		= 0;
	m_dwPart76		= 0;
	m_i64EnableMask	= 0;
	m_idProcess		= ID_NONE;
	m_nOpenCount	= 0;
	InitMaskTable();
}

CTotemGroup::~CTotemGroup()
{
	m_nOpenCount	= 0;
	ClearAllPoles();
	FreeBattleList();
}

CTotemGroup::MEMBER_SET& CTotemGroup::QueryPole(int nPos)
{
	enum { SIZE = TOTEM_POLE_AMOUNT };
	IF_NOT(nPos>=0 && nPos<SIZE)
		{}
	return m_setPole[nPos];
}

int CTotemGroup::GetEudemonTypeOf(int nType)
{
	CTotemTypeDataSet::MAP_TYPE setType = TotemTypeDataSet()->m_map;
	for(CTotemTypeDataSet::MAP_TYPE::iterator it = setType.begin(); it != setType.end(); it++)
	{
		CTotemTypeData* pData = it->second;
		if(pData && pData->GetInt(TOTEMTYPEDATA_TYPE) == nType)
			return pData->GetInt(TOTEMTYPEDATA_EUDEMON_TYPE);
	}
	return 0;
}

unsigned __int64 CTotemGroup::GetEnableMask()
{
	if(s_i64EnableMask)
		return s_i64EnableMask;

	unsigned __int64 i64Mask = 0;
	CTotemTypeDataSet::MAP_TYPE setType = TotemTypeDataSet()->m_map;
	for(CTotemTypeDataSet::MAP_TYPE::iterator it = setType.begin(); it != setType.end(); it++)
	{
		CTotemTypeData* pData = it->second;
		if(pData)
		{
			int nBit = pData->GetInt(TOTEMTYPEDATA_ID_) - 1;
			if(nBit >= 0)
				i64Mask	|= (unsigned __int64)1 << nBit;
		}
	}
	s_i64EnableMask	= i64Mask;
	return i64Mask;
}

unsigned __int64 CTotemGroup::MaskEnable(unsigned __int64 i64Mask)
{
	return GetEnableMask() & i64Mask;
}

void CTotemGroup::ClearAllPoles()
{
	for(int i = 0; i < TOTEM_POLE_AMOUNT; i++)
	{
		MEMBER_SET& setMember = QueryPole(i);
		for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++)
			delete *it;
		setMember.clear();
	}
}

bool CTotemGroup::Create(CSyndicate* pSyn)
{
	if(!pSyn)
		return false;

	m_linkSyn	= pSyn->QueryLink();
	OBJID idSyn	= m_linkSyn->GetID();
	m_i64EnableMask	= m_linkSyn->GetTotemPole64();
	m_i64EnableMask	= MaskEnable(m_i64EnableMask);

	char szSQL[1024];
	sprintf(szSQL, "SELECT e.id,e.item_type,e.player_id,e.star_lev,e.card_id,e.name FROM %s As e WHERE e.syndicate_id=%u", _TBL_EUDEMON, idSyn);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			OBJID idUser = pRes->GetInt(2);
			if(m_linkSyn->IsMember(idUser))
			{
				SYNMEMBER_INFO* pInfo = m_linkSyn->QueryMemberSet()->GetById(idUser);
				IF_NOT(pInfo)
					continue;

				TOTEM_MEMBER info;
				memset(&info, 0, sizeof(info));
				info.idEudemon	= pRes->GetInt(0);
				info.idUser		= idUser;
				info.dwItemType	= pRes->GetInt(1);
				info.nStar		= pRes->GetInt(3);
				info.dwCard		= pRes->GetInt(4);
				SafeCopy(info.szEudName, pRes->GetStr(5), _MAX_NAMESIZE);
				SafeCopy(info.szUserName, pInfo->szName, _MAX_NAMESIZE);
				AddMember(&info, NULL, true);
			}
		}
		pRes->Release();
	}

	RebuildBattle();
	ExpireAdds(true);
	return true;
}

bool CTotemGroup::AddMember(const TOTEM_MEMBER* pMember, int* pPos, bool bCount)
{
	if(pPos)
		*pPos	= 0;
	CHECKF(pMember);

	CTotemTypeData* pType = TotemTypeDataSet()->GetObjByType(GetTotemTypeOfItem(pMember->dwItemType));
	if(!pType)
		return false;
	int nTypeID = pType->GetInt(TOTEMTYPEDATA_ID_);
	if(!IsEnableTypeID(nTypeID))
		return false;

	if(QueryPole(nTypeID-1).size() >= TOTEM_POLE_MEMBER_MAX)
	{
		CUser* pOwner = UserManager()->GetUser(pMember->idUser);
		CEudStorageSet* pSet = NULL;
		CItem* pItem = NULL;
		CEudemonData* pData = NULL;
		if(pOwner && (pSet = pOwner->QueryEudStorageSet()) != NULL
				&& (pItem = pSet->QueryItem(pMember->idEudemon, 0)) != NULL && (pData = pItem->QueryEudemonData()) != NULL)
		{
			pData->SetInt(EUDEMONDATA_SYNDICATE_ID, 0);
			pData->Update();
		}
		else
			ClearEudSyndicate(pMember->idEudemon, ID_NONE);
		return false;
	}

	TOTEM_MEMBER* pInfo = new TOTEM_MEMBER;
	if(!pInfo)
		return false;
	*pInfo	= *pMember;
	bool bRet = InsertSorted(nTypeID, pInfo, pPos, bCount);
	if(!bRet)
		delete pInfo;
	return bRet;
}

bool CTotemGroup::InsertSorted(int nTypeID, TOTEM_MEMBER* pInfo, int* pPos, bool bCount)
{
	CHECKF(pInfo);
	CHECKF(IsValidTypeID(nTypeID));

	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	int nPos = 0;
	MEMBER_SET::iterator it = setMember.begin();
	for(; it != setMember.end(); it++, nPos++)
	{
		TOTEM_MEMBER* pTemp = *it;
		if(!pTemp)
			continue;

		CHECKF(pTemp->idEudemon != pInfo->idEudemon);
		if(pInfo->nStar > pTemp->nStar)
			break;
		if(pInfo->nStar == pTemp->nStar && pInfo->dwCard < pTemp->dwCard && pInfo->dwCard > 0)
			break;
	}
	setMember.insert(it, pInfo);

	if(pPos)
		*pPos	= nPos + 1;
	if(bCount)
		SynManager()->IncUserTotemCount(pInfo->idUser);
	return true;
}

bool CTotemGroup::RemoveAt(int nTypeID, int nPos, bool bNotify)
{
	CHECKF(IsValidTypeID(nTypeID));

	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	CHECKF(nPos >= 0 && nPos < setMember.size());

	MEMBER_SET::iterator it = setMember.begin() + nPos;
	if(it == setMember.end())
		return false;
	TOTEM_MEMBER* pInfo = *it;
	setMember.erase(it);
	if(!pInfo)
		return false;

	OBJID idUser = pInfo->idUser;
	CEudemon* pEud = NULL;
	CUser* pOwner = UserManager()->GetUser(pInfo->idUser);
	if(pOwner)
	{
		IRole* pRole = RoleManager()->QueryRole(pInfo->idEudemon);
		if(pRole)
			pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEud));
	}

	CEudStorageSet* pSet = NULL;
	CItem* pItem = NULL;
	CEudemonData* pData = NULL;
	if(pEud)
		pEud->SetSyndicateID(ID_NONE, true, true);
	else if(pOwner && (pSet = pOwner->QueryEudStorageSet()) != NULL
			&& (pItem = pSet->GetItem(pInfo->idEudemon, 0)) != NULL && (pData = pItem->QueryEudemonData()) != NULL)
	{
		pData->SetInt(EUDEMONDATA_SYNDICATE_ID, 0);
		pData->Update();
	}
	else
		ClearEudSyndicate(pInfo->idEudemon, ID_NONE);

	if(pOwner)
	{
		if(bNotify)
		{
			char szMsg[1024];
			sprintf(szMsg, "Your Eudemon %s lacked the stars and retired with honor from the %s Eudemon totem.", pInfo->szEudName, GetTypeName(nTypeID));
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, pOwner->GetName(), szMsg, NULL, 0xFF0000, _TXTATR_SYNDICATE))
				pOwner->SendMsg(&msg);
		}

		CSynAttr* pSynAttr = pOwner->QuerySynAttr();
		if(pSynAttr && pSynAttr->QuerySynUserEudSortMgr())
			pSynAttr->QuerySynUserEudSortMgr()->Remove(pInfo->idEudemon);
	}

	SynManager()->DecUserTotemCount(idUser);
	delete pInfo;
	return true;
}

TOTEM_MEMBER* CTotemGroup::FindMember(int nTypeID, OBJID idEudemon, int* pPos)
{
	CHECKF(IsValidTypeID(nTypeID));

	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	int nPos = 0;
	for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++, nPos++)
	{
		TOTEM_MEMBER* pInfo = *it;
		if(pInfo && pInfo->idEudemon == idEudemon)
		{
			if(pPos)
				*pPos	= nPos + 1;
			return pInfo;
		}
	}
	return NULL;
}

TOTEM_MEMBER* CTotemGroup::SetStar(int nTypeID, OBJID idEudemon, int nStar, CUser* pUser)
{
	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	MEMBER_SET::iterator it = setMember.begin();
	TOTEM_MEMBER* pInfo = NULL;
	for(; it != setMember.end(); it++)
	{
		pInfo = *it;
		if(pInfo && pInfo->idEudemon == idEudemon)
			break;
	}
	if(it == setMember.end())
		return NULL;

	pInfo->nStar	= nStar;
	if(setMember.size() != 1)
	{
		setMember.erase(it);
		int nPos = 0;
		InsertSorted(nTypeID, pInfo, &nPos, false);
	}
	Recompute(nTypeID, false, false);
	return pInfo;
}

bool CTotemGroup::MakeRoom(int nTypeID, int nStar, DWORD dwCard, int* pLowStar)
{
	CHECKF(IsValidTypeID(nTypeID));

	*pLowStar	= 0;
	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	MEMBER_SET::reverse_iterator it = setMember.rbegin();
	TOTEM_MEMBER* pInfo = NULL;
	for(; it != setMember.rend(); it++)
	{
		pInfo = *it;
		if(pInfo)
			break;
	}
	if(it == setMember.rend())
		return false;

	if(pInfo->nStar < nStar || (pInfo->nStar == nStar && pInfo->dwCard > dwCard && dwCard > 0))
	{
		RemoveAt(nTypeID, setMember.size() - (it - setMember.rbegin()) - 1, true);
		return true;
	}

	*pLowStar	= pInfo->nStar;
	return false;
}

bool CTotemGroup::Register(CUser* pUser, OBJID idEudemon)
{
	CHECKF(pUser);
	CHECKF(m_linkSyn);

	if(SynManager()->GetEudRegToday(idEudemon) >= 1)
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, pUser->GetName(), "Sorry, this Eudemon has already been registered once today. Please register it tomorrow.", NULL, 0xFF0000, _TXTATR_SYSTEM))
			pUser->SendMsg(&msg);
		return false;
	}

	CEudemon* pEud = pUser->QueryEudemonByID(idEudemon);
	CHECKF(pEud);
	if(pEud->GetInt(0x91))
		return false;
	if(!pEud->IsAlive())
		return false;

	DWORD dwItemType = pEud->GetInt(0x8C);
	if(!IsEnableType(GetTotemTypeOfItem(dwItemType)))
	{
		char szMsg[1024];
		sprintf(szMsg, "Sorry, your /rank9999's %s totem is not activated yet.", GetTypeName(GetTypeID(dwItemType)));
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xFF0000, _TXTATR_SYSTEM))
			pUser->SendMsg(&msg);
		return false;
	}

	int nStar = pEud->GetInt(0x70);
	if(nStar < TOTEM_REG_STAR_MIN)
		return false;

	if(pUser->GetLev() < TOTEM_REG_LIMIT_LEV)
	{
		int nLimit = GetRegLimit(pUser->GetLev());
		int nAmount = SynManager()->GetUserTotemCount(pUser->GetID());
		if(nAmount >= nLimit)
		{
			char szMsg[1024];
			sprintf(szMsg, "You have registered %d Eudemons, the limit for your level. Please remove some before registering more.", nAmount);
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xFF0000, _TXTATR_SYSTEM))
				pUser->SendMsg(&msg);
			return false;
		}
	}

	if(pEud->GetInt(0x90) == pUser->GetSynID())
		return false;
	if(pEud->GetInt(0x90))
		pEud->SetSyndicateID(ID_NONE, true, false);

	int nTypeID = GetTypeID(dwItemType);
	if(!nTypeID)
		return false;

	if(QueryPole(nTypeID-1).size() >= TOTEM_POLE_MEMBER_MAX)
	{
		int nLowStar = 0;
		if(!MakeRoom(nTypeID, nStar, pEud->GetInt(0x81), &nLowStar))
		{
			long arrData[3];
			arrData[0]	= idEudemon;
			arrData[1]	= 0;
			arrData[2]	= nLowStar;
			CMsgDataArray msg;
			IF_OK(msg.Create( _DATAARRAY_TOTEM_REG_EUDEMON, 3, arrData))
				pUser->SendMsg(&msg);
			return false;
		}
	}

	TOTEM_MEMBER info;
	memset(&info, 0, sizeof(info));
	info.idUser		= pUser->GetID();
	info.idEudemon	= idEudemon;
	info.dwItemType	= dwItemType;
	info.nStar		= nStar;
	info.dwCard		= pEud->GetInt(0x81);
	SafeCopy(info.szEudName, pEud->GetName(), _MAX_NAMESIZE);
	SafeCopy(info.szUserName, pUser->GetName(), _MAX_NAMESIZE);

	int nPos = 0;
	if(!AddMember(&info, &nPos, true))
		return false;

	CSynAttr* pSynAttr = pUser->QuerySynAttr();
	if(pSynAttr && pSynAttr->QuerySynUserEudSortMgr())
		pSynAttr->QuerySynUserEudSortMgr()->Add(&info);

	SynManager()->AddEudRegToday(pUser->GetID(), idEudemon);
	pEud->SetSyndicateID(pUser->GetSynID(), true, true);

	long arrData[4];
	arrData[0]	= idEudemon;
	arrData[1]	= m_linkSyn->GetID();
	arrData[2]	= GetPosShare(nStar, nPos);
	arrData[3]	= nPos;
	CMsgDataArray msg;
	IF_OK(msg.Create( _DATAARRAY_TOTEM_REG_EUDEMON, 4, arrData))
		pUser->SendMsg(&msg);

	char szMsg[1024];
	sprintf(szMsg, "%s registered the top-grade %d-star Eudemon %s in the %s Eudemon totem, took place %d in it and contributed to the /rank9999.",
			pUser->GetName(), pEud->GetStarLevel(), pEud->GetName(), GetTypeName(nTypeID), nPos);
	CMsgTalk msgTalk;
	IF_OK(msgTalk.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		m_linkSyn->BroadcastSynMsg(&msgTalk, NULL);

	Recompute(nTypeID, true, false);
	return true;
}

bool CTotemGroup::Unregister(CUser* pUser, OBJID idEudemon, bool bByOther)
{
	CHECKF(pUser);
	CHECKF(idEudemon);

	CEudemon* pEud = NULL;
	IRole* pRole = RoleManager()->QueryRole(idEudemon);
	if(pRole)
		pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEud));

	DWORD dwItemType = 0;
	if(pEud)
	{
		dwItemType	= pEud->GetInt(0x8C);
		pEud->GetInt(0x8E);
	}
	else
	{
		TOTEM_MEMBER* pInfo = FindAnyPole(idEudemon);
		if(pInfo)
			dwItemType	= pInfo->dwItemType;
	}
	if(!dwItemType)
		return false;

	int nTypeID = GetTypeID(dwItemType);
	bool bRet = RemoveByEudemon(nTypeID, pUser->GetID(), idEudemon, true, bByOther);
	if(!bRet)
		pEud->SetSyndicateID(ID_NONE, true, true);
	return bRet;
}

bool CTotemGroup::RemoveByEudemon(int nTypeID, OBJID idUser, OBJID idEudemon, bool bUnused, bool bByOther)
{
	CHECKF(IsValidTypeID(nTypeID));

	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++)
	{
		TOTEM_MEMBER* pInfo = *it;
		if(pInfo && pInfo->idEudemon == idEudemon && pInfo->idUser == idUser)
		{
			UnregisterAt(nTypeID, pInfo, it - setMember.begin(), true, bByOther);
			return true;
		}
	}
	return false;
}

bool CTotemGroup::RemoveAllOfUser(OBJID idUser, bool bByOther)
{
	bool bRet = false;
	for(int nTypeID = 1; nTypeID <= TOTEM_POLE_AMOUNT; nTypeID++)
	{
		bool bChanged = false;
		MEMBER_SET& setMember = QueryPole(nTypeID-1);
		for(int nPos = setMember.size(); nPos > 0; nPos--)
		{
			TOTEM_MEMBER* pInfo = setMember[nPos-1];
			if(pInfo && pInfo->idUser == idUser)
			{
				if(UnregisterAt(nTypeID, pInfo, nPos - 1, false, bByOther))
				{
					bRet		= true;
					bChanged	= true;
				}
			}
		}
		if(bChanged)
			Recompute(nTypeID, true, false);
	}
	return bRet;
}

bool CTotemGroup::UnregisterAt(int nTypeID, const TOTEM_MEMBER* pInfo, int nPos, bool bRecompute, bool bByOther)
{
	CHECKF(pInfo);
	CHECKF(IsValidTypeID(nTypeID));

	TOTEM_MEMBER info = *pInfo;
	if(!RemoveAt(nTypeID, nPos, false))
		return false;
	if(bRecompute)
		Recompute(nTypeID, true, false);

	CUser* pOwner = UserManager()->GetUser(info.idUser);
	if(pOwner)
		pOwner->SendSysMsg(bByOther ? "Eudemon %s was removed from the /rank9999 Eudemon totem." : "You have removed Eudemon %s from the /rank9999 Eudemon totem.", info.szEudName);
	return true;
}

void CTotemGroup::OnStarUp(CUser* pUser, CEudemon* pEudemon, int nPosition, int nUnused)
{
	CHECK(pUser);
	CHECK(pEudemon);
	CHECK(m_linkSyn);

	int nTypeID = GetTypeID(pEudemon->GetInt(0x8C));
	if(!IsValidTypeID(nTypeID))
		return;
	Recompute(nTypeID, true, false);
	if(!pEudemon->GetInt(0x90))
		return;

	char szMsg[1024];
	sprintf(szMsg, "Congratulations! Your Eudemon %s rose to place %d in the total star ranking and contributed to the /rank9999.", pEudemon->GetName(), nPosition);
	CMsgTalk msg;
	if(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xFF0000, _TXTATR_SYNDICATE))
		pUser->SendMsg(&msg);

	CMsgName msgName;
	IF_OK(msgName.Create(NAMEACT_EUD_STAR_POS_UP, pUser->GetName(), nPosition))
	{
		msgName.AppendStr(pEudemon->GetName());
		msgName.AppendStr(GetTypeName(nTypeID));
		m_linkSyn->BroadcastSynMsg(&msgName, NULL);
	}
}

bool CTotemGroup::OnEudemonChange(CUser* pUser, CEudemon* pEudemon)
{
	CHECKF(pUser);
	CHECKF(pEudemon);

	OBJID idSyn = pEudemon->GetInt(0x90);
	if(!idSyn)
		return false;
	if(idSyn != pUser->GetSynID())
	{
		pEudemon->SetSyndicateID(ID_NONE, true, true);
		return false;
	}

	int nTypeID = GetTypeID(pEudemon->GetInt(0x8C));
	if(!IsValidTypeID(nTypeID))
		return false;
	SetStar(nTypeID, pEudemon->GetID(), pEudemon->GetInt(0x70), pUser);

	CSynAttr* pSynAttr = pUser->QuerySynAttr();
	if(pSynAttr && pSynAttr->QuerySynUserEudSortMgr())
		pSynAttr->QuerySynUserEudSortMgr()->SetValue(pEudemon->GetID(), pEudemon->GetInt(0x70));
	return true;
}

int CTotemGroup::GetRegLimit(int nLev)
{
	if(nLev >= 120)
		return 20;
	if(nLev >= 110)
		return 15;
	if(nLev >= 100)
		return 10;
	if(nLev >= 90)
		return 6;
	if(nLev >= 70)
		return 3;
	return 0;
}

int CTotemGroup::GetTotemTypeOfItem(DWORD dwItemType)
{
	return ((dwItemType % 1000) / 10 + 107100) * 10;
}

int CTotemGroup::GetTypeID(DWORD dwItemType)
{
	CTotemTypeData* pData = TotemTypeDataSet()->GetObjByType(GetTotemTypeOfItem(dwItemType));
	if(pData)
		return pData->GetInt(TOTEMTYPEDATA_ID_);
	return 0;
}

OBJID CTotemGroup::GetTypeOfTypeID(int nTypeID)
{
	CTotemTypeData* pData = TotemTypeDataSet()->GetObjByID(nTypeID);
	if(pData)
		return pData->GetInt(TOTEMTYPEDATA_TYPE);
	return 0;
}

unsigned __int64 CTotemGroup::GetTypeMask(int nTypeID)
{
	if(IsValidTypeID(nTypeID))
		return s_i64TypeMask[nTypeID-1];
	return 0;
}

unsigned __int64 CTotemGroup::GetTypeMaskOfType(int nType)
{
	CTotemTypeData* pData = TotemTypeDataSet()->GetObjByType(nType);
	if(pData)
		return s_i64TypeMask[pData->GetInt(TOTEMTYPEDATA_ID_) - 1];
	return 0;
}

bool CTotemGroup::IsValidTypeID(int nTypeID)
{
	return TotemTypeDataSet()->IsValidID(nTypeID);
}

bool CTotemGroup::IsEnableTypeID(int nTypeID)
{
	unsigned __int64 i64Mask = GetTypeMask(nTypeID);
	return i64Mask > 0 && (m_i64EnableMask & i64Mask) == i64Mask;
}

bool CTotemGroup::IsEnableType(int nType)
{
	unsigned __int64 i64Mask = GetTypeMaskOfType(nType);
	return i64Mask > 0 && (m_i64EnableMask & i64Mask) == i64Mask;
}

bool CTotemGroup::OpenPole(int nTypeID, bool bUpdate)
{
	CHECKF(m_linkSyn);
	CHECKF(IsValidTypeID(nTypeID));

	TOTEM_BATTLE* pBattle = FindBattle(nTypeID);
	if(!pBattle)
		return false;
	if(!bUpdate)
		return false;
	if(IsEnableTypeID(nTypeID))
		return false;
	unsigned __int64 i64Mask = GetTypeMask(nTypeID);
	if(!i64Mask)
		return false;

	m_i64EnableMask	|= i64Mask;
	ResortBattle(pBattle);
	m_linkSyn->SetTotemPole64(m_i64EnableMask, true);
	m_nOpenCount++;
	return true;
}

LPCTSTR CTotemGroup::GetTypeName(int nTypeID)
{
	OBJID idType = GetTypeOfTypeID(nTypeID);
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	if(pType && pType->GetStr(ITEMTYPEDATA_NAME))
		return pType->GetStr(ITEMTYPEDATA_NAME);
	return "";
}

void CTotemGroup::FreeBattleList()
{
	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end(); it++)
		delete *it;
	m_setBattle.clear();
}

void CTotemGroup::RebuildBattle()
{
	m_nBattleTotal	= 0;
	CHECK(m_linkSyn);

	LoadAdd(m_linkSyn->GetID());
	for(int nTypeID = 1; nTypeID <= TOTEM_POLE_AMOUNT; nTypeID++)
	{
		if(IsValidTypeID(nTypeID))
		{
			DWORD dwBattle, dwStar;
			if(CalcBattle(nTypeID, &dwBattle, &dwStar))
				AddBattle(nTypeID, dwBattle, dwStar);
		}
	}
	m_nBattleTotal	= TotalBattle();
}

bool CTotemGroup::AddBattle(int nTypeID, DWORD dwBattle, DWORD dwStar)
{
	TOTEM_BATTLE* pBattle = new TOTEM_BATTLE;
	if(!pBattle)
		return false;
	pBattle->nTypeID	= nTypeID;
	pBattle->dwBattle	= dwBattle;
	pBattle->dwStar		= dwStar;
	if(!InsertBattle(pBattle))
		delete pBattle;
	return true;
}

bool CTotemGroup::InsertBattle(TOTEM_BATTLE* pBattle)
{
	bool bEnable = IsEnableTypeID(pBattle->nTypeID);
	DWORD dwBattle = pBattle->dwBattle;
	CTotemAdd* pAdd = FindAdd(pBattle->nTypeID);
	if(pAdd)
	{
		dwBattle	+= pAdd->GetInt(TOTEMADDDATA_BATTLE_ADD);
		if(dwBattle >= 8)
			dwBattle	= 8;
	}

	BATTLE_SET::iterator it = m_setBattle.begin();
	for(; it != m_setBattle.end(); it++)
	{
		TOTEM_BATTLE* pTemp = *it;
		if(!pTemp)
			continue;
		if(pTemp->nTypeID == pBattle->nTypeID)
			return false;

		DWORD dwTemp = pTemp->dwBattle;
		CTotemAdd* pTempAdd = FindAdd(pTemp->nTypeID);
		if(pTempAdd)
		{
			dwTemp	+= pTempAdd->GetInt(TOTEMADDDATA_BATTLE_ADD);
			if(dwTemp >= 8)
				dwTemp	= 8;
		}

		if(dwBattle > dwTemp)
			break;
		if(dwBattle == dwTemp)
		{
			if(pBattle->dwStar > pTemp->dwStar)
				break;
			if(pBattle->dwStar == pTemp->dwStar)
			{
				bool bTempEnable = IsEnableTypeID(pTemp->nTypeID);
				if(bEnable > bTempEnable)
					break;
				if(bEnable == bTempEnable && pBattle->nTypeID < pTemp->nTypeID)
					break;
			}
		}
	}
	m_setBattle.insert(it, pBattle);
	return true;
}

bool CTotemGroup::ResortBattle(TOTEM_BATTLE* pBattle)
{
	CHECKF(pBattle);

	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end(); it++)
	{
		TOTEM_BATTLE* pTemp = *it;
		if(pTemp && pTemp->nTypeID == pBattle->nTypeID)
		{
			m_setBattle.erase(it);
			InsertBattle(pTemp);
			return true;
		}
	}
	return false;
}

bool CTotemGroup::CalcBattle(int nTypeID, DWORD* pBattle, DWORD* pStar)
{
	CHECKF(IsValidTypeID(nTypeID));

	*pStar		= 0;
	*pBattle	= 0;
	if(!IsEnableTypeID(nTypeID))
		return true;

	int nSum = 0;
	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	int nPos = 0;
	for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++, nPos++)
	{
		TOTEM_MEMBER* pInfo = *it;
		if(pInfo)
		{
			if(nPos < 5)
				nSum	+= DynaSortMgr()->GetEudRankPoint(pInfo->idEudemon, pInfo->dwItemType, 40);
			*pStar	+= pInfo->nStar / 100;
		}
	}
	int nBattle = nSum / 10;
	if(nBattle > 8)
		nBattle	= 8;
	*pBattle	= nBattle;
	return true;
}

TOTEM_BATTLE* CTotemGroup::FindBattle(int nTypeID)
{
	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end(); it++)
	{
		TOTEM_BATTLE* pBattle = *it;
		if(pBattle && pBattle->nTypeID == nTypeID)
			return pBattle;
	}
	return NULL;
}

void CTotemGroup::Recompute(int nTypeID, bool bBroadcast, bool bForce)
{
	TOTEM_BATTLE* pBattle = FindBattle(nTypeID);
	if(!pBattle)
		return;

	DWORD dwOldBattle = pBattle->dwBattle;
	DWORD dwBattle, dwStar;
	if(!CalcBattle(nTypeID, &dwBattle, &dwStar))
		return;
	pBattle->dwBattle	= dwBattle;
	pBattle->dwStar		= dwStar;
	if(bForce || dwBattle != dwOldBattle)
	{
		ResortBattle(pBattle);
		m_nBattleTotal	= TotalBattle();
		if(bBroadcast)
			SendBattleSynchro(NULL);
	}
}

int CTotemGroup::TotalBattle()
{
	int nTotal = 0;
	int nPos = 0;
	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end() && nPos < 8; it++, nPos++)
	{
		TOTEM_BATTLE* pBattle = *it;
		if(pBattle)
		{
			DWORD dwBattle = pBattle->dwBattle;
			CTotemAdd* pAdd = FindAdd(pBattle->nTypeID);
			if(pAdd)
				dwBattle	+= pAdd->GetInt(TOTEMADDDATA_BATTLE_ADD);
			if(dwBattle >= 8)
				dwBattle	= 8;
			nTotal	+= dwBattle;
		}
	}
	return nTotal;
}

void CTotemGroup::SendBattleSynchro(CUser* pUser)
{
	CHECK(m_linkSyn);

	long arrData[2];
	arrData[0]	= m_linkSyn->GetID();
	arrData[1]	= m_nBattleTotal;
	CMsgDataArray msg;
	IF_OK(msg.Create( _DATAARRAY_TOTEM_BATTLE_SYNCHRO, 2, arrData))
		if(pUser)
			pUser->SendMsg(&msg);
		else
			m_linkSyn->BroadcastSynMsg(&msg, NULL);
}

void CTotemGroup::SendMemberList(CUser* pUser, int nPageNo, int nTypeID)
{
	CHECK(nPageNo > 0);
	CHECK(pUser);
	CHECK(m_linkSyn);
	CHECK(IsValidTypeID( nTypeID ));

	if(!IsEnableTypeID(nTypeID))
		return;
	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	int nSize = setMember.size();
	if(nPageNo*5 - 5 > nSize)
		return;
	int nPgAmount = nSize/5 + (nSize%5 != 0);

	CMsgSynTotemList msg;
	IF_NOT(msg.Create( nPageNo, nPgAmount, 0, TOTEM_LIST_MEMBER, m_linkSyn->GetID(), nTypeID ))
		return;

	int nAmount = 0;
	int nIndex = 0;
	for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++, nIndex++)
	{
		if(nIndex >= nPageNo*5)
			break;
		if(nPageNo*5 - 5 > nIndex)
			continue;
		TOTEM_MEMBER* pInfo = *it;
		if(!pInfo)
			continue;

		TOTEM_MEMBER_INFO info;
		memset(&info, 0, sizeof(info));
		info.nPos	= nIndex + 1;
		info.nRank	= DynaSortMgr()->GetEudRank(pInfo->idEudemon, pInfo->dwItemType, 40);
		info.nPoint	= 0;
		if(info.nPos <= 5)
			info.nPoint	= DynaSortMgr()->GetEudRankPoint(pInfo->idEudemon, pInfo->dwItemType, 40);
		info.infoMember	= *pInfo;
		msg.Append(&info);
		nAmount++;
	}
	if(nAmount > 0 || nPageNo == 1)
		pUser->SendMsg(&msg);
}

void CTotemGroup::SendBattleList(CUser* pUser, int nPageNo, int nType)
{
	CHECK(nPageNo > 0);
	CHECK(pUser);
	CHECK(m_linkSyn);

	int nAbleAmount = CountOpenPoles(false);
	CMsgSynTotemList msg;
	IF_NOT(msg.Create( nType, 1, 0, TOTEM_LIST_BATTLE, m_linkSyn->GetID(), nAbleAmount ))
		return;

	int nAmount = 0;
	int nPos = 1;
	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end(); it++)
	{
		TOTEM_BATTLE* pBattle = *it;
		if(!pBattle)
			continue;
		if(GetEudemonTypeOf(GetTypeOfTypeID(pBattle->nTypeID)) != nType)
			continue;

		TOTEM_BATTLE_INFO info;
		memset(&info, 0, sizeof(info));
		info.nPos		= nPos;
		info.nTypeID	= pBattle->nTypeID;
		info.dwBattle	= pBattle->dwBattle;
		info.dwStar		= pBattle->dwStar;
		int		nBattleAdd	= 0;
		DWORD	dwTimeLimit	= 0;
		CTotemAdd* pAdd = FindAdd(pBattle->nTypeID);
		if(pAdd)
		{
			nBattleAdd	= pAdd->GetInt(TOTEMADDDATA_BATTLE_ADD);
			dwTimeLimit	= pAdd->GetInt(TOTEMADDDATA_TIME_LIMIT);
		}
		info.nBattleAdd		= nBattleAdd;
		info.dwTimeLimit	= dwTimeLimit / 100;
		info.bEnable		= IsEnableTypeID(pBattle->nTypeID);
		msg.Append(&info);
		nAmount++;
		nPos++;
	}
	if(nAmount > 0 || nPageNo == 1)
		pUser->SendMsg(&msg);
}

int CTotemGroup::CountOpenPoles(bool bStarOnly)
{
	int nAmount = m_setBattle.size();
	for(BATTLE_SET::iterator it = m_setBattle.begin(); it != m_setBattle.end(); it++)
	{
		TOTEM_BATTLE* pBattle = *it;
		if(!pBattle || !IsEnableTypeID(pBattle->nTypeID))
		{
			nAmount--;
			continue;
		}
		if(bStarOnly && pBattle->dwStar < 100)
			nAmount--;
	}
	return nAmount;
}

int CTotemGroup::GetPosShare(int nStar, int nPos)
{
	if(nPos <= 0 || nPos > TOTEM_POLE_MEMBER_MAX)
		return 0;

	int nBase;
	if(nPos > 20)
		nBase	= 120000;
	else if(nPos > 10)
		nBase	= 130000;
	else if(nPos > 3)
		nBase	= 150000;
	else if(nPos > 2)
		nBase	= 180000;
	else if(nPos > 1)
		nBase	= 190000;
	else
		nBase	= 200000;
	return (nStar / 100) * 10000 + nBase;
}

int CTotemGroup::GetUserShare(OBJID idUser)
{
	int nShare = 0;
	for(int i = 0; i < TOTEM_POLE_AMOUNT; i++)
	{
		int nPos = 0;
		MEMBER_SET& setMember = QueryPole(i);
		for(MEMBER_SET::iterator it = setMember.begin(); it != setMember.end(); it++)
		{
			nPos++;
			TOTEM_MEMBER* pInfo = *it;
			if(pInfo && pInfo->idUser == idUser)
				nShare	+= GetPosShare(pInfo->nStar, nPos);
		}
	}
	return nShare;
}

bool CTotemGroup::ClearEudSyndicate(OBJID idEudemon, OBJID idSyn)
{
	char szSQL[1024];
	sprintf(szSQL, "UPDATE %s SET syndicate_id=%u WHERE id=%u LIMIT 1", _TBL_EUDEMON, idSyn, idEudemon);
	return Database()->ExecuteSQL(szSQL, true);
}

bool CTotemGroup::OpenPoleByUser(CUser* pUser, int nTypeID)
{
	CHECKF(IsValidTypeID( nTypeID ));
	CHECKF(pUser);
	CHECKF(m_linkSyn);

	if(pUser->GetSynRank() < 920)
		return false;
	if(m_nOpenCount > 0)
	{
		pUser->SendSysMsg("Sorry, each /rank9999 can activate only one Eudemon totem a day.");
		return false;
	}
	if(IsEnableTypeID(nTypeID))
	{
		pUser->SendSysMsg("Sorry, this Eudemon totem is already activated.");
		return false;
	}

	__int64 i64Cost = GetOpenCost(CountOpenPoles(false) + 1);
	if(m_linkSyn->GetInt64(SYNDATA_MONEY) < i64Cost)
		return false;
	m_linkSyn->AddMoney(-i64Cost, true);

	bool bRet = OpenPole(nTypeID, true);
	if(bRet)
	{
		CMsgTalk msg;
		char szMsg[1024];
		sprintf(szMsg, "%s Eudemon totem activated!", GetTypeName(nTypeID));
		IF_OK(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xFFFFFF, _TXTATR_MESSAGEBOX))
			pUser->SendMsg(&msg);

		sprintf(szMsg, "%s Eudemon totem has been activated!", GetTypeName(nTypeID));
		IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
			m_linkSyn->BroadcastSynMsg(&msg, pUser);
	}
	return bRet;
}

DWORD CTotemGroup::GetOpenCost(int nOpenAmount)
{
	if(nOpenAmount > 29)	return 30000000;
	if(nOpenAmount > 25)	return 25000000;
	if(nOpenAmount > 19)	return 20000000;
	if(nOpenAmount > 13)	return 15000000;
	if(nOpenAmount > 8)		return 10000000;
	return 5000000;
}

int CTotemGroup::GetEudShare(OBJID idEudemon, DWORD dwItemType)
{
	int nTypeID = GetTypeID(dwItemType);
	if(!IsEnableTypeID(nTypeID))
		return 0;
	int nPos = 0;
	TOTEM_MEMBER* pInfo = FindMember(nTypeID, idEudemon, &nPos);
	if(!pInfo)
		return 0;
	return GetPosShare(pInfo->nStar, nPos);
}

int CTotemGroup::GetPoleSize(int nIndex)
{
	if(nIndex < 0 || nIndex >= TOTEM_POLE_AMOUNT)
		return 0;
	return QueryPole(nIndex).size();
}

TOTEM_MEMBER* CTotemGroup::GetPoleEntry(int nIndex, int nPos)
{
	if(nIndex < 0 || nIndex >= TOTEM_POLE_AMOUNT)
		return NULL;
	MEMBER_SET& setMember = QueryPole(nIndex);
	if(nPos < 0 || nPos >= setMember.size())
		return NULL;
	return setMember[nPos];
}

TOTEM_MEMBER* CTotemGroup::FindAnyPole(OBJID idEudemon)
{
	CHECKF(idEudemon);
	for(int nTypeID = 1; nTypeID <= TOTEM_POLE_AMOUNT; nTypeID++)
	{
		TOTEM_MEMBER* pInfo = NULL;
		if(IsValidTypeID(nTypeID) && (pInfo = FindMember(nTypeID, idEudemon, NULL)) != NULL)
			return pInfo;
	}
	return NULL;
}

TOTEM_MEMBER* CTotemGroup::FindByEudemon(CEudemon* pEudemon)
{
	CHECKF(pEudemon);

	int nTypeID = GetTypeID(pEudemon->GetInt(0x8C));
	if(!IsValidTypeID(nTypeID))
		return NULL;
	return FindMember(nTypeID, pEudemon->GetID(), NULL);
}

bool CTotemGroup::LoadAdd(OBJID idSyn)
{
	CHECKF(idSyn);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE syndicate_id=%u", szTotemAddTable, idSyn);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); pRes->MoveNext(), i++)
		{
			CTotemAdd* pData = CTotemAdd::CreateNew();
			IF_OK(pData)
			{
				bool bSucc;
				IF_OK((bSucc = pData->Create(pRes)))
				{
					if(InsertAdd(pData))
						continue;
				}
				::DataLogSave("%s has repeated data: id[%u],type[%u]", szTotemAddTable, pData->GetInt(TOTEMADDDATA_ID), pData->GetInt(TOTEMADDDATA_TOTEM_TYPE));
				pData->ReleaseByOwner();
			}
		}
	}
	return true;
}

bool CTotemGroup::InsertAdd(CTotemAdd* pData)
{
	CHECKF(pData);

	int nTypeID = GetTypeID(pData->GetInt(TOTEMADDDATA_TOTEM_TYPE));
	CHECKF(IsEnableTypeID(nTypeID));
	if(FindAdd(nTypeID))
		return false;
	m_setAdd.insert(ADD_SET::value_type(nTypeID, pData));
	return true;
}

bool CTotemGroup::CreateAdd(OBJID idSyn, int nTypeID, int nAddition, DWORD dwTimeLimit)
{
	CHECKF(IsEnableTypeID(nTypeID));
	CHECKF(nAddition >0);

	OBJID idType = GetTypeOfTypeID(nTypeID);
	CHECKF(idType != ID_NONE);

	CTotemAdd* pData = CTotemAdd::CreateNew();
	CHECKF(pData);

	bool bSucc;
	IF_OK((bSucc = pData->Create(Database(), ID_NONE)))
	{
		pData->SetInt(TOTEMADDDATA_TOTEM_TYPE, idType);
		pData->SetInt(TOTEMADDDATA_SYNDICATE_ID, idSyn);
		pData->SetInt(TOTEMADDDATA_BATTLE_ADD, nAddition);
		pData->SetInt(TOTEMADDDATA_TIME_LIMIT, dwTimeLimit);
		bSucc	= (pData->InsertRecord() != ID_NONE);
		if(bSucc)
			bSucc	= InsertAdd(pData);
		if(!bSucc)
			pData->ReleaseByOwner();
		return bSucc;
	}
	pData->ReleaseByOwner();
	return bSucc;
}

CTotemAdd* CTotemGroup::FindAdd(int nTypeID)
{
	ADD_SET::iterator it = m_setAdd.find(nTypeID);
	if(it != m_setAdd.end())
		return it->second;
	return NULL;
}

bool CTotemGroup::BattleAdd(CUser* pUser, int nTypeID, int nAdd)
{
	CHECKF(pUser);
	CHECKF(m_linkSyn);
	CHECKF(nAdd > 0 && nAdd <= TOTEM_BATTLE_LEV_ADD_MAX);
	CHECKF(IsEnableTypeID(nTypeID));

	if(pUser->GetSynID() != m_linkSyn->GetID())
		return false;
	if(pUser->GetSynRank() < 920)
		return false;
	__int64 i64Cost = GetAddCost(nAdd);
	if(i64Cost == 0)
		return false;
	if(m_linkSyn->GetInt64(SYNDATA_MONEY) < i64Cost)
		return false;

	DWORD dwTimeLimit = ::TimeAddHour(::TimeGet(TIME_MINUTE)/100, 720);
	int nOldPoint = 0;
	CTotemAdd* pAdd = FindAdd(nTypeID);
	if(pAdd)
	{
		nOldPoint	= pAdd->GetInt(TOTEMADDDATA_BATTLE_ADD);
		pAdd->SetInt(TOTEMADDDATA_BATTLE_ADD, nAdd);
		pAdd->SetInt(TOTEMADDDATA_TIME_LIMIT, dwTimeLimit);
		pAdd->Update();
	}
	else if(!CreateAdd(m_linkSyn->GetID(), nTypeID, nAdd, dwTimeLimit))
		return false;

	m_linkSyn->AddMoney(-i64Cost, true);
	::MyLogSave("gmlog/TotemBattleAdd", "UserId[%u], UserName[%s], SynId[%u], TotemName[%s], OldPoint[%d], AddPoint[%d], money[%I64u]",
				pUser->GetID(), pUser->GetName(), m_linkSyn->GetID(), GetTypeName(nTypeID), nOldPoint, nAdd, i64Cost);
	Recompute(nTypeID, true, true);

	char szMsg[1024];
	sprintf(szMsg, "/rank9999 %s totem: %d extra potency added, lasting %d days.", GetTypeName(nTypeID), nAdd, 30);
	m_linkSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);

	sprintf(szMsg, "%s totem: %d extra potency added, valid until %02d-%d-%d (y-m-d).", GetTypeName(nTypeID), nAdd,
			dwTimeLimit/1000000 + 2000, (dwTimeLimit%1000000)/10000, (dwTimeLimit%10000)/100);
	CMsgTalk msg;
	IF_OK(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xFFFFFF, _TXTATR_MESSAGEBOX))
		pUser->SendMsg(&msg);
	return true;
}

void CTotemGroup::ExpireAdds(bool bUnused)
{
	if(m_setAdd.size() > 0)
	{
		DWORD dwNow = ::TimeGet(TIME_MINUTE)/100;
		std::vector<int> setExpire;
		for(ADD_SET::iterator it = m_setAdd.begin(); it != m_setAdd.end(); it++)
		{
			int nTypeID = it->first;
			CTotemAdd* pAdd = it->second;
			if(pAdd)
			{
				DWORD dwLimit = pAdd->GetInt(TOTEMADDDATA_TIME_LIMIT);
				if(dwLimit == 0 || dwNow/100 > dwLimit/100)
				{
					pAdd->SetInt(TOTEMADDDATA_BATTLE_ADD, 0);
					setExpire.push_back(nTypeID);
				}
			}
			else
				setExpire.push_back(nTypeID);
		}

		for(int i = 0; i < setExpire.size(); i++)
		{
			int nTypeID = setExpire[i];
			CTotemAdd* pAdd = m_setAdd[nTypeID];
			if(pAdd)
			{
				m_setAdd.erase(nTypeID);
				pAdd->DeleteRecord();
				pAdd->ReleaseByOwner();
			}
			Recompute(nTypeID, false, true);
		}
		if(setExpire.size())
			SendBattleSynchro(NULL);
	}
}

DWORD CTotemGroup::GetAddCost(int nAdd)
{
	int nCost = 0;
	switch(nAdd)
	{
	case 1:		nCost	= 10000;	break;
	case 2:		nCost	= 13000;	break;
	case 3:		nCost	= 16000;	break;
	case 4:		nCost	= 20000;	break;
	case 5:		nCost	= 25000;	break;
	case 6:		nCost	= 30000;	break;
	}
	return nCost * 10000;
}

bool CTotemGroup::CheckRegister(CUser* pUser, CEudemon* pEud, bool bQuery)
{
	CHECKF(pUser);
	CHECKF(pEud);
	CHECKF(m_linkSyn);

	if(!pEud->IsAlive())
		return false;
	if(!pEud->IsRebornOrEvolved())
		return false;
	if(pEud->GetInt(0x90) == pUser->GetSynID())
		return false;
	if(pEud->GetInt(0x70) < TOTEM_REG_STAR_MIN)
		return false;

	DWORD dwItemType = pEud->GetInt(0x8C);
	int nRank = DynaSortMgr()->GetEudRank(pEud->GetID(), pEud->GetInt(0x8C), 40);
	int nTypeID = GetTypeID(dwItemType);
	if(!nTypeID)
		return false;

	TOTEM_PREVIEW_INFO infoPreview;
	memset(&infoPreview, 0, sizeof(infoPreview));
	infoPreview.idEudemon	= pEud->GetID();
	infoPreview.nTypeID		= nTypeID;
	infoPreview.nRank		= nRank;
	infoPreview.bEnable		= IsEnableType(GetTotemTypeOfItem(dwItemType));
	if(!infoPreview.bEnable)
	{
		if(pUser->GetSynRank() < 920)
			return false;
		if(nRank > 0 && nRank <= 100)
		{
			infoPreview.nShare	= GetPosShare(pEud->GetInt(0x70), 1);
			SendPreview(pUser, infoPreview, bQuery);
		}
		return false;
	}

	infoPreview.bRegLimit	= false;
	if(pUser->GetLev() < TOTEM_REG_LIMIT_LEV)
	{
		int nLimit = GetRegLimit(pUser->GetLev());
		if(SynManager()->GetUserTotemCount(pUser->GetID()) >= nLimit)
			infoPreview.bRegLimit	= true;
	}
	infoPreview.nPost	= pUser->GetSynRank();

	MEMBER_SET& setMember = QueryPole(nTypeID-1);
	int nPos = setMember.size();
	infoPreview.nLowStar	= 0;
	if(nPos >= TOTEM_POLE_MEMBER_MAX)
	{
		TOTEM_MEMBER* pLast = setMember[nPos-1];
		if(pLast)
			infoPreview.nLowStar	= pLast->nStar;
		if(infoPreview.nLowStar >= pEud->GetInt(0x70))
		{
			if(bQuery)
				SendPreview(pUser, infoPreview, bQuery);
			return false;
		}
	}

	for(; nPos > 0; nPos--)
	{
		TOTEM_MEMBER* pInfo = setMember[nPos-1];
		if(pInfo && pEud->GetInt(0x70) <= pInfo->nStar)
			break;
	}
	nPos++;
	infoPreview.nShare	= GetPosShare(pEud->GetInt(0x70), nPos);
	if(infoPreview.nShare > 0)
	{
		CSynAttr* pSynAttr = pUser->QuerySynAttr();
		CHECKF(pSynAttr);

		CSynPostDistribute* pSynPD = m_linkSyn->QuerySynPostDistribute();
		CHECKF(pSynPD);

		infoPreview.nPost	= pSynPD->PreviewPost(pUser->GetID(), pSynAttr->GetProfferExploit(), pSynAttr->GetProfferMoney(),
									pSynAttr->GetProfferTrain(), pSynAttr->GetEudProffer() + infoPreview.nShare, pSynAttr->GetProfferEMoney());
	}
	SendPreview(pUser, infoPreview, bQuery);
	return true;
}

void CTotemGroup::SendPreview(CUser* pUser, const TOTEM_PREVIEW_INFO& infoPreview, bool bQuery)
{
	CHECK(pUser);

	CMsgTotemPreview msg;
	IF_OK(msg.Create(&infoPreview, bQuery))
		pUser->SendMsg(&msg);
}
void CTotemGroup::SendRegLimitFlag(CUser* pUser)
{
	CHECK(pUser);
	CHECK(m_linkSyn);
	CHECK(pUser->GetSynID() == m_linkSyn->GetID());

	if(pUser->GetLev() < 70)
		return;

	bool bRegLimit = false;
	if(pUser->GetLev() < TOTEM_REG_LIMIT_LEV)
	{
		int nLimit = GetRegLimit(pUser->GetLev());
		if(SynManager()->GetUserTotemCount(pUser->GetID()) >= nLimit)
			return;
	}

	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_SYN_TOTEM_LIMIT_FLAG, bRegLimit ? 1:0))
		pUser->SendMsg(&msg);
}
