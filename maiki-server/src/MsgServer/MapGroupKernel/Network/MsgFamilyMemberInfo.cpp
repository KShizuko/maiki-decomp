#include "AllMsg.h"
#include "MsgFamilyMemberInfo.h"
CMsgFamilyMemberInfo::CMsgFamilyMemberInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgFamilyMemberInfo::~CMsgFamilyMemberInfo()
{
}
BOOL CMsgFamilyMemberInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FAMILYMEMBERINFO != this->GetType())
		return false;

	return true;
}
bool CMsgFamilyMemberInfo::Create(const MK_FAMILY_MEMBER_INFO* pInfo)
{
	CHECKF(pInfo);

	this->Init();
	memcpy(&m_pInfo->info, pInfo, sizeof(MK_FAMILY_MEMBER_INFO));
	m_unMsgType	=_MSG_FAMILYMEMBERINFO;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgFamilyMemberInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgFamilyMemberInfo::Process()");
}
