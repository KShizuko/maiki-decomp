#include "stdafx.h"
#include "protocol.h"
#include "common.h"
#include "IniFile.h"
#include "LogFile.h"
#include "I_Shell.h"
#include "SocketThread.h"
#include "WorldThread.h"
#include "MapGroupThread.h"
#include "MessagePort.h"
#include "P_ServerManager.h"
#include "basetype.h"
#include "array.h"
#include "mystack.h"
#include "I_MessagePort.h"
#include "DBThread.h"
#include "CacheFile.h"
#include "ServerSetting.h"
#include "Analyst.h"
#include <io.h>

#include "MsgServer.h"
#include "MsgServerDlg.h"

typedef	CMyStack<const char*>	DEADLOOP;
typedef	Array<DEADLOOP>		DEADLOOP_SET;
DEADLOOP_SET	g_setDeadLoop;
inline DEADLOOP_SET&	DeadLoopSet() { return g_setDeadLoop; }
ST_CONFIG		CONFIG;

struct STAT_STRUCT	g_stat = {0};
long				g_nRestart		= false;
long				g_nServerClosed = false;

long				s_nDatabaseTimeSum;

int					g_nServerVersion		= 0;
int					g_nServerVersionMajor	= 0;
char				g_szTitle[128];
extern DWORD		g_dwMaxPlayer;
void				ReadGameServerCfg(DWORD* pdwMaxPlayer, DWORD* pdwServerID, char* pszDbInfo);
static void			WritePlayerOnline(const char* szServerName);
static BOOL			GetTranslationId(LPVOID lpData, UINT unBlockSize, WORD wLangId, DWORD& dwId, BOOL bPrimaryEnough);

int		GetServerVersion()			{ return g_nServerVersion; }
int		GetServerMajorVersion()		{ return g_nServerVersionMajor; }

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

CMsgServerDlg::CMsgServerDlg(CWnd* pParent )
	: CDialog(CMsgServerDlg::IDD, pParent)
{
	m_sKernelState = _T("");
	m_sShellState = _T("");
	m_sTalk = _T("");
	m_sText = _T("");
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_nState		= SHELLSTATE_NONE;
	m_nTextLines	= 0;
	m_pMsgPort		= NULL;
	m_pInterPort		= NULL;
	m_pDbThread		= NULL;
	m_pSocketThread	= NULL;
	m_pWorldThread	= NULL;

	m_hMutexThread	= NULL;

	m_nAllPlayers	= 0;
	m_nMaxPlayers	= 0;

	m_szServer[0]	= 0;
	memset(&m_FileInfo, 0, sizeof(m_FileInfo));
}

void CMsgServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_KERNEL, m_sKernelState);
	DDX_Text(pDX, IDC_SHELL, m_sShellState);
	DDX_Text(pDX, IDC_TALK, m_sTalk);
	DDX_Text(pDX, IDC_TEXT, m_sText);
}

BEGIN_MESSAGE_MAP(CMsgServerDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_SEND, OnSend)
END_MESSAGE_MAP()

BOOL CMsgServerDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

#if	!defined(PALED_DEBUG)
#ifdef _DEBUG
	this->MessageBox("This server version is for internal use only. Running it outside is strictly forbidden!", "Warning", MB_OK|MB_ICONEXCLAMATION);
#endif
#endif

	m_xTranslator.Install();

	memset(&g_stat, 0, sizeof(g_stat));
	DateTime(m_szStartServer, time(NULL));

	FILE* pFile = fopen("port.dat", "rb");
	if(pFile)
		fclose(pFile);
	else
	{
	m_hMutexServer = ::CreateMutex(NULL, false, "EudemonsServer");
	if (m_hMutexServer)
	{
		if (ERROR_ALREADY_EXISTS == ::GetLastError())
		{
			::ReleaseMutex(m_hMutexServer);
			::CloseHandle(m_hMutexServer);
			m_hMutexServer = NULL;
			MessageBox("Repeat run game server!");
			this->EndDialog(-1);
			return false;
		}
	}
	else
	{
		MessageBox("Create mutex failed!");
		this->EndDialog(-1);
		return false;
	}
	}

