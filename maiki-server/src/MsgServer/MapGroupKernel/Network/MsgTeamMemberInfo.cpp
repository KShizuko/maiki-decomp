#include "AllMsg.h"
#include "MsgTeamMemberInfo.h"

CMsgTeamMemberInfo::CMsgTeamMemberInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamMemberInfo::~CMsgTeamMemberInfo()
{
}

BOOL CMsgTeamMemberInfo::Create(USHORT usAction, OBJID id, DWORD dwData)
{
	this->Init();
	CHECKF(m_pInfo);
	m_unMsgType	=_MSG_TEAMMEMBERINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	m_pInfo->usAction	= usAction;
	m_pInfo->id			= id;
	m_pInfo->dwData		= dwData;
	return true;
}

BOOL CMsgTeamMemberInfo::Create(USHORT usAction, OBJID id, DWORD dwData, UCHAR ucData2)
{
	this->Init();
	CHECKF(m_pInfo);
	m_unMsgType	=_MSG_TEAMMEMBERINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	m_pInfo->usAction	= usAction;
	m_pInfo->id			= id;
	m_pInfo->dwData		= dwData;
	m_pInfo->ucData2	= ucData2;
	return true;
}

BOOL CMsgTeamMemberInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TEAMMEMBERINFO != this->GetType())
		return false;

	return true;
}

void CMsgTeamMemberInfo::Process(void* pInfo)
{
}
