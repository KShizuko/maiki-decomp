#include "AllMsg.h"
#include "WorldKernel.h"
using namespace world_kernel;
#include "MsgConnect_A.h"

CMsgConnect_A::CMsgConnect_A()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgConnect_A::~CMsgConnect_A()
{

}

void CMsgConnect_A::Process(void* pSocket)
{
	GameWorld()->ProcessConnect(m_pInfo->idAccount, m_pInfo->dwData, m_pInfo->szInfo);
}
