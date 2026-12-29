#include "BegTradeMgr.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Item.h"
#include "ItemData.h"
#include "ItemType.h"
#include "GameConfig.h"
#include "Eudemon.h"
#include "UserHatchBatchPackage.h"
#include "EudemonGradeDataSet.h"
#include "EudemonRbnTypeSet.h"
#include "I_mydb.h"
#include "AutoPtr.h"
#include "MsgDataArray.h"
#include "NetStringPacker.h"
#include "MsgName.h"
#include "MsgUserAttrib.h"
char	szTradeTable[]					= "cq_trade";
char	szTradeAutoFinishTypeTable[]	= "cq_trade_auto_finish_type";

const int	AUTOTRADE_FIDELITY_MAX	= 15000;

#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }

static int					MkAttrScale		(int nDataType);
static int					MkAttrConvert	(DWORD nDataType, int nValue, bool bMul);
static unsigned __int64		MkPriceConvert	(unsigned __int64 i64Price, bool bMul);

bool CTradeList::Add(CTradeData* pData)
{
	CHECKF(pData);
	CHECKF(Find(pData->GetID()) == NULL);

	m_setData.push_back(pData);
	return true;
}

bool CTradeList::Insert(CTradeData* pData)
{
	CHECKF(pData);
	CHECKF(Find(pData->GetID()) == NULL);

	TRADE_SET::iterator iter = m_setData.begin();
	for(; iter != m_setData.end(); iter++)
	{
		CTradeData* pTrade = *iter;
		if(!pTrade)
			continue;

		int nNeed		= pData->GetInt(TRADE_NeedData);
		int nCurNeed	= pTrade->GetInt(TRADE_NeedData);
		if(nNeed < nCurNeed)
			break;
		if(nNeed != nCurNeed)
			continue;

		unsigned __int64	i64Price	= pData->GetInt(TRADE_Price);
		unsigned __int64	i64Cur		= pTrade->GetInt(TRADE_Price);
		if(pTrade->GetInt(TRADE_PriceType) != pData->GetInt(TRADE_PriceType))
		{
			if(pData->GetInt(TRADE_PriceType) == 1)
				i64Price	= MkPriceConvert(i64Price, true);
			if(pTrade->GetInt(TRADE_PriceType) == 1)
				i64Cur		= MkPriceConvert(i64Cur, true);
		}
		if(i64Price > i64Cur)
			break;
	}

	m_setData.insert(iter, pData);
	return true;
}

CTradeData* CTradeList::Remove(OBJID idTrade)
{
	for(TRADE_SET::iterator iter = m_setData.begin(); iter != m_setData.end(); iter++)
	{
		CTradeData* pData = *iter;
		if(pData && pData->GetInt(TRADE_ID) == idTrade)
		{
			m_setData.erase(iter);
			return pData;
		}
	}
	return NULL;
}

CTradeData* CTradeList::PopFront()
{
	if(m_setData.size() == 0)
		return NULL;

	CTradeData* pData = *m_setData.begin();
	m_setData.erase(m_setData.begin());
	return pData;
}

CTradeData* CTradeList::Find(OBJID idTrade)
{
	for(TRADE_SET::iterator iter = m_setData.begin(); iter != m_setData.end(); iter++)
	{
		CTradeData* pData = *iter;
		if(pData && pData->GetInt(TRADE_ID) == idTrade)
			return pData;
	}
	return NULL;
}

CTradeData* CTradeList::GetByIndex(int nIndex)
{
	if(nIndex < 0 || nIndex >= (int)m_setData.size())
		return NULL;
	return m_setData[nIndex];
}

CTradeData* CTradeList::PickBest(OBJID idVendor, int nMatchData)
{
	CTradeData* pBest = NULL;
	for(TRADE_SET::iterator iter = m_setData.begin(); iter != m_setData.end(); iter++)
	{
		CTradeData* pData = *iter;
		if(!pData)
			break;
		if(pData->GetInt(TRADE_PlayerID) == idVendor)
			break;
		if(nMatchData < pData->GetInt(TRADE_NeedData))
			break;

		if(!pBest)
		{
			pBest = pData;
			continue;
		}

		unsigned __int64	i64Best		= pBest->GetInt(TRADE_Price);
		unsigned __int64	i64Price	= pData->GetInt(TRADE_Price);
		if(pData->GetInt(TRADE_PriceType) != pBest->GetInt(TRADE_PriceType))
		{
			if(pBest->GetInt(TRADE_PriceType) == 1)
				i64Best		= MkPriceConvert(i64Best, true);
			if(pData->GetInt(TRADE_PriceType) == 1)
				i64Price	= MkPriceConvert(i64Price, true);
		}
		if(i64Best < i64Price)
			pBest = pData;
	}
	return pBest;
}

CTradeSortSet::CTradeSortSet()
{
}

CTradeSortSet::~CTradeSortSet()
{
	Clear();
}

void CTradeSortSet::Clear()
{
	for(int i = 0; i < 2; i++)
	{
		for(SORT_SET::iterator iter = m_setSort[i].begin(); iter != m_setSort[i].end(); iter++)
		{
			CTradeList* pList = iter->second;
			if(pList)
				delete pList;
		}
		m_setSort[i].clear();
	}
}

bool CTradeSortSet::AddData(CTradeData* pData)
{
	CHECKF(pData);

	int nType = pData->GetInt(TRADE_Type);
	CHECKF(CBegTradeMgr::CheckTradeType(nType));

	OBJID idSort = pData->GetInt(TRADE_Sort);
	CTradeList* pList = NULL;
	SORT_SET::iterator iter = m_setSort[nType].find(idSort);
	if(iter != m_setSort[nType].end())
		pList = iter->second;
	else
	{
		pList = new CTradeList(nType, idSort, false);
		m_setSort[nType].insert(SORT_SET::value_type(idSort, pList));
	}
	if(!pList)
		return false;

	pList->Add(pData);
	return true;
}

bool CTradeSortSet::DelData(OBJID idTrade, int emTradeType, OBJID idSort)
{
	CHECKF(CBegTradeMgr::CheckTradeType(emTradeType));

	SORT_SET::iterator iter = m_setSort[emTradeType].find(idSort);
	if(iter != m_setSort[emTradeType].end() && iter->second)
		return iter->second->Remove(idTrade) != NULL;
	return false;
}

#include "MsgBegTradeList.h"
void CTradeSortSet::SendList(CUser* pUser, int nPageNo, int nType, OBJID idSort)
{
	CHECK(pUser);
	CHECK(nPageNo > 0);
	CHECK(CBegTradeMgr::CheckTradeType(nType));

	std::vector<BEGTRADE_LIST_INFO>	setInfo;
	int nIndex = 0;
	for(SORT_SET::iterator iter = m_setSort[nType].begin(); iter != m_setSort[nType].end(); iter++)
	{
		if(idSort != ID_NONE)
		{
			iter = m_setSort[nType].find(idSort);
			if(iter == m_setSort[nType].end())
				break;
		}
		CTradeList* pList = iter->second;
		if(pList)
		{
			int nAmount = pList->GetAmount();
			for(int i = 0; i < nAmount && i < 1000; i++)
			{
				CTradeData* pData = pList->GetByIndex(i);
				if(pData)
				{
					BEGTRADE_LIST_INFO	info;
					info.nIndex		= nIndex++;
					info.idTrade	= pData->GetInt(TRADE_ID);
					info.nType		= pData->GetInt(TRADE_Type);
					info.idSort		= pData->GetInt(TRADE_Sort);
					info.nNeedData	= pData->GetInt(TRADE_NeedData);
					info.nPriceType	= pData->GetInt(TRADE_PriceType);
					info.dwPrice	= pData->GetInt(TRADE_Price);
					setInfo.push_back(info);
				}
			}
		}
		if(idSort != ID_NONE)
			break;
	}

	int nSize = setInfo.size();
	if((nPageNo - 1) * 6 > nSize)
		return;
	int nPerPage	= (idSort != ID_NONE) ? 5 : 6;
	int nBegin		= (nPageNo - 1) * nPerPage;
	int nEnd		= nPageNo * nPerPage;
	pUser->GetID();

	CMsgBegTradeList	msg;
	msg.Create(nPageNo, nType, (idSort != ID_NONE) ? BEGTRADELIST_SORT : BEGTRADELIST_ALL);
	int nCount = 0;
	for(int i = 0; (UINT)i < setInfo.size(); i++)
	{
		if(i >= nEnd)
			break;
		if(i >= nBegin)
		{
			msg.Append(&setInfo[i]);
			nCount++;
		}
	}
	if(nCount > 0 || nPageNo == 1)
		pUser->SendMsg(&msg);
}

