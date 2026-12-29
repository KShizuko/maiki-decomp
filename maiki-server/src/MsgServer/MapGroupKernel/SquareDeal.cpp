#include "AllMsg.h"
#include "windows.h"
#include "SquareDeal.h"
#include "Item.h"
#include "User.h"
#include <algorithm>
using namespace std;
#include "MsgTrade.h"
#include "UserPackage.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "MapGroup.h"
#include "SuspicionMgr.h"
#include "GameConfig.h"
MYHEAP_IMPLEMENTATION(CSquareDeal,s_heap)
const int	MAX_SQUAREDEALITEMS		= 48;
const DWORD	MAX_SQUAREDEALMONEY		= 2000000000;
const int	MAX_SQUAREDEALEMONEY	= 100000000;
const char*	g_szTradeItemLog		= "gmlog/trade_item";	const char*	g_szTradePlunderLog	= "gmlog/trade_plunder";
CSquareDeal::CSquareDeal()
{
	m_iface1.m_pParent	= this;
	m_iface2.m_pParent	= this;

	m_pUser1			= NULL;
	m_pUser2			= NULL;
	m_nAllWeight1		= 0;
	m_nAllWeight2		= 0;
	m_nMoney1			= 0;
	m_nMoney2			= 0;
	m_nEmoney1			= 0;
	m_nEmoney2			= 0;
	m_nPlunderWarn		= 0;
	m_bClickOK1			= false;
	m_bClickOK2			= false;
	m_bTradeSuccess		= false;
}

CSquareDeal::~CSquareDeal()
{
	DEBUG_TRY
	if(!m_bTradeSuccess)
	{
		CUser*	pUser1	= m_pUser1->QueryUser();
		CUser*	pUser2	= m_pUser2->QueryUser();
		IF_OK(pUser1 && pUser2)
		{
			CMsgTrade	msg;
			IF_OK(msg.Create(_TRADE_FALSE, 0))
			{
				pUser1->SendMsg(&msg);
				pUser2->SendMsg(&msg);
			}
			pUser1->SendSysMsg(STR_TRADE_FAIL);
			pUser2->SendSysMsg(STR_TRADE_FAIL);

			for(int i = 0; i < m_setItem1.size(); i++)
			{
				CItem* pItem = pUser1->GetItem(m_setItem1[i]);
				if(pItem)
					pItem->m_bPart59	= 0;
			}
			for(int i = 0; i < m_setItem2.size(); i++)
			{
				CItem* pItem = pUser2->GetItem(m_setItem2[i]);
				if(pItem)
					pItem->m_bPart59	= 0;
			}
		}
	}
	DEBUG_CATCH("~CSquareDeal")

	if(m_pUser1)
		m_pUser1->Release();
	if(m_pUser2)
		m_pUser2->Release();
}

bool CSquareDeal::CheckPackSpare(CUser* pSource, CUser* pTarget, const ITEM_SET& setItem)
{
	CMyArray<int, ITEMPOSITION_PACK_END - ITEMPOSITION_PACK_BEGIN>	nCount;
	for(int i = 0; i < ITEMPOSITION_PACK_END - ITEMPOSITION_PACK_BEGIN; i++)
		nCount[i]	= 0;

	IUserPackage* pUserPackage = pSource->QueryPackage();
	if (!pUserPackage)
		return false;
	for(int i = 0; i < setItem.size(); i++)
	{
		CItem* pItem = pSource->GetItem(setItem[i]);
		if(!pItem)
			return false;
		int nPosition = pUserPackage->GetItemPosition(pItem);
		if (nPosition >= ITEMPOSITION_PACK_BEGIN && nPosition < ITEMPOSITION_PACK_END)
		{
			++nCount[nPosition - ITEMPOSITION_PACK_BEGIN];
		}
	}
	for (int i=0; i<ITEMPOSITION_PACK_END - ITEMPOSITION_PACK_BEGIN; i++)
	{
		if (!pTarget->IsBackPackSpare(nCount[i], ITEMPOSITION_PACK_BEGIN+i, 0))
			return false;
	}
	return true;
}

