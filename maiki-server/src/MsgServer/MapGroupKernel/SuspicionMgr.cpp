#include "windows.h"
#include "define.h"
#include "SuspicionMgr.h"
#include "Suspicion.h"
#include "SusPunishTypeSet.h"
#include "I_mydb.h"
#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "GameLogicFunc.h"
#include "AllMsg.h"
extern IIntraMsg*	g_pMapGroupMsg;

char	szGmCheckPunishTable[]	= "cq_gm_checkpunish";
char	szSuspicionLogTable[]	= "cq_suspicion_log";
MYHEAP_IMPLEMENTATION(CSuspicionMgr,s_heap)
CSuspicionMgr::CSuspicionMgr()
{	m_nKickInterval	= 0;	m_nKickStamp	= 0;	}

CSuspicionMgr::~CSuspicionMgr()
{	ClearGmCheck();	}

bool CSuspicionMgr::Create()
{
	std::map<OBJID, CGmCheckPunishData*>	setData;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE type=%d", "cq_gm_checkpunish", 1);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CGmCheckPunishData* pData = CGmCheckPunishData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(pRes))
				return false;

			setData[pData->GetID()] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

void CSuspicionMgr::OnUserLogin(CUser* pUser)
{
	CHECK(pUser);
	CHECK(pUser->QuerySuspicion());

	bool bAdd = false;
	if(IsEmoneySuspect(pUser))
		bAdd = pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), ID_NONE, SUSPICION_EMONEY, 86400, "");

	if(m_mapSuspectIP.find(pUser->GetIPAddress()) != m_mapSuspectIP.end())
	{
		char szMsg[256];
		sprintf(szMsg, "%u,%u", pUser->GetIPAddress(), ::TimeGet(TIME_MINUTE));
		bAdd = pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), pUser->GetIPAddress(), SUSPICION_SUSPECT_IP, 172800, szMsg);
	}

	if(bAdd)
		Punish(pUser->QuerySuspicion());
}

void CSuspicionMgr::AddIpSuspicion(CUser* pUser, DWORD dwData)
{
	CHECK(pUser);
	CHECK(pUser->QuerySuspicion());

	pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), dwData, SUSPICION_IP, 0xFFFFFFFF, "");
}

void CSuspicionMgr::CheckTrade(CUser* pUser1, int nValue1, CUser* pUser2, int nValue2, bool bFlag)
{
	CHECK(pUser1 && pUser2);
	CHECK(pUser1->QuerySuspicion() && pUser2->QuerySuspicion());

	if(nValue1 == nValue2)
		return;

	bool	bPunishGain	= false;
	bool	bPunishGive	= false;
	CUser*	pGain	= (nValue1 > nValue2) ? pUser2 : pUser1;
	CUser*	pGive	= (nValue1 > nValue2) ? pUser1 : pUser2;
	if(!pGive->QuerySuspicion()->HasEvent(SUSPICION_IP, ID_NONE))
		return;

	DWORD dwTime = ::TimeGet(TIME_MINUTE);
	char szMsg[256];
	char szText[256];
	if(pUser1->GetIPAddress() == pUser2->GetIPAddress())
	{
		if(!bFlag)
		{
			sprintf(szMsg, "%d,%u,%u,%u,%u", abs(nValue1 - nValue2), pGive->GetEmoney(), pGive->GetID(), pGive->GetIPAddress(), dwTime);
			bPunishGain = pGain->QuerySuspicion()->AddSuspicion(pGain->GetID(), pGive->GetID(), SUSPICION_TRADE_IP, 172800, szMsg);

			DWORD dwSum = 0;
			if(pGain->QuerySuspicion()->CheckTradeSum(pGive->GetID(), &dwSum))
			{
				sprintf(szText, "%u,%u,%u", dwSum, pGive->GetID(), dwTime);
				bPunishGain |= pGain->QuerySuspicion()->AddSuspicion(pGain->GetID(), pGive->GetID(), SUSPICION_TRADE_SUM, 172800, szText);
			}
		}

		if(pGive->QuerySuspicion()->HasEvent(SUSPICION_TRADE_IP, ID_NONE))
		{
			sprintf(szText, "%d,%u,%u,%u", abs(nValue1 - nValue2), pGive->GetID(), pGive->GetIPAddress(), dwTime);
			bPunishGain |= pGain->QuerySuspicion()->AddSuspicion(pGain->GetID(), pGive->GetID(), SUSPICION_TRADE_GIVER, 172800, szText);
		}
	}

	if(!bFlag && pGain->QuerySuspicion()->HasEvent(SUSPICION_ACTION2, ID_NONE) && pGive->QuerySuspicion()->HasEvent(SUSPICION_EMONEY, ID_NONE))
	{
		sprintf(szText, "%d,%u,%u,%u,%u", abs(nValue1 - nValue2), pGain->GetID(), pGain->GetIPAddress(), pGive->GetIPAddress(), ::TimeGet(TIME_MINUTE));
		bPunishGive = pGive->QuerySuspicion()->AddSuspicion(pGive->GetID(), pGain->GetID(), SUSPICION_TRADE_EMONEY, 86400, szText);
		m_mapSuspectIP[pGive->GetIPAddress()] = pGive->GetIPAddress();
	}

	if(bPunishGain)
		Punish(pGain->QuerySuspicion());
	if(bPunishGive)
		Punish(pGive->QuerySuspicion());
}

