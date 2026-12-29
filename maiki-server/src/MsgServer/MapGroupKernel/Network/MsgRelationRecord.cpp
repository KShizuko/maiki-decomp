#include "AllMsg.h"
#include "MsgRelationRecord.h"

CMsgRelationRecord::CMsgRelationRecord()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgRelationRecord::~CMsgRelationRecord()
{

}

BOOL CMsgRelationRecord::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	return _MSG_MK_RELATION_PARSE == this->GetType();
}

BOOL CMsgRelationRecord::Create(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, const char* pszName)
{
	this->Init();
	m_pInfo->dwData[0]	= dwData0;
	m_pInfo->dwData[1]	= dwData1;
	m_pInfo->dwData[2]	= dwData2;
	m_pInfo->dwData[3]	= dwData3;
	SafeCopy(m_pInfo->szName, pszName, _MAX_NAMESIZE);

	m_unMsgType	=_MSG_FRIEND;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgRelationRecord::Process(void* pInfo)
{
}
