#include "AllMsg.h"
#include "MsgPKGame.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "PKGameMgr.h"
CMsgPKGame::CMsgPKGame()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgPKGame::~CMsgPKGame()
{
}
BOOL CMsgPKGame::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_PKGAME != this->GetType())
		return false;
	return true;
}
bool CMsgPKGame::CreateA(USHORT usType, USHORT usData0, USHORT usData1, USHORT usAmount, const PKGAME_BALANCE_INFO* pstKill)
{
	CHECKF(usType);

	this->Init();
	m_unMsgType	=_MSG_PKGAME;
	m_unMsgSize	=usAmount*sizeof(PKGAME_RECORD) + sizeof(MSG_Info)-sizeof(PKGAME_RECORD);
	ASSERT(m_unMsgSize<=MAX_PACKETSIZE);

	m_pInfo->usType		= usType;
	m_pInfo->usData0	= usData0;
	m_pInfo->usData1	= usData1;
	m_pInfo->usAmount	= usAmount;
	if(usAmount > 0)
		CHECKF(pstKill);

	for(int i = 0; i < usAmount; i++)
	{
		m_pInfo->setRecord[i].dwData		= pstKill[i].dwData0;
		m_pInfo->setRecord[i].dwParam[0]	= pstKill[i].dwData1;
		m_pInfo->setRecord[i].dwParam[1]	= pstKill[i].dwData2;
	}
	return true;
}
bool CMsgPKGame::Create(USHORT usType, USHORT usData0, USHORT usData1, USHORT usAmount, const PKGAME_KILL_INFO* pstKill)
{
	CHECKF(usType);

	this->Init();
	m_unMsgType	=_MSG_PKGAME;
	m_unMsgSize	=usAmount*sizeof(PKGAME_RECORD) + sizeof(MSG_Info)-sizeof(PKGAME_RECORD);
	ASSERT(m_unMsgSize<=MAX_PACKETSIZE);

	m_pInfo->usType		= usType;
	m_pInfo->usData0	= usData0;
	m_pInfo->usData1	= usData1;
	m_pInfo->usAmount	= usAmount;
	if(usAmount > 0)
		CHECKF(pstKill);

	for(int i = 0; i < usAmount; i++)
	{
		m_pInfo->setRecord[i].dwData	= pstKill[i].id;
		::SafeCopy(m_pInfo->setRecord[i].szName, pstKill[i].szName, _MAX_NAMESIZE);
	}
	return true;
}
bool CMsgPKGame::Append(OBJID id, LPCTSTR pszName)
{
	CHECKF(pszName);
	m_pInfo->usAmount++;
	m_unMsgSize	=m_pInfo->usAmount*sizeof(PKGAME_RECORD) + sizeof(MSG_Info)-sizeof(PKGAME_RECORD);
	CHECKF(m_unMsgSize<=MAX_PACKETSIZE);

	m_pInfo->setRecord[m_pInfo->usAmount-1].dwData	= id;
	::SafeCopy(m_pInfo->setRecord[m_pInfo->usAmount-1].szName, pszName, _MAX_NAMESIZE);
	return true;
}
void CMsgPKGame::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	try {
	switch(m_pInfo->usType)
	{
	case MSGPKGAME_APPLY_ENTER:
		MapGroup(m_idProcess)->GetPKGameMgr()->EnterMap(pUser, false);
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGPKGAME) type [%d]", m_pInfo->usType);
	}
}
