#include "AllMsg.h"
#include "basefunc.h"
#include "WorldKernel.h"
using namespace world_kernel;
#include "MsgQueryFee_A.h"

CMsgQueryFee_A::CMsgQueryFee_A()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgQueryFee_A::~CMsgQueryFee_A()
{

}

BOOL CMsgQueryFee_A::Create(OBJID idAccount, unsigned char ucType, DWORD dwData, int nTime)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_QUERYFEE_A;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->dwData			=dwData;
	m_pInfo->nTime			=nTime;
	m_pInfo->ucType			=ucType;
	return true;
}

void CMsgQueryFee_A::Process(void *pInfo)
{
	GameWorld()->ProcessQueryFee(m_pInfo->idAccount, m_pInfo->dwData, m_pInfo->nTime, m_pInfo->ucType);
}