CBegTradeMgr::CBegTradeMgr()
{
	m_pAutoTradeMgr		= NULL;
	m_bAutoTradeEnable	= false;

	CConfigData* pConfig = ConfigSet()->QueryConfig(6001);
	if(pConfig && pConfig->GetInt(CONFIGDATA_DATA1) > 0)
		m_bAutoTradeEnable	= true;

	if(m_bAutoTradeEnable)
		m_pAutoTradeMgr		= new CAutoTradeMgr;
}

CBegTradeMgr::~CBegTradeMgr()
{
	ClearPlayer();
	ClearTrade();
	if(m_pAutoTradeMgr)
	{
		delete m_pAutoTradeMgr;
		m_pAutoTradeMgr = NULL;
	}
}

void CBegTradeMgr::ClearTrade()
{
	for(int i = 0; i < 2; i++)
	{
		for(TRADE_MAP::iterator iter = m_setTrade[i].begin(); iter != m_setTrade[i].end(); iter++)
		{
			CTradeList* pList = iter->second;
			if(pList)
				delete pList;
		}
		m_setTrade[i].clear();
	}
}

void CBegTradeMgr::ClearPlayer()
{
	for(PLAYER_MAP::iterator iter = m_setPlayer.begin(); iter != m_setPlayer.end(); iter++)
	{
		CTradeSortSet* pSet = iter->second;
		if(pSet)
			delete pSet;
	}
	m_setPlayer.clear();
}

bool CBegTradeMgr::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	ClearTrade();

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ORDER BY need_data, price DESC, id", "cq_trade");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		UINT nCount = pRes->RecordCount();
		for(UINT i = 0; i < nCount; i++)
		{
			CTradeData* pData = CTradeData::CreateNew();
			IF_OK(pData && pData->Create(pRes))
			{
				if(!AddData(pData, false))
				{
					pData->DeleteRecord();
					pData->Release();
				}
			}
			pRes->MoveNext();
		}
	}

	if(m_pAutoTradeMgr)
		m_pAutoTradeMgr->Create(pDb);

	return true;
}

bool CBegTradeMgr::AddData(CTradeData* pData, bool bLoad)
{
	CHECKF(pData);

	int nType = pData->GetInt(TRADE_Type);
	CHECKF(CheckTradeType(nType));

	OBJID idSort = pData->GetInt(TRADE_Sort);
	CTradeList* pList = NULL;
	TRADE_MAP::iterator iter = m_setTrade[nType].find(idSort);
	if(iter != m_setTrade[nType].end())
		pList = iter->second;
	else
	{
		pList = new CTradeList(nType, idSort, true);
		m_setTrade[nType].insert(TRADE_MAP::value_type(idSort, pList));
	}
	if(!pList)
		return false;

	bool bRet = bLoad ? pList->Add(pData) : pList->Insert(pData);
	if(bRet)
		AddToPlayer(pData);

	return true;
}

bool CBegTradeMgr::AddToPlayer(CTradeData* pData)
{
	CHECKF(pData);

	OBJID idPlayer = pData->GetInt(TRADE_PlayerID);
	CTradeSortSet* pSet = NULL;
	PLAYER_MAP::iterator iter = m_setPlayer.find(idPlayer);
	if(iter != m_setPlayer.end())
		pSet = iter->second;
	else
	{
		pSet = new CTradeSortSet;
		m_setPlayer.insert(PLAYER_MAP::value_type(idPlayer, pSet));
	}
	if(pSet)
		pSet->AddData(pData);

	return false;
}

bool CBegTradeMgr::CheckDataType(int nDataType)
{
	switch(nDataType % 100)
	{
	case 10:	case 11:	case 12:	case 13:	case 14:	case 15:	case 16:	case 17:
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:	case 26:
		return true;
	}
	ASSERT(!"CheckDataType");
	return false;
}

int CBegTradeMgr::GetEudemonAttrValue(CItem* pItem, int nDataType, bool bStar)
{
	CHECKF(pItem && pItem->IsEudemon());

#define	pData	pItem->QueryEudemonData()
	CHECKF(pData);
	CEudemonData* pEudData = pData;
#undef	pData
	if(bStar)
	{
		pEudData->GetInt(EUDEMONDATA_STAR_LEV);	return (DWORD)pEudData->GetInt(EUDEMONDATA_STAR_LEV) / 100;
	}
	switch(nDataType % 100)
	{
	case 10:	return pEudData->GetInt(EUDEMONDATA_PHYATK_GROW_RATE);
	case 11:	return pEudData->GetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX);
	case 12:	return pEudData->GetInt(EUDEMONDATA_MAGICATK_GROW_RATE);
	case 13:	return pEudData->GetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX);
	case 14:	return pEudData->GetInt(EUDEMONDATA_PHYDEF_GROW_RATE);
	case 15:	return pEudData->GetInt(EUDEMONDATA_MAGICDEF_GROW_RATE);
	case 16:	return pEudData->GetInt(EUDEMONDATA_LIFE_GROW_RATE);
	case 17:	return pEudData->GetInt(EUDEMONDATA_LUCK);
	case 20:	return (pEudData->GetInt(EUDEMONDATA_INITIAL_PHY) / 100) % 100;
	case 21:	return pEudData->GetInt(EUDEMONDATA_INITIAL_PHY) % 100;
	case 22:	return (pEudData->GetInt(EUDEMONDATA_INITIAL_MAGIC) / 100) % 100;
	case 23:	return pEudData->GetInt(EUDEMONDATA_INITIAL_MAGIC) % 100;
	case 24:	return (pEudData->GetInt(EUDEMONDATA_INITIAL_DEF) / 100) % 100;
	case 25:	return pEudData->GetInt(EUDEMONDATA_INITIAL_DEF) % 100;
	case 26:	return pEudData->GetInt(EUDEMONDATA_INITIAL_LIFE);
	}
	ASSERT(!"GetEudemonAttrValue");
	return 0;
}