static void DecEudemonFidelity(CItem* pItem, CUser* pUser, CUser* pTarget)
{
	CHECK(pItem && pUser && pTarget);
	CHECK(pItem->IsEudemon());

	if(pUser->IsMate(pTarget))
		return;

	CEudemonData* pData = pItem->QueryEudemonData();
	IF_OK(pData)
	{
		int nDecFidelity = EUDEMON_DEC_FIDELITY_WHEN_DEAL;
		if(strcmp(pUser->GetName(), pData->GetStr(EUDEMONDATA_ORI_OWNER_NAME)) == 0)
			nDecFidelity	= EUDEMON_DEC_FIDELITY_WHEN_DEAL * 2;
		if (pUser->GetFriend(pTarget->GetID()))
			nDecFidelity /= 2;
		int nFidelity = pData->GetInt(EUDEMONDATA_FIDELITY);
		nFidelity = __max(0, (nFidelity - nDecFidelity));
		pData->SetInt(EUDEMONDATA_FIDELITY, nFidelity);
		pData->Update();
	}
}

static bool IsFreeTrade(CUser* pUser1, CUser* pUser2)
{
	CHECKF(pUser1 && pUser2);

	if(pUser1->IsGM() && !pUser1->IsPM())
		return true;
	if(pUser2->IsGM() && !pUser2->IsPM())
		return true;
	if(pUser1->GetAccountID() == pUser2->GetAccountID())
		return true;
	if(pUser1->IsBizPartner(pUser2->GetID()))
		return true;
	return false;
}

struct TRADE_LOG_INFO
{
	LPCTSTR		szFile;
	bool		bWritten;
	CUser*		pUser1;
	CUser*		pUser2;
	int			nMoney1;
	int			nMoney2;
	int			nEmoney1;
	int			nEmoney2;
	bool		bPlunder;
};

static void WriteTradeLog(TRADE_LOG_INFO* pInfo)
{
	CHECK(pInfo);
	pInfo->bWritten	= true;
	CUser* pUser1 = pInfo->pUser1;
	CUser* pUser2 = pInfo->pUser2;
	CHECK(pUser1 && pUser2);
	CHECK(pInfo->szFile && pInfo->szFile[0]);

	::MyLogSave(pInfo->szFile, "======\nuser1_id[%u] user1[%s] lev1[%u] money1[%u] emoney1[%u]", pUser1->GetID(), pUser1->GetName(), pUser1->GetLev(), pInfo->nMoney1, pInfo->nEmoney1);
	::MyLogSave(pInfo->szFile, "user2_id[%u] user2[%s] lev2[%u] money2[%u] emoney2[%u]", pUser2->GetID(), pUser2->GetName(), pUser2->GetLev(), pInfo->nMoney2, pInfo->nEmoney2);
}

static void WriteTradeItemLog(TRADE_LOG_INFO* pInfo, CUser* pUser, CItem* pItem)
{
	if(!pInfo->bWritten)
		WriteTradeLog(pInfo);

	CUser* pUser1 = pInfo->pUser1;
	CUser* pUser2 = pInfo->pUser2;
	CHECK(pUser1 && pUser2);
	CHECK(pInfo->szFile && pInfo->szFile[0]);

	if(pInfo->bPlunder)
		::MyLogSave(pInfo->szFile, "user id[%u] name[%s] | item[%s][%u] type[%u] gem1[%d] gem2[%d] magic3[%d] officePrice[%u]",
					pUser->GetID(), pUser->GetName(), pItem->GetStr(ITEMDATA_NAME), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE),
					pItem->GetGem1(), pItem->GetGem2(), pItem->GetInt(ITEMDATA_MAGIC3), pItem->GetItemValue());
	else
		::MyLogSave(pInfo->szFile, "user id[%u] name[%s] | item[%s][%u] type[%u] gem1[%d] gem2[%d] magic3[%d]",
					pUser->GetID(), pUser->GetName(), pItem->GetStr(ITEMDATA_NAME), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE),
					pItem->GetGem1(), pItem->GetGem2(), pItem->GetInt(ITEMDATA_MAGIC3));
}

