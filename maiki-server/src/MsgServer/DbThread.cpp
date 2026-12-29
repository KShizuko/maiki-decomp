#include "stdafx.h"
#include "MessagePort.h"
#include "MsgServer.h"
#include "I_Shell.h"
#include "protocol.h"
#include "DBThread.h"
#include "common.h"

CDBThread::CDBThread(IMessagePort* pPort)
{
	ASSERT(pPort);
	m_pMsgPort		= pPort;
	m_pDbKernel		= NULL;
	m_tNextClock	= 0;

	m_hMutexThread	= NULL;
}

CDBThread::~CDBThread()
{
}

bool CDBThread::CreateThread(bool bRun )
{
	if(!CThreadBase::CreateThread(bRun))
		return false;

	m_pDbKernel	= IDBService::CreateNew();
	return m_pDbKernel->Create(m_pMsgPort);
}

void CDBThread::OnDestroy()
{
	char	buf[SHELL_MESSAGESIZE];
	CMessageStatus	cStatus;

	DEBUG_TRY
	while(m_pMsgPort->Recv(PORT_ANY, PACKET_ANY, STRUCT_TYPE(buf), buf, &cStatus))
	{
		if(!m_pDbKernel->ProcessMsg(cStatus.m_nPacket, buf, cStatus.m_nVarType, cStatus.m_nPortFrom))
		{
			LOGERROR("m_pDbKernel->ProcessMsg internal message error");
		}
	}
	DEBUG_CATCH("CDBThread::OnProcess()")

	if(m_pDbKernel)
		m_pDbKernel->Release();
	m_pDbKernel = NULL;
}

void CDBThread::OnInit()
{
	m_tNextClock = clock() + CLOCKS_PER_SEC;
	char	szText[1024];
	sprintf(szText, "#%u: Database kernel thread running.", m_pMsgPort->GetID());
	m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
}

bool CDBThread::OnProcess()
{
	char	buf[SHELL_MESSAGESIZE];
	CMessageStatus	cStatus;

	DEBUG_TRY
	while(m_pMsgPort->Recv(PORT_ANY, PACKET_ANY, STRUCT_TYPE(buf), buf, &cStatus))
	{
		if(!m_pDbKernel->ProcessMsg(cStatus.m_nPacket, buf, cStatus.m_nVarType, cStatus.m_nPortFrom))
		{
			LOGERROR("m_pDbKernel->ProcessMsg internal message error");
		}
	}
	DEBUG_CATCH("CDBThread::OnProcess()")

	clock_t	tCurr = clock();
	if(tCurr >= m_tNextClock)
	{
		m_tNextClock	+= 180*1000;

		{
			int nOffset	= (tCurr - m_tNextClock) / CLOCKS_PER_SEC;
			if(abs(nOffset) > 180)
			{
				m_tNextClock = tCurr + 180*1000;
				LOGWARNING("CDBThread::OnProcess() clock offset %d s, corrected.", nOffset);
			}
		}

		DEBUG_TRY
		m_pDbKernel->OnTimer(tCurr);
		DEBUG_CATCH("m_pDbKernel->OnTimer()")
	}

	DEBUG_TRY
	m_pMsgPort->WaitMsg(__min(THREADDELAY_MS, WORLDKERNEL_ONTIMER_MS));
	DEBUG_CATCH("CDBThread::OnProcess(2)")

	return true;
}
