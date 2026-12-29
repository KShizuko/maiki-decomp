#include "stdafx.h"
#include "myshell.h"
#include "DlgLog.h"

#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

static void LogPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

static void LogPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgLog::CDlgLog(CWnd* pParent )
	: CDialog(CDlgLog::IDD, pParent)
{
	m_EdtHbr = CreateSolidBrush ( RGB ( 0, 0, 0 ) ) ;
	m_bFirst = true ;
	m_nLastLine = 0 ;
	m_nLogChannel = 0 ;
	m_dwNextLogTime = 0 ;
}


void CDlgLog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1261, m_LogHelp);
	DDX_Control(pDX, 1259, m_LogSys);
	DDX_Control(pDX, 1260, m_LogMy);
	DDX_Control(pDX, 1258, m_LogTeam);
	DDX_Control(pDX, 1255, m_LogS);
	DDX_Control(pDX, 1254, m_LogG);
	DDX_Control(pDX, 1257, m_LogFrd);
	DDX_Control(pDX, 1256, m_LogFac);
	DDX_Control(pDX, 1253, m_LogAll);
	DDX_Control(pDX, 1252, m_LogClose);
	DDX_Control(pDX, 1251, m_LogDelAll);
	DDX_Control(pDX, 1250, m_LogDel);
	DDX_Control(pDX, 1249, m_LogRecord);
	DDX_Control(pDX, 1093, m_LogData);
	DDX_Control(pDX, 1099, m_LogFile);
}


BEGIN_MESSAGE_MAP(CDlgLog, CDialog)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(1099, OnSelchangeLogFile)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(1250, OnLogDel)
	ON_BN_CLICKED(1251, OnLogDelall)
	ON_BN_CLICKED(1249, OnLogRecord)
	ON_BN_CLICKED(1252, OnLogClose)
	ON_BN_CLICKED(1254, OnLogLogg)
	ON_BN_CLICKED(1255, OnLogLogs)
	ON_BN_CLICKED(1256, OnLogLogfac)
	ON_BN_CLICKED(1257, OnLogLogfrd)
	ON_BN_CLICKED(1258, OnLogLogteam)
	ON_BN_CLICKED(1253, OnLogLogall)
	ON_BN_CLICKED(1259, OnLogLogsys)
	ON_BN_CLICKED(1260, OnLogLogmy)
	ON_BN_CLICKED(1261, OnLogHelp)
	ON_WM_SETCURSOR()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
	ON_CBN_DROPDOWN(1099, OnDropdownLogFile)
END_MESSAGE_MAP()

BOOL CDlgLog::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgLog::IDD ) ;
	g_objFontScale.Adjust ( &m_LogHelp, 1261 ) ;
	g_objFontScale.Adjust ( &m_LogSys, 1259 ) ;
	g_objFontScale.Adjust ( &m_LogMy, 1260 ) ;
	g_objFontScale.Adjust ( &m_LogTeam, 1258 ) ;
	g_objFontScale.Adjust ( &m_LogS, 1255 ) ;
	g_objFontScale.Adjust ( &m_LogG, 1254 ) ;
	g_objFontScale.Adjust ( &m_LogFrd, 1257 ) ;
	g_objFontScale.Adjust ( &m_LogFac, 1256 ) ;
	g_objFontScale.Adjust ( &m_LogAll, 1253 ) ;
	g_objFontScale.Adjust ( &m_LogClose, 1252 ) ;
	g_objFontScale.Adjust ( &m_LogDelAll, 1251 ) ;
	g_objFontScale.Adjust ( &m_LogDel, 1250 ) ;
	g_objFontScale.Adjust ( &m_LogRecord, 1249 ) ;
	g_objFontScale.Adjust ( &m_LogData, 1093 ) ;
	g_objFontScale.Adjust ( &m_LogFile, 1099 ) ;

	LOGFONT lf ;
	m_LogData.GetFont ()->GetLogFont ( &lf ) ;
	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "Japanese" ) == 0 )
	{
		CFont font ;
		lf.lfHeight = -14 ;
		lf.lfCharSet = SHIFTJIS_CHARSET ;
		font.CreateFontIndirect ( &lf ) ;
		m_LogData.SetFont ( &font ) ;
	}
	CDlgLog::SetTimer ( 0x113, 30, NULL ) ;
	CDlgLog::LoadBk ( 0 ) ;
	m_bScrollClick = false ;
	return TRUE;
}