bool CBegTradeMgr::SetEudemonAttrValue(CItem* pItem, int nDataType, int nValue, bool bUpdate)
{
	CHECKF(pItem && pItem->IsEudemon());

	CEudemonData* pData = pItem->QueryEudemonData();
	CHECKF(pData);

	switch(nDataType % 100)
	{
	case 10:
		pData->SetInt(EUDEMONDATA_PHYATK_GROW_RATE, nValue);
		if(nValue > pData->GetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX))
			pData->SetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX, nValue);
		break;
	case 11:
		pData->SetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX, nValue);
		break;
	case 12:
		pData->SetInt(EUDEMONDATA_MAGICATK_GROW_RATE, nValue);
		if(nValue > pData->GetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX))
			pData->SetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX, nValue);
		break;
	case 13:
		pData->SetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX, nValue);
		break;
	case 14:
		pData->SetInt(EUDEMONDATA_PHYDEF_GROW_RATE, nValue);
		break;
	case 15:
		pData->SetInt(EUDEMONDATA_MAGICDEF_GROW_RATE, nValue);
		break;
	case 16:
		pData->SetInt(EUDEMONDATA_LIFE_GROW_RATE, nValue);
		break;
	case 17:
		pData->SetInt(EUDEMONDATA_LUCK, nValue);
		break;
	case 20:
		{
			DWORD dwLow = pData->GetInt(EUDEMONDATA_INITIAL_PHY) % 100;
			pData->SetInt(EUDEMONDATA_INITIAL_PHY, (dwLow > (DWORD)nValue ? dwLow : nValue) + nValue * 100);
		}
		break;
	case 21:
		{
			DWORD dwHigh = (pData->GetInt(EUDEMONDATA_INITIAL_PHY) / 100) % 100;
			pData->SetInt(EUDEMONDATA_INITIAL_PHY, ((DWORD)nValue > dwHigh ? nValue : dwHigh) + dwHigh * 100);
		}
		break;
	case 22:
		{
			DWORD dwLow = pData->GetInt(EUDEMONDATA_INITIAL_MAGIC) % 100;
			pData->SetInt(EUDEMONDATA_INITIAL_MAGIC, (dwLow > (DWORD)nValue ? dwLow : nValue) + nValue * 100);
		}
		break;
	case 23:
		{
			DWORD dwHigh = (pData->GetInt(EUDEMONDATA_INITIAL_MAGIC) / 100) % 100;
			pData->SetInt(EUDEMONDATA_INITIAL_MAGIC, ((DWORD)nValue > dwHigh ? nValue : dwHigh) + dwHigh * 100);
		}
		break;
	case 24:
		pData->SetInt(EUDEMONDATA_INITIAL_DEF, pData->GetInt(EUDEMONDATA_INITIAL_DEF) % 100 + nValue * 100);
		break;
	case 25:
		pData->SetInt(EUDEMONDATA_INITIAL_DEF, nValue + ((pData->GetInt(EUDEMONDATA_INITIAL_DEF) / 100) % 100) * 100);
		break;
	case 26:
		pData->SetInt(EUDEMONDATA_INITIAL_LIFE, nValue);
		break;
	default:
		ASSERT(!"SetEudemonAttrValue");
		return false;
	}

	if(bUpdate)
		pData->Update();
	return true;
}

static int MkAttrScale(int nDataType)
{
	switch(nDataType)
	{
	case 10:	case 11:	case 12:	case 13:	case 14:	case 15:
		return 1;
	case 16:
		return 10;
	case 17:
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:	case 26:
		return 1000;
	}
	return 1;
}

static int MkAttrConvert(DWORD nDataType, int nValue, bool bMul)
{
	int nScale = MkAttrScale(nDataType % 100);
	if(bMul)
		return nValue * nScale;
	return nValue / nScale;
}

static unsigned __int64 MkPriceConvert(unsigned __int64 i64Price, bool bMul)
{
	if(bMul)
		return i64Price * 1000000;
	return i64Price / 1000000;
}

bool CBegTradeMgr::TryBegTrade(CUser* pVendee, int emTradeType, int emPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed)
{
	CHECKF(pVendee);

	if(emPriceType == 1)
	{
		CHECKF(dwPrice <= 45000);
	}
	else if(emPriceType == 0)
	{
		CHECKF(dwPrice <= 4000000000);
	}

	OBJID idType = idItemType;
	if(emTradeType == 1)
		idType = ((idItemType % 10000) / 10 + 107000) * 10;

	CItemTypeData* pItemType = ItemType()->QueryItemType(idType);
	CHECKF(pItemType);

	CHECKF(CheckTradeType(emTradeType) && CheckPriceType(emPriceType));
	if(emTradeType == 1)
		CHECKF(CheckDataType(nDataType));

	return true;
}

bool CBegTradeMgr::CreateBegTrade(CUser* pVendee, int emTradeType, int emPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed)
{
	CTradeData* pData = CTradeData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		OBJID idSort = idItemType;
		if(emTradeType == 1)
			idSort = ((idItemType % 10000) / 10) * 1000 + nDataType % 100;

		pData->SetInt(TRADE_Type, emTradeType);
		pData->SetInt(TRADE_Sort, idSort);
		pData->SetInt(TRADE_PlayerID, pVendee->GetID());
		pData->SetInt(TRADE_NeedData, nDataNeed);
		pData->SetInt(TRADE_Price, dwPrice);
		pData->SetInt(TRADE_PriceType, emPriceType);
		pData->SetInt(TRADE_PublishDate, ::TimeGet(TIME_MINUTE));
		pData->SetInt(TRADE_AutoFinish, (m_bAutoTradeEnable && nDataType != 17) ? CalcAutoFinishTime(pData) : 0);
		pData->InsertRecord();

		if(AddData(pData, false))
		{
			pVendee->SendSysMsg("Purchase message posted!");
			return true;
		}

		pData->DeleteRecord();
		pData->Release();
		return false;
	}
	return false;
}

bool CBegTradeMgr::OfferEudemon(CUser* pVendor, CItem* pItem, bool bAttrB, bool bAlwaysReply, bool bNoStateCheck)
{
	CHECKF(pVendor);
	CHECKF(pItem);

	if(!pItem->IsEudemon())
		return false;

	if(!bNoStateCheck)
	{
		CEudemon* pEudemon = pVendor->QueryEudemonByItemID(pItem->GetID());
		if(!pEudemon)
			return false;
		if(!pEudemon->IsHaveOperatorAble(5))
			return false;
	}

	int nTypeBegin	= bAttrB ? 20 : 10;
	int nTypeEnd	= bAttrB ? 26 : 17;
	if(bAlwaysReply)
	{
		nTypeBegin	= 10;
		nTypeEnd	= 26;
	}

	CTradeData* pData = PickBestTrade(pVendor, pItem, nTypeBegin, nTypeEnd);
	DWORD setData[6] = { 0 };
	if(pData)
	{
		int		nPriceType	= pData->GetInt(TRADE_PriceType);
		DWORD	dwPrice		= pData->GetInt(TRADE_Price);
		setData[0]	= pData->GetInt(TRADE_ID);
		setData[1]	= pData->GetInt(TRADE_Type);
		setData[2]	= pItem->GetID();
		setData[3]	= pData->GetInt(TRADE_Sort);
		setData[4]	= dwPrice;
		setData[5]	= nPriceType;
	}

	if(setData[0] == ID_NONE && !bAlwaysReply)
		return false;

	CMsgDataArray msg;
	if(msg.Create(bAlwaysReply ? 100 : 97, 6, (long*)setData))
		pVendor->SendMsg(&msg);

	return setData[0] != ID_NONE;
}

CTradeData* CBegTradeMgr::PickBestTrade(CUser* pVendor, CItem* pEudItemToSell, int nTypeBegin, int nTypeEnd)
{
	CHECKF(pVendor);
	CHECKF(pEudItemToSell);
	CHECKF(nTypeBegin >= BTTYPE_BEGIN && nTypeBegin < BTTYPE_END);
	CHECKF(nTypeEnd >= BTTYPE_BEGIN && nTypeEnd < BTTYPE_END);

	CTradeData* pBest = NULL;
	int nBase = ((pEudItemToSell->GetInt(ITEMDATA_TYPE) % 10000) / 10) * 1000;
	DEBUG_TRY
	for(int i = nTypeBegin; i <= nTypeEnd; i++)
	{
		TRADE_MAP::iterator iter = m_setTrade[1].find(nBase + i);
		if(iter == m_setTrade[1].end())
			continue;
		CTradeList* pList = iter->second;
		if(!pList || pList->GetAmount() <= 0)
			continue;

		int nAttr		= GetEudemonAttrValue(pEudItemToSell, i, false);
		int nMatchData	= MkAttrConvert(i, nAttr, true);
		CTradeData* pData = pList->PickBest(pVendor->GetID(), nMatchData);
		if(!pData)
			continue;

		if(!pBest)
		{
			pBest = pData;
			continue;
		}

		unsigned __int64	i64Best		= pBest->GetInt(TRADE_Price);
		unsigned __int64	i64Price	= pData->GetInt(TRADE_Price);
		if(pBest->GetInt(TRADE_PriceType) != pData->GetInt(TRADE_PriceType))
		{
			if(pBest->GetInt(TRADE_PriceType) == 1)
				i64Best		= MkPriceConvert(i64Best, true);
			if(pData->GetInt(TRADE_PriceType) == 1)
				i64Price	= MkPriceConvert(i64Price, true);
		}
		if(i64Best < i64Price)
			pBest = pData;
	}
	DEBUG_CATCH("CBegTradeMgr::PickBestTrade(...for(;;)...)")

	return pBest;
}

