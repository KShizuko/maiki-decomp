#include "LostItemMgr.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Item.h"
#include "LeaveWord.h"
#include "G_Common.h"
#include "Auction.h"
#include <vector>
struct COwnedItem { CItem* m_p; COwnedItem(CItem* p) : m_p(p) {} ~COwnedItem() { if(m_p) m_p->ReleaseByOwner(); } };	char	szGmPwTable[]	= "cq_gmpw";
#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }

CLostItemMgr::CLostItemMgr()
{
	m_tTimer.Startup(60);
}

CLostItemMgr::~CLostItemMgr()
{
	ReleaseGmPw();
}

bool CLostItemMgr::Create()
{
	return true;
}

void CLostItemMgr::ReleaseGmPw()
{
	for(GMPW_MAP::iterator it = m_mapGmPw.begin(); it != m_mapGmPw.end(); it++)
	{
		CGmPwData* pData = it->second;
		SAFE_RELEASEBYOWNER(pData);
	}
	m_mapGmPw.clear();
}

void CLostItemMgr::CheckTimeOut()
{
	std::vector<OBJID>	setID;
	for(OPERATE_MAP::iterator it = m_mapOperate.begin(); it != m_mapOperate.end(); it++)
	{
		if(it->second + 900 > ::TimeGet(TIME_SECOND))
			continue;
		setID.push_back(it->first);
	}

	for(int i = 0; i < setID.size(); i++)
	{
		CUser* pUser = UserManager()->GetUser(setID[i]);
		if(pUser)
		{
			CMsgName	msg;
			IF_OK(msg.CreateHead(NAMEACT_GIVE_BACK_OPERATE_TIMEOVER, 0))
				pUser->SendMsg(&msg);
		}
		m_mapOperate.erase(setID[i]);
	}
}

void CLostItemMgr::OnTimer()
{
	if(m_tTimer.ToNextTime())
		CheckTimeOut();
}

void CLostItemMgr::RequestPwd(CUser* pUser)
{
	CHECK(pUser && pUser->IsGM());
	OPERATE_MAP::iterator it = m_mapPwdCheck.find(pUser->GetAccountID());
	if(it != m_mapPwdCheck.end() && it->second + 600 > ::TimeGet(TIME_SECOND))
		return;
	LoadGmPw(pUser);
	SendPwdMsg(pUser);
}

bool CLostItemMgr::LoadGmPw(CUser* pUser)
{

	CHECKF(pUser);
	if(!pUser->IsGM())
		return false;
	OBJID idAccount = pUser->GetAccountID();
	char szSQL[1024];
	sprintf(szSQL, "SELECT id, gm_account, gm_password, time_stamp, case_num FROM %s WHERE gm_account=%u LIMIT 1", "cq_gmpw", idAccount);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes || pRes->RecordCount() == 0)
		return false;
	GMPW_MAP::iterator it = m_mapGmPw.find(idAccount);
	if(it == m_mapGmPw.end())
	{
		CGmPwData* pData = CGmPwData::CreateNew();
		IF_OK(pData && pData->Create(pRes))
		{
			m_mapGmPw[idAccount] = pData;
			return true;
		}
		return false;
	}
	else
	{	CGmPwData* pData = it->second;
		IF_OK(pData)
		{
			pData->SetStr(GMPWDATA_PASSWORD, pRes->GetStr(GMPWDATA_PASSWORD), _MAX_NAMESIZE);
			pData->SetInt(GMPWDATA_TIMESTAMP, pRes->GetInt(GMPWDATA_TIMESTAMP));
			pData->SetInt(GMPWDATA_CASENUM, pRes->GetInt(GMPWDATA_CASENUM));
			return true;
		}
	}
	return false;
}

void CLostItemMgr::SendPwdMsg(CUser* pUser)
{
	CHECK(pUser);
	CHECK(pUser->IsGM());
	CMsgName	msg;

	IF_OK(msg.CreateHead(NAMEACT_GIVE_BACK_PWD, 0))
		pUser->SendMsg(&msg);
}

