#include "AllMsg.h"
#include "MsgDataInfo.h"
#include "MapGroup.h"
#include "UserManager.h"
CMsgDataInfo::CMsgDataInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgDataInfo::~CMsgDataInfo()
{
}
BOOL CMsgDataInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_DATAINFO != this->GetType())
		return false;

	return true;
}
bool CMsgDataInfo::Create(USHORT usType)
{
	CHECKF(usType > MSGDATAINFO_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(ROLE_DATA_INFO);
	m_unMsgType	=_MSG_DATAINFO;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;
	return true;
}
bool CMsgDataInfo::Append(OBJID idRole, DWORD dwData1, DWORD dwData2)
{
	CHECKF(m_unMsgSize + sizeof(ROLE_DATA_INFO) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(ROLE_DATA_INFO);
	m_pInfo->setInfo[m_pInfo->usAmount].idRole	= idRole;
	m_pInfo->setInfo[m_pInfo->usAmount].dwData1	= dwData1;
	m_pInfo->setInfo[m_pInfo->usAmount].dwData2	= dwData2;
	m_pInfo->usAmount++;
	return true;
}
void CMsgDataInfo::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	CHECK(pUser);
}