bool CSquareDeal::CheckPlunder(bool* pResult)
{
	CHECKF(m_pUser1 && m_pUser2);
	CUser*	pUser1	= m_pUser1->QueryUser();
	CUser*	pUser2	= m_pUser2->QueryUser();
	CHECKF(pUser1 && pUser2);

	int		nValue1	= CConfigSet::GetValueTypeRate(m_nMoney1) + m_nEmoney1;
	int		nValue2	= CConfigSet::GetValueTypeRate(m_nMoney2) + m_nEmoney2;
	bool	bItem	= false;
	for(int i = 0; i < m_setItem1.size(); i++)
	{
		CItem* pItem = pUser1->GetItem(m_setItem1[i]);
		IF_OK(pItem)
		{
			int nValue = pItem->GetValueForOwner(pUser1);
			if(nValue >= 500)
				bItem	= true;
			nValue1	+= nValue;
		}
	}

	for(int i = 0; i < m_setItem2.size(); i++)
	{
		CItem* pItem = pUser2->GetItem(m_setItem2[i]);
		IF_OK(pItem)
		{
			int nValue = pItem->GetValueForOwner(pUser2);
			if(nValue >= 500)
				bItem	= true;
			nValue2	+= nValue;
		}
	}

	int nMax	= __max(nValue1, nValue2);
	int nMin	= __min(nValue1, nValue2);
	bool bRet	= (bItem && nMax >= 1000 && nMax >= nMin * 5);
	bool bEmoney = ((nValue1 >= nValue2 * 5 && m_nEmoney1 > m_nEmoney2) || (nValue2 >= nValue1 * 5 && m_nEmoney2 > m_nEmoney1));
	if(pResult)
	{
		pResult[0]	= bRet;
		pResult[1]	= bEmoney;
	}
	return bRet;
}

void CSquareDeal::SetPlunderItems()
{
	CHECK(m_pUser1 && m_pUser2);
	CUser*	pUser1	= m_pUser1->QueryUser();
	CUser*	pUser2	= m_pUser2->QueryUser();
	CHECK(pUser1 && pUser2);

	for(int i = 0; i < m_setItem1.size(); i++)
	{
		CItem* pItem = pUser1->GetItem(m_setItem1[i]);
		IF_OK(pItem)
		{
			if(pItem->GetValueForOwner(pUser1) >= 500)
				pItem->SetPlunder(false, false);
		}
	}

	for(int i = 0; i < m_setItem2.size(); i++)
	{
		CItem* pItem = pUser2->GetItem(m_setItem2[i]);
		IF_OK(pItem)
		{
			if(pItem->GetValueForOwner(pUser2) >= 500)
				pItem->SetPlunder(false, false);
		}
	}
}