void CDlgLog::OnDestroy()
{
	CDialog::OnDestroy();
	CDlgLog::DestroyBk () ;
	if (m_Hbr)
		DeleteObject( m_Hbr ) ;

	if ( m_EdtHbr )
		DeleteObject ( m_EdtHbr ) ;
}

void CDlgLog::SetLog(BYTE btType)
{
	switch ( btType )
	{
	case 0:
		{
			m_LogFile.ResetContent () ;
			int nAmount = g_objGameMsg.m_objChatLog.GetLogFileAmount () ;
			for ( int i = 0; i < nAmount; i++ )
			{
				ChatLogFile* pLogFile ;
				pLogFile = g_objGameMsg.m_objChatLog.GetLogFileByIndex ( i ) ;
				if ( pLogFile != NULL )
				{
					char strTemp[64] ;
					sprintf ( strTemp, "%d-%d-%d", pLogFile->nYear, pLogFile->nMonth, pLogFile->nDay ) ;
					m_LogFile.InsertString ( 0, strTemp ) ;
				}
			}
			m_LogFile.SetCurSel ( 0 ) ;
			CDlgLog::OnSelchangeLogFile () ;
		}
		break ;
	case 1:
		{
			int nCurIndex = m_LogData.LineIndex ( m_LogData.GetFirstVisibleLine () ) ;
			int nLineAmount = g_objGameMsg.m_objChatLog.GetLineAmount () ;
			CString strText ;
			for ( int i = m_nLastLine; i < nLineAmount && i < m_nLastLine + 40; i++ )
			{
				ChatLogLine* pLogLine ;
				pLogLine = g_objGameMsg.m_objChatLog.GetLineByIndex ( i ) ;
				if ( pLogLine != NULL && g_objGameMsg.m_objChatLog.TestLine ( m_nLogChannel, pLogLine ))
				{
					int nLastSel = m_LogData.GetWindowTextLength () ;
					if ( nLastSel > 20000 )
					{
						int nCut = nLastSel - 20000 ;
						int nCutLen = 0 ;
						for ( int nLine = 0; nCutLen < nCut; nLine++ )
							nCutLen += m_LogData.LineLength ( nLine ) ;
						m_LogData.SetSel ( 0, nCutLen + 1, true ) ;
						strText = "" ;
						m_LogData.ReplaceSel ( strText ) ;
						nLastSel = m_LogData.GetWindowTextLength () ;
					}
					m_LogData.SetSel ( nLastSel, nLastSel, true ) ;
					strText = pLogLine->szTxt ;
					strText.Insert ( strText.GetLength (), "\r\n\r\n" ) ;
					m_LogData.ReplaceSel ( strText ) ;
				}
			}
			m_LogData.SetSel ( nCurIndex, nCurIndex ) ;
			if ( m_nLastLine + 40 < nLineAmount )
			{
				m_nLastLine += 40 ;
				m_dwNextLogTime = TimeGet () + 1000 ;
			}
			else
				m_nLastLine = nLineAmount ;
			m_LogData.PostMessage ( WM_VSCROLL, SB_BOTTOM, 0 ) ;
		}
		break ;
	}
}

void CDlgLog::OnSelchangeLogFile()
{
	LogPlayLayoutSound ( &m_LogFile, m_LogFile.GetDlgCtrlID (), "SoundSelLog" ) ;
	ChatLogFile* pLogFile = g_objGameMsg.m_objChatLog.GetLogFileByIndex ( m_LogFile.GetCount () - m_LogFile.GetCurSel () - 1 ) ;
	if ( pLogFile != NULL )
	{
		m_nLastLine = 0 ;
		m_LogData.SetWindowText ( NULL ) ;
		g_objGameMsg.m_objChatLog.LoadLog ( pLogFile->szFileName ) ;
	}
}

HBRUSH CDlgLog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if ( nCtlColor == CTLCOLOR_DLG )
		return m_Hbr ;
	else
	{
		pDC->SetBkColor ( RGB ( 0, 0, 0 ) ) ;
		pDC->SetTextColor ( RGB ( 214, 213, 211 ) ) ;
		return m_EdtHbr ;
	}
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}

