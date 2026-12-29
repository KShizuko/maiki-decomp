#include "AllMsg.h"
#include "MsgBoothOwnerInfo.h"
CMsgBoothOwnerInfo::CMsgBoothOwnerInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgBoothOwnerInfo::~CMsgBoothOwnerInfo()
{
}
bool CMsgBoothOwnerInfo::Create(USHORT usAction, OBJID idOwner)
{
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idOwner	= idOwner;
	m_pInfo->usAmount	= 0;
	m_unMsgSize	=8;
	m_unMsgType	=_MSG_BOOTHOWNERINFO;
	return true;
}
bool CMsgBoothOwnerInfo::Append(const MK_BOOTH_ENTRY* pInfo)
{
	m_pInfo->setInfo[m_pInfo->usAmount].idNpc	= pInfo->id;
	m_pInfo->setInfo[m_pInfo->usAmount].dwFlags	= pInfo->btFlags;
	m_pInfo->usAmount++;
	m_unMsgSize	+= sizeof(ENTRY_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
BOOL CMsgBoothOwnerInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_BOOTHOWNERINFO != this->GetType())
		return false;

	return true;
}

void CMsgBoothOwnerInfo::Process(void* pInfo)
{
	ASSERT(!"CMsgBoothOwnerInfo::Process");
}