void CSuspicionMgr::AddAction2Suspicion(CUser* pUser)
{
	CHECK(pUser);
	if(pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), ID_NONE, SUSPICION_ACTION2, 604800, ""))
		Punish(pUser->QuerySuspicion());
}
void CSuspicionMgr::CheckItemAction109(CUser* pUser, DWORD dwData)
{
	CHECK(pUser);
	CHECK(pUser->QuerySuspicion());

	if(pUser->QuerySuspicion()->HasEvent(SUSPICION_IP, ID_NONE))
	{
		char szMsg[256];
		sprintf(szMsg, "%u,%u,%u", dwData, pUser->GetIPAddress(), ::TimeGet(TIME_MINUTE));
		if(pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), dwData, SUSPICION_ITEM_A, 1296000, szMsg))
			Punish(pUser->QuerySuspicion());
	}
}

void CSuspicionMgr::CheckItemAction121(CUser* pUser, DWORD dwData)
{
	CHECK(pUser);
	CHECK(pUser->QuerySuspicion());

	if(pUser->QuerySuspicion()->HasEvent(SUSPICION_IP, ID_NONE))
	{
		char szMsg[256];
		sprintf(szMsg, "%u,%u,%u", dwData, pUser->GetIPAddress(), ::TimeGet(TIME_MINUTE));
		if(pUser->QuerySuspicion()->AddSuspicion(pUser->GetID(), dwData, SUSPICION_ITEM_B, 1296000, szMsg))
			Punish(pUser->QuerySuspicion());
	}
}

void CSuspicionMgr::CheckPartner(CUser* pUser1, CUser* pUser2)
{
	CHECK(pUser1 && pUser1->QuerySuspicion());
	CHECK(pUser2 && pUser2->QuerySuspicion());

	if(pUser1->GetIPAddress() != pUser2->GetIPAddress())
		return;
	if(!pUser1->QuerySuspicion()->HasEvent(SUSPICION_IP, ID_NONE) && !pUser2->QuerySuspicion()->HasEvent(SUSPICION_IP, ID_NONE))
		return;

	char szMsg[256];
	sprintf(szMsg, "%u,%u,%u", pUser2->GetID(), pUser1->GetIPAddress(), ::TimeGet(TIME_MINUTE));
	bool bPunish = pUser1->QuerySuspicion()->AddSuspicion(pUser1->GetID(), pUser2->GetID(), SUSPICION_PARTNER, 1296000, szMsg);
	sprintf(szMsg, "%u,%u,%u", pUser1->GetID(), pUser2->GetIPAddress(), ::TimeGet(TIME_MINUTE));
	bPunish |= pUser2->QuerySuspicion()->AddSuspicion(pUser2->GetID(), pUser1->GetID(), SUSPICION_PARTNER, 1296000, szMsg);
	if(bPunish)
	{
		Punish(pUser1->QuerySuspicion());
		Punish(pUser2->QuerySuspicion());
	}
}

