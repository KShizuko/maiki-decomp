#include "AllMsg.h"
#include "MsgEffectInfo.h"

CMsgEffectInfo::CMsgEffectInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgEffectInfo::~CMsgEffectInfo()
{
}
BOOL CMsgEffectInfo::Create(OBJID idRole, const DWORD* pEffect, DWORD dwSecs, DWORD dwData)
{
	CHECKF(idRole != ID_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EFFECTINFO;
	m_pInfo->idRole		= idRole;
	m_pInfo->dwEffect[0]	= pEffect[0];	m_pInfo->dwEffect[1]	= pEffect[1];	m_pInfo->dwEffect[2]	= pEffect[2];	m_pInfo->dwEffect[3]	= pEffect[3];
	m_pInfo->dwSecs		= dwSecs;
	m_pInfo->dwData		= dwData;
	return true;
}

BOOL CMsgEffectInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_EFFECTINFO != this->GetType())
		return false;

	return true;
}

void CMsgEffectInfo::Process(void* pInfo)
{
	ASSERT(!"Effect::Process");
}
