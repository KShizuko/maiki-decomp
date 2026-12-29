#include "AllMsg.h"
#include "MsgStudentAwardList.h"
#include "User.h"
CMsgStudentAwardList::CMsgStudentAwardList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgStudentAwardList::~CMsgStudentAwardList()
{
}
BOOL CMsgStudentAwardList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_STUDENTAWARDLIST != this->GetType())
		return false;

	return true;
}
bool CMsgStudentAwardList::Create(USHORT usType)
{
	this->Init();
	m_unMsgSize	=4;
	m_unMsgType	=_MSG_STUDENTAWARDLIST;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;
	return true;
}
bool CMsgStudentAwardList::Append(const TUTORCONTRI_INFO* pInfo, DWORD dwLookFace)
{
	CHECKF(m_unMsgSize + sizeof(StudentAward0_t) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(StudentAward0_t);
	StudentAward0_t* pAward = &m_pInfo->setAward[m_pInfo->usAmount];
	pAward->dwType			= pInfo->nType;
	pAward->idStudent		= pInfo->idStudent;
	pAward->dwUplevTime		= pInfo->nUplevTime;
	pAward->dwGodTime		= pInfo->nGodTime;
	pAward->dwRebornTimes	= pInfo->nRebornTimes;
	pAward->dwLookFace		= dwLookFace;
	::SafeCopy(pAward->szName, pInfo->szName, _MAX_NAMESIZE);
	m_pInfo->usAmount++;
	return true;
}
void CMsgStudentAwardList::Process(void* pInfo)
{
}
