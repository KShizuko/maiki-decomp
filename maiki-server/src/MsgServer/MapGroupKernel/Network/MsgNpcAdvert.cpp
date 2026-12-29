#include "AllMsg.h"
#include "MsgNpcAdvert.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Npc.h"
#include "AdNpcSet.h"
CMsgNpcAdvert::CMsgNpcAdvert()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgNpcAdvert::~CMsgNpcAdvert()
{
}
BOOL CMsgNpcAdvert::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	return _MSG_NPCADVERT == this->GetType();
}
BOOL CMsgNpcAdvert::Create(USHORT usAction)
{
	if(usAction == 0)
		return false;
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idNpc		= ID_NONE;
	m_pInfo->dwData		= 0;
	m_unMsgType	=_MSG_NPCADVERT;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgNpcAdvert::Create(USHORT usAction, OBJID idNpc, DWORD dwData, const char* pszText)
{
	if(usAction == 0)
		return false;
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idNpc		= idNpc;
	m_pInfo->dwData		= dwData;
	if(pszText)
		m_StrPacker.AddString(pszText);
	m_unMsgType	=_MSG_NPCADVERT;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgNpcAdvert::AppendStr(const char* pszText)
{
	if(!pszText)
		return false;
	m_StrPacker.AddString(pszText);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);
	return true;
}
void CMsgNpcAdvert::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	char szText[1024] = "";
	m_StrPacker.GetString(0, szText, sizeof(szText));

	try{
	switch(m_pInfo->usAction)
	{
	case MSG_AD_HIRE_POS:
		{
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idNpc);
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetType() == 127)
				pNpc->PurchaseAdNpcBySyn(pUser, m_pInfo->dwData, szText);
		}
		break;
	case MSG_AD_QUERY_POS:
	case MSG_AD_LOOK_POS:
		{
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idNpc);
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetType() == 127)
				pNpc->SendAdInfo(pUser, m_pInfo->usAction);
		}
		break;
	case MSG_AD_UPDATE_CONTENT:
		{
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idNpc);
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetType() == 127)
				pNpc->UpdateAdContent(pUser, szText);
		}
		break;
	case MSG_AD_FETCH_INCOME:
		{
			bool bFetched = false;
			for(int i = 0; i < AdNpcSet()->GetAmount(); i++)
			{
				CNpc* pNpc = NULL;
				IRole* pRole = RoleManager()->QueryRole(AdNpcSet()->GetByIndex(i));
				if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->FetchAdIncomeBySyn(pUser) > 0)
					bFetched = true;
			}
			if(bFetched)
				pUser->SendSysMsg("Income withdrawn. Your /rank9999 fund has increased!");
		}
		break;
	case MSG_AD_QUERY_INCOME:
		{
			int nIncome = 0;
			for(int i = 0; i < AdNpcSet()->GetAmount(); i++)
			{
				CNpc* pNpc = NULL;
				IRole* pRole = RoleManager()->QueryRole(AdNpcSet()->GetByIndex(i));
				if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					nIncome += pNpc->GetAdSynIncome(pUser->GetSynID());
			}
			IF_OK(this->Create(MSG_AD_QUERY_INCOME, 0, nIncome))
				pUser->SendMsg(this);
		}
		break;
	case MSG_AD_QUERY_CONTENT:
		{
			IF_NOT(this->Create(MSG_AD_QUERY_CONTENT))
				return;
			char szBuf[1024] = "";
			for(int i = 0; i < AdNpcSet()->GetAmount(); i++)
			{
				CNpc* pNpc = NULL;
				IRole* pRole = RoleManager()->QueryRole(AdNpcSet()->GetByIndex(i));
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					continue;
				char szOwner[_MAX_NAMESIZE] = "";
				if(pNpc->GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN)
					sprintf(szOwner, "%s", pNpc->GetStr(NPCDATA_OWNER_NAME));
				else
					sprintf(szOwner, "%d", 0);
				sprintf(szBuf, "%u %d %s %s", pNpc->GetID(), pNpc->GetInt(NPCDATA_OWNERTYPE), szOwner, pNpc->GetStr(NPCDATA_DATASTR));
				IF_NOT(this->AppendStr(szBuf))
					continue;
			}
			pUser->SendMsg(this);
		}
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGNPCADVERT) type [%d], npcid [%u], data [%u] ", m_pInfo->usAction, m_pInfo->idNpc, m_pInfo->dwData);
	}
}