bool CSuspicionMgr::IsEmoneySuspect(CUser* pUser)
{
	CHECKF(pUser);

	if(pUser->GetEmoney() <= 1000)
		return false;

	int nCardEmoney = pUser->CountUsedCard() * ::GetCard2Emoney() + pUser->CountUsedCard2() * ::GetCardEmoney();
	if(::MulDiv(nCardEmoney, 100, pUser->GetEmoney()) >= 20)
		return false;
	return true;
}

bool CSuspicionMgr::Punish(CSuspicion* pSuspicion)
{
	CHECKF(pSuspicion);

	int nCount = 0;
	CSusPunishSet::SUS_SET	setSus;
	pSuspicion->CollectTypes(setSus);
	CSusPunishData* pPunish = SusPunishSet()->QueryPunish(setSus);
	while(pPunish)
	{
		int nResult = pPunish->GetInt(SUSPUNISHDATA_PUNISH_RESULT);
		SUSPICION_PUNISH_INFO	info;
		memset(&info, 0, sizeof(info));
		info.nPunishResult	= nResult;
		pSuspicion->FillPunishInfo(pPunish, &info);
		if(pPunish->GetInt(SUSPUNISHDATA_TYPE) == 2)
		{
			CPunishTypeData* pPunishType = SusPunishTypeSet()->GetObj(nResult);
			IF_OK(pPunishType)
				pSuspicion->AddPunishStatus(pPunishType->GetInt(PUNISHTYPEDATA_PUNISH_STATUS), pPunishType->GetInt(PUNISHTYPEDATA_TIME)*60, true);

			SaveCheckPunishLog(&info, SYSTEM_NAME);
		}
		else
		{
			SaveCheckPunish(&info, pPunish->GetInt(SUSPUNISHDATA_TYPE));
		}

		DEAD_LOOP_BREAK(nCount, 10)
		setSus.clear();
		pSuspicion->CollectTypes(setSus);
		pPunish = SusPunishSet()->QueryPunish(setSus);
	}

	return true;
}

bool CSuspicionMgr::SaveCheckPunish(SUSPICION_PUNISH_INFO* pInfo, int nType)
{
	CHECKF(pInfo);

	CGmCheckPunishData* pData = CGmCheckPunishData::CreateNew();
	CHECKF(pData);

	IF_NOT(pData->Create( Database(), ID_NONE))
	{
		SAFE_RELEASE(pData);
		return false;
	}

	pData->SetInt(GMCHECKPUNISHDATA_TYPE, nType);
	pData->SetInt(GMCHECKPUNISHDATA_USER_ID, pInfo->idUser);
	pData->SetStr(GMCHECKPUNISHDATA_USER_NAME, pInfo->szName, _MAX_NAMESIZE);
	pData->SetInt(GMCHECKPUNISHDATA_PUNISH_RESULT, pInfo->nPunishResult);
	for(int i = 0; i < SUSPICION_PUNISH_PAIRS; i++)
	{
		pData->SetInt((GMCHECKPUNISHDATA)(GMCHECKPUNISHDATA_SUSPICION1 + i*2), pInfo->setSus[i].usType);
		pData->SetStr((GMCHECKPUNISHDATA)(GMCHECKPUNISHDATA_MSG1 + i*2), pInfo->setSus[i].szMsg, 255);
	}
	if(!pData->InsertRecord())
	{
		SAFE_RELEASE(pData);
		return false;
	}

	m_mapGmCheck[pData->GetID()] = pData;
	return true;
}