BOOL CSquareDeal::TradeOK()
{
	CHECKF(m_pUser1 && m_pUser2);

	CUser*	pUser1	= m_pUser1->QueryUser();
	CUser*	pUser2	= m_pUser2->QueryUser();
	CHECKF(pUser1 && pUser2);
	CHECKF(pUser1->GetMapID() == pUser2->GetMapID());
	IF_NOT(pUser1->GetDistance(pUser2->GetPosX(), pUser2->GetPosY()) <= CELLS_PER_VIEW)
		return 0;

	if(pUser1->GetStatusMask() & 6)
		return 0;
	if(pUser2->GetStatusMask() & 6)
		return 0;

	if(m_nMoney1)
	{
		if(m_nMoney1 > pUser1->GetMoney())
			return 0;
		if(m_nMoney1 > _MAX_MONEYLIMIT - pUser2->GetMoney())
			return 0;
	}
	if(m_nMoney2)
	{
		if(m_nMoney2 > pUser2->GetMoney())
			return 0;
		if(m_nMoney2 > _MAX_MONEYLIMIT - pUser1->GetMoney())
			return 0;
	}
	if(m_nEmoney1)
	{
		if(m_nEmoney1 > pUser1->GetEmoney())
			return 0;
		if(m_nEmoney1 > _MAX_MONEYLIMIT - pUser2->GetEmoney())
			return 0;
	}
	if(m_nEmoney2)
	{
		if(m_nEmoney2 > pUser2->GetEmoney())
			return 0;
		if(m_nEmoney2 > _MAX_MONEYLIMIT - pUser1->GetEmoney())
			return 0;
	}

	if(!CheckPackSpare(pUser1, pUser2, m_setItem1))
		return 0;
	if(!CheckPackSpare(pUser2, pUser1, m_setItem2))
		return 0;

	TRADE_LOG_INFO	info;
	info.szFile		= "";
	info.bWritten	= false;
	info.pUser1		= pUser1;
	info.pUser2		= pUser2;
	info.nMoney1	= m_nMoney1;
	info.nMoney2	= m_nMoney2;
	info.nEmoney1	= m_nEmoney1;
	info.nEmoney2	= m_nEmoney2;
	info.bPlunder	= false;
	m_bClickOK1		= false;
	m_bClickOK2		= false;

	bool bFree = IsFreeTrade(pUser1, pUser2);
	if(!bFree)
	{
		for(int i = 0; i < m_setItem1.size(); i++)
		{
			CItem* pItem = pUser1->GetItem(m_setItem1[i]);
			if(pItem && pUser1->QueryUserData()->GetBusiness() != 0xFF && pUser1->QueryPackage()->IsBestEquip(pItem))
				return 0;
		}
		for(int i = 0; i < m_setItem2.size(); i++)
		{
			CItem* pItem = pUser2->GetItem(m_setItem2[i]);
			if(pItem && pUser2->QueryUserData()->GetBusiness() != 0xFF && pUser2->QueryPackage()->IsBestEquip(pItem))
				return 0;
		}
	}

	bool bResult[2]	= { false, false };
	bool bItemPlunder = CheckPlunder(bResult);
	bool bFlag		= true;
	DEBUG_TRY
	if(!bFree && bItemPlunder)
	{
		info.bPlunder	= true;
		if(++m_nPlunderWarn <= 1)
		{
			CMsgTrade	msg;
			IF_OK(msg.Create(_TRADE_PLUNDER_FAIL, 0))
			{
				pUser1->SendMsg(&msg);
				pUser2->SendMsg(&msg);
			}
			return 1;
		}
	}
	DEBUG_CATCH("Trade plunder check.")

	info.szFile	= info.bPlunder ? g_szTradePlunderLog : g_szTradeItemLog;
	if(bResult[1])
	{
		if(!bFree)
			bFlag	= false;
		SuspicionMgr()->CheckTrade(pUser1, m_nEmoney1, pUser2, m_nEmoney2, bFlag);
		if(pUser1->GetStatusMask() & 3)
			return 0;
		if(pUser2->GetStatusMask() & 3)
			return 0;
	}

	if(info.bPlunder)
		SetPlunderItems();
	DEBUG_TRY
	if(m_nMoney1)
	{
		IF_NOT(pUser1->GiveMoneyTo(pUser2, m_nMoney1, SYNCHRO_FALSE))
			return 0;
	}

	if(m_nEmoney1 > 0)
	{
		IF_OK(pUser1->AddAttrib(_USERATTRIB_EMONEY, -1 * m_nEmoney1, SYNCHRO_TRUE))
		{
			IF_OK(pUser2->AddAttrib(_USERATTRIB_EMONEY, m_nEmoney1, SYNCHRO_TRUE))
			{
				EmoneyTraceLog(2, pUser1->GetID(), pUser2->GetID(), m_nEmoney1);
			}
			else
			{
				EmoneyTraceLog(5, pUser1->GetID(), pUser2->GetID(), m_nEmoney1);
				return 0;
			}
		}
		else
			return 0;
	}

	if(m_nMoney2)
	{
		IF_NOT(pUser2->GiveMoneyTo(pUser1, m_nMoney2, SYNCHRO_FALSE))
			return 0;
	}

	if(m_nEmoney2 > 0)
	{
		IF_OK(pUser2->AddAttrib(_USERATTRIB_EMONEY, -1 * m_nEmoney2, SYNCHRO_TRUE))
		{
			IF_OK(pUser1->AddAttrib(_USERATTRIB_EMONEY, m_nEmoney2, SYNCHRO_TRUE))
			{
				EmoneyTraceLog(2, pUser2->GetID(), pUser1->GetID(), m_nEmoney2);
			}
			else
			{
				EmoneyTraceLog(5, pUser2->GetID(), pUser1->GetID(), m_nEmoney2);
				return 0;
			}
		}
		else
			return 0;
	}

	if(m_nMoney1 >= 100000 || m_nMoney2 >= 100000 || m_nEmoney1 > 0 || m_nEmoney2 > 0)
		WriteTradeLog(&info);
	for(int i = 0; i < m_setItem1.size(); i++)
	{
		CItem* pItem = pUser1->GetItem(m_setItem1[i]);
		IF_OK(pItem)
		{
			DEBUG_TRY
			if(pItem->IsEudemon())
			{
				DecEudemonFidelity(pItem, pUser1, pUser2);
				pUser1->QueryEudemonOfficial()->DelEudemon(pItem->GetID());
			}
			DEBUG_CATCH("Eudemon Fidelity")

			ASSERT(pUser1->PopItem(pItem->GetID(), SYNCHRO_TRUE, UPDATE_FALSE));
			ASSERT(pUser2->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE));
			pItem->m_bPart59	= 0;
			pUser1->AddShadinessEmoneyByItem(pItem);
			if(pItem->IsNonsuchItem())
				WriteTradeItemLog(&info, pUser1, pItem);
			if(pItem->IsEudemon())
			{
				CEudemon* pEudemon = pUser2->QueryEudemonByItemID(pItem->GetID());
				if(pEudemon)
					pEudemon->AutoBindSoulContract();
			}
			else
				pUser2->ItemLog(pItem, true);
		}
	}
	for(int i = 0; i < m_setItem2.size(); i++)
	{
		CItem* pItem = pUser2->GetItem(m_setItem2[i]);
		IF_OK(pItem)
		{
			DEBUG_TRY
			if(pItem->IsEudemon())
			{
				DecEudemonFidelity(pItem, pUser2, pUser1);
				pUser2->QueryEudemonOfficial()->DelEudemon(pItem->GetID());
			}
			DEBUG_CATCH("Eudemon Fidelity")

			ASSERT(pUser2->PopItem(pItem->GetID(), SYNCHRO_TRUE, UPDATE_FALSE));
			ASSERT(pUser1->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE));
			pItem->m_bPart59	= 0;
			pUser2->AddShadinessEmoneyByItem(pItem);
			if(pItem->IsNonsuchItem())
				WriteTradeItemLog(&info, pUser2, pItem);
			if(pItem->IsEudemon())
			{
				CEudemon* pEudemon = pUser1->QueryEudemonByItemID(pItem->GetID());
				if(pEudemon)
					pEudemon->AutoBindSoulContract();
			}
			else
				pUser2->ItemLog(pItem, true);
		}
	}
	pUser1->SendSysMsg(STR_TRADE_SUCCEED);
	pUser2->SendSysMsg(STR_TRADE_SUCCEED);
	DEBUG_CATCH("*Fair trade error*")

	CMsgTrade	msg;
	CHECKF(msg.Create(_TRADE_SUCCESS, 0));
	pUser1->SendMsg(&msg);
	pUser2->SendMsg(&msg);
	m_bTradeSuccess	= true;

	pUser1->SaveInfo();
	pUser2->SaveInfo();

	return 0;
}

