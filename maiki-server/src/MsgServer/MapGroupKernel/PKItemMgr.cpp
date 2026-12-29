#include "PKItemMgr.h"
#include "MapGroup.h"
#include "GameConfig.h"
#include "PKItemData.h"
#include "RoleManager.h"
#include "User.h"
#include "Npc.h"
#include "BaseFunc.h"
#include "UserManager.h"
#include "UserPackage.h"
#include "MsgUserAttrib.h"
#include "MsgPKItem.h"
#include "MsgName.h"
const int	PKITEM_BONUS_PRIZED = -10, PKITEM_BONUS_TIMEOUT = -1, PKITEM_PAGE_MAX = 12;
const OBJID	PKITEM_NPC_CONFIG		= 8021;
const int	PKITEM_REDEEM_DAYS		= 7;

CPKItemMgr::CPKItemMgr()
{
	m_pNpc	= NULL;
}
CPKItemMgr::~CPKItemMgr()
{
}
bool CPKItemMgr::Create()
{
	CConfigData* pConfig = ConfigSet()->QueryConfig(PKITEM_NPC_CONFIG);
	if(pConfig)
	{
		OBJID idNpc = pConfig->GetInt(CONFIGDATA_DATA1);
		if(idNpc)
		{
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			if(pRole)
				pRole->QueryObj(OBJ_NPC, IPP_OF(m_pNpc));
		}
	}
	return true;
}
void CPKItemMgr::NotifyLogin(CUser* pUser)
{
	if(!pUser)
		return;

	bool	bTarget	= false;
	bool	bHunter	= false;
	bool	bAward	= false;
	for(int i = 0; i < PkItemDataSet()->GetAmount(); i++)
	{
		CPkItemData* pData = PkItemDataSet()->GetDataByIndex(i);
		if(!pData)
			continue;

		if(GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) <= PKITEM_REDEEM_DAYS)
		{
			if(pData->GetInt(PKITEMDATA_TARGET_ID) == pUser->GetID() && pData->GetInt(PKITEMDATA_BONUS) == 0)
				bTarget	= true;
			if(pData->GetInt(PKITEMDATA_HUNTER_ID) == pUser->GetID() && pData->GetInt(PKITEMDATA_BONUS) > 0)
				bHunter	= true;
		}
		else
		{
			if(pData->GetInt(PKITEMDATA_HUNTER_ID) == pUser->GetID()
					&& pData->GetInt(PKITEMDATA_BONUS) >= -1 && pData->GetInt(PKITEMDATA_BONUS) <= 0)
				bAward	= true;
		}
	}

	if(bTarget)
		pUser->SendSysMsg("Some of your equipment has been seized. Redeem it soon, before it expires and can no longer be redeemed.");
	if(bHunter)
		pUser->SendSysMsg("You are rewarded for helping the authorities seize a criminal's equipment. Please collect it at %s(%d,%d).", m_pNpc->GetName(), m_pNpc->GetPosX(), m_pNpc->GetPosY());
	if(bAward)
		pUser->SendSysMsg("You helped the authorities seize a criminal's equipment; as the criminal has vanished, it is awarded to you. Please collect it at %s(%d,%d).", m_pNpc->GetName(), m_pNpc->GetPosX(), m_pNpc->GetPosY());
}
bool CPKItemMgr::Redeem(CUser* pUser, OBJID id)
{
	if(!pUser)
		return false;
	CPkItemData* pData = PkItemDataSet()->QueryData(id);
	if(!pData)
		return false;

	if(GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) > PKITEM_REDEEM_DAYS)
		return false;
	if(pUser->GetID() != pData->GetInt(PKITEMDATA_TARGET_ID))
		return false;
	if(pData->GetInt(PKITEMDATA_BONUS) == PKITEM_BONUS_PRIZED)
		return false;
	OBJID	idItem	= pData->GetInt(PKITEMDATA_ITEM_ID);
	if(!idItem)
		return false;
	OBJID	idHunter = pData->GetInt(PKITEMDATA_HUNTER_ID);
	char	szHunter[_MAX_NAMESIZE] = "";
	SafeCopy(szHunter, pData->GetStr(PKITEMDATA_HUNTER_NAME), _MAX_NAMESIZE);
	CItem* pItem = PKItemDataDetail()->GetItem(idItem);
	if(!pItem)
		return false;

	if(pUser->QueryPackage()->IsPackFull(ITEMPOSITION_BACKPACK))
	{
		pUser->SendSysMsg("Your inventory is full. Please make some room in it and come back.");
		return false;
	}
	int		nEMoeny	= GetRedeemEMoney(pItem);
	if(nEMoeny <= 0 || pUser->GetEmoney() < (DWORD)nEMoeny)
		return false;
	IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * nEMoeny, SYNCHRO_TRUE))
	{
		::EmoneyTraceLog(42, pUser->GetID(), pItem->GetID(), nEMoeny);
		::EmoneyCostLog(33, pUser->GetID(), nEMoeny, pItem->GetID(), 0, 0, 0, 0, 0, 0);
		if(pData->GetInt(PKITEMDATA_HUNTER_ID) == ID_NONE)
			PkItemDataSet()->DeleteData(pData->GetInt(PKITEMDATA_ID_));
		else
		{
			pData->SetInt(PKITEMDATA_BONUS, nEMoeny);
			pData->Update();
		}

		CItem* pPopItem = PKItemDataDetail()->PopItem(idItem);
		if(!pPopItem)
			return false;
		pUser->AddItem(pPopItem, SYNCHRO_TRUE, true, 0);

		CUser* pHunter = UserManager()->GetUser(idHunter);
		if(pHunter && m_pNpc)
			pHunter->SendSysMsg("You are rewarded for helping the authorities seize a criminal's equipment. Please collect it at %s(%d,%d).",
					m_pNpc->GetName(), m_pNpc->GetPosX(), m_pNpc->GetPosY());

		char	szMsg[1024];
		sprintf(szMsg, "The criminal %s has redeemed the seized equipment. The ransom of %d EPs goes to %s, who helped to seize it.",
				pUser->GetName(), nEMoeny, szHunter);
		UserManager()->BroadcastMsg(szMsg);

		CMsgPKItem	msgSucc;
		IF_OK(msgSucc.Create(MSG_PK_ITEM_TYPE_REDEEM, pUser->GetID(), idItem))
			pUser->SendMsg(&msgSucc);
		::MyLogSave("gmlog/PKItemRedeem", "%s[%u] redeem item:[id=%u,type=%u,addition_level=%d,gem1=%d,gem2=%d]----%u", pUser->GetName(), pUser->GetID(),
					pPopItem->GetID(), pPopItem->GetInt(ITEMDATA_TYPE), pPopItem->GetInt(ITEMDATA_ADDITION), pPopItem->GetInt(ITEMDATA_GEM1), pPopItem->GetInt(ITEMDATA_GEM2), TimeGet(TIME_MINUTE));
		return true;
	}
	return false;
}
bool CPKItemMgr::Prize(CUser* pUser, OBJID id)
{
	if(!pUser)
		return false;
	CPkItemData* pData = PkItemDataSet()->QueryData(id);
	if(!pData)
		return false;
	OBJID	idItem	= pData->GetInt(PKITEMDATA_ITEM_ID);
	if(!idItem)
		return false;
	if(pData->GetInt(PKITEMDATA_HUNTER_ID) != pUser->GetID())
		return false;

	int		nBonus	= pData->GetInt(PKITEMDATA_BONUS);
	int		nGetFlag;
	if(nBonus > 0)
	{
		nGetFlag	= 0;
		IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, nBonus, SYNCHRO_TRUE))
		{
			::EmoneyTraceLog(43, pUser->GetID(), idItem, nBonus);
			::EmoneyCostLog(34, pUser->GetID(), nBonus, idItem, 0, 0, 0, 0, 0, 0);

			char	szMsg[1024];
			sprintf(szMsg, "%s helped to seize the equipment of the criminal %s and receives the ransom of %d EPs.",
					pUser->GetName(), pData->GetStr(PKITEMDATA_TARGET_NAME), nBonus);
			UserManager()->BroadcastMsg(szMsg);
			PkItemDataSet()->DeleteData(pData->GetInt(PKITEMDATA_ID_));
		}
		else
			return false;
	}
	else
	{
		nGetFlag	= 1;
		if(pUser->QueryPackage()->IsPackFull(ITEMPOSITION_BACKPACK))
			return false;
		if(!(GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) > PKITEM_REDEEM_DAYS))
			return false;
		CItem* pItem = PKItemDataDetail()->GetItem(idItem);
		if(!pItem)
			return false;
		if(!pItem->IsExchangeEnable() || pItem->TestStatus(3))
			return false;
		CItem* pPopItem = PKItemDataDetail()->PopItem(idItem);
		if(!pPopItem)
			return false;
		pUser->AddItem(pPopItem, SYNCHRO_TRUE, true, 0);
		::MyLogSave("gmlog/PKItemPrize", "PK item hunter=%s[%u] draw target=%s[%u] item:[id=%u,type=%u,addition_level=%d,gem1=%d,gem2=%d]----%u", pUser->GetName(), pUser->GetID(),
					pData->GetStr(PKITEMDATA_TARGET_NAME), pData->GetInt(PKITEMDATA_TARGET_ID),
					pPopItem->GetID(), pPopItem->GetInt(ITEMDATA_TYPE), pPopItem->GetInt(ITEMDATA_ADDITION), pPopItem->GetInt(ITEMDATA_GEM1), pPopItem->GetInt(ITEMDATA_GEM2), TimeGet(TIME_MINUTE));

		char	szMsg[1024];
		sprintf(szMsg, "%s helped to seize the equipment of the criminal %s and receives %s as a reward.",
				pUser->GetName(), pData->GetStr(PKITEMDATA_TARGET_NAME), pPopItem->GetStr(ITEMDATA_NAME));
		UserManager()->BroadcastMsg(szMsg);

		if(nBonus == 0)
		{
			pData->SetInt(PKITEMDATA_BONUS, PKITEM_BONUS_PRIZED);
			pData->Update();
		}
		else if(nBonus == PKITEM_BONUS_TIMEOUT)
			PkItemDataSet()->DeleteData(pData->GetInt(PKITEMDATA_ID_));
	}

	CMsgPKItem	msgSucc;
	IF_OK(msgSucc.Create(MSG_PK_ITEM_TYPE_PRIZE, nGetFlag, idItem))
		pUser->SendMsg(&msgSucc);
	return true;
}
void CPKItemMgr::QuerySize(CUser* pUser, DWORD dwData)
{
	if(!pUser)
		return;

	int		nBurke		= 0;
	int		nGuerdon	= 0;
	for(int i = 0; i < PkItemDataSet()->GetAmount(); i++)
	{
		CPkItemData* pData = PkItemDataSet()->GetDataByIndex(i);
		if(!pData)
			continue;

		int		nBonus	= pData->GetInt(PKITEMDATA_BONUS);
		if(pData->GetInt(PKITEMDATA_HUNTER_ID) == pUser->GetID() && nBonus > PKITEM_BONUS_PRIZED)
		{
			if(nBonus <= 0)
			{
				CItem* pItem = PKItemDataDetail()->GetItem(pData->GetInt(PKITEMDATA_ITEM_ID));
				if(pItem && GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) > PKITEM_REDEEM_DAYS
						&& (!pItem->IsExchangeEnable() || pItem->TestStatus(3)))
					continue;
			}
			nGuerdon++;
		}
		if(pData->GetInt(PKITEMDATA_TARGET_ID) == pUser->GetID() && (nBonus == 0 || nBonus == PKITEM_BONUS_PRIZED))
			nBurke++;
	}

	CMsgPKItem	msgSize;
	IF_OK(msgSize.Create(MSG_PK_ITEM_TYPE_QUERY_SIZE, nBurke, nGuerdon, dwData))
		pUser->SendMsg(&msgSize);
}
void CPKItemMgr::QueryItemList(CUser* pUser, int nPage, int nPageSize, bool bIsEx)
{
	if(!pUser || nPage <= 0 || nPageSize < 0)
		return;

	if(nPageSize >= PKITEM_PAGE_MAX)
		nPageSize	= PKITEM_PAGE_MAX;
	int		nBegin	= (nPage-1) * nPageSize;
	int		nEnd	= nPage * nPageSize;
	int		nIndex	= 0;
	int		nItemInc = 0,	nEMoneyInc = 0;
	int		nMsgType		= bIsEx ? MSG_PK_ITEM_TYPE_QUERY_ITEM_EX : MSG_PK_ITEM_TYPE_QUERY_ITEM;
	int		nMsgEMoneyType	= bIsEx ? NAMEACT_PK_ITEM_EMONEY_EX : NAMEACT_PK_ITEM_EMONEY;
	PKITEM_MSG_INFO	buf[6], bufex[6];

	CMsgName	msgEMoney;
	IF_NOT(msgEMoney.CreateHead(nMsgEMoneyType, 0))
		return;
	for(int i = PkItemDataSet()->GetAmount()-1; i >= 0; i--)
	{
		CPkItemData* pData = PkItemDataSet()->GetDataByIndex(i);
		if(!pData)
			continue;
		int		nBonus	= pData->GetInt(PKITEMDATA_BONUS);
		if(pData->GetInt(PKITEMDATA_HUNTER_ID) != pUser->GetID())
			continue;

		if(nBonus > 0)
		{
			if(nIndex >= nBegin && nIndex < nEnd)
			{
				char	szBuf[1024];
				sprintf(szBuf, "%u %s %d %d %u %u", pData->GetInt(PKITEMDATA_TARGET_ID), pData->GetStr(PKITEMDATA_TARGET_NAME), nBonus,
						GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)), pData->GetInt(PKITEMDATA_ITEM_ID), pData->GetInt(PKITEMDATA_ID_));
				IF_NOT(msgEMoney.AppendStr(szBuf))
					return;
				nEMoneyInc++;
			}
			nIndex++;
		}
		else if(nBonus > PKITEM_BONUS_PRIZED)
		{
			CItem* pItem = PKItemDataDetail()->GetItem(pData->GetInt(PKITEMDATA_ITEM_ID));
			if(pItem)
			{
				if(GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) > PKITEM_REDEEM_DAYS
						&& (!pItem->IsExchangeEnable() || pItem->TestStatus(3)))
					continue;
				if(nIndex >= nBegin && nIndex < nEnd)
				{
					int		nEMoney	= GetRedeemEMoney(pItem);
					BuildItemInfo(pData->GetInt(PKITEMDATA_ID_), pItem, nItemInc < 6 ? &buf[nItemInc] : &bufex[nItemInc-6],
							pData->GetInt(PKITEMDATA_TARGET_ID), pData->GetStr(PKITEMDATA_TARGET_NAME),
							GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)), nEMoney, pData->GetInt(PKITEMDATA_BONUS));
					nItemInc++;
				}
				nIndex++;
			}
		}
		if(nIndex >= nEnd)
			break;
	}

	if(nEMoneyInc > 0)
		pUser->SendMsg(&msgEMoney);
	if(nItemInc > 0)
	{
		CMsgPKItem	msgItem;
		int		nFirst	= nItemInc < 6 ? nItemInc : 6;
		IF_OK(msgItem.Create(nMsgType, pUser->GetID(), buf, nFirst, 0))
			pUser->SendMsg(&msgItem);
		if(nItemInc > nFirst)
		{
			IF_OK(msgItem.Create(nMsgType, pUser->GetID(), bufex, nItemInc-nFirst, 0))
				pUser->SendMsg(&msgItem);
		}
	}
}
void CPKItemMgr::QueryDestroyList(CUser* pUser, int nPage, int nPageSize, bool bIsEx)
{
	if(!pUser || nPage <= 0 || nPageSize <= 0)
		return;

	if(nPageSize >= PKITEM_PAGE_MAX)
		nPageSize	= PKITEM_PAGE_MAX;
	int		nBegin	= (nPage-1) * nPageSize;
	int		nEnd	= nPage * nPageSize;
	int		nIndex	= 0;
	int		nItemInc = 0,	nDestroyInc = 0;
	int		nMsgType	= bIsEx ? MSG_PK_ITEM_TYPE_QUERY_DESTROY_EX : MSG_PK_ITEM_TYPE_QUERY_DESTROY;
	PKITEM_MSG_INFO	buf[6], bufex[6];

	CMsgName	msgDestroy;
	IF_NOT(msgDestroy.CreateHead(bIsEx ? NAMEACT_PK_ITEM_DESTORY_ITEM_EX : NAMEACT_PK_ITEM_DESTORY_ITEM, 0))
		return;
	for(int i = PkItemDataSet()->GetAmount()-1; i >= 0; i--)
	{
		CPkItemData* pData = PkItemDataSet()->GetDataByIndex(i);
		if(!pData)
			continue;
		int		nBonus	= pData->GetInt(PKITEMDATA_BONUS);
		if(pData->GetInt(PKITEMDATA_TARGET_ID) != pUser->GetID())
			continue;

		if(nBonus == 0)
		{
			CItem* pItem = PKItemDataDetail()->GetItem(pData->GetInt(PKITEMDATA_ITEM_ID));
			if(pItem)
			{
				if(nIndex >= nBegin && nIndex < nEnd)
				{
					int		nEMoney	= GetRedeemEMoney(pItem);
					BuildItemInfo(pData->GetInt(PKITEMDATA_ID_), pItem, nItemInc < 6 ? &buf[nItemInc] : &bufex[nItemInc-6],
							pData->GetInt(PKITEMDATA_TARGET_ID), pData->GetStr(PKITEMDATA_HUNTER_NAME),
							GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)), nEMoney, pData->GetInt(PKITEMDATA_BONUS));
					nItemInc++;
				}
				nIndex++;
			}
		}
		else if(nBonus == PKITEM_BONUS_PRIZED)
		{
			if(nIndex >= nBegin && nIndex < nEnd)
			{
				char	szDestroy[1024];
				sprintf(szDestroy, "%u %s", pData->GetInt(PKITEMDATA_ID_), pData->GetStr(PKITEMDATA_HUNTER_NAME));
				IF_NOT(msgDestroy.AppendStr(szDestroy))
					return;
				nDestroyInc++;
			}
			nIndex++;
		}
		if(nIndex >= nEnd)
			break;
	}

	if(nItemInc > 0)
	{
		CMsgPKItem	msgItem;
		int		nFirst	= nItemInc < 6 ? nItemInc : 6;
		IF_OK(msgItem.Create(nMsgType, pUser->GetID(), buf, nFirst, 0))
			pUser->SendMsg(&msgItem);
		if(nItemInc > nFirst)
		{
			IF_OK(msgItem.Create(nMsgType, pUser->GetID(), bufex, nItemInc-nFirst, 0))
				pUser->SendMsg(&msgItem);
		}
	}
	if(nDestroyInc > 0)
		pUser->SendMsg(&msgDestroy);
}
bool CPKItemMgr::ProcessTimeOut(OBJID idTarget)
{
	std::vector<OBJID>	setDel;
	for(int i = 0; i < PkItemDataSet()->GetAmount(); i++)
	{
		CPkItemData* pData = PkItemDataSet()->GetDataByIndex(i);
		if(!pData || pData->GetInt(PKITEMDATA_TARGET_ID) != idTarget)
			continue;
		if(GetPassDays(pData->GetInt(PKITEMDATA_MANHUNT_TIME)) <= PKITEM_REDEEM_DAYS)
			continue;

		OBJID	idPkItem = pData->GetInt(PKITEMDATA_ID_);
		OBJID	idItem	= pData->GetInt(PKITEMDATA_ITEM_ID);
		OBJID	idHunter = pData->GetInt(PKITEMDATA_HUNTER_ID);
		int		nBonus	= pData->GetInt(PKITEMDATA_BONUS);
		bool	bBound	= false;
		CItem* pItem = PKItemDataDetail()->GetItem(idItem);
		if(pItem && (!pItem->IsExchangeEnable() || pItem->TestStatus(3)))
			bBound	= true;

		if(idHunter != ID_NONE && nBonus != PKITEM_BONUS_PRIZED)
		{
			if(nBonus == 0 && !bBound)
			{
				pData->SetInt(PKITEMDATA_BONUS, PKITEM_BONUS_TIMEOUT);
				pData->Update();
				continue;
			}
			if((nBonus != 0 && nBonus != PKITEM_BONUS_TIMEOUT) || !bBound)
				continue;
		}

		if(pItem)
			::MyLogSave("gmlog/PKItemTimeOut", "PK item delete target=%s[%u] item:[id=%u,type=%u,addition_level=%d,gem1=%d,gem2=%d]----%u",
						pData->GetStr(PKITEMDATA_HUNTER_NAME), pData->GetInt(PKITEMDATA_HUNTER_ID),
						idItem, pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_ADDITION), pItem->GetInt(ITEMDATA_GEM1), pItem->GetInt(ITEMDATA_GEM2), TimeGet(TIME_MINUTE));
		setDel.push_back(idPkItem);
		PKItemDataDetail()->DelItem(idItem);
	}
	for(UINT j = 0; j < setDel.size(); j++)
		PkItemDataSet()->DeleteData(setDel[j]);
	setDel.clear();
	return true;
}
bool CPKItemMgr::BuildItemInfo(OBJID id, CItem* pItem, PKITEM_MSG_INFO* pInfo, OBJID idBeHunter, LPCTSTR pszBeHunter, int nPassDays, int nEMoney, int nBonus)
{
	CHECKF(pItem && pInfo && pszBeHunter);

	pInfo->id					= id;
	pInfo->idItem				= pItem->GetID();
	pInfo->dwType				= pItem->GetInt(ITEMDATA_TYPE);
	pInfo->usAmount				= pItem->GetInt(ITEMDATA_AMOUNT);
	pInfo->usAmountLimit		= pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
	pInfo->ucIdent				= pItem->GetInt(ITEMDATA_IDENT);
	pInfo->ucGem1				= pItem->GetInt(ITEMDATA_GEM1);
	pInfo->ucGem2				= pItem->GetInt(ITEMDATA_GEM2);
	pInfo->ucMagic1				= pItem->GetInt(ITEMDATA_MAGIC1);
	pInfo->ucMagic2				= pItem->GetInt(ITEMDATA_MAGIC2);
	pInfo->ucMagic3				= pItem->GetInt(ITEMDATA_MAGIC3);
	pInfo->nData				= pItem->GetInt(ITEMDATA_DATA);
	pInfo->dwLocked				= pItem->GetInt(ITEMDATA_LOCKED);
	pInfo->dwWarGhostExp		= pItem->GetInt(ITEMDATA_WARGHOSTEXP);
	pInfo->dwGemAtkType			= pItem->GetInt(ITEMDATA_GEMTYPE);
	pInfo->dwAvailabeTime		= pItem->GetInt(ITEMDATA_AVAILABLETIME);
	pInfo->ucEudemonAttack1		= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK1);
	pInfo->ucEudemonAttack2		= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK2);
	pInfo->ucEudemonAttack3		= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK3);
	pInfo->ucEudemonAttack4		= pItem->GetInt(ITEMDATA_EUDEMON_ATTACK4);
	pInfo->ucSpecialEffect		= pItem->GetInt(ITEMDATA_SPECIAL_EFFECT);
	pInfo->ucMonopoly			= pItem->GetStatus();
	SafeCopy(pInfo->szForgeName, pItem->GetStr(ITEMDATA_FORGENAME), _MAX_NAMESIZE);
	SafeCopy(pInfo->szName, pItem->GetStr(ITEMDATA_NAME), _MAX_NAMESIZE);
	if(pItem->IsNeedIdent())
	{
		pInfo->ucIdent				= _ITEM_STATUS_NOT_IDENT;
		pInfo->dwType				= CItem::HideTypeUnident(pInfo->dwType);
	}
	if(pItem->IsPlunder())
		pInfo->ucIdent				|= 0x40;

	pInfo->idBeHunter			= idBeHunter;
	SafeCopy(pInfo->szBeHunter, pszBeHunter, _MAX_NAMESIZE);
	pInfo->nPassDays			= nPassDays;
	pInfo->nEMoney				= nEMoney;
	pInfo->nBonus				= nBonus;
	return true;
}
int CPKItemMgr::GetRedeemEMoney(CItem* pItem)
{
	if(!pItem)
		return 0;

	int		nValue	= pItem->GetItemValue();
	if(nValue < 100)
		return 10;
	if(nValue < 1000)
		return 50;
	if(nValue < 2000)
		return 100;
	if(nValue < 3000)
		return 200;
	if(nValue < 4000)
		return 300;
	return nValue < 5000 ? 400 : 500;
}
bool CPKItemMgr::IsHunter(OBJID idHunter)
{
	if(!idHunter)
		return false;
	return PkItemDataSet()->IsHunter(idHunter);
}
bool CPKItemMgr::IsTarget(OBJID idTarget)
{
	if(!idTarget)
		return false;
	return PkItemDataSet()->IsTarget(idTarget);
}
int CPKItemMgr::GetPassDays(DWORD dwDate)
{
	return ::DateStampDiff(::TimeGet(TIME_MINUTE, 0)/10000, dwDate);
}
