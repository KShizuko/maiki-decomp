#include "AllMsg.h"
#include "MsgFamilyInfo.h"
#include "Family.h"
CMsgFamilyInfo::CMsgFamilyInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgFamilyInfo::~CMsgFamilyInfo()
{
}
BOOL CMsgFamilyInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FAMILYINFO != this->GetType())
		return false;

	return true;
}
bool CMsgFamilyInfo::Create(const MK_FAMILY_INFO* pInfo)
{
	CHECKF(pInfo);

	this->Init();
	m_pInfo->idFamily		= pInfo->id;
	::SafeCopy(m_pInfo->szName, pInfo->szName, _MAX_NAMESIZE);
	m_pInfo->nRank			= pInfo->nRank;
	m_pInfo->idLeader		= pInfo->idLeader;
	::SafeCopy(m_pInfo->szLeader, pInfo->szLeader, _MAX_NAMESIZE);
	m_pInfo->nRepute		= pInfo->nRepute;
	m_pInfo->dwMoneyHigh	= (DWORD)(pInfo->i64Money >> 32);
	m_pInfo->dwMoneyLow		= (DWORD)pInfo->i64Money;
	m_pInfo->nAmount		= pInfo->nAmount;
	m_pInfo->dwCreateDate	= pInfo->dwCreateDate;
	::SafeCopy(m_pInfo->szCreator, pInfo->szCreator, _MAX_NAMESIZE);

	m_unMsgType	=_MSG_FAMILYINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgFamilyInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgFamilyInfo::Process()");
}