bool CBegTradeMgr::TryTrade(CUser* pVendor, CItem* pItem, OBJID idTrade, int emTradeType, OBJID idSort, CTradeData* pData, bool bChargeFee)
{
	CHECKF(pVendor);
	CHECKF(pItem);
	CHECKF(pData);

	bool	bRet		= false;
	OBJID	idVendee	= pData->GetInt(TRADE_PlayerID);
	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD	dwPrice		= pData->GetInt(TRADE_Price);

	if(nPriceType == 1)
	{
		CHECKF(dwPrice < 85000);
	}

	DWORD dwFee = 0;
	if(bChargeFee)
	{
		dwFee = dwPrice * 3 / 100;
		if(nPriceType == 1)
		{
			if(dwFee < 3)
				dwFee = 3;
			if(pVendor->GetEmoney() + dwPrice < dwFee)
				return false;
		}
		else
		{
			if(dwFee < 24000)
				dwFee = 24000;
			if(pVendor->GetMoney() + dwPrice < dwFee)
				return false;
		}
	}

	if(nPriceType == 0)
	{
		if((__int64)dwPrice > (__int64)_MAX_MONEYLIMIT - dwFee - pVendor->GetMoney())
			return false;
	}

	CHECKF(emTradeType==pData->GetInt(TRADE_Type) && idSort==pData->GetInt(TRADE_Sort));

	DEBUG_TRY
	if(emTradeType == 1)
	{
		CHECKF(pItem->IsEudemon());

		int nDataType = idSort % 100;
		OBJID idNewSort = ((pItem->GetInt(ITEMDATA_TYPE) % 10000) / 10) * 1000 + nDataType;
		CHECKF(idNewSort == idSort);

		int nMatchData = MkAttrConvert(nDataType, GetEudemonAttrValue(pItem, nDataType, false), true);
		CHECKF(nMatchData >= pData->GetInt(TRADE_NeedData));

		bRet = true;
	}
	DEBUG_CATCH("CBegTradeMgr::TryTrade(...)")
	return bRet;
}

bool CBegTradeMgr::Trade(CUser* pVendor, CItem* pItem, OBJID idTrade, int emTradeType, OBJID idSort, DWORD* pPrice, int* pPriceType, bool bChargeFee)
{
	*pPrice			= 0;
	*pPriceType		= 2;

	CHECKF(CheckTradeType(emTradeType));

	TRADE_MAP::iterator iter = m_setTrade[emTradeType].find(idSort);
	if(iter == m_setTrade[emTradeType].end())
		return false;
	CTradeList* pList = iter->second;
	if(!pList)
		return false;
	CTradeData* pData = pList->Find(idTrade);
	if(!pData)
		return false;

	*pPrice			= pData->GetInt(TRADE_Price);
	*pPriceType		= pData->GetInt(TRADE_PriceType);

	if(!TryTrade(pVendor, pItem, idTrade, emTradeType, idSort, pData, bChargeFee))
		return false;

	bool	bRet		= false;
	OBJID	idVendee	= pData->GetInt(TRADE_PlayerID);
	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD	dwPrice		= pData->GetInt(TRADE_Price);

	DEBUG_TRY
	if(emTradeType == 1)
	{
		CTradeData* pDetach = DetachTrade(pData);
		if(!pDetach)
			return false;

		OBJID idItem = pItem->GetID();
		CItem* pPop = pVendor->PopItem(idItem, true, true);
		if(!pPop)
			pPop = pVendor->QueryHatchBatchPackage()->CheckOut(idItem, true);
		if(!pPop)
		{
			AddData(pDetach, false);
			return false;
		}

		bool bRelease = false;
		CUser* pVendee = UserManager()->GetUser(idVendee);
		if(pVendee)
		{
			if(pVendee->GetAuctionPackageAmount(0, ITEMPOSITION_AUCTION_STORAGE) >= 5 || !pVendee->AuctionGoodsBackOff(pPop, ITEMPOSITION_AUCTION_STORAGE, true))
			{
				pVendor->AddItem(pPop, true, true, false);
				AddData(pDetach, false);
				pVendor->SendSysMsg("The buyer's warehouse is full and cannot hold the eudemon. Sale failed!");
				return false;
			}
			pPop->SetInt(ITEMDATA_OWNERID, idVendee, true);
		}
		else
		{
			pPop->SetInt(ITEMDATA_OWNERID, idVendee, false);
			pPop->SetInt(ITEMDATA_PLAYERID, idVendee, false);
			pPop->SetInt(ITEMDATA_POSITION, ITEMPOSITION_AUCTION_STORAGE, true);
			bRelease = true;
		}

		DeleteTrade(pDetach);
		bRet = true;
		if(pVendee)
			pVendee->SendSysMsg("Your purchase is complete! Collect the eudemon at the Auction House's eudemon warehouse!");

		if(GetEudemonAttrValue(pPop, 0, true) > 10)
		{
			LPCTSTR szVendeeName = "";
			if(pVendee)
				szVendeeName = pVendee->GetName();
			::MyLogSave("gmlog/BegTrade_item", "%s(%u) sell item:[id=%u, type=%u], dur=%d, max_dur=%d to %s(%u) cost money[%u] cost emoney[%u]",
						pVendor->GetName(), pVendor->GetID(), pPop->GetID(), pPop->GetInt(ITEMDATA_TYPE), pPop->GetInt(ITEMDATA_AMOUNT), pPop->GetInt(ITEMDATA_AMOUNTLIMIT),
						szVendeeName, idVendee, nPriceType == 0 ? dwPrice : 0, nPriceType == 1 ? dwPrice : 0);
		}

		if(bRelease)
			SAFE_RELEASEBYOWNER(pPop);

		pVendor->SendSysMsg("Eudemon sold!");
	}
	DEBUG_CATCH("CBegTradeMgr::Trade(...)")

	if(bRet)
	{
		*pPriceType	= nPriceType;
		*pPrice		= dwPrice;
	}
	return bRet;
}