bool CLostItemMgr::CheckPwd(CUser* pUser, LPCTSTR lpcszPwd)
{
	CHECKF(pUser);
	CHECKF(lpcszPwd && strlen(lpcszPwd)>0);
	CHECKF(pUser->IsGM());
	OBJID idAccount = pUser->GetAccountID();
	GMPW_MAP::iterator it = m_mapGmPw.find(idAccount);
	if(it == m_mapGmPw.end())
	{
		pUser->SendSysMsg("This GM account has no temporary password.");
		return false;
	}
	CGmPwData* pData = it->second;
	IF_NOT(pData)
		return false;
	if(::TimeGet(TIME_MINUTE, -3600) > (DWORD)pData->GetInt(GMPWDATA_TIMESTAMP))
	{
		pUser->SendSysMsg("The temporary password has expired. Please apply for a new one.");
		return false;
	}
	if(strcmp(pData->GetStr(GMPWDATA_PASSWORD), lpcszPwd) != 0)
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_GIVE_BACK_PWD_FAIL, 0))
			pUser->SendMsg(&msg);
		pUser->SendSysMsg("Wrong password.");
		return false;
	}
	m_mapOperate[pUser->GetID()] = ::TimeGet(TIME_SECOND);
	m_mapPwdCheck[idAccount] = ::TimeGet(TIME_SECOND);
	CMsgName	msg;
	IF_OK(msg.CreateHead(NAMEACT_GIVE_BACK_PWD_OK, 0))
		pUser->SendMsg(&msg);
	return true;
}

bool CLostItemMgr::GiveBack(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pUser);
	CHECKF(pInfo);
	bool bSucc = DoGiveBack(pUser, pInfo);
	CMsgName	msg;
	IF_OK(msg.CreateHead((bSucc ? NAMEACT_GIVE_BACK_OPERATE_OK:NAMEACT_GIVE_BACK_OPERATE_FAIL), pInfo->idCN))
		pUser->SendMsg(&msg);
	return bSucc;
}

bool CLostItemMgr::DoGiveBack(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pUser);
	CHECKF(pInfo);
	CHECKF(pInfo->idCN != ID_NONE && pInfo->idFrom != ID_NONE && pInfo->idTarget != ID_NONE && pInfo->nData != 0);

	IF_NOT(pUser->IsGM())
	{
		pUser->SendSysMsg("This operation needs the special client.");
		return false;
	}
	GMPW_MAP::iterator it = m_mapGmPw.find(pUser->GetAccountID());
	if(it == m_mapGmPw.end())
	{
		pUser->SendSysMsg("This GM account has no temporary password.");
		return false;
	}
	CGmPwData* pData = it->second;
	IF_NOT(pData)
		return false;
	if(::TimeGet(TIME_MINUTE, -3600) > (DWORD)pData->GetInt(GMPWDATA_TIMESTAMP))
	{
		pUser->SendSysMsg("The temporary password has expired. Please apply for a new one.");
		return false;
	}
	if(m_mapOperate.find(pUser->GetID()) == m_mapOperate.end())
	{
		pUser->SendSysMsg("The operation timed out. Please enter the password again.");
		return false;
	}
	m_mapOperate[pUser->GetID()] = ::TimeGet(TIME_SECOND);
	switch(pInfo->usType)
	{
	case GIVEBACK_TYPE_ITEM:		return GiveBackItem(pUser, pInfo);
	case GIVEBACK_TYPE_EUDEMON:		return GiveBackEudemon(pUser, pInfo);
	case GIVEBACK_TYPE_EMONEY:		return GiveBackEmoney(pUser, pInfo);
	case GIVEBACK_TYPE_MONEY:		return GiveBackMoney(pUser, pInfo);
	}
	return false;
}

