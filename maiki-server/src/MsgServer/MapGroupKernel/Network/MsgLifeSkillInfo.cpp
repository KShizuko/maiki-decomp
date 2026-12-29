#include "AllMsg.h"
#include "MsgLifeSkillInfo.h"

CMsgLifeSkillInfo::CMsgLifeSkillInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgLifeSkillInfo::~CMsgLifeSkillInfo()
{
}

BOOL CMsgLifeSkillInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_LIFESKILLINFO != this->GetType())
		return false;

	return true;
}

bool CMsgLifeSkillInfo::Create(OBJID idUser, int nType, int nLevel, DWORD dwExp, int nExpReward)
{
	CHECKF(nType);

	this->Init();

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->dwExp			= dwExp;
	m_pInfo->ucExpReward	= nExpReward;

	m_unMsgType	=_MSG_LIFESKILLINFO;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgLifeSkillInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgLifeSkillInfo::Process()");
}
