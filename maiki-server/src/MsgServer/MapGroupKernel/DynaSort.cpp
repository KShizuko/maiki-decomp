#include "AllMsg.h"
#include "MsgDataArray.h"
#include "DynaSort.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "SynManager.h"
#include "Syndicate.h"
#include "AutoPtr.h"
char	szDynaRankTable[]	= "cq_dyna_rank_rec";
CDynaRankData*	g_SortData	= NULL;
static std::map<int, SORT_BLOCK*>	s_setSortBlock;
#include "MsgEudAttrDynaSortList.h"
CDynaSortMgr::~CDynaSortMgr()
{
	for(SORT_SET::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->second)
			iter->second->Release();
	}
	SAFE_RELEASE(g_SortData);
}
#include "UserManager.h"
bool CDynaSortMgr::Create()
{
	m_nSuperiorData1	= 0;
	m_nSuperiorData2	= 0;
	ClearDirty();

	IDatabase* pDb = Database();
	CHECKF(pDb);

	char	szSQL[1024];
	sprintf(szSQL, "select * from %s", "cq_dyna_rank_type");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;

	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		int nType	= pRes->GetInt(1);
		int nAmount	= pRes->GetInt(2);
		if(nType)
		{
			CDynaSort* pSort = new CDynaSort;
			if(pSort && pSort->Create(pDb, nType, nAmount))
				m_setSort[nType]	= pSort;
		}
		pRes->MoveNext();
	}
	return true;
}

void CDynaSortMgr::SaveAll()
{
	for(SORT_SET::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->second)
			iter->second->SaveAll();
	}
}

void CDynaSortMgr::ClearDirty()
{
	char	szSQL[1024];
	sprintf(szSQL, "SELECT r.id FROM %s AS r LEFT JOIN %s AS e ON (r.obj_id=e.id) WHERE r.obj_id != 0 && e.id is null && (r.type < %u OR (r.type >= %u AND r.type < %u)) ",
			"cq_dyna_rank_rec", _TBL_EUDEMON, DSTYPE_SUPERIOR, 6000000, 7000000);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		UINT i = 0;
		for(i = 0; i < pRes->RecordCount(); i++)
		{
			sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", "cq_dyna_rank_rec", pRes->GetInt(0));
			Database()->ExecuteSQL(szSQL, false);
			pRes->MoveNext();
		}
		LOGMSG("Delete dyna_rank_rec dirty record %u.", i);
	}

	sprintf(szSQL, "DELETE FROM %s WHERE obj_id=0", "cq_dyna_rank_rec");
	Database()->ExecuteSQL(szSQL, false);
}

bool CDynaSortMgr::FillTypes(std::vector<int>& setType, CEudemon* pEudemon)
{
	CHECKF(pEudemon);

	setType.clear();
	int nBase = CalcTypeId(pEudemon->GetItemType(), 0);
	int i;
	for(i = 10; i <= 16; i++)
		setType.push_back(nBase + i);
	for(i = 20; i <= 26; i++)
		setType.push_back(nBase + i);
	setType.push_back(nBase + DSTYPE_EUD_STAR);
	return true;
}

int CDynaSortMgr::GetEudSortValue(CEudemon* pEudemon, int nType)
{
	CHECKF(pEudemon);

	switch(nType % 100)
	{
	case 10:	return pEudemon->GetInt(EUD_PHYATK_GROW_RATE);
	case 11:	return pEudemon->GetInt(EUD_PHYATK_GROW_RATE_MAX);
	case 12:	return pEudemon->GetInt(EUD_MAGICATK_GROW_RATE);
	case 13:	return pEudemon->GetInt(EUD_MAGICATK_GROW_RATE_MAX);
	case 14:	return pEudemon->GetInt(EUD_PHYDEF_GROW_RATE);
	case 15:	return pEudemon->GetInt(EUD_MAGICDEF_GROW_RATE);
	case 16:	return pEudemon->GetInt(EUD_LIFE_GROW_RATE);
	case 20:	return pEudemon->GetInitAtkMin();
	case 21:	return pEudemon->GetInitAtkMax();
	case 22:	return pEudemon->GetInitMgcAtkMin();
	case 23:	return pEudemon->GetInitMgcAtkMax();
	case 24:	return pEudemon->GetInitDef();
	case 25:	return pEudemon->GetInitMgcDef();
	case 26:	return pEudemon->GetInitLife();
	case DSTYPE_EUD_STAR:
	case DSTYPE_EUD_OFFICIAL:
		return pEudemon->GetInt(EUD_STAR_LEV);
	default:
		ASSERT(!"GetEudSortValue");
	}
	return 0;
}

