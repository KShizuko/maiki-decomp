#include "AllMsg.h"
#include "MsgTeamEx.h"

CMsgTeamEx::CMsgTeamEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamEx::~CMsgTeamEx()
{

}

BOOL CMsgTeamEx::Create(OBJID idUser, int nAction, DWORD dwData)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TEAMEX;

	m_pInfo->idUser		= idUser;
	m_pInfo->usAction	= nAction;
	m_pInfo->dwData		= dwData;

	return true;
}

BOOL CMsgTeamEx::Create(OBJID idUser, int nAction, DWORD dwData, DWORD dwMagicType, int nXpLevel, int nProfession, int nLevel,
						int nExpAdjust, LPCTSTR pszName)
{
	this->Init();

	int nLen = 0;
	if(pszName)
	{
		nLen = strlen(pszName);
		if(nLen > 0)
			nLen--;
	}
	m_unMsgSize	=sizeof(MSG_Info) + nLen;
	m_unMsgType	=_MSG_TEAMEX;

	m_pInfo->idUser			= idUser;
	m_pInfo->usAction		= nAction;
	m_pInfo->dwData			= dwData;
	m_pInfo->dwMagicType	= dwMagicType;
	m_pInfo->ucXpLevel		= nXpLevel;
	m_pInfo->ucProfession	= nProfession;
	m_pInfo->ucLevel		= nLevel;
	m_pInfo->sExpAdjust		= nExpAdjust;
	strcpy(m_pInfo->szName, pszName);

	return true;
}

BOOL CMsgTeamEx::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgTeamEx::Process(void *pInfo)
{
}
