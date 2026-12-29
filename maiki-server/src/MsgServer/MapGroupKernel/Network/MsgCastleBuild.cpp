#include "AllMsg.h"
#include "MsgCastleBuild.h"
#include "CastleBuild.h"
CMsgCastleBuild::CMsgCastleBuild()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgCastleBuild::~CMsgCastleBuild()
{
}
bool CMsgCastleBuild::Create(CCastleBuild* pBuild)
{
	CHECKF(pBuild);

	this->Init();
	m_pInfo->dwData1	= pBuild->GetInt(1);
	for(int i = 0; i < 22; i++)
		m_pInfo->setData[i]	= pBuild->GetInt(2 + i);

	m_unMsgType	=_MSG_CASTLEBUILD;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
BOOL CMsgCastleBuild::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CASTLEBUILD != this->GetType())
		return false;

	return true;
}
void CMsgCastleBuild::Process(void* pInfo)
{
}