bool CDynaSortMgr::IsValidType(int nType)
{
	switch(nType % 100)
	{
	case 10:	case 11:	case 12:	case 13:	case 14:	case 15:	case 16:
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:	case 26:
	case DSTYPE_EUD_STAR:
	case DSTYPE_EUD_OFFICIAL:
		return true;
	}
	ASSERT(!"Is Invalid type!");
	return false;
}
int CDynaSortMgr::CalcTypeId(DWORD dwItemType, int nSub)
{
	int nType = dwItemType % 10000;
	return (nType % 1000 - nType % 10 + 21000) * 100 + nSub;
}

bool CDynaSortMgr::UpdateEudemon(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	if(pEudemon->GetInt(EUD_STAR_LEV) >= DYNASORT_STARLEV_LIMIT)
		return false;

	CUser* pUser = pEudemon->QueryOwnerUser();
	CHECKF(pUser);

	OBJID idEudemon = pEudemon->GetID();
	OBJID idBest = ID_NONE;
	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if(pOfficial)
	{
		EUDOFFICIAL_INFO* pInfo = pOfficial->IsRankEnable(11);
		if(pInfo)
			idBest	= pInfo->id;
	}
	int nOldRank = 0;
	if(idEudemon == idBest)
		nOldRank	= GetEudRank(idEudemon, pEudemon->GetInt(EUD_ITEM_TYPE), DSTYPE_EUD_STAR);

	std::vector<int>	setType;
	FillTypes(setType, pEudemon);
	bool bChanged = false;
	for(int i = 0; i < setType.size(); i++)
	{
		int nType = setType[i];
		CDynaSort* pSort = m_setSort[nType];
		if(!pSort)
			continue;

		int nRank = 0;
		int nValue = GetEudSortValue(pEudemon, nType);
		SORT_DATA* pData = pSort->AddToSort(idEudemon, nValue, &nRank);
		if(pData)
		{
			pData->nValue	= nValue;
			pData->nType	= nType;
			pData->idObj	= idEudemon;
			bChanged		= true;
			SafeCopy(pData->szData, pEudemon->GetName(), _MAX_NAMESIZE);
			pData->idUser	= pUser->GetID();
			SafeCopy(pData->szUserName, pUser->GetName(), _MAX_NAMESIZE);
			pData->bUpdate	= true;
			pEudemon->JoinChart(nType % 100, nRank);
		}
	}
	if(bChanged)
		pEudemon->SendChartInfo(NULL, false);

	CSyndicate* pSyn = SynManager()->QuerySyndicate(pEudemon->GetInt(EUD_SYNDICATE_ID));
	if(pSyn)
		pSyn->OnEudemonChange(pEudemon);

	UpdateOfficial(pUser, idEudemon, false);
	if(idEudemon == idBest && GetEudRank(idEudemon, pEudemon->GetInt(EUD_ITEM_TYPE), DSTYPE_EUD_STAR) != nOldRank)
		pUser->UpdateEvocatorLev(1, 1);
	return true;
}

