#include "stdafx.h"
#include "I_Shell.h"
#include "SocketThread.h"
#include "MessagePort.h"
#include "MsgServer.h"
#include "protocol.h"
#include "IniFile.h"

CSocketThread::CSocketThread(IMessagePort* pPort)
{
	ASSERT(pPort);
	m_pMsgPort		= pPort;
	m_pServerSocket	= NULL;
	m_tNextClock	= 0;
	m_tNextSocket	= 0;

	m_hMutexThread	= NULL;
}

CSocketThread::~CSocketThread()
{
}

bool CSocketThread::CreateThread(bool bRun )
{
#ifdef	DEBUG_MULTITHREAD
	m_hMutexThread    =::CreateMutex(NULL, false, "FW_DEBUG_MULTITHREAD");
	if(!m_hMutexThread)
	{
		LOGERROR("Can't create the mutex handle!");
		return false;
	}
#endif
	if(!CThreadBase::CreateThread(bRun))
		return false;

	CIniFile	ini("shell.ini", "SYSTEM");
	m_nAcceptMS	= __max(50, ini.GetInt("ACCEPT_MS"));
	m_nAcceptMS	= __min(m_nAcceptMS, 5000);

	m_pServerSocket	= ISocketKernel::CreateNew();
	return m_pServerSocket->Create(m_pMsgPort);
}

void CSocketThread::OnDestroy()
{
	if(m_pServerSocket)
		m_pServerSocket->Release();
	m_pServerSocket = NULL;

#ifdef	DEBUG_MULTITHREAD
	if(m_hMutexThread)
	{
		::CloseHandle(m_hMutexThread);
		m_hMutexThread = NULL;
	}
#endif
}

void CSocketThread::OnInit()	
{ 
	m_tNextClock = clock() + CLOCKS_PER_SEC; 
	m_tNextSocket = clock() + CLOCKS_PER_SEC;
	char	szText[1024];
	sprintf(szText, "#%u: Socket kernel thread running.", m_pMsgPort->GetID());
	m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
}

bool CSocketThread::OnProcess()
{
#ifdef	DEBUG_MULTITHREAD
	if(::WaitForSingleObject(m_hMutexThread, INFINITE) == WAIT_ABANDONED)
		return false;
#endif
	if(m_tReadIni.ToNextTime(60))
	{
		CIniFile	ini("shell.ini", "SYSTEM");
		m_nAcceptMS	= __max(50, ini.GetInt("ACCEPT_MS"));
		m_nAcceptMS	= __min(m_nAcceptMS, 5000);
	}

	char	buf[SHELL_MESSAGESIZE];
	CMessageStatus	cStatus;
	clock_t	clkStart = clock();

	clock_t	clkDebug = clock();
	DEBUG_TRY
	while(m_pMsgPort->Recv(PORT_ANY, PACKET_ANY, STRUCT_TYPE(buf), buf, &cStatus))
	{
		clock_t	clkDebug = clock();
		if(!m_pServerSocket->ProcessMsg(cStatus.m_nPacket, buf, cStatus.m_nVarType, cStatus.m_nPortFrom))
		{
			LOGERROR("CSocketThread internal message error");
		}
		{
			extern struct STAT_STRUCT	g_stat;
			InterlockedExchangeAdd(&g_stat.setDebug[1], clock() - clkDebug);
		}
	}
	DEBUG_CATCH("CMapGroupThread::OnProcess(msg)")
	{
		extern struct STAT_STRUCT	g_stat;
		InterlockedExchangeAdd(&g_stat.setDebug[2], clock() - clkDebug);
		clkDebug = clock();
	}

	clock_t	tCurr = clock();
	if(tCurr >= m_tNextClock)
	{
		m_tNextClock	+= SOCKETKERNEL_ONTIMER_MS;

		{
			int nOffset	= (tCurr - m_tNextClock) / CLOCKS_PER_SEC;
			if(abs(nOffset) > TIMER_OFFSET_LIMIT)
			{
				m_tNextClock = tCurr + SOCKETKERNEL_ONTIMER_MS;
				LOGWARNING("CSocketThread::OnProcess() clock offset %d s, corrected.", nOffset);
			}
		}

		DEBUG_TRY
		m_pServerSocket->OnTimer(tCurr);
		DEBUG_CATCH("m_pServerSocket->OnTimer()")
	}

	clkDebug = clock();
	DEBUG_TRY
	if(tCurr >= m_tNextSocket)
	{
		m_tNextSocket	+= SOCKET_PROCESS_INTERVAL;

		if(CMessagePort::GetQueueSize(MSGPORT_MAPGROUP_FIRST) >= 5000)
		{
			if(m_tPipeFull.ToNextTime(60*1000))
			{
				const char* pszText = "MapGroup pipe full, refuse accept new socket connect!";
				m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pszText), pszText);
			}
		}
		else
		{
			if(m_tAccept.ToNextTime(m_nAcceptMS))
			{
				if(!m_pServerSocket->ProcessNewComing())
				{
					LOGERROR("CSocketThread: error handling NewComingSocket");
				}
			}
		}

		if(!m_pServerSocket->ProcessSocket())
		{
			LOGERROR("CSocketThread: error handling a SOCKET");
		}
	}
	DEBUG_CATCH("CMapGroupThread::OnProcess(socket)")
	{
		extern struct STAT_STRUCT	g_stat;
	}
	{
		extern struct STAT_STRUCT	g_stat;
		InterlockedExchangeAdd(&g_stat.setDebug[4], clock() - clkStart);
	}
#ifdef	DEBUG_MULTITHREAD
	::ReleaseMutex(m_hMutexThread);
#endif

	clock_t	 clkLeave	= SOCKET_PROCESS_INTERVAL - (clock() - clkStart);
	if(clkLeave < 0 || clkLeave > SOCKET_PROCESS_INTERVAL)
		clkLeave = 0;

	{
		clock_t	 clkUsed	= clock() - clkStart;
		extern struct STAT_STRUCT	g_stat;
		InterlockedExchangeAdd(&g_stat.nAllSocketMS, clkUsed);
		InterlockedIncrement(&g_stat.nSocketTimes);
		if(g_stat.nMaxSocketMS < clkUsed)
		{
			g_stat.nMaxSocketMS = clkUsed;
		}
	}
	DEBUG_TRY
	m_pMsgPort->WaitMsg(clkLeave);
	DEBUG_CATCH("CMapGroupThread::OnProcess(wait msg)")

	return true;
}