bool CLostItemMgr::GiveBackItem(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(pInfo->usType == GIVEBACK_TYPE_ITEM);
	CHECKF(pUser && pUser->IsGM());
	bool bResult = false;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id=%u AND id=%u LIMIT 1", "cq_item", pInfo->idFrom, pInfo->nData);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes || pRes->RecordCount() == 0)
	{
		pUser->SendSysMsg("The item's current owner is not the owner ID given.");
		return bResult;
	}
	CItem* pItem = CItem::CreateNew();	COwnedItem holder(pItem);
	CHECKF(pItem);

	IF_OK(pItem->CreateByRes(pRes))
	{
		bResult = true;
		CUser* pFrom = UserManager()->GetUser(pInfo->idFrom);
		if(pFrom)
		{
			UserManager()->LoginBan(pFrom->GetAccountID(), 600);
			UserManager()->KickOutSocket(pFrom->GetSocketID(), "Giving back stolen goods (item).");
		}
		EndAuctionItem(pInfo->idFrom, pItem->GetID());
		pItem->SetInt(ITEMDATA_OWNERID, pInfo->idTarget, false);
		pItem->SetInt(ITEMDATA_PLAYERID, pInfo->idTarget, false);
		pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_USERLOSTITEM_STORAGE, false);
		pItem->SetInt(ITEMDATA_PLUNDER, 0, true);
		CUser* pTarget = UserManager()->GetUser(pInfo->idTarget);
		if(pTarget)
		{
			CItemTypeData* pItemType = ItemType()->QueryItemType(pItem->GetInt(ITEMDATA_TYPE));
			IF_OK(pItemType)
				pTarget->SendSysMsg("Congratulations! Your lost %s has been found. Log in again to collect it from the lost-item storage.", pItemType->GetStr(ITEMTYPEDATA_NAME));
		}
		char szWords[1024];
		sprintf(szWords, "%d %u %u", pInfo->usType, pItem->GetInt(ITEMDATA_TYPE), pInfo->idCN);
		LeaveWord()->InsertSysWords("SYSTEM", "", pInfo->idFrom, szWords, 2, pItem->GetID());
		LeaveWord()->InsertSysWords("SYSTEM", pInfo->szTargetName, pInfo->idTarget, szWords, SYSLEAVEWORD_TYPE_GETBACK, pItem->GetID());
		LogGmOpt(pUser, pInfo, pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE));
	}
	return bResult;
}

bool CLostItemMgr::GiveBackEudemon(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(pInfo->usType == GIVEBACK_TYPE_EUDEMON);
	CHECKF(pUser && pUser->IsGM());
	bool bResult = false;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id=%u AND id=%u LIMIT 1", "cq_eudemon", pInfo->idFrom, pInfo->nData);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes || pRes->RecordCount() == 0)
	{
		pUser->SendSysMsg("The item's current owner is not the owner ID given.");
		return bResult;
	}
	CItem* pItem = CItem::CreateNew();	COwnedItem holder(pItem);
	CHECKF(pItem);

	IF_OK(pItem->CreateByEudemonRes(pRes))
	{
		CEudemonData* pData = pItem->QueryEudemonData();
		IF_OK(pData)
		{
			bResult = true;
			CUser* pFrom = UserManager()->GetUser(pInfo->idFrom);
			if(pFrom)
			{
				UserManager()->LoginBan(pFrom->GetAccountID(), 600);
				UserManager()->KickOutSocket(pFrom->GetSocketID(), "Giving back stolen goods (eudemon).");
			}
			EndAuctionItem(pInfo->idFrom, pInfo->nData);
			ReleaseNpcEudemon(pInfo->idFrom);
			int nRelationShip = pData->GetInt(EUDEMONDATA_RELATIONSHIP) & 0xFFFF8007;
			pData->SetInt(EUDEMONDATA_OWNERID, pInfo->idTarget);
			pData->SetInt(EUDEMONDATA_PLAYERID, pInfo->idTarget);
			pData->SetInt(EUDEMONDATA_POSITION, ITEMPOSITION_USERLOSTITEM_STORAGE);
			pData->SetInt(EUDEMONDATA_PLUNDER, 0);
			pData->SetInt(EUDEMONDATA_RELATIONSHIP, nRelationShip);
			pData->SetInt(EUDEMONDATA_CONTRACT_TIME, 0);
			pData->SetInt(EUDEMONDATA_SYNDICATE_ID, 0);
			pData->Update();
			CUser* pTarget = UserManager()->GetUser(pInfo->idTarget);
			if(pTarget)
			{
				CItemTypeData* pItemType = ItemType()->QueryItemType(pData->GetInt(EUDEMONDATA_ITEM_TYPE));
				IF_OK(pItemType)
					pTarget->SendSysMsg("Congratulations! Your lost %s has been found. Log in again to collect it from the lost-item storage.", pItemType->GetStr(ITEMTYPEDATA_NAME));
			}
			char szWords[1024];
			sprintf(szWords, "%d %u %u", pInfo->usType, pData->GetInt(EUDEMONDATA_ITEM_TYPE), pInfo->idCN);
			LeaveWord()->InsertSysWords("SYSTEM", "", pInfo->idFrom, szWords, 2, pItem->GetID());
			LeaveWord()->InsertSysWords("SYSTEM", pInfo->szTargetName, pInfo->idTarget, szWords, SYSLEAVEWORD_TYPE_GETBACK, pItem->GetID());
			LogGmOpt(pUser, pInfo, pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE));
		}
	}
	return bResult;
}