bool CDynaSortMgr::UpdateEudemonType(CEudemon* pEudemon, int nSub)
{
	CHECKF(pEudemon);
	if(pEudemon->GetInt(EUD_STAR_LEV) >= DYNASORT_STARLEV_LIMIT)
		return false;

	CUser* pUser = pEudemon->QueryOwnerUser();
	CHECKF(pUser);

	OBJID idBest = ID_NONE;
	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if(pOfficial)
	{
		EUDOFFICIAL_INFO* pInfo = pOfficial->IsRankEnable(11);
		if(pInfo)
			idBest	= pInfo->id;
	}
	int nOldRank = 0;
	if(nSub == DSTYPE_EUD_STAR && pEudemon->GetID() == idBest)
		nOldRank	= GetEudRank(pEudemon->GetID(), pEudemon->GetInt(EUD_ITEM_TYPE), nSub);

	int nType = CalcTypeId(pEudemon->GetItemType(), nSub);
	CDynaSort* pSort = m_setSort[nType];
	if(pSort)
	{
		int nRank = 0;
		int nValue = GetEudSortValue(pEudemon, nType);
		SORT_DATA* pData = pSort->AddToSort(pEudemon->GetID(), nValue, &nRank);
		if(pData)
		{
			pData->nType	= nType;
			pData->nValue	= nValue;
			pData->idObj	= pEudemon->GetID();
			SafeCopy(pData->szData, pEudemon->GetName(), _MAX_NAMESIZE);
			pData->idUser	= pUser->GetID();
			SafeCopy(pData->szUserName, pUser->GetName(), _MAX_NAMESIZE);
			pData->bUpdate	= true;
			pEudemon->JoinChart(nType % 100, nRank);
			pEudemon->SendChartInfo(NULL, false);
		}
	}

	if(nSub == DSTYPE_EUD_STAR)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(pEudemon->GetInt(EUD_SYNDICATE_ID));
		if(pSyn)
			pSyn->OnEudemonChange(pEudemon);
		if(pEudemon->GetID() == idBest && GetEudRank(pEudemon->GetID(), pEudemon->GetInt(EUD_ITEM_TYPE), DSTYPE_EUD_STAR) != nOldRank)
			pUser->UpdateEvocatorLev(1, 1);
	}

	UpdateOfficial(pUser, pEudemon->GetID(), false);
	return true;
}

bool CDynaSortMgr::UpdateOfficial(CUser* pUser, OBJID idEudemon, bool bNoChart)
{
	CHECKF(pUser);

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	CHECKF(pOfficial);
	EUDOFFICIAL_INFO* pInfo = pOfficial->FindOfficial(idEudemon);
	if(!pInfo)
		return false;
	if(pInfo->nStar >= DYNASORT_STARLEV_LIMIT)
		return false;

	int nType = OFFICIALEUD_SORT_BASE + 100 * pOfficial->GetOfficialType(pInfo->dwRelationship);
	CDynaSort* pSort = m_setSort[nType];
	if(pSort)
	{
		int nRank = 0;
		int nValue = pInfo->nStar;
		SORT_DATA* pData = pSort->AddToSort(idEudemon, nValue, &nRank);
		if(pData)
		{
			pData->nType	= nType;
			pData->nValue	= nValue;
			pData->idObj	= idEudemon;
			SafeCopy(pData->szData, pInfo->szName, _MAX_NAMESIZE);
			pData->idUser	= pUser->GetID();
			SafeCopy(pData->szUserName, pUser->GetName(), _MAX_NAMESIZE);
			pData->bUpdate	= true;
			if(!bNoChart)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByID(idEudemon);
				if(pEudemon)
				{
					pEudemon->JoinChart(DSTYPE_EUD_OFFICIAL, nRank);
					pEudemon->SendChartInfo(NULL, false);
				}
			}
		}
	}
	return true;
}

void CDynaSortMgr::DelOfficial(CUser* pUser, OBJID idEudemon, int nPost)
{
	CDynaSort* pSort = m_setSort[OFFICIALEUD_SORT_BASE + 100 * nPost];
	if(!pSort)
		return;

	pSort->RemoveByObj(idEudemon);
	IF_OK(pUser)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByID(idEudemon);
		if(pEudemon && pEudemon->CancelOfficialChart(DSTYPE_EUD_OFFICIAL))
			pEudemon->SendChartInfo(NULL, true);
	}
}