void CDlgLog::OnLogDel()
{
	LogPlayLayoutSound ( &m_LogDel, m_LogDel.GetDlgCtrlID (), "Sound" ) ;
	g_objGameMsg.m_objChatLog.DelLogLine(m_nLogChannel);
	m_LogData.SetWindowText ( NULL ) ;
	m_nLastLine = 0 ;
	CDlgLog::SetLog(1);
}

void CDlgLog::OnLogDelall()
{
	LogPlayLayoutSound ( &m_LogDelAll, m_LogDelAll.GetDlgCtrlID (), "Sound" ) ;
	ChatLogFile* pLogFile = g_objGameMsg.m_objChatLog.GetLogFileByIndex ( m_LogFile.GetCount () - m_LogFile.GetCurSel () - 1 ) ;
	if ( pLogFile != NULL )
		g_objGameMsg.m_objChatLog.DelLogFile ( pLogFile->szFileName ) ;
}

void CDlgLog::OnLogRecord()
{
	LogPlayLayoutSound ( &m_LogRecord, m_LogRecord.GetDlgCtrlID (), "Sound" ) ;
	if ( m_LogRecord.GetCheck () )
		g_objGameMsg.m_objChatLog.LogOn () ;
	else
		g_objGameMsg.m_objChatLog.LogOff () ;
}

void CDlgLog::OnLogClose()
{
	LogPlayLayoutSound ( &m_LogClose, m_LogClose.GetDlgCtrlID (), "Sound" ) ;
	LogPlayLayoutSound ( this, CDlgLog::IDD, "SoundClose" ) ;
	CDlgLog::ShowWindow ( SW_HIDE ) ;
}

void CDlgLog::SelectChannel(int nChannel)
{
	switch ( nChannel )
	{
	case _TXTATR_PRIVATE:
		CDlgLog::OnLogLogs () ;
		break ;
	case _TXTATR_TEAM:
		CDlgLog::OnLogLogteam () ;
		break ;
	case _TXTATR_SYNDICATE:
		CDlgLog::OnLogLogfac () ;
		break ;
	case _TXTATR_TALK:
		CDlgLog::OnLogLogg () ;
		break ;
	case _TXTATR_FRIEND:
		CDlgLog::OnLogLogfrd () ;
		break ;
	default:
		CDlgLog::OnLogLogall () ;
		break ;
	}
}