bool CLostItemMgr::GiveBackEmoney(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(pInfo->usType == GIVEBACK_TYPE_EMONEY);
	CHECKF(pUser && pUser->IsGM());
	bool bResult = false;
	char szSQL[1024];
	sprintf(szSQL, "SELECT id,account_id,emoney,chk_sum FROM %s WHERE id=%u LIMIT 1", "cq_user", pInfo->idFrom);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes || pRes->RecordCount() == 0)
	{
		pUser->SendSysMsg("The current owner (ID: %u) no longer exists.", pInfo->idFrom);
		return bResult;
	}
	DWORD dwEmoney = pRes->LoadUInt("emoney");
	DWORD dwEmoney2 = pRes->LoadUInt("emoney2");
	pRes->LoadUInt("chk_sum");
	OBJID idAccount = pRes->LoadUInt("account_id");
	if((DWORD)pInfo->nData > dwEmoney)
	{
		pUser->SendSysMsg("The player does not have enough EP.");
		return false;
	}
	CItem* pItem = CItem::CreateNew();	COwnedItem holder(pItem);
	CHECKF(pItem);

	IF_OK(pItem->CreateByType(ITEMTYPE_GIVEBACK_EMONEY, pInfo->idTarget, ITEMPOSITION_USERLOSTITEM_STORAGE))
	{
		bResult = true;
		CUser* pFrom = UserManager()->GetUser(pInfo->idFrom);
		if(pFrom)
		{
			UserManager()->LoginBan(pFrom->GetAccountID(), 600);
			UserManager()->KickOutSocket(pFrom->GetSocketID(), "Giving back stolen goods (EPs).");
		}
		pItem->SetInt(ITEMDATA_DATA, pInfo->nData, true);
		dwEmoney -= pInfo->nData;
		DWORD dwChkSum = ::EmoneyChkSum(idAccount, dwEmoney, dwEmoney2);
		pRes->SetUInt("emoney", dwEmoney);
		pRes->SetUInt("chk_sum", dwChkSum);
		pRes->UpdateRecord(false);
		::EmoneyTraceLog(34, pInfo->idFrom, pInfo->idTarget, pInfo->nData);
		CUser* pTarget = UserManager()->GetUser(pInfo->idTarget);
		if(pTarget)
			pTarget->SendSysMsg("Congratulations! Your lost %u EPs have been found. Log in again to collect them from the lost-item storage.", pInfo->nData);
		char szWords[1024];
		sprintf(szWords, "%d %u %u", pInfo->usType, pInfo->nData, pInfo->idCN);
		LeaveWord()->InsertSysWords("SYSTEM", "", pInfo->idFrom, szWords, 2, pItem->GetID());
		LeaveWord()->InsertSysWords("SYSTEM", pInfo->szTargetName, pInfo->idTarget, szWords, SYSLEAVEWORD_TYPE_GETBACK, pItem->GetID());
		LogGmOpt(pUser, pInfo, pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE));
	}
	return bResult;
}