void CDynaSortMgr::QueryList(CUser* pUser, OBJID idEudemon, int nSubType, int nPageNo)
{
	CHECK(nPageNo >= 0);
	CHECK(pUser);
	CHECK(IsValidType(nSubType));

	bool	bFirst	= (nPageNo == 0);
	EUDATTR_SORT_INFO	info;
	memset(&info, 0, sizeof(info));
	int		nType	= 0;
	if(nSubType != DSTYPE_EUD_OFFICIAL)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByID(idEudemon);
		CHECK(pEudemon);
		nType = CalcTypeId(pEudemon->GetItemType(), nSubType);
		SafeCopy(info.szName, pEudemon->GetName(), _MAX_NAMESIZE);
		SafeCopy(info.szUserName, pUser->GetName(), _MAX_NAMESIZE);
		info.nStarLev	= pEudemon->GetStarLevel();
		info.nValue		= GetEudSortValue(pEudemon, nSubType);
	}
	else
	{
		CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
		CHECK(pOfficial);
		EUDOFFICIAL_INFO* pOffInfo = pOfficial->FindOfficial(idEudemon);
		if(!pOffInfo)
			return;
		nType = OFFICIALEUD_SORT_BASE + 100 * pOfficial->GetOfficialType(pOffInfo->dwRelationship);
		SafeCopy(info.szName, pOffInfo->szName, _MAX_NAMESIZE);
		SafeCopy(info.szUserName, pUser->GetName(), _MAX_NAMESIZE);
		info.nStarLev	= pOffInfo->nStar / 100;
		info.nValue		= pOffInfo->nStar;
	}
	CDynaSort* pSort = m_setSort[nType];
	CHECK(pSort);
	int		nAmount		= pSort->GetAmount();
	int		nRank		= pSort->GetIndexByObj(idEudemon) + 1;
	info.nRank	= nRank;
	int		nPgAmount	= nAmount / 10 + (nAmount % 10 != 0 ? 1 : 0);
	nPgAmount	= (std::min)(nPgAmount, 10);
	nPgAmount	= (std::max)(nPgAmount, 1);
	if(bFirst)
	{
		if(nRank == 0)
			nPageNo	= nPgAmount;
		else
			nPageNo	= nRank / 10 + (nRank % 10 != 0 ? 1 : 0);
	}
	if(nPageNo > nPgAmount)
		return;

	CMsgEudAttrDynaSortList	msgList;
	IF_NOT(msgList.Create( nPgAmount, nPageNo, 0, nSubType ))
		return;
	msgList.Append(&info);	pSort->AppendPage(&msgList, nRank, nPageNo);	pUser->SendMsg(&msgList);
}
int CDynaSortMgr::GetEudRank(OBJID idEudemon, DWORD dwItemType, int nSub)
{
	CDynaSort* pSort = m_setSort[CalcTypeId(dwItemType, nSub)];
	if(pSort)
		return pSort->GetIndexByObj(idEudemon) + 1;
	return 0;
}

int CDynaSortMgr::GetEudRankPoint(OBJID idEudemon, DWORD dwItemType, int nSub)
{
	CDynaSort* pSort = m_setSort[CalcTypeId(dwItemType, nSub)];
	if(pSort)
	{
		int nRank = pSort->GetIndexByObj(idEudemon) + 1;
		if(nSub == DSTYPE_EUD_STAR)
			return RankToValue(nRank);
	}
	return 0;
}

int CDynaSortMgr::RankToValue(int nRank)
{
	if(nRank == 0 || nRank > 100)
		return 0;
	if(nRank > 90)
		return 5;
	if(nRank > 80)
		return 8;
	if(nRank > 50)
		return 10;
	if(nRank > 20)
		return 12;
	if(nRank > 10)
		return 13;
	if(nRank > 3)
		return 15;
	if(nRank > 2)
		return 18;
	return nRank <= 1 ? 20 : 19;
}

void CDynaSortMgr::GetSuperiorData(int* pnData1, int* pnData2)
{
	*pnData1	= 0;
	*pnData2	= 0;
	CDynaSort* pSort = m_setSort[DSTYPE_SUPERIOR];
	if(!pSort)
		return;

	int nAmount = pSort->GetAmount();
	if(nAmount == 0)
		return;
	if(nAmount <= 10)
	{
		if(nAmount == 10)
			*pnData1	= pSort->GetValueByIndex(9);
		else
			*pnData1	= 0;
		*pnData2	= 0;
	}
	else
	{
		*pnData1	= pSort->GetValueByIndex(9);
		if(nAmount >= 50)
			*pnData2	= pSort->GetValueByIndex(49);
		else
			*pnData2	= 0;
	}
}