void CBegTradeMgr::SendTradeList(CUser* pUser, int nPageNo, int nType, OBJID idSort)
{
	CHECK(pUser);

	PLAYER_MAP::iterator iter = m_setPlayer.find(pUser->GetID());
	if(iter != m_setPlayer.end())
	{
		CTradeSortSet* pSet = iter->second;
		if(pSet)
			pSet->SendList(pUser, nPageNo, nType, idSort);
		return;
	}

	CMsgBegTradeList	msg;
	msg.Create(1, nType, (idSort != ID_NONE) ? BEGTRADELIST_SORT : BEGTRADELIST_ALL);
	pUser->SendMsg(&msg);
}
bool	GmActionLog(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9);
bool CBegTradeMgr::ModifyBegTrade(CUser* pVendee, BEGTRADEINFO* pBegTradeInfo)
{
	CHECKF(pVendee && pBegTradeInfo);
	CHECKF(CheckTradeType(pBegTradeInfo->nType));

	OBJID	idTrade		= pBegTradeInfo->idTrade;
	int		nTradeType	= pBegTradeInfo->nType;
	OBJID	idSort		= pBegTradeInfo->idSort;
	int		nNeedData	= pBegTradeInfo->nNeedData;
	TRADE_MAP::iterator iter = m_setTrade[nTradeType].find(idSort);
	if(iter == m_setTrade[nTradeType].end() || !iter->second)
		return false;
	CTradeData* pData = iter->second->Find(idTrade);
	if(!pData)
		return false;
	if(pData->GetInt(TRADE_PlayerID) != pVendee->GetID())
		return false;

	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD	dwCost		= (DWORD)pData->GetInt(TRADE_Price) / 100;
	if(nPriceType == 1)
	{
		if(dwCost < 1)
			dwCost = 1;
		if(pVendee->GetEmoney() < dwCost)
			return false;
		IF_OK(pVendee->AddAttrib(_USERATTRIB_EMONEY, -1*(__int64)dwCost, SYNCHRO_TRUE))
		{
			::EmoneyCostLog(8, pVendee->GetID(), dwCost, 0, 0, 0, 0, 0, 0, 0);
			::EmoneyTraceLog(21, pVendee->GetID(), ID_NONE, dwCost);
		}
	}
	else
	{
		if(dwCost < 80000)
			dwCost = 80000;
		if(pVendee->GetMoney() < dwCost)
			return false;
		pVendee->AddAttrib(_USERATTRIB_MONEY, -1*(__int64)dwCost, SYNCHRO_TRUE);
		if(dwCost >= 500000)
			::GmActionLog(3, pVendee->GetID(), 0, dwCost, 0, 0, 0, 0, 0);
	}

	pData->SetInt(TRADE_NeedData, nNeedData);
	if(m_bAutoTradeEnable)
	{
		DWORD dwAutoFinish = CalcAutoFinishTime(pData);
		if(dwAutoFinish != pData->GetInt(TRADE_AutoFinish))
		{
			pData->SetInt(TRADE_AutoFinish, dwAutoFinish);
			if(m_pAutoTradeMgr)
				m_pAutoTradeMgr->RemovePending(idTrade, nTradeType, idSort);
		}
	}
	pData->Update();
	pVendee->SendSysMsg("Purchase message modified.");
	return true;
}

bool CBegTradeMgr::CancelBegTrade(CUser* pVendee, BEGTRADEINFO* pBegTradeInfo)
{
	CHECKF(pVendee && pBegTradeInfo);
	CHECKF(CheckTradeType(pBegTradeInfo->nType));

	OBJID	idTrade		= pBegTradeInfo->idTrade;
	OBJID	idSort		= pBegTradeInfo->idSort;
	TRADE_MAP::iterator iter = m_setTrade[pBegTradeInfo->nType].find(idSort);
	if(iter == m_setTrade[pBegTradeInfo->nType].end() || !iter->second)
		return false;
	CTradeData* pData = iter->second->Find(idTrade);
	if(!pData)
		return false;
	if(pData->GetInt(TRADE_PlayerID) != pVendee->GetID())
		return false;

	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD	dwPrice		= pData->GetInt(TRADE_Price);
	if(nPriceType == 1)
		CHECKF(dwPrice < 85000);

	int nAttrib = (nPriceType == 1) ? _USERATTRIB_EMONEY : _USERATTRIB_MONEY;
	if(nPriceType == 0)
	{
		if(dwPrice > 4000000000 - pVendee->GetMoney())
			return false;
	}

	if(!DeleteTrade(pData))
		return false;
	pVendee->AddAttrib(nAttrib, (__int64)dwPrice, SYNCHRO_TRUE);
	if(nPriceType == 1)
		::EmoneyTraceLog(24, pVendee->GetID(), ID_NONE, dwPrice);
	pVendee->SendSysMsg("Purchase message withdrawn.");
	return true;
}

CTradeData* CBegTradeMgr::DetachTrade(CTradeData* pData)
{
	CHECKF(pData);

	OBJID	idTrade		= pData->GetID();
	int		nTradeType	= pData->GetInt(TRADE_Type);
	OBJID	idSort		= pData->GetInt(TRADE_Sort);
	OBJID	idPlayer	= pData->GetInt(TRADE_PlayerID);
	CHECKF(CheckTradeType(nTradeType));

	bool bFound = false;
	TRADE_MAP::iterator iter = m_setTrade[nTradeType].find(idSort);
	if(iter != m_setTrade[nTradeType].end() && iter->second)
		bFound = iter->second->Remove(idTrade) != NULL;

	PLAYER_MAP::iterator iterPlayer = m_setPlayer.find(idPlayer);
	if(iterPlayer != m_setPlayer.end() && iterPlayer->second)
		iterPlayer->second->DelData(idTrade, nTradeType, idSort);

	if(m_pAutoTradeMgr)
		m_pAutoTradeMgr->RemovePending(idTrade, nTradeType, idSort);

	return bFound ? pData : NULL;
}

bool CBegTradeMgr::DeleteTrade(CTradeData* pData)
{
	CHECKF(pData);

	OBJID	idTrade		= pData->GetID();
	int		nTradeType	= pData->GetInt(TRADE_Type);
	OBJID	idSort		= pData->GetInt(TRADE_Sort);
	OBJID	idPlayer	= pData->GetInt(TRADE_PlayerID);
	CHECKF(CheckTradeType(nTradeType));

	DetachTrade(pData);
	if(!pData->DeleteRecord())
	{
		AddData(pData, false);
		return false;
	}
	pData->Release();
	return true;
}

DWORD CBegTradeMgr::CalcAutoFinishTime(CTradeData* pData)
{
	CHECKF(pData);

	if(!m_bAutoTradeEnable)
		return 0;
	CHECKF(m_pAutoTradeMgr);

	OBJID	idSort		= pData->GetInt(TRADE_Sort);
	int		nNeed		= pData->GetInt(TRADE_NeedData);
	DWORD	dwPrice		= pData->GetInt(TRADE_Price);
	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD dwSecs = m_pAutoTradeMgr->CalcCostHour(idSort, nNeed, dwPrice, nPriceType) * 3600;
	if(dwSecs == 0)
		return 0;
	return ::TimeGet(TIME_SECOND) + dwSecs;
}

void CBegTradeMgr::ScanAutoTrade()
{
	CHECK(m_pAutoTradeMgr);

	m_pAutoTradeMgr->ResetPending();
	DWORD dwNow = ::TimeGet(TIME_SECOND);
	for(TRADE_MAP::iterator iter = m_setTrade[1].begin(); iter != m_setTrade[1].end(); iter++)
	{
		CTradeList* pList = iter->second;
		if(!pList)
			continue;

		for(int i = 0; i < pList->GetAmount(); i++)
		{
			CTradeData* pData = pList->GetByIndex(i);
			DWORD dwFinish = pData->GetInt(TRADE_AutoFinish);
			if(!pData || dwFinish == 0)
				continue;

			if(pData->GetInt(TRADE_PriceType) == 1)
			{
				IF_NOT(pData->GetInt(TRADE_Price) < 85000)
					continue;
			}

			int nAward = 0;
			if(!m_pAutoTradeMgr->CalcAward(pData->GetInt(TRADE_Sort), pData->GetInt(TRADE_NeedData), nAward))
				continue;

			if(dwNow >= dwFinish)
			{
				DWORD dwPass = dwNow - dwFinish;
				if((dwPass > 172800 && nAward >= 100) || (dwPass > 86400 && nAward < 100) || ::RandGet(100, true) <= 80)
					m_pAutoTradeMgr->AddPending(pData);
			}
			else
			{
				DWORD dwLeft = dwFinish - dwNow;
				if((dwLeft <= 172800 && nAward >= 100) || (dwLeft <= 86400 && nAward < 100))
				{
					if(::RandGet(100, true) <= 20)
						m_pAutoTradeMgr->AddPending(pData);
				}
			}
		}
	}

	m_pAutoTradeMgr->StartProcess();
}