bool CLostItemMgr::GiveBackMoney(CUser* pUser, GIVEBACK_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(pInfo->usType == GIVEBACK_TYPE_MONEY);
	CHECKF(pUser && pUser->IsGM());
	bool bResult = false;
	char szSQL[1024];
	sprintf(szSQL, "SELECT id,money,money_saved FROM %s WHERE id=%u LIMIT 1", "cq_user", pInfo->idFrom);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes || pRes->RecordCount() == 0)
	{
		pUser->SendSysMsg("The current owner (ID: %u) no longer exists.", pInfo->idFrom);
		return bResult;
	}
	DWORD dwMoney = pRes->LoadUInt("money"), dwData = pInfo->nData;
	__int64 i64Saved = pRes->LoadInt64("money_saved");
	if(dwData > (unsigned __int64)(dwMoney + i64Saved))
	{
		pUser->SendSysMsg("The player does not have enough gold.");
		return false;
	}
	CItem* pItem = CItem::CreateNew();	COwnedItem holder(pItem);
	CHECKF(pItem);

	IF_OK(pItem->CreateByType(ITEMTYPE_GIVEBACK_MONEY, pInfo->idTarget, ITEMPOSITION_USERLOSTITEM_STORAGE))
	{
		bResult = true;
		CUser* pFrom = UserManager()->GetUser(pInfo->idFrom);
		if(pFrom)
		{
			UserManager()->LoginBan(pFrom->GetAccountID(), 600);
			UserManager()->KickOutSocket(pFrom->GetSocketID(), "Giving back stolen goods (gold).");
		}
		pItem->SetInt(ITEMDATA_DATA, pInfo->nData, true);
		if(dwMoney < dwData)
			i64Saved -= dwData - dwMoney;
		pRes->SetUInt("money", dwMoney - __min(dwData, dwMoney));
		pRes->SetInt64("money_saved", i64Saved);
		pRes->UpdateRecord(false);
		CUser* pTarget = UserManager()->GetUser(pInfo->idTarget);
		if(pTarget)
			pTarget->SendSysMsg("Congratulations! Your lost %u gold has been found. Log in again to collect it from the lost-item storage.", pInfo->nData);
		char szWords[1024];
		sprintf(szWords, "%d %u %u", pInfo->usType, pInfo->nData, pInfo->idCN);
		LeaveWord()->InsertSysWords("SYSTEM", "", pInfo->idFrom, szWords, 2, pItem->GetID());
		LeaveWord()->InsertSysWords("SYSTEM", pInfo->szTargetName, pInfo->idTarget, szWords, SYSLEAVEWORD_TYPE_GETBACK, pItem->GetID());
		LogGmOpt(pUser, pInfo, pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE));
	}
	return bResult;
}

void CLostItemMgr::EndAuctionItem(OBJID idUser, OBJID idItem)
{
	CHECK(idUser && idItem);
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(1900);

	CHECK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)));
	if(pNpc->IsAuctionNpc())
	{
		IAuction* pAuction = pNpc->QueryAuction();
		if(pAuction)
			pAuction->EndAuction(idUser, idItem);
	}
}

void CLostItemMgr::ReleaseNpcEudemon(OBJID idUser)
{
	CHECK(idUser);
	for(CRoleSet::Iter it = RoleManager()->QuerySet()->Begin(); it != RoleManager()->QuerySet()->End(); it++)
	{
		CNpc* pNpc = NULL;
		IRole* pRole = RoleManager()->QuerySet()->GetObjByIter(it);
		if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			pNpc->ClearUserStorage(idUser);
	}
}