bool CSquareDeal::XSquareDeal1::Create(IUserSquareDeal* pUser, IUserSquareDeal* pTarget)
{
	This()->m_pUser1		= pUser;
	This()->m_pUser2		= pTarget;

	if(!pUser->Create(&This()->m_iface1))
		return false;
	if(!pTarget->Create(&This()->m_iface2))
		return false;

	return true;
}

bool CSquareDeal::XSquareDeal1::AddItem(CItem* pItem)
{
	CHECKF(pItem && pItem->GetID());

	if(This()->m_bClickOK1)
		return false;

	if(This()->m_setItem1.size() >= MAX_SQUAREDEALITEMS)
		return false;

	if(find(This()->m_setItem1.begin(), This()->m_setItem1.end(), pItem->GetID()) != This()->m_setItem1.end())
		return false;

	ITEM_SET	setItem = This()->m_setItem1;
	setItem.push_back(pItem->GetID());
	if(!This()->CheckPackSpare(This()->m_pUser1->QueryUser(), This()->m_pUser2->QueryUser(), setItem))
		return false;

	CUser* pSource = This()->m_pUser1->QueryUser();
	CUser* pTarget = This()->m_pUser2->QueryUser();
	CHECKF(pSource && pTarget);

	if((pSource->GetStatusMask() >> 1) & 1)
		return false;
	if((pTarget->GetStatusMask() >> 1) & 1)
		return false;

	bool bFree = IsFreeTrade(pSource, pTarget);
	if(!bFree)
	{
		if((CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon)) && pItem->IsLocked())
			return false;
		if(pSource->QueryUserData()->GetBusiness() != 0xFF && pSource->QueryPackage()->IsBestEquip(pItem))
			return false;
		if((CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
				&& pItem->GetInt(ITEMDATA_REQ_LEVEL) - (int)pTarget->GetLev() > 30 && pTarget->GetLev() < 70)
			return false;
	}
	if(!pSource->CheckSecondPassword())
		return false;

	if(pItem->IsEudemon())
	{
		CEudemon* pEudemon = pSource->QueryEudemonByItemID(pItem->GetID());
		if(!pEudemon)
			return false;
		if(!pEudemon->IsHaveOperatorAble(2))
			return false;
		if(!bFree)
		{
			if(pEudemon->GetStarLevel() >= 20 && pTarget->GetLev() < 70)
				return false;
			if((pEudemon->GetInt(EUD_RELATIONSHIP) >> 3) & 1)
				return false;
			if(pEudemon->IsOwnerTopEudemon())
				return false;
		}
		pSource->CallBackEudemon(pItem->GetID(), 1);
		pSource->RefreshEudemon(pItem->GetID());
	}

	if(!This()->m_pUser2->AddItem(pItem, This()->m_setItem1.size()+1, This()->m_nAllWeight1 + pItem->GetWeight()))
		return false;

	CEudemon* pEudemon = pSource->QueryEudemonByItemID(pItem->GetID());
	if(pEudemon)
	{
		pEudemon->SendAllAttrib(pTarget, 4, false);
		pEudemon->SendChartInfo(pTarget, false);
	}

	This()->m_nAllWeight1	+= pItem->GetWeight();
	This()->m_setItem1.push_back(pItem->GetID());
	pItem->m_bPart59	= 1;
	return true;
}

