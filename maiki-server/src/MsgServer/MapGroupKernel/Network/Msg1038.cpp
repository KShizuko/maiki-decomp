#include "AllMsg.h"
#include "Msg1038.h"
#include "User.h"
CMsg1038::CMsg1038()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsg1038::~CMsg1038()
{
}
BOOL CMsg1038::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_1038 != this->GetType())
		return false;

	return true;
}
bool CMsg1038::Create(const TUTORCONTRI_INFO* pInfo, DWORD dwLookFace)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_1038;

	m_pInfo->dwType			= pInfo->nType;
	m_pInfo->idStudent		= pInfo->idStudent;
	m_pInfo->dwUplevTime	= pInfo->nUplevTime;
	m_pInfo->usGodTime		= pInfo->nGodTime;
	m_pInfo->usRebornTimes	= pInfo->nRebornTimes;
	m_pInfo->dwLookFace		= dwLookFace;
	::SafeCopy(m_pInfo->szName, pInfo->szName, _MAX_NAMESIZE);
	return true;
}
void CMsg1038::Process(void* pInfo)
{
}