void CDynaSortMgr::SetSuperior(CUser* pUser)
{
	CHECK(pUser);

	int nValue = pUser->GetLevTotal(15);
	if(nValue < 300)
		return;
	CDynaSort* pSort = m_setSort[DSTYPE_SUPERIOR];
	if(!pSort)
		return;

	int nRank = 0;
	SORT_DATA* pData = pSort->AddToSort(pUser->GetID(), nValue, &nRank);
	int nSaved = 0;
	if(pData)
	{
		pData->nType	= DSTYPE_SUPERIOR;
		pData->nValue	= nValue;
		pData->idObj	= pUser->GetID();
		pData->idUser	= pUser->GetID();
		SafeCopy(pData->szData, pUser->GetName(), _MAX_NAMESIZE);
		SafeCopy(pData->szUserName, pUser->GetName(), _MAX_NAMESIZE);
		pData->bUpdate	= true;
		nSaved	= pData->nValue;
	}
	nSaved	= (USHORT)nSaved;
	if(nSaved > nValue)
		nValue	= nSaved;

	int nAmount = pSort->GetAmount();
	WORD	sData[MAX_SUPERIOR_DATA_ARRAY] = { 0, 0, 0, (WORD)nAmount, (WORD)nValue };
	if(nAmount != 0)
	{
		if(nAmount <= 10)
		{
			sData[0]	= (nAmount == 10) ? pSort->GetValueByIndex(9) : 0;
			sData[1]	= 0;	sData[2]	= 0;
		}
		else if(nAmount <= 50)
		{
			sData[0]	= pSort->GetValueByIndex(9);
			sData[1]	= (nAmount == 50) ? pSort->GetValueByIndex(49) : 0;
			sData[2]	= 0;
		}
		else
		{
			sData[0]	= pSort->GetValueByIndex(9);
			sData[1]	= pSort->GetValueByIndex(49);
			sData[2]	= pSort->GetValueByIndex(nAmount - 1);
		}
	}

	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_SUPERIOR_SORT, MAX_SUPERIOR_DATA_ARRAY, sData))
		pUser->SendMsg(&msg);
}

void CDynaSortMgr::SendSuperiorSort(CUser* pUser)
{
	CHECK(pUser);
	CDynaSort* pSort = m_setSort[DSTYPE_SUPERIOR];
	if(!pSort)
		return;
	int nValue = pSort->GetValueByUser(pUser->GetID());
	CMsgDataArray	msg;
	int nAmount = pSort->GetAmount();
	WORD	sData[MAX_SUPERIOR_DATA_ARRAY] = { 0, 0, 0, (WORD)nAmount, (WORD)nValue };
	if(nAmount == 0)
	{
		IF_OK(msg.Create(_DATAARRAY_SUPERIOR_SORT, MAX_SUPERIOR_DATA_ARRAY, sData))
		{
			pUser->SendMsg(&msg);
			return;
		}
	}

	if(nAmount <= 10)
	{
		sData[0]	= (nAmount == 10) ? pSort->GetValueByIndex(9) : 0;
		sData[1]	= 0;	sData[2]	= 0;
	}
	else if(nAmount <= 50)
	{
		sData[0]	= pSort->GetValueByIndex(9);
		sData[1]	= (nAmount == 50) ? pSort->GetValueByIndex(49) : 0;
		sData[2]	= 0;
	}
	else
	{
		sData[0]	= pSort->GetValueByIndex(9);
		sData[1]	= pSort->GetValueByIndex(49);
		sData[2]	= pSort->GetValueByIndex(nAmount - 1);
	}
	IF_OK(msg.Create(_DATAARRAY_SUPERIOR_SORT, MAX_SUPERIOR_DATA_ARRAY, sData))
		pUser->SendMsg(&msg);
}

static void AllocSortBlock(int nType, int nSize)
{
	CHECK(nSize >=0);

	SORT_BLOCK* pBlock = (SORT_BLOCK*)calloc(1, nSize * sizeof(SORT_DATA) + 8);
	pBlock->nSize	= nSize;
	s_setSortBlock[nType]	= pBlock;
}

static void FreeSortBlock(int nType)
{
	if(s_setSortBlock[nType])
		free(s_setSortBlock[nType]);
	s_setSortBlock[nType]	= NULL;
}

