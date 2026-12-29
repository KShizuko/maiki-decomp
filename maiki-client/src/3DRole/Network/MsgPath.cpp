#include "AllMsg.h"

CMsgPath::CMsgPath()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgPath::~CMsgPath()
{

}

BOOL CMsgPath::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_PATH != this->GetType())
		return false;

	return true;
}

bool CMsgPath::Create(OBJID idUser, int nPosX, int nPosY, int nAmount, int nMode, const char* pStep)
{
	this->Init();

	m_pInfo->unMsgSize	=(unsigned short)(nAmount + 0x17);
	m_pInfo->unMsgType	=_MSG_PATH;
	m_pInfo->idUser		=idUser;
	m_pInfo->usPosX		=(unsigned short)nPosX;
	m_pInfo->usPosY		=(unsigned short)nPosY;
	m_pInfo->usAmount	=(unsigned short)nAmount;
	m_pInfo->ucMode		=(unsigned char)nMode;
	memcpy(m_pInfo->cStep, pStep, (unsigned short)nAmount);

	return true;
}

void CMsgPath::Process(void* pInfo)
{
}
