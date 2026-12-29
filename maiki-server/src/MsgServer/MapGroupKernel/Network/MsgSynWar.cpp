#include "AllMsg.h"
#include "MsgSynWar.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "SynWarMgr.h"
CMsgSynWar::CMsgSynWar()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgSynWar::~CMsgSynWar()
{
}
BOOL CMsgSynWar::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_SYNWAR != this->GetType())
		return false;

	return true;
}
bool CMsgSynWar::Create(USHORT usType, DWORD dwData, LPCTSTR pszName)
{
	CHECKF(usType > MSGSYNWAR_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(SYN_WAR_SCORE_INFO);
	m_unMsgType	=_MSG_SYNWAR;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;

	m_unMsgSize	+= sizeof(SYN_WAR_SCORE_INFO);
	m_pInfo->setInfo[m_pInfo->usAmount].dwData	= dwData;
	if(pszName)
		::SafeCopy(m_pInfo->setInfo[m_pInfo->usAmount].szName, pszName, _MAX_NAMESIZE);
	m_pInfo->usAmount++;
	return true;
}
bool CMsgSynWar::Create(USHORT usType, const SYN_WAR_SCORE_INFO* pInfo)
{
	CHECKF(usType > MSGSYNWAR_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(SYN_WAR_SCORE_INFO);
	m_unMsgType	=_MSG_SYNWAR;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;

	if(pInfo)
	{
		m_unMsgSize	+= sizeof(SYN_WAR_SCORE_INFO);
		m_pInfo->setInfo[m_pInfo->usAmount].dwData	= pInfo->dwData;
		::SafeCopy(m_pInfo->setInfo[m_pInfo->usAmount].szName, pInfo->szName, _MAX_NAMESIZE);
		m_pInfo->usAmount++;
	}
	return true;
}
bool CMsgSynWar::Append(DWORD dwData, LPCTSTR pszName)
{
	CHECKF(m_unMsgSize + sizeof(SYN_WAR_SCORE_INFO) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(SYN_WAR_SCORE_INFO);
	m_pInfo->setInfo[m_pInfo->usAmount].dwData	= dwData;
	if(pszName)
		::SafeCopy(m_pInfo->setInfo[m_pInfo->usAmount].szName, pszName, _MAX_NAMESIZE);
	m_pInfo->usAmount++;
	return true;
}
void CMsgSynWar::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	try {
	switch(m_pInfo->usType)
	{
	case MSGSYNWAR_QUERY_SYNWAR_SCORE:
		MapGroup(m_idProcess)->GetSynWarMgr()->QuerySynWarScore(pUser);
		break;
	case MSGSYNWAR_ENTER:
		MapGroup(m_idProcess)->GetSynWarMgr()->EnterWar(pUser, true);
		break;
	case MSGSYNWAR_REVIVE_OTHER2:
		{
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->setInfo[0].dwData);
			if(!pEudemon)
				break;
			MapGroup(m_idProcess)->GetSynWarMgr()->ReviveOther(pUser, pEudemon, true);
		}
		break;
	case MSGSYNWAR_REVIVE_SELF2:
		MapGroup(m_idProcess)->GetSynWarMgr()->ReviveSelf(pUser, true);
		break;
	case MSGSYNWAR_REVIVE_OTHER:
		{
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->setInfo[0].dwData);
			if(!pEudemon)
				break;
			MapGroup(m_idProcess)->GetSynWarMgr()->ReviveOther(pUser, pEudemon, false);
		}
		break;
	case MSGSYNWAR_REVIVE_SELF:
		MapGroup(m_idProcess)->GetSynWarMgr()->ReviveSelf(pUser, false);
		break;
	case MSGSYNWAR_LEAVE:
		MapGroup(m_idProcess)->GetSynWarMgr()->LeaveWar(pUser);
		break;
	case MSGSYNWAR_QUERY_AMOUNT:
		{
			char szAmount[1024];
			sprintf(szAmount, "%d", MapGroup(m_idProcess)->GetSynWarMgr()->m_nOwnerAmount);
			this->Create(MSGSYNWAR_QUERY_AMOUNT, MapGroup(m_idProcess)->GetSynWarMgr()->m_nOtherAmount, szAmount);
			pUser->SendMsg(this);
		}
		break;
	case MSGSYNWAR_QUERY_MONEY:
		{
			char szKill[1024];
			sprintf(szKill, "%d", pUser->GetSynWarKill());
			this->Create(MSGSYNWAR_QUERY_MONEY, pUser->GetSynWarMoney(), szKill);
			pUser->SendMsg(this);
		}
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGSYNWAR) type [%d]", m_pInfo->usType);
	}
}