bool CBegTradeMgr::OnTimer()
{
	if(!m_bAutoTradeEnable)
		return true;

	if(!m_tAutoTrade.IsActive())
		m_tAutoTrade.Startup(3600);
	else if(m_tAutoTrade.ToNextTime())
		ScanAutoTrade();

	DEBUG_TRY
	if(m_pAutoTradeMgr)
		m_pAutoTradeMgr->OnTimer();
	DEBUG_CATCH("m_pAutoTradeMgr->OnTimer(tCurr);")
	return true;
}

void CBegTradeMgr::SendAutoTradeEnable(CUser* pUser)
{
	CHECK(pUser);

	CMsgName msg;
	IF_OK(msg.CreateHead( NAMEACT_AUTO_TRADE_ENABLE, (this->IsAutoTradeEnable() ? 1:0) ))
		pUser->SendMsg(&msg);
}

CAutoTradeMgr::CAutoTradeMgr()
{
	m_nPending = 0;
	InitTradeConfig();
}

CAutoTradeMgr::~CAutoTradeMgr()
{
	ClearFinishType();
	ClearPending();
	m_setConfig.clear();
}

bool CAutoTradeMgr::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	ClearFinishType();
	ClearPending();

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ORDER BY id ", "cq_trade_auto_finish_type");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		UINT nCount = pRes->RecordCount();
		for(UINT i = 0; i < nCount; i++)
		{
			CFinishType* pData = CFinishType::CreateNew();
			IF_OK(pData && pData->Create(pRes))
			{
				int nKey = CalcFinishKey(pData->GetInt(FINISHTYPE_EudType), pData->GetInt(FINISHTYPE_AutoTradeType), pData->GetInt(FINISHTYPE_AttrType));
				FINISH_MAP::iterator iter = m_setFinishType.find(nKey);
				if(iter == m_setFinishType.end())
					m_setFinishType[nKey] = pData;
				else
				{
					CFinishType* pExist = iter->second;
					OBJID idExist = pExist ? pExist->GetID() : ID_NONE;
					LOGERROR("Auto-finish buy order, repeated configuration: id(New)= %u, id(Exist)= %u, EudType[%d], auto_trade_type[%d], attr_type[%d]", pData->GetID(), idExist,
							pData->GetInt(FINISHTYPE_EudType), pData->GetInt(FINISHTYPE_AutoTradeType), pData->GetInt(FINISHTYPE_AttrType));
					pData->ReleaseByOwner();
				}
			}
			pRes->MoveNext();
		}
	}
	return true;
}

void CAutoTradeMgr::ClearFinishType()
{
	for(FINISH_MAP::iterator iter = m_setFinishType.begin(); iter != m_setFinishType.end(); iter++)
	{
		if(iter->second)
			iter->second->ReleaseByOwner();
	}
	m_setFinishType.clear();
}

void CAutoTradeMgr::ClearPending()
{
	m_nPending = 0;
	for(int i = 0; i < 2; i++)
	{
		for(PENDING_MAP::iterator iter = m_setPending[i].begin(); iter != m_setPending[i].end(); iter++)
		{
			CTradeList* pList = iter->second;
			if(pList)
				delete pList;
		}
		m_setPending[i].clear();
	}
}

int CAutoTradeMgr::CalcFinishKey(DWORD dwEudType, int nAutoTradeType, int nAttrType)
{
	return ((dwEudType / 10) % 100) * 10000 + (nAutoTradeType % 100) * 100 + nAttrType % 100;
}

CFinishType* CAutoTradeMgr::FindFinishType(int nAttrType)
{
	CHECKF(nAttrType > ID_NONE);

	FINISH_MAP::iterator iter = m_setFinishType.find(nAttrType);
	if(iter != m_setFinishType.end() && iter->second)
		return iter->second;

	iter = m_setFinishType.find(nAttrType % 10000);
	if(iter != m_setFinishType.end())
		return iter->second;
	return NULL;
}

bool CAutoTradeMgr::AddPending(CTradeData* pData)
{
	CHECKF(pData);

	int nTradeType = pData->GetInt(TRADE_Type);
	CHECKF(CBegTradeMgr::CheckTradeType(nTradeType));

	OBJID idSort = pData->GetInt(TRADE_Sort);
	CTradeList* pList = NULL;
	PENDING_MAP::iterator iter = m_setPending[nTradeType].find(idSort);
	if(iter != m_setPending[nTradeType].end())
		pList = iter->second;
	else
	{
		pList = new CTradeList(nTradeType, idSort, false);
		m_setPending[nTradeType].insert(PENDING_MAP::value_type(idSort, pList));
	}
	if(!pList)
		return false;

	pList->Add(pData);
	m_nPending++;
	return true;
}

bool CAutoTradeMgr::RemovePending(OBJID idTrade, int nTradeType, OBJID idSort)
{
	CHECKF(CBegTradeMgr::CheckTradeType(nTradeType));

	CTradeData* pData = NULL;
	PENDING_MAP::iterator iter = m_setPending[nTradeType].find(idSort);
	if(iter == m_setPending[nTradeType].end())
		return pData != NULL;

	CTradeList* pList = iter->second;
	if(!pList)
	{
		m_setPending[nTradeType].erase(iter);
		return pData != NULL;
	}

	pData = pList->Remove(idTrade);
	if(pList->GetAmount() <= 0)
	{
		m_setPending[nTradeType].erase(iter);
		delete pList;
	}
	if(pData && m_nPending > 0)
		m_nPending--;
	return pData != NULL;
}

CTradeData* CAutoTradeMgr::PopPending(int nTradeType, OBJID idSort)
{
	CHECKF(CBegTradeMgr::CheckTradeType(nTradeType));

	CTradeData* pData = NULL;
	PENDING_MAP::iterator iter = m_setPending[nTradeType].find(idSort);
	if(iter == m_setPending[nTradeType].end())
		return pData;

	CTradeList* pSort = iter->second;
	if(!pSort)
		m_setPending[nTradeType].erase(iter);
	CHECKF(pSort);

	pData = pSort->PopFront();
	if(pSort->GetAmount() <= 0)
	{
		m_setPending[nTradeType].erase(iter);
		delete pSort;
	}
	if(pData && m_nPending > 0)
		m_nPending--;
	return pData;
}

bool CAutoTradeMgr::OnTimer()
{
	if(m_tProcess.IsActive() && m_tProcess.ToNextTime())
	{
		if(m_nPending > 0)
			TradeProcess();
	}
	return true;
}

bool CAutoTradeMgr::StartProcess()
{
	if(m_nPending > 0)
	{
		if(!m_tProcess.IsActive())
			m_tProcess.Startup(10);
	}
	else
		m_tProcess.Clear();
	return true;
}

bool CAutoTradeMgr::ResetPending()
{
	m_tProcess.Clear();
	ClearPending();
	return true;
}

