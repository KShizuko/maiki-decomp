#include "AllMsg.h"

CMsg1060::CMsg1060()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1060::~CMsg1060()
{

}

BOOL	CMsg1060::Create	(const char* pszAccount, const char* pszPsw, const char* pszServer)
{
	if (!pszAccount || strlen(pszAccount) >= 128)
		return false;

	if (!pszPsw)
		return false;

	if (!pszServer || strlen(pszServer) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	strcpy(m_pInfo->szAccount, pszAccount);
	memcpy(m_pInfo->szPassword, pszPsw, 128);
	strcpy(m_pInfo->szServer, pszServer);
	m_pInfo->unMsgType	=_MSG_TYPE1060;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);

	return true;
}

BOOL CMsg1060::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TYPE1060 != this->GetType())
		return false;

	return true;
}

void CMsg1060::Process(void* pInfo)
{
}