void CDlgLog::OnLogLogg()
{
	LogPlayLayoutSound ( &m_LogG, m_LogG.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_TALK != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_TALK ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogs()
{
	LogPlayLayoutSound ( &m_LogS, m_LogS.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_PRIVATE != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_PRIVATE ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogfac()
{
	LogPlayLayoutSound ( &m_LogFac, m_LogFac.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_SYNDICATE != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_SYNDICATE ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogfrd()
{
	LogPlayLayoutSound ( &m_LogFrd, m_LogFrd.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_FRIEND != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_FRIEND ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogteam()
{
	LogPlayLayoutSound ( &m_LogTeam, m_LogTeam.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_TEAM != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_TEAM ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogall()
{
	LogPlayLayoutSound ( &m_LogAll, m_LogAll.GetDlgCtrlID (), "Sound" ) ;
	if ( 0 != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = 0 ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::ResetBk(int nMode)
{
	m_LogHelp.SetBitmap ( m_hBmpHelp ) ;
	m_LogDel.SetBitmap ( m_hBmpDel ) ;
	m_LogDelAll.SetBitmap ( m_hBmpDelAll ) ;
	m_LogAll.SetBitmap ( m_hBmpAll ) ;
	m_LogFac.SetBitmap ( m_hBmpFac ) ;
	m_LogFrd.SetBitmap ( m_hBmpFrd ) ;
	m_LogG.SetBitmap ( m_hBmpG ) ;
	m_LogS.SetBitmap ( m_hBmpS ) ;
	m_LogTeam.SetBitmap ( m_hBmpTeam ) ;
	m_LogClose.SetBitmap ( m_hBmpClose ) ;
	m_LogMy.SetBitmap ( m_hBmpMy ) ;
	m_LogSys.SetBitmap ( m_hBmpSys ) ;

	CDlgLog::RedrawWindow () ;
}

void CDlgLog::OnLogLogsys()
{
	LogPlayLayoutSound ( &m_LogSys, m_LogSys.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_SYSTEM != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_SYSTEM ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::OnLogLogmy()
{
	LogPlayLayoutSound ( &m_LogMy, m_LogMy.GetDlgCtrlID (), "Sound" ) ;
	if ( _TXTATR_MY != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
		m_nLogChannel = _TXTATR_MY ;
		CDlgLog::SetLog ( 1 ) ;
		PopupCurChannel(m_nLogChannel);
	}
}

void CDlgLog::PopupCurChannel(int nChannels)
{
	CDlgLog::ResetBk(0);
	switch(nChannels)
	{
	case 0:
		m_LogAll.SetBitmap ( m_hBmpAllClick ) ;
		break;
	case 100:
		m_LogClose.SetBitmap ( m_hBmpCloseClick ) ;
		break;
	case 101:
		m_LogHelp.SetBitmap ( m_hBmpHelpClick ) ;
		break;
	case _TXTATR_TALK:
		m_LogG.SetBitmap ( m_hBmpGClick ) ;
		break;
	case _TXTATR_PRIVATE:
		m_LogS.SetBitmap ( m_hBmpSClick ) ;
		break;
	case _TXTATR_FRIEND:
		m_LogFrd.SetBitmap ( m_hBmpFrdClick ) ;
		break;
	case _TXTATR_TEAM:
		m_LogTeam.SetBitmap ( m_hBmpTeamClick ) ;
		break;
	case _TXTATR_SYNDICATE:
		m_LogFac.SetBitmap ( m_hBmpFacClick ) ;
		break;
	case _TXTATR_SYSTEM:
		m_LogSys.SetBitmap ( m_hBmpSysClick ) ;
		break;
	case _TXTATR_MY:
		m_LogMy.SetBitmap ( m_hBmpMyClick ) ;
		break;
	default:
		break;
	}
	CDlgLog::RedrawWindow () ;
}

void CDlgLog::OnLogHelp()
{
	LogPlayLayoutSound ( &m_LogHelp, m_LogHelp.GetDlgCtrlID (), "Sound" ) ;
}

LRESULT CDlgLog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgLog::PreTranslateMessage(MSG* pMsg)
{
	if ( ( pMsg->message == WM_NCLBUTTONDOWN || pMsg->message == WM_NCLBUTTONDBLCLK ) && pMsg->hwnd == m_LogData.GetSafeHwnd () )
	{
		m_bScrollClick = true ;
	}
	else if ( pMsg->message >= WM_LBUTTONDOWN && pMsg->message <= WM_LBUTTONUP )
	{
		char szName[64] = "" ;
		char szDir[128] ;
		::GetCurrentDirectory ( 128, szDir ) ;
		char szPath[512] ;
		sprintf ( szPath, "%s%s", szDir, "/data/interface/" ) ;
		::SetCurrentDirectory ( szPath ) ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		CRect rect ;
		m_LogHelp.GetWindowRect ( rect ) ;
		if ( rect.PtInRect ( pt ) )
		{
			strcpy ( szName, pMsg->message == WM_LBUTTONUP ? "Style01/Log/LogHelp.bmp" : "Style01/Log/LogHelpClick.bmp" ) ;
			HBITMAP hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
			m_LogHelp.SetBitmap ( hBmp ) ;
		}
		else
		{
			m_LogClose.GetWindowRect ( rect ) ;
			if ( rect.PtInRect ( pt ) )
			{
				strcpy ( szName, pMsg->message == WM_LBUTTONUP ? "Style01/Log/LogClose.bmp" : "Style01/Log/LogCloseClick.bmp" ) ;
				HBITMAP hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
				m_LogClose.SetBitmap ( hBmp ) ;
			}
		}
		::SetCurrentDirectory ( szDir ) ;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlgLog::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	if ( gpDlgShell != NULL )
		::SetCursor ( gpDlgShell->m_hCursorPoint ) ;
	return true ;
}

void CDlgLog::LoadBk(int nMode)
{
	char szName[64] = "" ;
	char strMain[8] ;
	strcpy ( strMain, "Main" ) ;
	char szDir[128] ;
	::GetCurrentDirectory ( 128, szDir ) ;
	char szPath[512] ;
	sprintf ( szPath, "%s%s", szDir, "/data/interface/" ) ;
	::SetCurrentDirectory ( szPath ) ;

	strcpy ( szName, "Style01/Log/LogBG.bmp" ) ;
	m_hBmpBk = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	m_Hbr = CreatePatternBrush ( m_hBmpBk ) ;
	strcpy ( szName, "Style01/Log/LogHelp.bmp" ) ;
	m_hBmpHelp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogHelpClick.bmp" ) ;
	m_hBmpHelpClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogDel.bmp" ) ;
	m_hBmpDel = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogDelAll.bmp" ) ;
	m_hBmpDelAll = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogAll.bmp" ) ;
	m_hBmpAll = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogAllClick.bmp" ) ;
	m_hBmpAllClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogFac.bmp" ) ;
	m_hBmpFac = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogFacClick.bmp" ) ;
	m_hBmpFacClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogFrd.bmp" ) ;
	m_hBmpFrd = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogFrdClick.bmp" ) ;
	m_hBmpFrdClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogG.bmp" ) ;
	m_hBmpG = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogGClick.bmp" ) ;
	m_hBmpGClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogS.bmp" ) ;
	m_hBmpS = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogSClick.bmp" ) ;
	m_hBmpSClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogTeam.bmp" ) ;
	m_hBmpTeam = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogTeamClick.bmp" ) ;
	m_hBmpTeamClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogClose.bmp" ) ;
	m_hBmpClose = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogCloseClick.bmp" ) ;
	m_hBmpCloseClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogMy.bmp" ) ;
	m_hBmpMy = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogMyClick.bmp" ) ;
	m_hBmpMyClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogSys.bmp" ) ;
	m_hBmpSys = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;
	strcpy ( szName, "Style01/Log/LogSysClick.bmp" ) ;
	m_hBmpSysClick = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(), szName, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE ) ;

	::SetCurrentDirectory ( szDir ) ;
}

void CDlgLog::DestroyBk()
{
	DeleteObject ( m_hBmpBk ) ;
	DeleteObject ( m_hBmpClose ) ;
	DeleteObject ( m_hBmpCloseClick ) ;
	DeleteObject ( m_hBmpHelp ) ;
	DeleteObject ( m_hBmpHelpClick ) ;
	DeleteObject ( m_hBmpAll ) ;
	DeleteObject ( m_hBmpAllClick ) ;
	DeleteObject ( m_hBmpG ) ;
	DeleteObject ( m_hBmpGClick ) ;
	DeleteObject ( m_hBmpS ) ;
	DeleteObject ( m_hBmpSClick ) ;
	DeleteObject ( m_hBmpFrd ) ;
	DeleteObject ( m_hBmpFrdClick ) ;
	DeleteObject ( m_hBmpTeam ) ;
	DeleteObject ( m_hBmpTeamClick ) ;
	DeleteObject ( m_hBmpFac ) ;
	DeleteObject ( m_hBmpFacClick ) ;
	DeleteObject ( m_hBmpSys ) ;
	DeleteObject ( m_hBmpSysClick ) ;
	DeleteObject ( m_hBmpMy ) ;
	DeleteObject ( m_hBmpMyClick ) ;
}

void CDlgLog::OnTimer(UINT_PTR nIDEvent)
{
	if ( m_dwNextLogTime != 0 && m_dwNextLogTime <= TimeGet () )
	{
		m_dwNextLogTime = 0 ;
		PostCmd ( CMD_FLASHCURRENTCHATLOGLINELIST ) ;
	}
	if ( m_bScrollClick && !( ::GetKeyState ( VK_LBUTTON ) & 0x8000 ) )
	{
		m_bScrollClick = false ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		CRect rect ;
		m_LogData.GetWindowRect ( rect ) ;
		if ( pt.y - rect.top < 18 )
			LogPlaySoundEvent ( 10034 ) ;
		else if ( rect.bottom - pt.y < 18 )
			LogPlaySoundEvent ( 10035 ) ;
		else
			LogPlaySoundEvent ( 10033 ) ;
	}
	CDialog::OnTimer(nIDEvent);
}

void CDlgLog::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);

	if ( bShow )
		LogPlayLayoutSound ( this, CDlgLog::IDD, "SoundOpen" ) ;
}

void CDlgLog::OnDropdownLogFile()
{
	LogPlayLayoutSound ( &m_LogFile, m_LogFile.GetDlgCtrlID (), "SoundDropDown" ) ;
}
