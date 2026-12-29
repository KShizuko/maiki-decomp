#include "Auction.h"
#include "MapGroup.h"
#include "MsgAuction.h"
#include "UserManager.h"
#include "MsgItemInfo.h"
#include "MsgTalk.h"
#include "MsgItem.h"
#include "User.h"
#include "UserPackage.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "EudemonInfo.h"
#include "GameConfig.h"

const unsigned short	_TXTATR_AUCTION	= 2021;

MYHEAP_IMPLEMENTATION(CAuction, s_heap)
CAuction::CAuction(PROCESS_ID idProcess)
{
	m_nCountUp = 0 ; 
	m_pAuctionInfo = NULL;
	m_nState = auction_none;
	m_idProcess = idProcess;
	memset(&m_Current, 0, sizeof(AUCTION_STORAGE_INFO));
}

CAuction::~CAuction()
{
	if((m_nState == auction_bating || m_nState == auction_bated) && m_pAuctionInfo && m_pAuctionInfo->dwValue > m_Current.dwValue)
		CAuctionChip(m_pAuctionInfo->idPlayer, m_pAuctionInfo->dwValue);
	SAFE_DELETE(m_pAuctionStorage);
	SAFE_RELEASE(m_pPackage);
}
bool CAuction::Create(PROCESS_ID idProcess, OBJID idNpc)
{
	ASSERT(idNpc > 0);
	m_idProcess	= idProcess;
	m_idAuction = idNpc;
	DEBUG_TRY
		m_pAuctionStorage = new CAuctionStorage;
	    CHECKF(m_pAuctionStorage);
	    m_pPackage = CPackage::CreateNew();
		CHECKF(m_pPackage);
	    m_pAuctionStorage->Create(idNpc,PLAYER_ITEM,Database());
	    m_pPackage->Create(ITEMPOSITION_AUCTION_STORAGE,idNpc,0,Database());
	DEBUG_CATCH("CAuctionStorage Create Error!")
	return true;
}
void CAuction::OnTimer(DWORD nCurr)
{ 
	CHECK(m_pAuctionStorage);
	if(!m_tClock.ToNextTime(1))
		return ;
	DEBUG_TRY
	switch(m_nState)
	{		
	case	auction_none:
		{			
		if(!m_pAuctionStorage->m_SetAuctionQueue.size())
			return;
		m_pAuctionInfo = m_pAuctionStorage->m_SetAuctionQueue.pop();
		if(m_pAuctionInfo == NULL)
			return ;
		CItemPtr pItem = QueryPackage()->GetItemByID(m_pAuctionInfo->idItem);
		if(!pItem)
		{
			m_pAuctionStorage->DeleteRecord(m_pAuctionInfo->id,Database());
			return;
		}
		m_pAuctionInfo->idPlayer = pItem->GetInt(ITEMDATA_PLAYERID);
 		m_Current.idAuction = m_pAuctionInfo->idAuction;
        m_Current.idItem = m_pAuctionInfo->idItem;
		m_Current.idPlayer = m_pAuctionInfo->idPlayer;
		m_Current.dwValue = m_pAuctionInfo->dwValue ;
		SafeCopy(m_Current.szPlayer,m_pAuctionInfo->szPlayer,_MAX_NAMESIZE);
	    CMsgAuction nMsg;
		if(nMsg.Create(m_pAuctionInfo->szPlayer,m_pAuctionInfo->idItem,m_pAuctionInfo->dwValue,AUCTION_NEW))
			this->BroadcastListMsg(&nMsg,NULL);
		char szMsg[1024] = "";
		sprintf(szMsg, "0|%d|%s|%s", m_Current.dwValue, pItem->GetTypeName(), m_Current.szPlayer);
		this->BroadcastSysMsg(szMsg, NULL, _TXTATR_AUCTION);
		m_nState = auction_bating;
		m_tHammer	= clock() + AUCTION_INTERVAL*CLOCKS_PER_SEC;
		m_tBroadcast = clock() + AUCTION_BROADCAST_BID*CLOCKS_PER_SEC;
		}
		break;
	case	auction_bating:
		{
			if(m_tBroadcast < clock())
			{
			    CMsgAuction nMsg;
				if(nMsg.Create(m_pAuctionInfo->szPlayer,m_pAuctionInfo->idItem,m_pAuctionInfo->dwValue,AUCTION_HINT_USER))
					this->BroadcastListMsg(&nMsg,NULL);
				m_tBroadcast = clock() + AUCTION_BROADCAST_BID*CLOCKS_PER_SEC;
			}
			if(m_tHammer < clock())
			{
				m_nCountUp++;
				if(m_nCountUp <= AUCTION_DEGREE_MAX)
				{
					char szName[16];
					CItemPtr pItem = QueryPackage()->GetItemByID(m_Current.idItem);
					CHECK(pItem);
					SafeCopy(szName,pItem->GetTypeName(),_MAX_NAMESIZE);
					SQLBUF szMsg;
					sprintf(szMsg,"%d|%d|%s|%s",m_nCountUp,m_pAuctionInfo->dwValue,szName,m_pAuctionInfo->szPlayer);
					this->BroadcastSysMsg(szMsg, NULL, _TXTATR_AUCTION);
					if(m_nCountUp == AUCTION_DEGREE_MAX)
						m_nState = auction_bated;
				}
				m_tHammer	= clock() + AUCTION_INTERVAL*CLOCKS_PER_SEC;
			}
		}
		break;
	case	auction_bated:
		Hammer();
		m_nCountUp	= 0;
		m_nState	= auction_none;
		if(m_pAuctionInfo)
		{
			delete m_pAuctionInfo;
			m_pAuctionInfo = NULL;
		}
		break;
	default:
		LOGERROR("CAuction::OnTimer() internal exception");
	}
	DEBUG_CATCH("CAuction::OnTimer(DWORD nCurr)  ERROR")
}
void CAuction::Hammer()
{
	CMsgAuction nMsg;
	if(nMsg.Create(0,0,AUCTION_HAMMER))
		this->BroadcastListMsg(&nMsg,NULL);
	CHECK(m_pAuctionInfo);
	DEBUG_TRY
	if(m_pAuctionInfo->dwValue != m_Current.dwValue)
	{
		CItemPtr pItem = QueryPackage()->GetItemByID(m_pAuctionInfo->idItem);
		if(!pItem)
		{
			LOGERROR("AUCTION QUERY ITEM ERROR");
			return;
		}
		SQLBUF szMsg;
		sprintf(szMsg,STR_AUCTION_HAMMER,m_pAuctionInfo->szPlayer,m_pAuctionInfo->dwValue,pItem->GetTypeName());
		this->BroadcastSysMsg(szMsg, NULL, _TXTATR_SYSTEM);
		int nValue = pItem->GetItemValue();
		if(nValue >= 1000 && nValue >= (int)(CConfigSet::GetValueTypeRate(m_Current.dwValue) * 5))
			pItem->SetPlunder(true, false);
		CUser* pSeller = UserManager()->GetUser(m_Current.idPlayer);
		if(pSeller)
		{
			if(pItem->IsEudemon())
				pSeller->QueryEudemonOfficial()->DelEudemon(pItem->GetID());
			else
				pSeller->AddShadinessEmoneyByItem(pItem);
		}
		else
			this->AddShadinessEmoneyOffline(m_Current.idPlayer, pItem);
		QueryPackage()->AuctionGoodsBackOff(m_pAuctionInfo->idPlayer,m_pAuctionInfo->idItem,true);
		CUser* pProprietor = UserManager()->GetUser(m_pAuctionInfo->idPlayer);
		if(pProprietor)
			pProprietor->AuctionGoodsBackOff(pItem,ITEMPOSITION_AUCTION_STORAGE,false);
		DWORD dwMoney = MulDiv(m_pAuctionInfo->dwValue, 100-AUCTION_REVENUE, 100) + MulDiv(m_Current.dwValue, AUCTION_REVENUE, 100);
		ASSERT(dwMoney > 0);
		if(pSeller)
		{
			pSeller->GainMoneySaved(dwMoney, SYNCHRO_TRUE);
			pSeller->SendSysMsg(STR_AUCTION_BID_SUCCESS, dwMoney);
		}
		else
		{
			this->CAuctionChip(m_Current.idPlayer, dwMoney);
		}
		if(!pProprietor)
			pItem->ReleaseByOwner();
	}
	else
	{
		CItemPtr pItem = QueryPackage()->GetItemByID(m_pAuctionInfo->idItem);
		if(!pItem)
		{
			LOGERROR("AUCTION QUERY ITEM ERROR");
			return;
		}
		QueryPackage()->AuctionGoodsBackOff(m_Current.idPlayer,m_Current.idItem,true);
		CUser* pUser = UserManager()->GetUser(m_Current.idPlayer);
		if(pUser)	
		{
			pUser->SendSysMsg(STR_AUCTION_BID_FAIL);
			pUser->AuctionGoodsBackOff(pItem,ITEMPOSITION_AUCTION_STORAGE,false);
		}
		else
			pItem->ReleaseByOwner();
	}
	DEBUG_CATCH("auction_bated Error!")
	DEBUG_TRY
	m_pAuctionStorage->DeleteRecord(m_pAuctionInfo->id,Database());
	DEBUG_CATCH("m_pAuctionStorage->UpdateRecord ERROR!")
}
void CAuction::BroadcastListMsg(CNetMsg* pMsg, CUser* pExcludeUser)
{
	UserManager()->BroadcastMapGroupMsg(pMsg,pExcludeUser);
}
bool  CAuction::CheckAuctionState(int nType)
{
	switch(nType)
	{
	case SYSTEM_ITEM:
		return false;
		break;
	case PLAYER_ITEM:
		{	
			if(m_nState == auction_bating||m_nState == auction_bated)
				return true;	
			return false;
		}
		break;
	default:
		LOGERROR("CheckAuctionState(int nType) Enable Type");
		return false;
		break;
	}
}
void CAuction::EndAuction(OBJID idUser, OBJID idItem)
{
	CHECK(idUser && idItem);
	if(!m_pAuctionInfo || m_nState == auction_none || m_pAuctionInfo->idItem != idItem)
		return;
	if(m_pAuctionInfo->dwValue > m_Current.dwValue)
		this->CAuctionChip(m_pAuctionInfo->idPlayer, m_pAuctionInfo->dwValue);
	CItem* pItem = QueryPackage()->AuctionGoodsBackOff(m_Current.idPlayer, m_Current.idItem, true);
	if(pItem)
		pItem->ReleaseByOwner();
	m_nCountUp	= 0;
	m_nState	= auction_none;
	if(m_pAuctionInfo)
	{
		delete m_pAuctionInfo;
		m_pAuctionInfo = NULL;
	}
	memset(&m_Current, 0, sizeof(AUCTION_STORAGE_INFO));
}
bool  CAuction::SysAuctionStart(char* szInfo)
{
	ASSERT(!"SysAuctionStart Disable");
	return false;
}
bool CAuction::ShoutPrice(OBJID idItem,OBJID idUser, int nMoney)
{
	if(m_nState != auction_bating)
		return false;
	if(!m_pAuctionInfo)
		return false;
	CUser* pUser = UserManager()->GetUser(idUser);
	CHECKF(pUser);
	if(m_pAuctionInfo->dwValue >= (DWORD)nMoney)
	{
		pUser->SendSysMsg(STR_AUCTION_SHOUTPRICE_LOW);
		return false;
	}
	if(m_pAuctionInfo->idItem != idItem)
	{
		pUser->SendSysMsg(STR_AUCTION_BIDED);
		return false;
	}
	if(m_Current.idPlayer==idUser)
	{
		pUser->SendSysMsg(STR_SHOUT_PRICE_SELF_ERR);
		return false;
	}
	if(m_pAuctionInfo->dwValue > m_Current.dwValue)
		this->ReturnMoney(m_pAuctionInfo->idPlayer, m_pAuctionInfo->dwValue);
	m_pAuctionInfo->idPlayer = idUser;
	m_pAuctionInfo->dwValue = nMoney;
	SafeCopy(m_pAuctionInfo->szPlayer,pUser->GetName(),_MAX_NAMESIZE);
	pUser->SpendMoneySaved(nMoney,true);
	m_tHammer	= clock() + AUCTION_INTERVAL*CLOCKS_PER_SEC;
	m_nCountUp = 0;
	CItemPtr pItem = QueryPackage()->GetItemByID(idItem);
	IF_OK(pItem)
		pUser->SendSysMsg(STR_SHOUT,nMoney,pItem->GetTypeName());
	return true;
}
bool CAuction::SendAuctionItemInfo(OBJID idUser,OBJID idItem, int nType)
{
	bool bRet = false;
    DEBUG_TRY
	CUser* pUser = UserManager()->GetUser(idUser);
	CHECKF(pUser);
	if(nType == 5 || nType == 6)
	{
		CItem* pEudItem = NULL;
		if(nType == 5)
			pEudItem = QueryPackage()->GetItemByID(idItem);
		else
			pEudItem = (CItem*)pUser->QueryStorage()->GetAmountLimit(idItem);
		IF_OK(pEudItem)
			CEudemonInfo(pEudItem).SendInfo(pUser, nType, false);
	}
	else
	{	
		CItemPtr pItem = QueryPackage()->GetItemByID(idItem);	
		if(!pItem)
		{
			pUser->SendSysMsg(STR_AUCTION_NOT_ITEM);
			return bRet;
		}
		CMsgItemInfo msg;
		if(msg.Create(pItem,ITEMINFO_AUCTION))
			bRet = pUser->SendMsg(&msg);
	}	
	if(bRet)
	{
		CMsgItem msg;
		IF_OK(msg.CreateUint64( pUser->GetID(), ITEMACT_QUERYMONEYSAVED, pUser->GetMoneySaved() ))
			pUser->SendMsg(&msg);
	}
	DEBUG_CATCH("CAuction SendAuctionItemInfo Error!")
	return bRet;
}
const int MIN_VALUE = 100;
bool CAuction::JoinAuction( OBJID idUser,  OBJID idItem, DWORD dwValue,IDatabase* pDb)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	ASSERT(pUser);
	if(pUser->GetStatusMask() & 6)
		return false;
	if(dwValue < MIN_VALUE)
	{
		pUser->SendSysMsg(STR_AUCTION_MIN_VALUE,MIN_VALUE);
		return false;
	}
	CItem* pItem = pUser->GetItem(idItem);
	if (!pItem)
		return false;
    if(!pItem->IsExchangeEnable())
	{
		pUser->SendSysMsg(STR_SPECIAL_GOODS_JOIN_ERR);
	 	return false;
	}
	if(pItem->TestStatus(3))
		return false;
	if(pItem->IsPlunder())
		return false;
	if(pItem->IsLocked())
		return false;
	if(pUser->QueryUserData()->GetBusiness() != 0xFF && pUser->QueryPackage()->IsBestEquip(pItem))
		return false;
	if (pItem->IsEudemon())
	{
		CEudemon* pEudemon = pUser->QueryEudemonByItemID(pItem->GetID());
		if(!pEudemon)
			return false;
		if(!pEudemon->IsHaveOperatorAble(4))
			return false;
	}
	if(m_pAuctionStorage->m_SetAuctionQueue.size() >= AUCTION_PACKAGE_MAX)
	{
		pUser->SendSysMsg(STR_AUCTION_BID_PACKAGE_FULL);
		return false;
	}
	DWORD dwFee = dwValue*AUCTION_REVENUE/100;
	if(pUser->GetMoneySaved() < dwFee)
	{
		pUser->SendSysMsg(STR_AUCTION_LESS_MONEY_SAVED);
		return false;
	}
	if (pItem->IsEudemon())
		pUser->QueryEudemonOfficial()->DelEudemon(pItem->GetID());
	OBJID id = m_pAuctionStorage->CreateRecord(m_idAuction,pUser->GetName(),idItem,dwValue,PLAYER_ITEM,pDb);
	pAUCTION_STORAGE_INFO pInfo = CAuctionStorage::CreateInfo(id, m_idAuction, pUser->GetName(), idItem, dwValue, PLAYER_ITEM);
	IF_OK(pInfo)
	{
		m_pAuctionStorage->m_SetAuctionQueue.push(pInfo);
		pUser->SendSysMsg(STR_AUCTION_JOIN_SUCCESS,m_pAuctionStorage->m_SetAuctionQueue.size());
	}
	else
	{
		pUser->SendSysMsg(STR_AUCTION_JOIN_ERROR);
		return false;
	}
	DEBUG_TRY
	pUser->SpendMoneySaved(dwFee, SYNCHRO_TRUE);
	CItem* pTemp = pUser->PopItem(idItem, SYNCHRO_TRUE, false);
	CHECKF(pTemp);
	QueryPackage()->CheckIn(pUser,pTemp,true);
	pTemp->m_bPart8 = 1;
	DEBUG_CATCH("CAuction::JoinAuction ERROR!")
	return true;
}
void CAuction::BroadcastSysMsg(LPCTSTR szMsg, CUser* pSendSelf, int nAttribute)
{
	CMsgTalk	msg;	
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, nAttribute))
		UserManager()->BroadcastMapGroupMsg(&msg, pSendSelf);
}
void CAuction::ReturnMoney(OBJID idUser, DWORD dwMoney)
{
	CUser* pLastUser = UserManager()->GetUser(idUser);
	if(pLastUser)
		pLastUser->GainMoneySaved(dwMoney, SYNCHRO_TRUE);
	else
		this->CAuctionChip(idUser, dwMoney);
}
void CAuction::CAuctionChip(OBJID idUser, DWORD dwMoney)
{
	DEBUG_TRY
	SQLBUF szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%d && position=%d && type=%u  LIMIT 1", _TBL_ITEM, idUser, ITEMPOSITION_AUCTION_STORAGE, AUCTION_CHIP);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		pRes->SetInt(ITEMDATA_DATA, pRes->GetInt(ITEMDATA_DATA) + dwMoney);
		pRes->UpdateRecord();
		return;
	}
	CItem* pItem = CItem::CreateNew();
	CHECK(pItem);
	if(pItem->CreateByType(AUCTION_CHIP, idUser, ITEMPOSITION_AUCTION_STORAGE))
	{
		pItem->SetInt(ITEMDATA_DATA, dwMoney, true);
		pItem->ReleaseByOwner();
	}
	else
	{
		pItem->ReleaseByOwner();
		LOGERROR("Create DefaultItem Error!");
	}
	DEBUG_CATCH("CPackage::CAuctionChip Error!")
}
bool CAuction::AddShadinessEmoneyOffline(OBJID idUser, CItem* pItem)
{
	if(!idUser || !pItem)
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40))
		return false;
	int nEmoney = pItem->GetInt(ITEMDATA_DATA) * 10 / 1000000;
	if(pItem->GetInt(ITEMDATA_DATA) * 10 - nEmoney * 1000000 > 0)
		nEmoney++;
	SQLBUF szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE id=%u LIMIT 1", _TBL_USER, idUser);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;
	pRes->SetInt(USERDATA_SHADINESS_EMONEY, pRes->GetInt(USERDATA_SHADINESS_EMONEY) + nEmoney);
	pRes->UpdateRecord();
	return true;
}