int CSquareDeal::XSquareDeal1::AddMoney(int nMoney)
{
	ASSERT(nMoney >= 0);
	CHECKF(This()->m_nMoney1 >= 0);

	CUser* pSource = This()->m_pUser1->QueryUser();
	CUser* pTarget = This()->m_pUser2->QueryUser();
	CHECKF(pSource && pTarget);

	if(nMoney <= 0)
		return This()->m_nMoney1;

	if(This()->m_nMoney1 + nMoney > pSource->GetMoney())
		return This()->m_nMoney1;

	if(nMoney > MAX_SQUAREDEALMONEY - This()->m_nMoney1)
		return This()->m_nMoney1;

	if(!This()->m_pUser2->AddMoney(This()->m_nMoney1 + nMoney))
	{
		CMsgTrade	msg;
		if(msg.Create(15, 0))
			pSource->SendMsg(&msg);
		if(msg.Create(16, 0))
			pTarget->SendMsg(&msg);
		return This()->m_nMoney1;
	}
	This()->m_nMoney1	+= nMoney;
	return This()->m_nMoney1;
}

int CSquareDeal::XSquareDeal1::AddEmoney(int nEmoney)
{
	if(This()->m_nEmoney1 != 0)
	{
		ASSERT(!"XSquareDeal1::Repeat add emoney.");
		return 0;
	}

	if(This()->m_bClickOK1)
		return 0;

	ASSERT(nEmoney >= 0);
	if(nEmoney <= 0)
		return This()->m_nEmoney1;

	CUser* pSource = This()->m_pUser1->QueryUser();
	CUser* pTarget = This()->m_pUser2->QueryUser();
	CHECKF(pSource && pTarget);

	if(!pSource->CheckSecondPassword())
		return This()->m_nEmoney1;

	if(This()->m_nEmoney1 + nEmoney > pSource->GetEmoney())
		return This()->m_nEmoney1;
	if(This()->m_nEmoney1 + nEmoney > MAX_SQUAREDEALEMONEY)
		return This()->m_nEmoney1;

	if(!This()->m_pUser2->AddEmoney(This()->m_nEmoney1 + nEmoney))
		return This()->m_nEmoney1;
	This()->m_nEmoney1	+= nEmoney;
	return This()->m_nEmoney1;
}