void CSuspicionMgr::SaveCheckPunishLog(SUSPICION_PUNISH_INFO* pInfo, LPCTSTR pszCheckerName)
{
	CHECK(pInfo);
	CHECK(pszCheckerName);

	CSuspicionLogData* pData = CSuspicionLogData::CreateNew();
	CHECK(pData);

	IF_NOT(pData->Create( Database(), ID_NONE))
	{
		SAFE_RELEASE(pData);
		return;
	}

	pData->SetInt(SUSPICIONLOGDATA_SERVER_ID, 0);
	pData->SetInt(SUSPICIONLOGDATA_ACCOUNT_ID, pInfo->idAccount);
	pData->SetInt(SUSPICIONLOGDATA_USER_ID, pInfo->idUser);
	pData->SetStr(SUSPICIONLOGDATA_USER_NAME, pInfo->szName, _MAX_NAMESIZE);
	pData->SetInt(SUSPICIONLOGDATA_PUNISH_RESULT, pInfo->nPunishResult);
	for(int i = 0; i < SUSPICION_PUNISH_PAIRS; i++)
	{
		pData->SetInt((SUSPICIONLOGDATA)(SUSPICIONLOGDATA_SUSPICION1 + i*2), pInfo->setSus[i].usType);
		pData->SetStr((SUSPICIONLOGDATA)(SUSPICIONLOGDATA_MSG1 + i*2), pInfo->setSus[i].szMsg, 255);
	}
	pData->SetInt(SUSPICIONLOGDATA_LOG_TIME, ::TimeGet(TIME_MINUTE));
	pData->SetStr(SUSPICIONLOGDATA_CHECK_GM, pszCheckerName, _MAX_NAMESIZE);
	if(!pData->InsertRecord())
		::DataLogSave("CSuspicionMgr::SaveCheckPunishLog() InsertRecord error.");

	SAFE_RELEASE(pData);
}

void CSuspicionMgr::ClearGmCheck()
{
	for(GMCHECK_SET::iterator it = m_mapGmCheck.begin(); it != m_mapGmCheck.end(); it++)
	{
		CGmCheckPunishData* pData = it->second;
		SAFE_RELEASE(pData);
	}
}

void CSuspicionMgr::KickOut(CUser* pUser, bool bNow)
{
	CHECK(pUser);

	CMsgTalk msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "susKickOut", NULL, 0, (USHORT)(_TXTATR_NORMAL+115), 0, 0))
		pUser->SendMsgToAll(&msg, true);

	g_pMapGroupMsg->QueryFee(pUser->GetAccountID(), 111);

	CUser* pMain = pUser->GetMainUser();
	if(!pMain)
	{
		if(bNow)
			UserManager()->KickOutSocket(pUser->GetSocketID(), "Suspicious state penalty: banned!");
		else
			m_setKickOut.push_back(pUser->GetID());
	}
	else
	{
		std::map<OBJID, int>	setSocket;
		setSocket[pMain->GetID()] = pMain->GetSocketID();
		int nAmount = pMain->GetSubUserAmount();
		for(int i = 0; i < nAmount; i++)
		{
			CUser* pSub = pMain->GetSubUserObjByIndex(i);
			if(pSub)
				setSocket[pSub->GetID()] = pSub->GetSocketID();
		}

		for(std::map<OBJID, int>::iterator it = setSocket.begin(); it != setSocket.end(); it++)
		{
			if(bNow)
				UserManager()->KickOutSocket((SOCKET_ID)it->second, "Suspicious state penalty: banned!");
			else
				m_setKickOut.push_back(it->first);
		}
	}
}

void CSuspicionMgr::OnTimer()
{
	if(m_nKickStamp == 0)
	{
		m_nKickInterval	= 5;
		m_nKickStamp	= clock()/1000;
		return;
	}

	if(clock()/1000 < m_nKickStamp + m_nKickInterval)
		return;

	m_nKickStamp	= clock()/1000;
	if(m_setKickOut.size() == 0)
		return;

	for(int i = 0; i < m_setKickOut.size(); i++)
	{
		CUser* pUser = UserManager()->GetUser(m_setKickOut[i]);
		if(pUser)
			UserManager()->KickOutSocket(pUser->GetSocketID(), "Suspicious state penalty: banned!");
	}
	m_setKickOut.clear();
}