bool CAutoTradeMgr::TradeProcess()
{
	PENDING_MAP::iterator iter = m_setPending[1].begin();
	if(iter == m_setPending[1].end())
		return false;

	CTradeList* pSort = iter->second;
	if(!pSort)
		m_setPending[1].erase(iter);
	CHECKF(pSort);

	CTradeData* pData = PopPending(1, pSort->GetSort());
	CHECKF(pData);

	if(pData->GetInt(TRADE_AutoFinish) == 0)
		return false;

	int nGrade = 0;
	if(!GetGrade(pData->GetInt(TRADE_Sort), nGrade))
		return false;

	int		nEudType	= pData->GetInt(TRADE_Sort) / 100;
	int		nAttrType	= (DWORD)pData->GetInt(TRADE_Sort) % 100;
	CFinishType* pType = FindFinishType(CalcFinishKey(nEudType, nGrade, pData->GetInt(TRADE_Sort)));
	if(!pType)
	{
		::DataLogSave("CAutoTradeMgr::TradeProcess(...): cq_trade_auto_finish_type: EudType[%d], auto_trade_type[%d], attr_type[%d] not found.", nEudType + 1070000, nGrade, nAttrType);
		return false;
	}

	bool bRet = false;
	CItem* pItem = GainEudemonItem(pData, pType);
	if(pItem)
	{
		OBJID	idVendee	= pData->GetInt(TRADE_PlayerID);
		int		nPriceType	= pData->GetInt(TRADE_PriceType);
		DWORD	dwPrice		= pData->GetInt(TRADE_Price);

		bool bRelease = false;
		CUser* pVendee = UserManager()->GetUser(idVendee);
		if(pVendee)
		{
			if(pVendee->GetAuctionPackageAmount(0, ITEMPOSITION_AUCTION_STORAGE) >= 5 || !pVendee->AuctionGoodsBackOff(pItem, ITEMPOSITION_AUCTION_STORAGE, true))
			{
				pItem->DeleteRecord();
				pItem->ReleaseByOwner();
				goto LABEL_END;
			}
			pItem->SetInt(ITEMDATA_OWNERID, idVendee, true);
		}
		else
		{
			pItem->SetInt(ITEMDATA_OWNERID, idVendee, false);
			pItem->SetInt(ITEMDATA_PLAYERID, idVendee, false);
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_AUCTION_STORAGE, true);
			bRelease = true;
		}

		bRet = true;
		BegTradeManager()->DeleteTrade(pData);
		if(pVendee)
			pVendee->SendSysMsg("Your purchase is complete! Collect the eudemon at the Auction House's eudemon warehouse!");

		if(bRelease)
			SAFE_RELEASEBYOWNER(pItem);
	}

LABEL_END:
	if(m_nPending <= 0)
		ResetPending();
	return bRet;
}

int CAutoTradeMgr::CalcAwardFactor(int nAward)
{
	if(nAward >= 100)
		return 500;
	if(nAward >= 80)
		return 400 + (nAward - 80) * (500 - 400) / (100 - 80);
	if(nAward >= 70)
		return 350 + (nAward - 70) * (400 - 350) / (80 - 70);
	if(nAward >= 60)
		return 300 + (nAward - 60) * (350 - 300) / (70 - 60);
	return 250;
}

int CAutoTradeMgr::CalcGradeFactor(int nGrade)
{
	switch(nGrade)
	{
	case 0:	return 100;
	case 1:	return 120;
	case 2:	return 150;
	case 3:	return 180;
	}
	return 200;
}

int CAutoTradeMgr::CalcHour(int nAward)
{
	if(nAward >= 100)
		return 336;
	if(nAward >= 80)
		return 240;
	if(nAward >= 70)
		return 192;
	if(nAward >= 60)
		return 120;
	return 72;
}

bool CAutoTradeMgr::GetGrade(OBJID idSort, int& nGrade)
{
	OBJID idType = idSort / 100 + 1070000;
	CItemTypeData* pTypeData = ItemType()->QueryItemType(idType);
	CHECKF(pTypeData);

	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	if(!pGradeData)
	{
		::DataLogSave("Auto-finish buy order: type [%u] not found in cq_grade", idType);
		return false;
	}
	nGrade = pGradeData->GetInt(51);
	return true;
}

bool CAutoTradeMgr::GetEudItemAttrB(OBJID idSort, int& nAttrB)
{
	int nDataType = idSort % 100;
	CHECKF(CBegTradeMgr::CheckDataType(nDataType));

	OBJID idType = idSort / 100 + 1070000;
	CItemTypeData* pTypeData = ItemType()->QueryItemType(idType);
	CHECKF(pTypeData);

	CEudemonRbnTypeData* pRbnType = EudemonRbnTypeSet()->GetObj(idType);
	if(!pRbnType)
	{
		::DataLogSave("Auto-finish buy order: cq_eudemon_rbn_type attr_type[%d] not found.", nDataType);
		return false;
	}
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	if(!pGradeData)
	{
		::DataLogSave("Auto-finish buy order: type [%u] not found in cq_grade", idType);
		return false;
	}

	switch(nDataType)
	{
	case 10:	nAttrB = pGradeData->GetInt(11);	return true;
	case 11:	nAttrB = pGradeData->GetInt(17);	return true;
	case 12:	nAttrB = pGradeData->GetInt(29);	return true;
	case 13:	nAttrB = pGradeData->GetInt(35);	return true;
	case 14:	nAttrB = pGradeData->GetInt(23);	return true;
	case 15:	nAttrB = pGradeData->GetInt(41);	return true;
	case 16:	nAttrB = pGradeData->GetInt(5);		return true;
	case 17:	nAttrB = 0;							return true;
	case 20:	nAttrB = pGradeData->GetInt(8);		return true;
	case 21:	nAttrB = pGradeData->GetInt(14);	return true;
	case 22:	nAttrB = pGradeData->GetInt(26);	return true;
	case 23:	nAttrB = pGradeData->GetInt(32);	return true;
	case 24:	nAttrB = pGradeData->GetInt(20);	return true;
	case 25:	nAttrB = pGradeData->GetInt(38);	return true;
	case 26:	nAttrB = pGradeData->GetInt(2);		return true;
	}
	::DataLogSave("ITEMTYPE_EUDEMON[%u]: no standard B value for AttrType[%d].", idType, nDataType);
	return false;
}

int CAutoTradeMgr::CalcCostHour(OBJID idSort, int nNeed, DWORD dwPrice, int nPriceType)
{
	int nGrade = 0;
	if(!GetGrade(idSort, nGrade))
		return 0;

	int nAttrType = idSort % 100;
	CFinishType* pType = FindFinishType(CalcFinishKey(idSort / 100, nGrade, nAttrType));
	if(!pType)
	{
		::DataLogSave("CAutoTradeMgr::CalcCostHour(...): cq_trade_auto_finish_type: EudType[%d], auto_trade_type[%d], attr_type[%d] not found.", idSort / 100, nGrade, nAttrType);
		return 0;
	}

	if(IsRbnAttr(idSort))
		return 0;

	int nAward = 0;
	if(!CalcAward(idSort, nNeed, nAward))
		return 0;
	if(!CheckConfigLimit(idSort, nAward))
		return 0;

	unsigned __int64 i64Cost = CalcCost(nAward, nGrade, pType->GetInt(FINISHTYPE_AttrTypeCoe));
	if(nPriceType == 0)
		i64Cost = MkPriceConvert(i64Cost, true);
	if(dwPrice < i64Cost)
		return 0;

	return CalcHour(nAward);
}

DWORD CAutoTradeMgr::CalcCostBase(int nAward, int nGrade)
{
	return (DWORD)(CalcAwardFactor(nAward) * CalcGradeFactor(nGrade)) / 100;
}

DWORD CAutoTradeMgr::CalcCost(int nAward, int nGrade, int nCoe)
{
	if(nCoe <= 0)
		nCoe = 100;
	return CalcCostBase(nAward, nGrade) * nCoe / 100;
}

int CAutoTradeMgr::CalcPercent(int nData, int nBase)
{
	if(nBase == 0)
		return 0;
	return nData * 100 / nBase;
}

