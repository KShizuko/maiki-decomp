#include "AllMsg.h"
#include "basefunc.h"
#include "WorldKernel.h"
using namespace world_kernel;
#include "MsgLogin_A.h"

CMsgLogin_A::CMsgLogin_A()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgLogin_A::~CMsgLogin_A()
{

}

BOOL CMsgLogin_A::Create(OBJID idAccount, DWORD dwCheckData, USHORT usVersion, const char* pszName)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_LOGIN_A;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->dwCheckData	=dwCheckData;
	m_pInfo->usVersion		=usVersion;
	SafeCopy(m_pInfo->szUserName, pszName);
	return true;
}

void CMsgLogin_A::Process(void *pInfo)
{
	GameWorld()->ProcessLogin(m_pInfo->idAccount, m_pInfo->dwCheckData, m_pInfo->usVersion, m_pInfo->szUserName);
}
