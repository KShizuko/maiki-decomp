#include "AllMsg.h"
#include "basefunc.h"
#include "WorldKernel.h"
using namespace world_kernel;
#include "MsgFee_A.h"

CMsgFee_A::CMsgFee_A()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgFee_A::~CMsgFee_A()
{

}

BOOL CMsgFee_A::Create(OBJID idAccount, unsigned char ucType)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_FEE_A;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->ucType			=ucType;
	return true;
}

void CMsgFee_A::Process(void *pInfo)
{
	GameWorld()->ProcessFee(m_pInfo->idAccount, m_pInfo->ucType);
}
