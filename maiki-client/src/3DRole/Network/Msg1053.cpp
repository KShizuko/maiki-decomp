#include "AllMsg.h"
#include "FeatureHub.h"

CMsg1053::CMsg1053()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1053::~CMsg1053()
{

}

bool CMsg1053::Create(OBJID id, USHORT usLevel, USHORT usProfession, const char* pszName)
{
	this->Init();

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_TYPE1053;
	m_pInfo->id				=id;
	m_pInfo->usLevel		=usLevel;
	m_pInfo->usProfession	=usProfession;
	if (pszName)
		strcpy(m_pInfo->szName, pszName);

	return true;
}

BOOL CMsg1053::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1053 == this->GetType();
}

void CMsg1053::Process(void* pInfo)
{
	FeatureHubQuery()->SetInfo3A4(m_pInfo->id, m_pInfo->szName, m_pInfo->usLevel, m_pInfo->usProfession);
	::PostCmd(CMD_NORMAL + 933, 0);
}