void CLostItemMgr::LogGmOpt(CUser* pGm, GIVEBACK_INFO* pInfo, OBJID idItem, OBJID idType)
{
	CHECK(pGm);
	CHECK(pInfo);
	int nCaseNum = 0;
	GMPW_MAP::iterator it = m_mapGmPw.find(pGm->GetAccountID());
	if(it != m_mapGmPw.end())
	{
		CGmPwData* pData = it->second;
		IF_OK(pData)
			nCaseNum = pData->GetInt(GMPWDATA_CASENUM);
	}
	switch(pInfo->usType)
	{
	case GIVEBACK_TYPE_ITEM:
	case GIVEBACK_TYPE_EUDEMON:
		::MyLogSave("gmlog/GiveBack_Opt_GM", "CN[%u]: GM[id=%u, name=%s], optType[%d], Item[id=%u, type=%u], from_id[%u], target_id[%u], case_num[%u], Time[%u]",
				pInfo->idCN, pGm->GetID(), pGm->GetName(), pInfo->usType, idItem, idType, pInfo->idFrom, pInfo->idTarget, nCaseNum, ::TimeGet(TIME_MINUTE));
		break;
	case GIVEBACK_TYPE_EMONEY:
		::MyLogSave("gmlog/GiveBack_Opt_GM", "CN[%u]: GM[id=%u, name=%s], optType[%d], Item[id=%u, type=%u], Emoney[%u], from_id[%u], target_id[%u], case_num[%u], Time[%u]",
				pInfo->idCN, pGm->GetID(), pGm->GetName(), pInfo->usType, idItem, idType, pInfo->nData, pInfo->idFrom, pInfo->idTarget, nCaseNum, ::TimeGet(TIME_MINUTE));
		break;
	case GIVEBACK_TYPE_MONEY:
		::MyLogSave("gmlog/GiveBack_Opt_GM", "CN[%u]: GM[id=%u, name=%s], optType[%d], Item[id=%u, type=%u], Money[%u], from_id[%u], target_id[%u], case_num[%u], Time[%u]",
				pInfo->idCN, pGm->GetID(), pGm->GetName(), pInfo->usType, idItem, idType, pInfo->nData, pInfo->idFrom, pInfo->idTarget, nCaseNum, ::TimeGet(TIME_MINUTE));
		break;
	}
}

void CLostItemMgr::LogUserOpt(CUser* pUser, CItem* pItem)
{
	CHECK(pUser);
	CHECK(pItem);

	int nOptType = GIVEBACK_TYPE_ITEM;
	if(pItem->IsEudemon() || pItem->IsEudemonEgg())
		nOptType = GIVEBACK_TYPE_EUDEMON;
	else if(pItem->GetInt(ITEMDATA_TYPE) == ITEMTYPE_GIVEBACK_EMONEY)
		nOptType = GIVEBACK_TYPE_EMONEY;
	else if(pItem->GetInt(ITEMDATA_TYPE) == ITEMTYPE_GIVEBACK_MONEY)
		nOptType = GIVEBACK_TYPE_MONEY;

	switch(nOptType)
	{
	case GIVEBACK_TYPE_ITEM:
	case GIVEBACK_TYPE_EUDEMON:
		::MyLogSave("gmlog/GiveBack_Opt_USER", "optType[%d], User[id=%u, name=%s], Item[id=%u, type=%u], Time[%u]",
				nOptType, pUser->GetID(), pUser->GetName(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), ::TimeGet(TIME_MINUTE));
		break;
	case GIVEBACK_TYPE_EMONEY:
		::MyLogSave("gmlog/GiveBack_Opt_USER", "optType[%d], User[id=%u, name=%s], Item[id=%u, type=%u], Emoney[%u], Time[%u]",
				nOptType, pUser->GetID(), pUser->GetName(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_DATA), ::TimeGet(TIME_MINUTE));
		break;
	case GIVEBACK_TYPE_MONEY:
		::MyLogSave("gmlog/GiveBack_Opt_USER", "optType[%d], User[id=%u, name=%s], Item[id=%u, type=%u], Money[%u], Time[%u]",
				nOptType, pUser->GetID(), pUser->GetName(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_DATA), ::TimeGet(TIME_MINUTE));
		break;
	}
}