bool CAutoTradeMgr::CalcAward(OBJID idSort, int nNeed, int& nAward)
{
	int nMatch = MkAttrConvert(idSort % 100, nNeed, false);
	int nAttrB = 0;
	CHECKF(GetEudItemAttrB(idSort, nAttrB));

	int nPercent = CalcPercent(nMatch, nAttrB);
	if(nPercent > 100)
		return false;
	nAward = nPercent;
	return true;
}

bool CAutoTradeMgr::AdjustAttrData(OBJID idSort, int nNeed, int& nValue)
{
	int nGrade = 0;
	if(!GetGrade(idSort, nGrade))
		return false;

	CFinishType* pType = FindFinishType(CalcFinishKey(idSort / 100, nGrade, idSort % 100));
	if(!pType)
	{
		::DataLogSave("CAutoTradeMgr::AdjustAttrData(...): cq_trade_auto_finish_type: EudType[%d], auto_trade_type[%d], attr_type[%d] not found.", idSort / 100, nGrade, idSort % 100);
		return false;
	}

	int nAttrB;
	CHECKF(GetEudItemAttrB(idSort, nAttrB));

	int nPercent = CalcPercent(nNeed, nAttrB);
	if(nPercent > 100)
		return false;

	int nMax = 0;
	if(nPercent >= 80)
		nMax = nAttrB;
	else if(nPercent >= 70 && nPercent < 80)
		nMax = nAttrB * 80 / 100;
	else if(nPercent >= 60 && nPercent < 70)
		nMax = nAttrB * 70 / 100;
	else
		nMax = nAttrB * 60 / 100;

	nValue = ::RandGet(nMax - nNeed, false) + nNeed;
	return true;
}

bool CAutoTradeMgr::IsRbnAttr(OBJID idSort)
{
	int nDataType = idSort % 100;
	CHECKF(CBegTradeMgr::CheckDataType(nDataType));

	OBJID idType = idSort / 100 + 1070000;
	CItemTypeData* pTypeData = ItemType()->QueryItemType(idType);
	CHECKF(pTypeData);

	CEudemonRbnTypeData* pRbnType = EudemonRbnTypeSet()->GetObj(idType);
	if(!pRbnType)
	{
		::DataLogSave("Auto-finish buy order: cq_eudemon_rbn_type attr_type[%d] not found.", nDataType);
		return false;
	}

	switch(nDataType)
	{
	case 10:	case 11:	return pRbnType->GetInt(2) > 0;
	case 12:	case 13:	return pRbnType->GetInt(4) > 0;
	case 14:				return pRbnType->GetInt(3) > 0;
	case 15:				return pRbnType->GetInt(5) > 0;
	case 16:				return pRbnType->GetInt(1) > 0;
	}
	return false;
}

bool CAutoTradeMgr::CheckConfigLimit(OBJID idSort, int nAward)
{
	int nDataType	= idSort % 100;
	int nKey		= ((idSort / 100) % 1000) / 10;
	CONFIG_MAP::iterator iter = m_setConfig.find(nKey);
	if(iter == m_setConfig.end() || !iter->second)
		return true;

	CConfigData* pConfig = iter->second;
	int nLimit = 0;
	if(nDataType >= 20 && nDataType <= 26)
		nLimit = pConfig->GetInt(CONFIGDATA_DATA2);
	else if(nDataType >= 10 && nDataType <= 17)
	{
		if(nDataType == 16)
			nLimit = pConfig->GetInt(CONFIGDATA_DATA4);
		else
			nLimit = pConfig->GetInt(CONFIGDATA_DATA3);
	}
	return nAward < nLimit;
}

CItem* CAutoTradeMgr::GainEudemonItem(CTradeData* pData, CFinishType* pType)
{
	CHECKF(pData && pType);

	OBJID	idVendee	= pData->GetInt(TRADE_PlayerID);
	OBJID	idSort		= pData->GetInt(TRADE_Sort);
	OBJID	idItemType	= idSort / 100 + 1080000;
	int		nDataType	= idSort % 100;
	CHECKF(CBegTradeMgr::CheckDataType(nDataType));

	CHECKF(CItem::IsEudemonEgg(idItemType));

	ItemInfoStruct	info;
	CHECKF(ItemType()->GetInfo(idItemType, &info));
	info.idOwner	= idVendee;
	info.idPlayer	= idVendee;
	info.nIdent		&= ~1;
	info.nPosition	= ITEMPOSITION_NONE;

	CItem* pItem = CItem::CreateNew();
	CHECKF(pItem);

	if(!pItem->Create(&info))
	{
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		ASSERT(!"CAutoTradeMgr::GainEudemonItem(){pItem->Create(...)}");
		return NULL;
	}
	if(!CEudemon::Hatch(NULL, pItem, false))
	{
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		return NULL;
	}
	CEudemonData* pEudData = pItem->QueryEudemonData();
	if(!pEudData)
	{
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		return NULL;
	}

	int nNeedData	= pData->GetInt(TRADE_NeedData);
	int nCurValue	= CBegTradeMgr::GetEudemonAttrValue(pItem, nDataType, false);
	int nNeed		= MkAttrConvert(nDataType, nNeedData, false);
	int nValue		= nCurValue;
	if(nCurValue < nNeed)
	{
		if(!AdjustAttrData(idSort, nNeed, nValue))
		{
			pItem->DeleteRecord();
			pItem->ReleaseByOwner();
			return NULL;
		}
		if(nValue != nCurValue)
			CBegTradeMgr::SetEudemonAttrValue(pItem, nDataType, nValue, true);
	}

	if(nDataType >= 10 && nDataType <= 17)
	{
		int nLevel = ::RandGet(11, false) + 20;
		pEudData->SetInt(EUDEMONDATA_LEVEL, nLevel);
		int nFidelity = pEudData->GetInt(EUDEMONDATA_FIDELITY) + nLevel * 100;
		nFidelity = __max(0, __min(nFidelity, AUTOTRADE_FIDELITY_MAX));
		pEudData->SetInt(EUDEMONDATA_FIDELITY, nFidelity);
		int nType = pItem->GetInt(ITEMDATA_TYPE);
		pItem->ChangeType(nType - nType % 10 + 1);
	}

	int		nPriceType	= pData->GetInt(TRADE_PriceType);
	DWORD	dwPrice		= pData->GetInt(TRADE_Price);
	LPCTSTR szVendeeName = "";
	CUser* pVendee = UserManager()->GetUser(idVendee);
	if(pVendee)
		szVendeeName = pVendee->GetName();
	::MyLogSave("gmlog/BegTrade_item", "Auto Finish Trade: item[id=%u, type=%u], user[id=%u, name=%s], money[%u], emoney[%u], attr[type=%u, need=%d, award=%d], startTime[%u], finishTime[%u]",
				pItem->GetID(), idItemType, idVendee, szVendeeName, nPriceType == 0 ? dwPrice : 0, nPriceType == 1 ? dwPrice : 0, nDataType, nNeed, nValue, pData->GetInt(TRADE_PublishDate), ::TimeGet(TIME_MINUTE));
	return pItem;
}

void CAutoTradeMgr::InitTradeConfig()
{
	for(int i = 60; i <= 119; i++)
	{
		CConfigData* pConfig = ConfigSet()->QueryConfig(i);
		if(!pConfig)
			continue;

		int nKey = (pConfig->GetInt(CONFIGDATA_DATA1) % 1000) / 10;
		CONFIG_MAP::iterator iter = m_setConfig.find(nKey);
		if(iter == m_setConfig.end())
			m_setConfig.insert(CONFIG_MAP::value_type(nKey, pConfig));
		else
			::DataLogSave("CAutoTradeMgr::InitTradeConfig(): cq_config Type[%d], Data1[%d]: repeated configuration.", i, pConfig->GetInt(CONFIGDATA_TYPE));
	}
}