static SORT_DATA* AllocSortData(int nType)
{
	SORT_BLOCK* pBlock = s_setSortBlock[nType];
	if(!pBlock)
	{
		LOGCATCH("AllocSortData allocter not found.");
		return (SORT_DATA*)calloc(1, sizeof(SORT_DATA));
	}
	if(!(pBlock->nCursor < pBlock->nSize))
	{
		LOGCATCH("AllocSortData cursor:%d, size:%d", pBlock->nCursor, pBlock->nSize);
		return (SORT_DATA*)calloc(1, sizeof(SORT_DATA));
	}
	return &pBlock->setData[pBlock->nCursor++];
}

static void SaveData(SORT_DATA* pData)
{
	CHECK(pData);

	if(!g_SortData)
	{
		g_SortData	= CDynaRankData::CreateNew();
		g_SortData->Create(Database(), ID_NONE);
	}
	g_SortData->SetInt(DYNARANKDATA_ID, pData->id);
	g_SortData->SetInt(DYNARANKDATA_TYPE, pData->nType);
	g_SortData->SetInt(DYNARANKDATA_VALUE, pData->nValue);
	g_SortData->SetInt(DYNARANKDATA_OBJID, pData->idObj);
	g_SortData->SetStr(DYNARANKDATA_DATASTR, pData->szData, _MAX_NAMESIZE);
	g_SortData->SetInt(DYNARANKDATA_USERID, pData->idUser);
	g_SortData->SetStr(DYNARANKDATA_USERNAME, pData->szUserName, _MAX_NAMESIZE);
	if(pData->bInsert)
	{
		g_SortData->InsertRecord();
		pData->bInsert	= false;	pData->bUpdate	= false;
		return;
	}
	if(pData->bUpdate)
		g_SortData->Update();
	pData->bInsert	= false;	pData->bUpdate	= false;
}

CDynaSort::~CDynaSort()
{
	SaveAll();
	FreeSortBlock(m_nType);
}

bool CDynaSort::Create(IDatabase* pDb, int nType, int nAmount)
{
	m_pDb		= pDb;
	m_nType		= nType;
	m_nAmount	= nAmount;
	m_setData.resize(nAmount, NULL);
	AllocSortBlock(nType, nAmount);

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE type = %d ORDER BY value DESC", "cq_dyna_rank_rec", nType);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;
	for(int i = 0; i < pRes->RecordCount() && i < nAmount; i++)
	{
		SORT_DATA* pData = AllocSortData(nType);
		CHECKF(pData);
		m_setData[i]	= pData;
		pData->id		= pRes->GetInt(DYNARANKDATA_ID);
		pData->nType	= pRes->GetInt(DYNARANKDATA_TYPE);
		pData->nValue	= pRes->GetInt(DYNARANKDATA_VALUE);
		pData->idObj	= pRes->GetInt(DYNARANKDATA_OBJID);
		SafeCopy(pData->szData, pRes->GetStr(DYNARANKDATA_DATASTR), _MAX_NAMESIZE);
		pData->idUser	= pRes->GetInt(DYNARANKDATA_USERID);
		SafeCopy(pData->szUserName, pRes->GetStr(DYNARANKDATA_USERNAME), _MAX_NAMESIZE);
		pData->bInsert	= false;
		pRes->MoveNext();
	}
	return true;
}

void CDynaSort::SaveAll()
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		if(m_setData[i])
			SaveData(m_setData[i]);
	}
}

SORT_DATA* CDynaSort::AddToSort(OBJID idObj, int nValue, int* pnRank)
{
	DEBUG_TRY
	return DoAddToSort(idObj, nValue, pnRank);
	DEBUG_CATCH("AddToSort")
	return NULL;
}

