#include "Msg1119.h"

CMsg1119::CMsg1119()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1119::~CMsg1119()
{

}

BOOL CMsg1119::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1119 != this->GetType())
		return false;

	return true;
}

BOOL CMsg1119::Create(OBJID id, USHORT usAction, DWORD dwData, DWORD dwData2)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1119;
	m_pInfo->usAction	=usAction;
	m_pInfo->id			=id;
	m_pInfo->dwData		=dwData;
	m_pInfo->dwData2	=dwData2;
	return true;
}