bool CSquareDeal::XSquareDeal1::ClickOK()
{
	This()->m_bClickOK1		= true;
	This()->m_pUser2->ClickOK();

	if(This()->m_bClickOK2 == true)
	{
		return !This()->TradeOK();
	}

	return false;
}

CUser* CSquareDeal::XSquareDeal1::GetTarget()
{
	return This()->m_pUser2->QueryUser();
}

bool CSquareDeal::XSquareDeal2::Create(IUserSquareDeal* pUser, IUserSquareDeal* pTarget)
{
	This()->m_pUser2		= pUser;
	This()->m_pUser1		= pTarget;

	if(!pUser->Create(&This()->m_iface2))
		return false;
	if(!pTarget->Create(&This()->m_iface1))
		return false;

	return true;
}

bool CSquareDeal::XSquareDeal2::AddItem(CItem* pItem)
{
	CHECKF(pItem);

	if(This()->m_bClickOK2)
		return false;

	if(This()->m_setItem2.size() >= MAX_SQUAREDEALITEMS)
		return false;

	if(find(This()->m_setItem2.begin(), This()->m_setItem2.end(), pItem->GetID()) != This()->m_setItem2.end())
		return false;

	ITEM_SET	setItem = This()->m_setItem2;
	setItem.push_back(pItem->GetID());
	if(!This()->CheckPackSpare(This()->m_pUser2->QueryUser(), This()->m_pUser1->QueryUser(), setItem))
		return false;

	CUser* pSource = This()->m_pUser2->QueryUser();
	CUser* pTarget = This()->m_pUser1->QueryUser();
	CHECKF(pSource && pTarget);

	if(pSource->GetStatusMask() & 6)
		return false;
	if(pTarget->GetStatusMask() & 6)
		return false;

	bool bFree = IsFreeTrade(pSource, pTarget);
	if(!bFree)
	{
		if((CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon)) && pItem->IsLocked())
			return false;
		if(pSource->QueryUserData()->GetBusiness() != 0xFF && pSource->QueryPackage()->IsBestEquip(pItem))
			return false;
		if((CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
				&& pItem->GetInt(ITEMDATA_REQ_LEVEL) - (int)pTarget->GetLev() > 30 && pTarget->GetLev() < 70)
			return false;
	}
	if(!pSource->CheckSecondPassword())
		return false;

	if(pItem->IsEudemon())
	{
		CEudemon* pEudemon = pSource->QueryEudemonByItemID(pItem->GetID());
		if(!pEudemon)
			return false;
		if(!pEudemon->IsHaveOperatorAble(2))
			return false;
		if(!bFree)
		{
			if(pEudemon->GetStarLevel() >= 20 && pTarget->GetLev() < 70)
				return false;
			if((pEudemon->GetInt(EUD_RELATIONSHIP) >> 3) & 1)
				return false;
			if(pEudemon->IsOwnerTopEudemon())
				return false;
		}
		pSource->CallBackEudemon(pItem->GetID(), 1);
		pSource->RefreshEudemon(pItem->GetID());
	}

	if(!This()->m_pUser1->AddItem(pItem, This()->m_setItem2.size()+1, This()->m_nAllWeight2 + pItem->GetWeight()))
		return false;

	CEudemon* pEudemon = pSource->QueryEudemonByItemID(pItem->GetID());
	if(pEudemon)
	{
		pEudemon->SendAllAttrib(pTarget, 4, false);
		pEudemon->SendChartInfo(pTarget, false);
	}

	This()->m_nAllWeight2	+= pItem->GetWeight();
	This()->m_setItem2.push_back(pItem->GetID());
	pItem->m_bPart59	= 1;
	return true;
}