SORT_DATA* CDynaSort::DoAddToSort(OBJID idObj, int nValue, int* pnRank)
{
	*pnRank = 0;
	if(!m_setData.empty() && m_setData.back() && nValue < m_setData.back()->nValue)
		return NULL;

	int nOld = -1;
	int nNew = -1;
	for(int i = 0; i < m_setData.size(); i++)
	{
		SORT_DATA* pData = m_setData[i];
		if(!pData)
		{
			if(nNew == -1)
				nNew	= i;
			break;
		}
		if(nOld == -1 && pData->idObj == idObj)
			nOld	= i;
		if(nNew == -1 && nValue >= pData->nValue)
			nNew	= i;
		if(nOld != -1 && nNew != -1)
			break;
	}
	if(nNew == -1)
		return NULL;

	if(nNew == nOld)
	{
		*pnRank	= nNew + 1;
		return m_setData[nNew];
	}

	SORT_DATA* pData = NULL;
	if(nOld != -1)
	{
		pData	= m_setData[nOld];
		CHECKF(pData);
		m_setData.erase(m_setData.begin() + nOld);
		if(nOld < nNew)
			nNew--;
	}
	if(!pData)
	{
		pData	= m_setData.back();
		m_setData.pop_back();
		if(!pData)
		{
			pData	= AllocSortData(m_nType);
			CHECKF(pData);
			pData->bInsert	= true;
		}
	}
	m_setData.insert(m_setData.begin() + nNew, pData);
	if(m_setData.size() > m_nAmount)
		ASSERT(!"sort::error size");
	*pnRank	= nNew + 1;
	return m_setData[nNew];
}

int CDynaSort::GetIndexByObj(OBJID idObj)
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		if(m_setData[i] && m_setData[i]->idObj == idObj)
			return i;
	}
	return -1;
}

int CDynaSort::GetIndexByUser(OBJID idUser)
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		if(m_setData[i] && m_setData[i]->idUser == idUser)
			return i;
	}
	return -1;
}

OBJID CDynaSort::GetObjByIndex(int nIndex, OBJID* pidUser)
{
	if(nIndex >= 0 && nIndex < m_setData.size() && m_setData[nIndex])
	{
		*pidUser	= m_setData[nIndex]->idUser;
		return m_setData[nIndex]->idObj;
	}
	return ID_NONE;
}

int CDynaSort::GetValueByIndex(int nIndex)
{
	if(nIndex >= 0 && nIndex < m_setData.size() && m_setData[nIndex])
		return m_setData[nIndex]->nValue;
	return 0;
}

int CDynaSort::GetValueByUser(OBJID idUser)
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		if(m_setData[i] && m_setData[i]->idUser == idUser)
			return m_setData[i]->nValue;
	}
	return 0;
}

void CDynaSort::RemoveByObj(OBJID idObj)
{
	SORT_DATA* pData = NULL;
	for(int i = 0; i < m_setData.size(); i++)
	{
		if(m_setData[i] && m_setData[i]->idObj == idObj)
		{
			pData	= m_setData[i];
			pData->idObj	= ID_NONE;
			pData->nValue	= 0;
			m_setData.erase(m_setData.begin() + i);
			break;
		}
	}
	if(pData)
		m_setData.push_back(pData);
}

void CDynaSort::AppendPage(CNetMsg* pMsg, int nRank, int nPageNo)
{
	CHECK(nPageNo > 0);

	int		nAmount		= GetCount();
	if(nAmount <= 0)
		return;
	nAmount	= (std::min)(nAmount, 100);
	bool	bStarSort	= (m_nType % 100 == DSTYPE_EUD_STAR || m_nType % 100 == DSTYPE_EUD_OFFICIAL);
	int		nBegin		= nPageNo * 10 - 10;
	if(nBegin >= nAmount)
		return;
	int		nEnd		= (std::min)(nAmount - 1, nPageNo * 10 - 1);
	for(int i = nEnd; i >= nBegin; i--)
	{
		SORT_DATA* pData = m_setData[i];
		if(!pData)
			continue;

		EUDATTR_SORT_INFO	info;
		memset(&info, 0, sizeof(info));
		info.nRank	= (i + 1 <= nRank) ? i + 1 : -(i + 1);
		SafeCopy(info.szName, pData->szData, _MAX_NAMESIZE);
		SafeCopy(info.szUserName, pData->szUserName, _MAX_NAMESIZE);
		info.nValue		= pData->nValue;
		info.nStarLev	= -1;
		if(bStarSort)
			info.nStarLev	= __max(0, pData->nValue / 100);
		else
		{
			CUser* pUser = UserManager()->GetUser(pData->idUser);
			if(pUser)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByID(pData->idObj);
				if(pEudemon)
					info.nStarLev	= pEudemon->GetStarLevel();
			}
		}
		((CMsgEudAttrDynaSortList*)pMsg)->Append(&info);
	}
}
