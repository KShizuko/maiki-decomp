#define _WINSOCKAPI_
#include "AllMsg.h"
#include "basefunc.h"
#include "common.h"
#include "WorldKernel.h"
using namespace world_kernel;
#include "UserList.h"
#include "MsgAccount_A.h"
#include "MsgLogin_A.h"
#include "MsgConnect_A.h"
#include "MsgFee_A.h"
#include "MsgQueryFee_A.h"

CNetMsg::CNetMsg()
{
	m_dwClientIP	= 0;
	Init();
}

CNetMsg::~CNetMsg()
{

}

void CNetMsg::Init()
{
	memset(m_bufMsg, 0L, sizeof(m_bufMsg));
	m_unMsgSize	=0;
	m_unMsgType	=_MSG_NONE;
}

BOOL CNetMsg::IsValid(void)
{
	if(_MSG_NONE == this->GetType())
		return false;

	return true;
}

BOOL CNetMsg::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CNetMsg::Process(void *pInfo)
{
	char szMsg[1024];
	sprintf(szMsg, "Process Msg:%d, Size:%d", m_unMsgType, m_unMsgSize);
	::LogSave(szMsg);
}

bool CNetMsg::SendMsg(CNetMsg* pMsg)
{
#ifdef _MYDEBUG
	::LogMsg("SendMsg:%d, size:%d", m_unMsgType, m_unMsgSize);

#endif
	if(!IsNpcMsg())
		return GameWorld()->SendClientMsg(m_idSocket, pMsg);
	else
		return GameWorld()->SendNpcMsg(m_idNpc, pMsg);
}

CNetMsg* CNetMsg::CreateClientMsg(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idMsg,
										const char* pbufMsg, DWORD dwMsgSize, int nTrans, DWORD dwIP)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return NULL;

	CNetMsg* pMsg = CreateMsg(idMsg, pbufMsg, dwMsgSize, false);
	if(!pMsg)
		return NULL;

	pMsg->m_idProcess	= idProcess;
	pMsg->m_idSocket	= idSocket;
	pMsg->m_dwClientIP	= dwIP;
	pMsg->m_idNpc		= ID_NONE;
	pMsg->m_unMsgType	= idMsg;
	pMsg->m_unMsgSize	= dwMsgSize;
	pMsg->m_nTransData	= nTrans;

	if(!pMsg->CNetMsg::Create((char*)pbufMsg, dwMsgSize))
	{
		SAFE_DELETE(pMsg);
		return NULL;
	}
	else
	{
	#ifdef _MYDEBUG
		::LogMsg("\n--Receive Msg:%u, Size:%u", pMsg->GetType(), pMsg->GetSize());
	#endif
		return pMsg;
	}
}

CNetMsg* CNetMsg::CreateNpcMsg(PROCESS_ID idProcess, OBJID idNpc, OBJID idMsg,
										const char* pbufMsg, DWORD dwMsgSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return NULL;

	CNetMsg* pMsg = CreateMsg(idMsg, pbufMsg, dwMsgSize, false);
	if(!pMsg)
		return NULL;

	pMsg->m_idProcess	= idProcess;
	pMsg->m_idSocket	= SOCKET_NONE;
	pMsg->m_idNpc		= idNpc;
	pMsg->m_unMsgType	= idMsg;
	pMsg->m_unMsgSize	= dwMsgSize;
	pMsg->m_nTransData	= nTrans;

	if(!pMsg->CNetMsg::Create((char*)pbufMsg, dwMsgSize))
	{
		SAFE_DELETE(pMsg);
		return NULL;
	}
	else
	{
	#ifdef _MYDEBUG
		::LogMsg("\n--Receive Msg:%u, Size:%u", pMsg->GetType(), pMsg->GetSize());
	#endif
		return pMsg;
	}
}

CNetMsg* CNetMsg::CreateAccountMsg(PROCESS_ID idProcess, OBJID idMsg, const char* pbufMsg, DWORD dwMsgSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || (int)dwMsgSize > GetMaxSize())
		return NULL;

	CNetMsg* pMsg = CreateMsg(idMsg, pbufMsg, dwMsgSize, true);
	if(!pMsg)
		return NULL;

	pMsg->m_unMsgType	= idMsg;
	pMsg->m_idProcess	= idProcess;
	pMsg->m_idSocket	= SOCKET_ACCOUNT;
	pMsg->m_idNpc		= ID_NONE;
	pMsg->m_unMsgSize	= dwMsgSize;
	pMsg->m_nTransData	= nTrans;

	if(!pMsg->CNetMsg::Create((char*)pbufMsg, dwMsgSize))
	{
		SAFE_DELETE(pMsg);
		return NULL;
	}
	return pMsg;
}

CNetMsg* CNetMsg::CreateMsg(OBJID idMsg, const char* pbufMsg, DWORD dwMsgSize, bool bAccount)
{
	CNetMsg* pMsg	=NULL;
	if(bAccount)
	{
		switch(idMsg)
		{
		case _MSG_LOGIN_A:
			pMsg	=new CMsgLogin_A;
			break;
		case _MSG_ACCOUNT_A:
			pMsg	=new CMsgAccount_A;
			break;
		case _MSG_CONNECT:
			pMsg	=new CMsgConnect_A;
			break;
		case _MSG_FEE_A:
			pMsg	=new CMsgFee_A;
			break;
		case _MSG_QUERYFEE_A:
			pMsg	=new CMsgQueryFee_A;
			break;
		default:
			break;
		}
		return pMsg;
	}

	switch(idMsg)
	{
	case _MSG_TALK:
		pMsg	=new CMsgTalk;
		break;
	case _MSG_MESSAGEBOARD:
		pMsg	=new CMsgMessageBoard;
		break;
	case _MSG_REGISTER:
		pMsg	=new CMsgRegister;
		break;
	case _MSG_LOGIN:
		pMsg	=new CMsgLogin;
		break;
	case _MSG_AINPCINFO:
		pMsg	=new CMsgAiNpcInfo;
		break;
	case _MSG_CONNECT:
		pMsg	=new CMsgConnect;
		break;
	case _MSG_NAME:
		pMsg	=new CMsgName;
		break;
	case _MSG_FRIEND:
		pMsg	=new CMsgFriend;
		break;
	case _MSG_DIALOG:
		pMsg	=new CMsgDialog;
		break;
	case _MSG_RESUMEPLAYER:
		pMsg	=new CMsgResumePlayer;
		break;
	default:
		break;
	}
	return pMsg;
}

CMsgAccount_A::CMsgAccount_A()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAccount_A::~CMsgAccount_A()
{

}

BOOL CMsgAccount_A::Create(const char* pszAccount, const char* pszPsw, const char* pszServer, DWORD dwPort)
{
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_GAMESERVER_A;

	SafeCopy(m_pInfo->szAccount, pszAccount, _MAX_NAMESIZE);
	SafeCopy(m_pInfo->szPassword, pszPsw, _MAX_NAMESIZE);
	SafeCopy(m_pInfo->szServer, pszServer, _MAX_NAMESIZE);
	m_pInfo->dwPort	= dwPort;
	return true;
}

void CMsgAccount_A::Process(void* pInfo)
{
}