int CSquareDeal::XSquareDeal2::AddMoney(int nMoney)
{
	ASSERT(nMoney >= 0);
	CHECKF(This()->m_nMoney2 >= 0);

	CUser* pSource = This()->m_pUser2->QueryUser();
	CUser* pTarget = This()->m_pUser1->QueryUser();
	CHECKF(pSource && pTarget);

	if(nMoney <= 0)
		return This()->m_nMoney2;

	if(This()->m_nMoney2 + nMoney > pSource->GetMoney())
		return This()->m_nMoney2;

	if(nMoney > MAX_SQUAREDEALMONEY - This()->m_nMoney2)
		return This()->m_nMoney2;

	if(!This()->m_pUser1->AddMoney(This()->m_nMoney2 + nMoney))
	{
		CMsgTrade	msg;
		if(msg.Create(15, 0))
			pSource->SendMsg(&msg);
		if(msg.Create(16, 0))
			pTarget->SendMsg(&msg);
		return This()->m_nMoney2;
	}
	This()->m_nMoney2	+= nMoney;
	return This()->m_nMoney2;
}

int CSquareDeal::XSquareDeal2::AddEmoney(int nEmoney)
{
	if(This()->m_nEmoney2 != 0)
	{
		ASSERT(!"XSquareDeal2::Repeat add emoney.");
		return 0;
	}

	if(This()->m_bClickOK2)
		return 0;

	ASSERT(nEmoney >= 0);
	if(nEmoney <= 0)
		return This()->m_nEmoney2;

	CUser* pSource = This()->m_pUser2->QueryUser();
	CUser* pTarget = This()->m_pUser1->QueryUser();
	CHECKF(pSource && pTarget);

	if(!pSource->CheckSecondPassword())
		return This()->m_nEmoney2;

	if(This()->m_nEmoney2 + nEmoney > pSource->GetEmoney())
		return This()->m_nEmoney2;
	if(This()->m_nEmoney2 + nEmoney > MAX_SQUAREDEALEMONEY)
		return This()->m_nEmoney2;

	if(!This()->m_pUser1->AddEmoney(This()->m_nEmoney2 + nEmoney))
		return This()->m_nEmoney2;
	This()->m_nEmoney2	+= nEmoney;
	return This()->m_nEmoney2;
}

bool CSquareDeal::XSquareDeal2::ClickOK()
{
	This()->m_bClickOK2		= true;
	This()->m_pUser1->ClickOK();

	if(This()->m_bClickOK1 == true)
	{
		return !This()->TradeOK();
	}

	return false;
}

CUser* CSquareDeal::XSquareDeal2::GetTarget()
{
	return This()->m_pUser1->QueryUser();
}