#ifdef	DEBUG_MULTITHREAD
	m_hMutexThread    =::CreateMutex(NULL, false, "FW_DEBUG_MULTITHREAD");
	if(!m_hMutexThread)
	{
		PrintText("Create mutex handle failed!");
		return false;
	}
#endif
	if(!LoadConfigIni())
	{
		LOGMSG("Load config.ini failed!");
		return false;
	}
	if(!CMessagePort::InitPortSet(MSGPORT_MAPGROUP_FIRST + CONFIG.MAPGROUP_SIZE))
	{
		LOGMSG("Initial intra message port failed!");
		return false;
	}

	CString strFile = AfxGetAppName();
	strFile += ".exe";
	ReadVersionInfo(strFile);
	g_nServerVersion		= LOWORD(m_FileInfo.dwFileVersionLS);
	g_nServerVersionMajor	= LOWORD(m_FileInfo.dwFileVersionMS);

	CString strTitle;
	strTitle.Format("%s V%d.%d C%d.%d  - %s (%s %s)", (LPCTSTR)m_strComments,
					HIWORD(m_FileInfo.dwFileVersionMS), LOWORD(m_FileInfo.dwFileVersionMS),
					HIWORD(m_FileInfo.dwFileVersionLS), LOWORD(m_FileInfo.dwFileVersionLS),
					GetServerSetting() + SETTING_SERVERNAME, __DATE__, __TIME__);
	SetWindowText(strTitle);
	SafeCopy(g_szTitle, strTitle.GetBuffer(strTitle.GetLength()), 128);

	InitLog(strTitle, LOGFILE_FILENAME, time(NULL));

	m_pMsgPort = CMessagePort::GetInterface(MSGPORT_SHELL);
	m_pMsgPort->Open();
	m_nState	= SHELLSTATE_INIT;

	int i;
	for(i = 0; i < CONFIG.MAPGROUP_SIZE + MSGPORT_MAPGROUP_FIRST; i++)
		DeadLoopSet().Push(DEADLOOP());

	CreateDirectory(LOGFILE_DIR, NULL);
	CreateDirectory("crimelog", NULL);
	CreateDirectory("errorlog", NULL);
	CreateDirectory("d_log", NULL);
	{
		time_t	tNow	= time(NULL);
		tm*		pTm		= localtime(&tNow);
		int		nYear		= pTm->tm_year + 1900;
		int		nMonth		= pTm->tm_mon + 1;
		int		nNextYear	= nYear;
		int		nNextMonth	= nMonth + 1;
		if(nMonth == 12)
		{
			nNextMonth	= 1;
			nNextYear	= nYear + 1;
		}
		char	szDir[256];
		sprintf(szDir, "errorlog/%d-%d", nYear, nMonth);
		CreateDirectory(szDir, NULL);
		sprintf(szDir, "errorlog/%d-%d", nNextYear, nNextMonth);
		CreateDirectory(szDir, NULL);
		sprintf(szDir, "d_log/%d-%d", nYear, nMonth);
		CreateDirectory(szDir, NULL);
		sprintf(szDir, "d_log/%d-%d", nNextYear, nNextMonth);
		CreateDirectory(szDir, NULL);
		sprintf(szDir, "syslog/%d-%d", nYear, nMonth);
		CreateDirectory(szDir, NULL);
		sprintf(szDir, "syslog/%d-%d", nNextYear, nNextMonth);
		CreateDirectory(szDir, NULL);
	}

	LOGMSG("\n\n\n=================================================================");
	LOGMSG(strTitle);
	LOGMSG("=================================================================");

	CAnalyst::Instance()->Register(0, 1, "SQL SELECT statistics");
	CAnalyst::Instance()->Register(1, 1, "SQL INSERT statistics");
	CAnalyst::Instance()->Register(2, 1, "SQL UPDATE statistics");
	CAnalyst::Instance()->Register(3, 1, "SQL DELETE statistics");
	CAnalyst::Instance()->Register(4, 1, "DB Execute SQL statistics");
	CAnalyst::Instance()->Register(5, 2, "SOCKET bytes statistics");
	CAnalyst::Instance()->Register(7, 1, "MapGroup OnTimer");
	CAnalyst::Instance()->Register(8, 1, "UserLogin:MapGroup");
	CAnalyst::Instance()->Register(10, 1, "Npc:WalkEx");
	CAnalyst::Instance()->Register(11, 1, "User::OnTimer");
	CAnalyst::Instance()->Register(12, 1, "Monster::OnTimer");
	CAnalyst::Instance()->Register(13, 1, "Eudemon::OnTimer");
	CAnalyst::Instance()->Register(17, 1, "EudOnTimerBattle");
	CAnalyst::Instance()->Register(14, 1, "PhyAttack");
	CAnalyst::Instance()->Register(15, 1, "MgcAttack");
	CAnalyst::Instance()->Register(16, 1, "BattleHand2Hand");

	SetTimer(1, 200, NULL);

	return TRUE;
}

void CMsgServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else if ((nID & 0xFFF0) == SC_CLOSE)
	{
		PostMessage(WM_COMMAND, IDCANCEL);
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CMsgServerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CMsgServerDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CMsgServerDlg::OnTimer(UINT nIDEvent)
{
#ifdef	DEBUG_MULTITHREAD
	if(::WaitForSingleObject(m_hMutexThread, INFINITE) == WAIT_ABANDONED)
		return ;
#endif

	static	int nLock = 0;
	if(nIDEvent == 1 && nLock <= 0)
	{
		nLock++;

		if(m_pMsgPort)
			Process();

		DEBUG_TRY
		if(m_pInterPort)
			ProcessInterMsg();
		DEBUG_CATCH("ProcessInterMsg()")

		extern long				g_nRestart;
		switch(m_nState)
		{
		case	SHELLSTATE_NONE:
			{
				m_nState	= SHELLSTATE_END;
			}
			break;
		case	SHELLSTATE_INIT:
			{
				m_nState	= SHELLSTATE_CLOSEKERNEL;

				CAnalyst::InitClock(0);
				PrintText("0. Init Database thread...");
				m_pDbThread = new CDBThread(CMessagePort::GetInterface(MSGPORT_DBSERVICE));
				if(!m_pDbThread)
					break;
				if(!m_pDbThread->CreateThread(false))
					break;

				PrintText("1. Init world thread...");
				m_pWorldThread = new CWorldThread(CMessagePort::GetInterface(MSGPORT_WORLD));
				if(!m_pWorldThread)
					break;
				if(!m_pWorldThread->CreateThread(false))
					break;

				PrintText("2. Init map group thread...");
				int i;
				for(i = 0; i < CONFIG.MAPGROUP_SIZE; i++)
				{
					CMapGroupThread* pThread = new CMapGroupThread(CMessagePort::GetInterface(i + MSGPORT_MAPGROUP_FIRST));
					if(!pThread)
						break;
					m_setMapGroupThread.push_back(pThread);
					if(!pThread->CreateThread(false))
						break;

					SYSTEM_INFO	info;
					::GetSystemInfo(&info);
					if(info.dwNumberOfProcessors > 1)
					{
						if(!pThread->SetThreadPriority(THREAD_PRIORITY_ABOVE_NORMAL))
							break;
					}
				}
				if(i < CONFIG.MAPGROUP_SIZE)
					break;

				PrintText("3. Init socket thread...");
				m_pSocketThread = new CSocketThread(CMessagePort::GetInterface(MSGPORT_SOCKET));
				if(!m_pSocketThread)
					break;
				if(!m_pSocketThread->CreateThread(false))
					break;
				PrintText("Init OK.");

				m_pDbThread->ResumeThread();
				m_pWorldThread->ResumeThread();
				for( i = 0; i < CONFIG.MAPGROUP_SIZE; i++)
					m_setMapGroupThread[i]->ResumeThread();
				m_pSocketThread->ResumeThread();
				PrintText("All thread start OK.");
				WritePlayerOnline(m_szServer);

				m_nState	= SHELLSTATE_RUNNING;
			}
			break;
		case	SHELLSTATE_RUNNING:
			{
				const int nSecsPerLogin = 5*60;
				if(m_tStat5Min.ToNextTime(nSecsPerLogin))
				{
					m_nLoginPlayers		= InterlockedExchange(&g_stat.nLoginPlayers, 0);
					m_nLogoutPlayers	= InterlockedExchange(&g_stat.nLogoutPlayers, 0);

					LOGMSG("\n-----------------------------------------------\n"
							"%s"
							"-----------------------------\n"
							"%s"
							"-----------------------------------------------\n",
							m_sShellState, m_sKernelState);

					CAnalyst::Instance()->Report();
					CAnalyst::Instance()->Reset();
					WritePlayerOnline(m_szServer);
				}
				const int nSecsPerUpdate = 5;
				if(m_tStat.ToNextTime(nSecsPerUpdate))
				{
					long lDatabaseTime	= ::InterlockedExchange(&s_nDatabaseTimeSum, 0);

					memcpy(&m_stat, &g_stat, sizeof(g_stat));

					STAT_STRUCT stat;
					memset(&stat, 0L, sizeof(STAT_STRUCT));
					stat.nAllPlayers	= m_stat.nAllPlayers;
					memcpy(&g_stat, &stat, sizeof(STAT_STRUCT));

					SafeCopy(m_stat.szStartServer, m_szStartServer, 20);
					DateTime(m_stat.szCurr, time(NULL));
					m_nAllPlayers = m_stat.nAllPlayers;
					if(m_stat.nMaxPlayers)
						m_nMaxPlayers = m_stat.nMaxPlayers;

					m_sShellState.Format("start server: %s\r\n"
											"current: %s\r\n\r\n"
											"socket thread: %3d(max:%d)\r\n"
											"world thread:  %3d(max:%d)\r\n"
											"map group 0 thread: %3d(max:%d)[%3d]\r\n"
											"map group 1 thread: %3d(max:%d)\r\n"
											"map group 2 thread: %3d(max:%d)\r\n"
											"map group 3 thread: %3d(max:%d)\r\n"
											"map group 4 thread: %3d(max:%d)\r\n"
											"debug [%d][%d][%d][%d][%d]\r\n"
											"OnTimer [%3d] Database [%3d]\r\n"
											, m_stat.szStartServer
											, m_stat.szCurr
											, m_stat.nSocketTimes ? m_stat.nAllSocketMS/m_stat.nSocketTimes : 0
												, m_stat.nMaxSocketMS
											, m_stat.nWorldTimes ? m_stat.nAllWorldMS/m_stat.nWorldTimes : 0
												, m_stat.nMaxWorldMS
											, m_stat.setMapGroupTimes[0] ? m_stat.setAllMapGroupMS[0]/m_stat.setMapGroupTimes[0] : 0
												, m_stat.setMaxMapGroupMS[0]
												, m_stat.nPacketID
											, m_stat.setMapGroupTimes[1] ? m_stat.setAllMapGroupMS[1]/m_stat.setMapGroupTimes[1] : 0
												, m_stat.setMaxMapGroupMS[1]
											, m_stat.setMapGroupTimes[2] ? m_stat.setAllMapGroupMS[2]/m_stat.setMapGroupTimes[2] : 0
												, m_stat.setMaxMapGroupMS[2]
											, m_stat.setMapGroupTimes[3] ? m_stat.setAllMapGroupMS[3]/m_stat.setMapGroupTimes[3] : 0
												, m_stat.setMaxMapGroupMS[3]
											, m_stat.setMapGroupTimes[4] ? m_stat.setAllMapGroupMS[4]/m_stat.setMapGroupTimes[4] : 0
												, m_stat.setMaxMapGroupMS[4]
											, m_stat.setDebug[0], m_stat.setDebug[1], m_stat.setDebug[2], m_stat.setDebug[3], m_stat.setDebug[4]
											, m_stat.setMapGroupTimerMS[0], lDatabaseTime
											);
					m_sKernelState.Format("players: %3d(max:%d)\r\n"
											"login: %d/5min, logout: %d/5min\r\n\r\n"
											"socket bytes: %3d/s (pps: %d)\r\n"
											"npc socket bytes: %3d/s (pps: %d)\r\n"
											, m_nAllPlayers, m_nMaxPlayers
											, m_stat.nLoginPlayers, m_stat.nLogoutPlayers
											, m_stat.nSocketBytes/nSecsPerUpdate, m_stat.nSocketPackets/nSecsPerUpdate
											, m_stat.nNpcSocketBytes/nSecsPerUpdate, m_stat.nNpcSocketPackets/nSecsPerUpdate
											);
					UpdateData(false);

					IMessagePort* pPort = CMessagePort::GetInterface(MSGPORT_MAPGROUP_FIRST);
					if(pPort && !pPort->IsOpen())
						m_nState = SHELLSTATE_CLOSEKERNEL;

					char	szText[256];
					sprintf(szText, "%s %u\n", m_szServer, CMessagePort::GetQueueSize(MSGPORT_MAPGROUP_FIRST) / 10000);
					FILE* pFile = fopen(ONLINE_FILENAME, "wt");
					if(pFile)
					{
						fprintf(pFile, szText);
						fprintf(pFile, m_sShellState);
						fprintf(pFile, "\n\n");
						fprintf(pFile, m_sKernelState);
						fclose(pFile);
					}
				}

				extern long g_nMessagePortErrorCount;
				if(g_nMessagePortErrorCount > 0 && g_nMessagePortErrorCount%50000 == 0)
				{
					InterlockedExchange(&g_nMessagePortErrorCount, 0);

					PrintText("Message pipe block, server may be slowly!!!");
					LOGERROR("dump all call stack:");
					while(DeadLoopSet()[MSGPORT_MAPGROUP_FIRST].size())
						LOGERROR("* %s", (LPCTSTR)DeadLoopSet()[MSGPORT_MAPGROUP_FIRST].pop());
				}

				extern long g_nRestart;
				if(g_nRestart)
					m_nState = SHELLSTATE_CLOSEKERNEL;
			}
			break;
		case	SHELLSTATE_CLOSEKERNEL:
			{
				PrintText("Kernel logic closing...");
				int	nData = 0;
				m_pMsgPort->Send(MSGPORT_MAPGROUP_FIRST, MAPGROUP_CLOSELOGIC, VARTYPE_INT, &nData);
				m_tCloseKernel.Startup(20);
				m_nState	= SHELLSTATE_WAITKERNEL;
			}
			break;
		case	SHELLSTATE_WAITKERNEL:
			{
				if(m_tCloseKernel.ToNextTime())
				{
					PrintText("Kernel logic close timeup.");
					m_nState	= SHELLSTATE_CLOSING;
				}
			}
			break;
		case	SHELLSTATE_CLOSING:
			{
				PrintText("Kernel closing...");

				int i;
				if(m_pSocketThread)
					m_pSocketThread->CloseThread();
				for( i = 0; i < m_setMapGroupThread.size(); i++)
					m_setMapGroupThread[i]->CloseThread();
				if(m_pWorldThread)
					m_pWorldThread->CloseThread();
				if(m_pSocketThread)
				{
					if(m_pSocketThread->CloseThread(CLOSETHREAD_MILLISECS))
						PrintText("Close socket OK.");
					else
						PrintText("Close socket failed!");
					SAFE_DELETE(m_pSocketThread);
					Process();
				}
				for( i = 0; i < m_setMapGroupThread.size(); i++)
				{
					char szText[1024];
					if(m_setMapGroupThread[i]->CloseThread(CLOSETHREAD_MILLISECS))
						sprintf(szText, "Close map group thread[%d] OK.", i);
					else
						sprintf(szText, "Close map group thread[%d] failed!", i);
					PrintText(szText);
					SAFE_DELETE(m_setMapGroupThread[i]);
					Process();
				}
				if(m_pWorldThread)
				{
					if(m_pWorldThread->CloseThread(CLOSETHREAD_MILLISECS))
						PrintText("Close world thread OK.");
					else
						PrintText("Close world thread failed!");
					SAFE_DELETE(m_pWorldThread);
					Process();
				}

				Sleep(20000);
				if(m_pDbThread)
				{
					if(m_pDbThread->CloseThread(CLOSETHREAD_MILLISECS))
						PrintText("Close database thread OK.");
					else
						PrintText("Close database thread failed!");
					SAFE_DELETE(m_pDbThread);
					Process();
				}

				if (m_hMutexServer)
				{
					::WaitForSingleObject(m_hMutexServer, 10*1000);
					::ReleaseMutex(m_hMutexServer);
					::CloseHandle(m_hMutexServer);
					m_hMutexServer = NULL;
				}

				PrintText("Flush all cache buffer to file.");
				CacheFile_Release();

				PrintText("Server is over, close all  after 3 second!");
				Process();

				m_pMsgPort->Close();
				CMessagePort::ClearPortSet();
				m_pMsgPort = NULL;

				if(m_pInterPort)
				{
					SAFE_DELETE(m_pInterPort);
				}

				m_nState	= SHELLSTATE_END;
			}
			break;
		case	SHELLSTATE_END:
			{
				KillTimer(1);
#ifdef	DEBUG_MULTITHREAD
	if(m_hMutexThread)
	{
		::CloseHandle(m_hMutexThread);
		m_hMutexThread = NULL;
	}
#endif
				Sleep(3000);

				if(g_nRestart)
					::ShellExecute(m_hWnd, NULL, AfxGetAppName(), NULL, NULL, SW_SHOWNORMAL);

				CDialog::OnOK();
			}
			break;
		default:
			ASSERT(!"switch(m_nState)");
		}

		nLock--;
	}

#ifdef	DEBUG_MULTITHREAD
	::ReleaseMutex(m_hMutexThread);
#endif

	CDialog::OnTimer(nIDEvent);
}

void CMsgServerDlg::OnCancel()
{
	PrintText("CLOSE key pressed");
	if(AfxMessageBox("Are you sure?", MB_OKCANCEL | MB_DEFBUTTON2) == IDOK)
	{
		m_nState	= SHELLSTATE_CLOSEKERNEL;
		PrintText("Server closing...");
	}

}

void CMsgServerDlg::OnSend()
{
	this->UpdateData(TRUE);
	if(m_pMsgPort)
	{
		m_pMsgPort->Send(MSGPORT_WORLD, WORLD_SHELLTALK, STRING_TYPE((LPCTSTR)m_sTalk), (LPCTSTR)m_sTalk);
	}
}

bool CMsgServerDlg::Process()
{
	char			buf[SHELL_MESSAGESIZE];
	CMessageStatus	cStatus;

	DEBUG_TRY
	while(m_pMsgPort->Recv(PORT_ANY, PACKET_ANY, STRUCT_TYPE(buf), buf, &cStatus))
	{
		if(ProcessMsg(cStatus.m_nPacket, buf, cStatus.m_nVarType, cStatus.m_nPortFrom))
			return true;

		PrintText("ERROR: CMsgServerDlg::Process() ProcessMsg()");
		return false;
	}
	DEBUG_CATCH("CMsgServerDlg::Process()")

	return true;
}

bool CMsgServerDlg::ProcessInterMsg()
{
	if(!m_pInterPort)
		return false;

	char			buf[SHELL_MESSAGESIZE];
	CMessageStatus	cStatus;

	DEBUG_TRY
	if(!m_pInterPort->IsOpen())
	{
		if(!m_pInterPort->Open())
			return false;
	}

	while(m_pInterPort->Recv(PORT_ANY, PACKET_ANY, STRUCT_TYPE(buf), buf, &cStatus))
	{
		switch(cStatus.m_nPacket)
		{
		case	QUERY_STATUS:
			{
				m_pInterPort->Send(cStatus.m_nPortFrom, ACK_TITLE, STRING_TYPE(m_szServer), m_szServer);
				m_pInterPort->Send(cStatus.m_nPortFrom, ACK_SHELLMSG, STRING_TYPE(m_sShellState), m_sShellState);
				m_pInterPort->Send(cStatus.m_nPortFrom, ACK_KERNELMSG, STRING_TYPE(m_sKernelState), m_sKernelState);
				m_pInterPort->Send(cStatus.m_nPortFrom, ACK_TEXT, STRING_TYPE(m_sText), m_sText);
			}
			break;
		case	QUERY_COMMOND:
			{
				LPCTSTR pStr = (LPCTSTR)buf;
				CString str;
				str.Format("[remote]%s", pStr);
				PrintText(str);
				m_pMsgPort->Send(MSGPORT_WORLD, WORLD_SHELLTALK, STRING_TYPE(pStr), pStr);
			}
			break;
		default:
			PrintText("CMsgServerDlg::ProcessInterMsg()");
			return false;
		}
	}
	DEBUG_CATCH("CMsgServerDlg::Process()")

	return true;
}

void CMsgServerDlg::PrintText(LPCTSTR szMsg)
{
	if(m_nTextLines >= TEXTWINDOW_SIZE)
	{
		int nPos = m_sText.Find("\n", 0);
		if(nPos != -1)
			m_sText = m_sText.Mid(nPos + 1);
	}

	char	buf[20];
	DateTime(buf);
	m_sText += buf+11;
	m_sText += "[";
	m_sText += szMsg;
	m_sText += "]";
	m_sText += "\r\n";
	m_nTextLines++;

	UpdateData(false);

	LOGMSG("SHELL: %s", szMsg);
}

bool CMsgServerDlg::ProcessMsg(OBJID idPacket, void* pMsg, int nType, int nSource)
{
	switch(idPacket)
	{
	case	SHELL_PRINTTEXT:
		{
			PrintText((char*)pMsg);
		}
		break;
	case	SHELL_KERNELSTATE:
		{
			m_sKernelState = (char*)pMsg;
			UpdateData(false);
		}
		break;
	default:
		LOGERROR("Shell process invalid msg [%d].", idPacket);
		return false;
	}
	return true;
}

bool CMsgServerDlg::LoadConfigIni()
{
	if(!LoadServerSetting())
		return false;

	CONFIG.MAPGROUP_SIZE	= 1;
	return true;
}

static void WritePlayerOnline(const char* szServerName)
{
	time_t	tNow;
	time(&tNow);
	tm*		pTm		= localtime(&tNow);

	char	szFile[256] = "";
	sprintf(szFile, "%s %d-%02d-%02d.txt", "playeronline\\playeronline", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday);
	if(_access(szFile, 0) == -1)
	{
		FILE*	pFile	= fopen(szFile, "a+");
		if(pFile)
		{
			fprintf(pFile, "date servername currentplayers limitmaxplayer\n");
			fclose(pFile);
		}
	}

	FILE*	pFile	= fopen(szFile, "a+");
	if(pFile)
	{
		long	nPlayers	= g_stat.nAllPlayers;
		int		nShow		= g_dwMaxPlayer;
		if(nPlayers >= 1000 && nShow > 1000 && nPlayers < g_dwMaxPlayer)
			nShow	= (int)(nPlayers / ((double)(nPlayers - 1000) / (nShow - 1000) * 0.1f + 0.9));
		if(nPlayers < 1100 && nShow > 1000)
			nShow	= 1100;
		if(nPlayers > nShow)
			nShow	= nPlayers;
		fprintf(pFile, "%02d:%02d:%02d %s %d %d\n", pTm->tm_hour, pTm->tm_min, pTm->tm_sec, szServerName, nPlayers, nShow);
		fclose(pFile);
	}

	ReadGameServerCfg(&g_dwMaxPlayer, NULL, NULL);
}

static BOOL GetTranslationId(LPVOID lpData, UINT unBlockSize, WORD wLangId, DWORD& dwId, BOOL bPrimaryEnough)
{
	LPWORD lpwData;
	for(lpwData = (LPWORD)lpData; (LPBYTE)lpwData < ((LPBYTE)lpData)+unBlockSize; lpwData+=2)
	{
		if(*lpwData == wLangId)
		{
			dwId = *((DWORD*)lpwData);
			return TRUE;
		}
	}

	if(!bPrimaryEnough)
		return FALSE;

	for(lpwData = (LPWORD)lpData; (LPBYTE)lpwData < ((LPBYTE)lpData)+unBlockSize; lpwData+=2)
	{
		if(((*lpwData)&0x00FF) == (wLangId&0x00FF))
		{
			dwId = *((DWORD*)lpwData);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CMsgServerDlg::ReadVersionInfo(LPCTSTR szFile)
{
	DWORD	dwHandle;
	DWORD	dwFileVersionInfoSize = ::GetFileVersionInfoSize((LPTSTR)szFile, &dwHandle);
	if(!dwFileVersionInfoSize)
		return FALSE;

	LPBYTE	lpData = new BYTE[dwFileVersionInfoSize];
	if(!lpData)
		return FALSE;

	try
	{
		if(!::GetFileVersionInfo((LPTSTR)szFile, dwHandle, dwFileVersionInfoSize, lpData))
			throw FALSE;

		LPVOID	lpInfo;
		UINT	unInfoLen;
		if(::VerQueryValue(lpData, "\\", &lpInfo, &unInfoLen))
		{
			ASSERT(unInfoLen == sizeof(m_FileInfo));
			if(unInfoLen == sizeof(m_FileInfo))
				memcpy(&m_FileInfo, lpInfo, sizeof(m_FileInfo));
		}

		::VerQueryValue(lpData, "\\VarFileInfo\\Translation", &lpInfo, &unInfoLen);
		DWORD	dwLangCode = 0;
		if(!GetTranslationId(lpInfo, unInfoLen, GetUserDefaultLangID(), dwLangCode, FALSE))
		{
			if(!GetTranslationId(lpInfo, unInfoLen, GetUserDefaultLangID(), dwLangCode, TRUE))
			{
				if(!GetTranslationId(lpInfo, unInfoLen, MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL), dwLangCode, TRUE))
				{
					if(!GetTranslationId(lpInfo, unInfoLen, MAKELANGID(LANG_ENGLISH, SUBLANG_NEUTRAL), dwLangCode, TRUE))
						dwLangCode = *((DWORD*)lpInfo);
				}
			}
		}

		CString	strSubBlock;
		strSubBlock.Format("\\StringFileInfo\\%04X%04X\\", dwLangCode&0x0000FFFF, (dwLangCode&0xFFFF0000)>>16);

		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"CompanyName"), &lpInfo, &unInfoLen))
			m_strCompanyName = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"FileDescription"), &lpInfo, &unInfoLen))
			m_strFileDescription = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"FileVersion"), &lpInfo, &unInfoLen))
			m_strFileVersion = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"InternalName"), &lpInfo, &unInfoLen))
			m_strInternalName = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"LegalCopyright"), &lpInfo, &unInfoLen))
			m_strLegalCopyright = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"OriginalFileName"), &lpInfo, &unInfoLen))
			m_strOriginalFileName = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"ProductName"), &lpInfo, &unInfoLen))
			m_strProductName = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"ProductVersion"), &lpInfo, &unInfoLen))
			m_strProductVersion = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"Comments"), &lpInfo, &unInfoLen))
			m_strComments = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"LegalTrademarks"), &lpInfo, &unInfoLen))
			m_strLegalTrademarks = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"PrivateBuild"), &lpInfo, &unInfoLen))
			m_strPrivateBuild = CString((LPCTSTR)lpInfo);
		if(::VerQueryValue(lpData, (LPTSTR)(LPCTSTR)(strSubBlock+"SpecialBuild"), &lpInfo, &unInfoLen))
			m_strSpecialBuild = CString((LPCTSTR)lpInfo);

		delete lpData;
	}
	catch(BOOL)
	{
		delete lpData;
		return FALSE;
	}

	return TRUE;
}
