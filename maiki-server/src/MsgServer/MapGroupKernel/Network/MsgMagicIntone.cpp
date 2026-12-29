#include "AllMsg.h"
#include "MsgMagicIntone.h"

CMsgMagicIntone::CMsgMagicIntone()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicIntone::~CMsgMagicIntone()
{
}

BOOL CMsgMagicIntone::Create(OBJID idUser, UCHAR ucAction, USHORT usType, USHORT usLevel, USHORT usPosX, USHORT usPosY, UCHAR ucDir)
{
	CHECKF(idUser != ID_NONE);

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_MAGICINTONE;
	m_pInfo->idUser		= idUser;
	m_pInfo->usType		= usType;
	m_pInfo->usLevel	= usLevel;
	m_pInfo->ucAction	= ucAction;
	m_pInfo->ucDir		= ucDir;
	m_pInfo->usPosX		= usPosX;
	m_pInfo->usPosY		= usPosY;
	m_pInfo->ucAmount	= 0;
	return true;
}

BOOL CMsgMagicIntone::Append(const EudemonPos_ST& info)
{
	CHECKF(info.idEudemon != ID_NONE);
	CHECKF(m_unMsgSize + sizeof(EudemonPos_ST) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(EudemonPos_ST);
	m_pInfo->setEudemon[m_pInfo->ucAmount]	= info;
	m_pInfo->ucAmount++;
	return true;
}

BOOL CMsgMagicIntone::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICINTONE != this->GetType())
		return false;

	return true;
}

void CMsgMagicIntone::Process(void* pInfo)
{
	::LogSave("invalid msg CMsgMagicIntone.");
}
