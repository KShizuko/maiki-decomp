#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "FlashStandIn.h"
#include "basefunc.h"
#include "3dgamemap.h"
#include "role.h"
#include "gameplayerset.h"
#include "hero.h"
#include "gamemsg.h"
#include "GameDataSet.h"
#include "GameDataSetProvisional.h"
#include "NetMsg.h"
#include "Entrance.h"
#include "Register.h"
#include "Shop.h"
#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include "StatusTips.h"
#include "FieldTips.h"
#include "3DMapEffect.h"
#include "InteractiveLayer.h"
#include "MsgAction.h"
#include "MsgItem.h"
#include "MsgName.h"
#include <math.h>
#include "RoleEffect.h"
#include "3DRoleDataEx.h"
#include "ShellExecuteThread.h"
#include "FeatureHub.h"
#include "Counsellor.h"
#include "BitIdSet.h"
#include "CastleManager.h"
#include "CorpsWar.h"
#include "Nobility.h"
#include "Instruct.h"
#include "AutoRun.h"
#include "PkGame.h"
#include "Quiz.h"
#include "RecordMap.h"
#include "SynTotem.h"
#include "SynPrompt.h"
#include "TeamSearch.h"
#include "MonsterFace.h"
#include "ImgNumCounter.h"
#include "RC5_321216.h"
#include "GameLogin.h"
#include "MateInTeam.h"
#include "SysTip.h"
#include "../NDSound/NDsound.h"
#include <string>
#include <stdlib.h>
#include "ChatNotifyBar.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define	REPLAY_OK_STR		"ANSWER_OK"
#define NEW_ROLE_STR		"NEW_ROLE"

extern HWND	g_hGameWnd;
extern UINT	g_uStatus;

void	GameScreenMsg	(const char* pszMsg, BOOL bFlip);
BOOL	GameInit		(HWND hWnd);
BOOL	m_bAlt = false ;
BOOL	m_bShiftDown = false ;
DWORD	g_dwLastTime = 0 ;
int		g_nQUseAmount = 5 ;
int		g_nQUseXpCell = 5 ;
static int	s_nShakeStep = 1 ;
static int	s_nShakeHeight = 0 ;
static int	s_nShake = 0 ;
static BOOL		s_bAnswerOk = false ;
static DWORD	s_dwRegistTime = 0 ;
extern CMyShellDlg* gpDlgShell ;
CFont*	g_pGameFont = NULL ;
static CRoleStatus ShellStatusLow ( __int64 i64Low )
{
	CRoleStatus status ;
	status.i64Low = i64Low ;
	return status ;
}
const __int64	USERSTATUS_DATA62	=0x4000000000000000;

typedef void ( *XLLOGIN_ANSWER ) ( const BYTE* pData, int nResult ) ;
typedef void ( *XLLOGIN_DLG ) ( HWND hWnd, XLLOGIN_ANSWER pAnswer ) ;

static void XlLoginAnswer ( const BYTE* pData, int nResult )
{
	if ( nResult == 0 )
	{
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 1, 1 ) ;
		return ;
	}
	char szText1[256] = "" ;
	char szText2[256] = "" ;
	if ( pData )
	{
		szText1[0] = 0 ;
		int i ;
		for ( i = 0; i < 63; i ++ )
		{
			char szHex[10] = "" ;
			sprintf ( szHex, "%02X", pData[i] ) ;
			strcat ( szText1, szHex ) ;
		}
		szText2[0] = 0 ;
		for ( i = 63; i < 100; i ++ )
		{
			char szHex[10] = "" ;
			sprintf ( szHex, "%02X", pData[i] ) ;
			strcat ( szText2, szHex ) ;
		}
	}
	gpDlgShell->m_DlgLogin.SetGivenAccount ( szText1 ) ; gpDlgShell->m_DlgLogin.SetGivenPassword ( szText2 ) ; gpDlgShell->m_DlgLogin.m_bGivenAccount = 1 ;
	gpDlgShell->m_DlgLogin.ShowWindow ( SW_SHOW ) ; gpDlgShell->m_DlgLogin.m_bData1288 = 1 ;
	if ( gpDlgShell->m_DlgLogin.m_pFlash ) gpDlgShell->m_DlgLogin.m_pFlash->Play () ;
	gpDlgShell->m_DlgLogin.SetFocus () ;
}

static bool XlLoginStart ( HWND hWnd )
{
	HMODULE hModule = ::LoadLibrary ( "XlLogin.dll" ) ;
	if ( hModule == NULL )
		return false ;
	XLLOGIN_DLG pLoginDlg = ( XLLOGIN_DLG )::GetProcAddress ( hModule, "LoginDlg" ) ;
	if ( pLoginDlg == NULL )
		return false ;
	gpDlgShell->m_DlgLogin.ShowWindow ( SW_HIDE ) ;
	if ( gpDlgShell->m_DlgLogin.m_pFlash ) gpDlgShell->m_DlgLogin.m_pFlash->Stop () ;
	pLoginDlg ( hWnd, XlLoginAnswer ) ;
	return true ;
}

bool TestDebuger(const char* pszFile)
{
	if (!pszFile)
		return false;

	HFILE hFile = _lopen(pszFile, OF_READ);
	if (HFILE_ERROR == hFile)
		return false;


	_lclose(hFile);
	return true;
}

void GameShow ( BOOL bShow, BOOL bSound )
{
	CMyPos posHeroAlign	=g_objHero.GetAlignPos();
	g_objPlayerSet.Process(posHeroAlign.x, posHeroAlign.y);

	DWORD dwProcTime = ::TimeGet();
	g_objGameMap.Process(NULL);
	dwProcTime = ::TimeGet()-dwProcTime;

	CMyPos posWorld;
	g_objHero.GetWorldPos(posWorld);

	posWorld.x	-=CMyBitmap::GetScreenWidth()/2;
	posWorld.y	-=CMyBitmap::GetScreenHeight()/2;

	if ( gpDlgShell )
	{
		if ( gpDlgShell->m_pDlgMindCompete && gpDlgShell->m_pDlgMindCompete->IsWindowVisible () )
			posWorld.y += - ( gpDlgShell->m_pDlgMindCompete->GetHeight () / 2 ) ;
		else if ( gpDlgShell && gpDlgShell->m_DlgMain.m_DlgBoothAdBar.m_bShow )
			posWorld.y += - ( gpDlgShell->m_DlgMain.m_DlgBoothAdBar.GetHeight () / 2 ) ;
	}

	BYTE btState[256] ;
	GetKeyboardState( btState ) ;

	if ( gpDlgShell && gpDlgShell->m_DlgMain.GetSafeHwnd () )
	{
		if ( gpDlgShell->m_DlgMain.m_DlgImprove.m_dwFlashTime <= ::TimeGet () )
		{
			if ( gpDlgShell->m_DlgMain.m_DlgImprove.m_bFlash )
			{
				s_nShakeHeight = CMyBitmap::GetScreenHeight () / 2 ;
				gpDlgShell->m_DlgMain.m_DlgImprove.m_bFlash = 0 ;
			}
			s_nShake += s_nShakeStep * 2 ;
			if ( s_nShake >= 100 )
			{
				s_nShakeStep = -1 ;
				s_nShake = 100 ;
			}
			else if ( s_nShake <= 0 )
			{
				s_nShakeStep = 1 ;
				s_nShake = 0 ;
				gpDlgShell->m_DlgMain.m_DlgImprove.m_dwFlashTime = 99999999 ;
			}
			posWorld.y += s_nShake * s_nShakeHeight / -100 ;
		}
	}

	if ( g_objHero.TestStatus ( ShellStatusLow ( 0x20 ) ) )
	{
		int nPercent = ( g_objHero.m_Info.nFlyOffsetGoal == 0 ) ? 0 : g_objHero.m_Info.nFlyOffset * 100 / g_objHero.m_Info.nFlyOffsetGoal ;
		posWorld.y += g_nEvocatorFlyOffset * nPercent / -100 ;
	}

	if ( btState [ VK_MENU ] >> 7  == 1 && m_bAlt )
		g_objGameMap.SetViewPos(posWorld, true);
	else
		g_objGameMap.SetViewPos(posWorld);

	::MouseProcess();

	DWORD dwShowTime = ::TimeGet();
	if ( bShow )
	{
		if ( m_bShiftDown )
			g_objGameMap.Show ( true ) ;
		else
		{
			if ( btState [ VK_SHIFT ] >> 7 == 1 )
				g_objGameMap.Show( true );
			else
				g_objGameMap.Show () ;
		}

		g_objPlayerSet.ShowX();
		if((::TimeGet() - g_objHero.GetTimeWhoAttackme() < 10*1000)
			|| CPlayer::s_bShowName || g_objGameMap.GetShowMapObjInfoFlag()
			|| g_objHero.IsMouseFocus(0))
			g_objHero.ShowLife();
	}
	dwShowTime = ::TimeGet()-dwShowTime;
	(void)dwProcTime ;
	(void)dwShowTime ;

	GameDataSetQuery()->Process();

	if ( bSound )
	{
		int nWorldX, nWorldY;
		g_objHero.GetWorldPos(nWorldX, nWorldY);

		::DXProcessSound(nWorldX, nWorldY);
	}

	g_objNetwork.ProcessNetMsg();
}

BOOL BeginShow ()
{
	int nLost = CMyBitmap::IfDeviceLost () ;
	if ( nLost == 1 )
	{
		g_objGameMap.ProcessPuzzle () ;
		return false ;
	}
	if ( nLost == 2 )
		CMyBitmap::ResetDevice () ;
	CMyBitmap::Begin3D () ;
	CMyBitmap::ClearBuffer ( true, false, 0xff000000 ) ;
	return true ;
}

void EndShow ()
{
	CMyBitmap::End3D ();
	CMyBitmap::Flip ( NULL, NULL, NULL );
}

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

CMyShellDlg::CMyShellDlg(CWnd* pParent )
	: CDialog(CMyShellDlg::IDD, pParent)
	, m_nData17BD08 ( 0 )
{
	gpDlgShell = this ;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_dwGameLoop	=0;
	CMyShellDlg::SetCmd ( CMD_NORMAL ) ;

	m_hCursorPoint = AfxGetApp()->LoadCursor( 0x90 ) ;
	m_hCursorPointDown = AfxGetApp()->LoadCursor( 0x161 ) ;

	memset ( m_szCursorAni, 0, sizeof ( m_szCursorAni ) ) ;

	m_bLogin = false ;
	m_uMsgDlgType = 0 ;
	m_bIconFix = false ;
	m_nScreenMode = 0 ;
	m_MagicID = 0 ;
	m_DisMagicID = 0 ;
	m_XpID = 0 ;
	m_uCurSkill = 0 ;
	m_bDlgMove = false ;
	m_bWait = false ;
	m_dwScale = 256 ;
	m_bData17BBEC = false ;
	m_bExpShow = true ;
	m_bExit = false ;
	m_bLbuttonDown = false ;
	m_bLbuttonHold = false ;
	m_bRbuttonDown = false ;
	m_bRbuttonHold = false ;

	m_dwLastBtnDTime = 0 ;
	m_bInitSuc = false ;
	m_bSysMsg = true ;
	m_bHeadClosed = false ;

	m_bProgressHold = false;
	m_dwDayOffset = 0 ;
	m_nDayMode = 0 ;
	m_MusicVolume = 0 ;
	m_SoundVolume = 0 ;
	m_dwData17BC18 = 0 ;
	m_dwData17BC1C = 0 ;
	m_nData17BD04 = 0 ;
	m_dwData17BCA8 = 0 ;
	m_dwData17BCAC = 0 ;

	m_strData39612C = "Hand" ;
	m_strData39613C = "Friend" ;
	m_strData39614C = "Point" ;
	m_strData39615C = "StallCursor" ;
	m_strData39616C = "Npcmouse" ;
	m_strData39617C = "LookCursor" ;
	m_strData39618C = "FriendCursor" ;
	m_strData39619C = "TreadCursor" ;
	m_strData3961AC = "CorpsCursor" ;
	m_strData3961BC = "TeachersCursor" ;
	m_strData3961CC = "TeamCursor" ;
	m_strData3961EC = "SX_CarryIcon" ;
	m_strData3960AC = "Chip100" ;
	m_strData3960BC = "Chip1000" ;
	m_strData3960CC = "Chip10000" ;
	m_strData39609C = "CursorPoint" ;
	m_strData39610C = "CursorPointDown" ;
	m_strData3960DC = "Marry" ;
	m_strData3960EC = "DelNpc" ;
	m_strData3960FC = "H_NS" ;
	m_strData3961DC = "coach" ;
	m_strData39611C = "LookCursor" ;
	m_dwData395E24 = 0 ;
	m_pDlgHelp = NULL ;
	m_pDlgMindCompete = NULL ;
	m_dwData39A0A8 = 0 ;
	m_dwData396204 = 0 ;
	m_dwData396218 = 0 ;
	m_dwData396210 = 0 ;
	m_dwData396214 = 0 ;
	g_pScreenEffect = ::Game3DEffectCreate ( NULL ) ;
	m_dwData39607C = 0 ;
	m_dwData396080 = 0 ;
	m_dwData39A070 = 0 ;
	m_btData60 = 0 ;
}

void CMyShellDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1196, m_BtnData39621C);
	DDX_Control(pDX, 1623, m_BtnData3964C0);
	DDX_Control(pDX, 1627, m_BtnData396764);
	DDX_Control(pDX, 1724, m_BtnData396A08);
	DDX_Control(pDX, 1626, m_BtnData396CAC);
	DDX_Control(pDX, 1723, m_BtnData396F50);
	DDX_Control(pDX, 1621, m_BtnData397498);
	DDX_Control(pDX, 1194, m_BtnData39773C);
	DDX_Control(pDX, 1622, m_ImgData3979E0);
	DDX_Control(pDX, 1629, m_ImgData397B7C);
	DDX_Control(pDX, 3071, m_StcData397D18);
	DDX_Control(pDX, 3070, m_StcData397E68);
	DDX_Control(pDX, 1618, m_BtnData397FB8);
	DDX_Control(pDX, 1524, m_PrgData39825C);
	DDX_Control(pDX, 1523, m_PrgData398328);
	DDX_Control(pDX, 1193, m_BtnData3983F4);
	DDX_Control(pDX, 1620, m_BtnData398698);
	DDX_Control(pDX, 1619, m_BtnData39893C);
	DDX_Control(pDX, 1617, m_BtnData398BE0);
	DDX_Control(pDX, 2399, m_ImgData3993CC);
	DDX_Control(pDX, 2301, m_BtnData399568);
	DDX_Control(pDX, 2300, m_BtnCapitulate);
	DDX_Control(pDX, 2298, m_BtnDropGoods);
	DDX_Control(pDX, 2299, m_BtnMainCombat);
	DDX_Control(pDX, IDC_STCBG, m_stcBg);
}

void CMyShellDlg::SetCmd ( UINT uCmd )
{
	if ( m_uCmd == CMD_DATA30 && uCmd != CMD_DATA30 )
		g_objHero.QueryInstruct ()->SetFlag ( 4, 1 ) ;
	if ( m_uCmd == CMD_DATA31 && uCmd != CMD_DATA31 )
		g_objHero.QueryInstruct ()->SetFlag ( 8, 1 ) ;
	if ( m_uCmd == CMD_TRADE )
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xBF, 0xC6 ) ;
	else if ( m_uCmd == 0x15 )
	{
		if ( m_dwData17BC18 != 0 )	m_dwData17BC18 = 0 ;
		if ( m_dwData17BC1C != 0 )	m_dwData17BC1C = 0 ;
	}
	else if ( m_uCmd == 0x18 )
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xBF, 0x10F ) ;
	m_uCmd = uCmd ;
	if ( uCmd == CMD_TRADE )	g_objHero.QueryInstruct ()->SetData04 ( 1 ) ;
	else						g_objHero.QueryInstruct ()->SetData04 ( 0 ) ;
}

BEGIN_MESSAGE_MAP(CMyShellDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR()
	ON_WM_SETCURSOR()
	ON_MESSAGE(WM_MY_MESSAGE, OnMyMessage)
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(2298, OnBtnDropGoods)
	ON_BN_CLICKED(2299, OnBtnMainCombat)
	ON_BN_CLICKED(2300, OnBtnCapitulate)
	ON_BN_CLICKED(2301, OnBtnVipSign)
	ON_BN_CLICKED(2399, OnImgFaceColor)
	ON_BN_CLICKED(1617, OnBtnMindCompete)
	ON_BN_CLICKED(1619, OnBtnAlcCb)
	ON_BN_CLICKED(1193, OnBtnAlcZoom)
	ON_BN_CLICKED(1620, OnBtnAlcLkcb)
	ON_BN_CLICKED(1618, OnBtnDragon)
	ON_BN_CLICKED(1194, OnBtnCorpsWar)
	ON_BN_CLICKED(1621, OnBtnHailFellow)
	ON_BN_CLICKED(1723, OnBtnTodoList)
	ON_WM_TIMER()
	ON_BN_CLICKED(1724, OnBtnEquipLost)
	ON_BN_CLICKED(1626, OnBtnAntiquityMagic)
	ON_BN_CLICKED(1623, OnBtnPathDisplay)
	ON_BN_CLICKED(1196, OnBtnData4AC)
	ON_BN_CLICKED(1627, OnBtnAntiquityMagic2)
END_MESSAGE_MAP()

BOOL CMyShellDlg::OnInitDialog()
{
	EnumDisplaySettings( NULL,
						 ENUM_CURRENT_SETTINGS,
						 &m_OldDeviceMode ) ;

	if (m_OldDeviceMode.dmBitsPerPel != 16 && m_OldDeviceMode.dmBitsPerPel != 32)
	{
		AfxMessageBox ( GameDataSetQuery()->GetStr(10022) ) ;
		CMyShellDlg::EndDialog( 0 ) ;
		::PostQuitMessage( WM_QUIT ) ;
		return false ;
	}

	ChaterInfoMgrQuery()->SetParentWnd(GetSafeHwnd());

	if ( m_OldDeviceMode.dmPelsWidth < 1024 ||
		 m_OldDeviceMode.dmPelsHeight < 768 )
	{
		const char* pszCaption = GameDataSetQuery()->GetStr(10040) ;
		if ( CMyShellDlg::MessageBox( GameDataSetQuery()->GetStr(10023),  pszCaption, MB_YESNO ) == IDYES )
		{
			m_OldDeviceMode.dmPelsWidth = 1024 ;
			m_OldDeviceMode.dmPelsHeight = 768 ;
			ChangeDisplaySettings( &m_OldDeviceMode,
								   0 ) ;
		}
		else
		{
			CMyShellDlg::EndDialog( 0 ) ;
			::PostQuitMessage( WM_QUIT ) ;
			return false ;
		}
	}

	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	m_nScreenMode = GetPrivateProfileInt ( "ScreenMode", "ScreenModeRecord", -1, g_strSetupIni ) ;

	_SCR_WIDTH = 1024 ;
	_SCR_HEIGHT = 768 ;
	if ( m_nScreenMode == 1 )
	{
		m_nScreenMode = 1 ;
		CMyShellDlg::SetScreenMode ( 1 ) ;
	}
	else
	{
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &m_OldDeviceMode ) ;
		m_nScreenMode = 2 ;
		CMyShellDlg::SetScreenMode ( 2 ) ;
	}

	LOGFONT SystemLogFont ;
	CMyShellDlg::GetFont ()->GetLogFont ( &SystemLogFont ) ;
	if ( SystemLogFont.lfHeight != -12 )
	{
		AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10407 ) ) ) ;
	}

#ifndef _SOUND_DISABLE
	if ( 0 != DXSoundinit ( this->GetSafeHwnd ( ) ) )
	{
		this->MessageBox ( GameDataSetQuery()->GetStr ( 10048 ), "Error", MB_OK|MB_ICONERROR ) ;
	}
#endif

	this->MoveWindow(0, 0, _SCR_WIDTH, _SCR_HEIGHT);
	m_stcBg.MoveWindow(0, 0, _SCR_WIDTH, _SCR_HEIGHT);

	if ( ! GameInit ( m_stcBg.m_hWnd) )
	{
		EndDialog(0) ;
		return false;
	}

	g_hGameWnd = this->GetSafeHwnd () ;

	int nCharSet = atoi ( GameDataSetQuery()->GetStr ( 49999 ) ) ;
	if ( nCharSet == 0 ) nCharSet = GB2312_CHARSET ;
	HFONT font;
	font = ::CreateFont ( CMyBitmap::GetFontSize (),
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  nCharSet,
						  OUT_DEFAULT_PRECIS,
						  CLIP_DEFAULT_PRECIS,
						  ANTIALIASED_QUALITY,
						  VARIABLE_PITCH,
						  GameDataSetQuery()->GetStr ( 10049 ) ) ;

	g_pGameFont = CFont::FromHandle ( font ) ;
	m_pGameFont = g_pGameFont ;

	CRect rect ;
	int nWidth ;
	int nHeight ;
	m_DlgConfirm.Register ( IDD_DIALOG_CONFIRM, this, 2, 0 ) ;
	m_DlgConfirm.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgConfirm.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
							 CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
							 nWidth,
							 nHeight ) ;
	m_DlgConfirm.ShowWindow( SW_SHOW ) ;
	m_DlgConfirm.EnableWindow( false ) ;

	m_DlgTotemPotency.Register ( 496, this, 2, 0 ) ; m_DlgTotemPotency.GetDlgRect ( rect ) ; nWidth = rect.Width () ; nHeight = rect.Height () ; m_DlgTotemPotency.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgTotemPotency.ShowWindow ( SW_SHOW ) ; m_DlgTotemPotency.EnableWindow ( false ) ;

	m_DlgDecide.Register ( CDlgDecide::IDD, this, 2, 0 ) ;
	m_DlgDecide.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgDecide.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
							CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
							nWidth,
							nHeight ) ;
	m_DlgDecide.ShowWindow( SW_SHOW ) ;
	m_DlgDecide.EnableWindow( false ) ;

	m_DlgCost.Register ( CDlgCost::IDD, this, 2, 0 ) ;
	m_DlgCost.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgCost.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
						  CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
						  nWidth,
						  nHeight ) ;
	m_DlgCost.ShowWindow( SW_SHOW ) ;
	m_DlgCost.EnableWindow( false ) ;
	m_DlgTotemCue.Register ( CDlgTotemCue::IDD, this, 2, 0 ) ; m_DlgTotemCue.GetDlgRect ( rect ) ;
	m_DlgTotemCue.SetDlgPos ( 400, 400, 200, 200 ) ; m_DlgTotemCue.ShowWindow ( SW_SHOW ) ; m_DlgTotemCue.EnableWindow ( false ) ;
	m_DlgExitConfirm.Register ( 497, this, 2, 0 ) ; m_DlgExitConfirm.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgExitConfirm.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgExitConfirm.ShowWindow ( SW_SHOW ) ; m_DlgExitConfirm.EnableWindow ( false ) ;

	m_DlgDelay.Register ( CDlgDelay::IDD, this, 2, 0 ) ;
	m_DlgDelay.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgDelay.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
							CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
							nWidth,
							nHeight ) ;
	m_DlgDelay.ShowWindow( SW_SHOW ) ;
	m_DlgDelay.EnableWindow( false ) ;

	m_DlgCultivate.Register ( CDlgCultivate::IDD, this, 2, 0 ) ;
	m_DlgCultivate.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgCultivate.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
							   CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
							   nWidth,
							   nHeight ) ;
	m_DlgCultivate.ShowWindow( SW_SHOW ) ;
	m_DlgCultivate.EnableWindow( false ) ;

	m_DlgConverge.Register ( CDlgConverge::IDD, this, 2, 0 ) ;
	m_DlgConverge.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgConverge.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - nWidth ) / 2,
							  ( CMyBitmap::GetScreenHeight () - nHeight ) / 2 - 100,
							  nWidth,
							  nHeight ) ;
	m_DlgConverge.ShowWindow( SW_SHOW ) ;
	m_DlgConverge.EnableWindow( false ) ;

	m_DlgOccupyNotice.Register ( 514, this, 2, 0 ) ; m_DlgOccupyNotice.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgOccupyNotice.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - nWidth ) / 2, ( CMyBitmap::GetScreenHeight () - nHeight ) / 2 - 100, nWidth, nHeight ) ; m_DlgOccupyNotice.ShowWindow ( SW_SHOW ) ; m_DlgOccupyNotice.EnableWindow ( false ) ;
	m_DlgCastleMapEnter.Register ( 632, this, 2, 0 ) ; m_DlgCastleMapEnter.SetDlgPos ( 100, 200, 600, 400 ) ; m_DlgCastleMapEnter.ShowWindow ( SW_SHOW ) ; m_DlgCastleMapEnter.EnableWindow ( false ) ;
	m_DlgCastleMapBuy.Register ( 633, this, 2, 0 ) ; m_DlgCastleMapBuy.SetDlgPos ( 100, 200, 600, 400 ) ; m_DlgCastleMapBuy.ShowWindow ( SW_SHOW ) ; m_DlgCastleMapBuy.EnableWindow ( false ) ;

	m_DlgRoleCreate.Register ( IDD_DIALOG_ROLECREATE, this, 2, 0 ) ;
	m_DlgRoleCreate.ShowWindow(SW_SHOW);
	m_DlgRoleCreate.EnableWindow(false) ;

	m_DlgEudemonName.Register ( 678, this, 2, 0 ) ; m_DlgEudemonName.ShowWindow ( SW_SHOW ) ; m_DlgEudemonName.EnableWindow ( false ) ;

	m_DlgCourtship.Register ( CDlgCourtship::IDD, this, 2, 0 ) ;
	m_DlgCourtship.GetDlgRect ( rect ) ;
	nWidth = rect.Width () ;
	nHeight = rect.Height () ;
	m_DlgCourtship.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2,
							   CMyBitmap::GetScreenHeight () / 2 - nHeight / 2,
							   nWidth,
							   nHeight ) ;
	m_DlgCourtship.ShowWindow( SW_SHOW ) ;
	m_DlgCourtship.EnableWindow( false ) ;

	m_DlgBoothAdvertise.Register ( 602, this, 2, 0 ) ; m_DlgBoothAdvertise.GetDlgRect ( rect ) ; m_DlgBoothAdvertise.SetDlgPos ( 300, 300, 200, 200 ) ; m_DlgBoothAdvertise.ShowWindow ( SW_SHOW ) ; m_DlgBoothAdvertise.EnableWindow ( false ) ;
	m_DlgShopAmount.Register ( 471, this, 2, 0 ) ; m_DlgShopAmount.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgShopAmount.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2 - 70, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgShopAmount.ShowWindow ( SW_SHOW ) ; m_DlgShopAmount.EnableWindow ( false ) ;
	m_DlgFamilyWarPrompt.Register ( 500, this, 2, 0 ) ; m_DlgFamilyWarPrompt.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgFamilyWarPrompt.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgFamilyWarPrompt.ShowWindow ( SW_SHOW ) ; m_DlgFamilyWarPrompt.EnableWindow ( false ) ;
	m_DlgPwdCardActivate.Register ( 491, this, 2, 0 ) ; m_DlgPwdCardActivate.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgPwdCardActivate.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2 - 100, nWidth, nHeight ) ; m_DlgPwdCardActivate.ShowWindow ( SW_SHOW ) ; m_DlgPwdCardActivate.EnableWindow ( false ) ;
	m_DlgCodeEnter.Register ( 492, this, 2, 0 ) ; m_DlgCodeEnter.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgCodeEnter.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2 - 100, nWidth, nHeight ) ; m_DlgCodeEnter.ShowWindow ( SW_SHOW ) ; m_DlgCodeEnter.EnableWindow ( false ) ;
	m_DlgDifferentPlace.Register ( 666, this, 2, 0 ) ; m_DlgDifferentPlace.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgDifferentPlace.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2 - 100, nWidth, nHeight ) ; m_DlgDifferentPlace.ShowWindow ( SW_SHOW ) ; m_DlgDifferentPlace.EnableWindow ( false ) ;
	m_DlgGmAppeal.Register ( 687, this, 2, 0 ) ; m_DlgGmAppeal.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgGmAppeal.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgGmAppeal.ShowWindow ( SW_SHOW ) ; m_DlgGmAppeal.EnableWindow ( false ) ;
	m_DlgRoleResume.Register ( 692, this, 2, 0 ) ; m_DlgRoleResume.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgRoleResume.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgRoleResume.ShowWindow ( SW_SHOW ) ; m_DlgRoleResume.EnableWindow ( false ) ;
	m_DlgRoleResumeErr.Register ( 693, this, 2, 0 ) ; m_DlgRoleResumeErr.GetDlgRect ( rect ) ; nHeight = rect.Height () ; nWidth = rect.Width () ; m_DlgRoleResumeErr.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - nWidth / 2, CMyBitmap::GetScreenHeight () / 2 - nHeight / 2, nWidth, nHeight ) ; m_DlgRoleResumeErr.ShowWindow ( SW_SHOW ) ; m_DlgRoleResumeErr.EnableWindow ( false ) ;

	ChaterInfoMgrQuery()->SetTextFunc(MarkChatWords); ChaterInfoMgrQuery()->SetSendFunc(CopyChatWords);
	CMyBitmap::GetScreenWidth () ;
	if (TestDebuger("\\\\.\\SICE")
			|| TestDebuger("\\\\.\\SIWDEBUG")
			|| TestDebuger("\\\\.\\NTICE")
			|| TestDebuger("\\\\.\\SIWVID"))
	{
		EndDialog(0);
		return false;
	}

	if (IsDebuggerPresent())
	{
		EndDialog(0) ;
		return false;
	}

	CMyShellDlg::GetParent()->CenterWindow() ;

	m_DlgLog.Create ( IDD_DIALOG_LOG, this ) ;

	m_DlgTitleBar.Create ( IDD_DIALOG_TITLEBAR, this ) ;
	m_DlgTitleBar.m_pParentWnd = this ;
	int nMode = GetPrivateProfileInt ( "Interface", "InterfaceRecord", -1, g_strSetupIni ) ;
	if ( nMode != -1 )
	{
		if ( nMode != 0 )
			sprintf ( g_strControlAni, "ani/Control%d.Ani", nMode + 1 ) ;
		else
			strcpy ( g_strControlAni, "ani/Control.Ani" ) ;
		m_DlgTitleBar.ResetBk ( nMode ) ;
		m_DlgLog.ResetBk ( nMode ) ;
	}
	else
	{
		m_DlgTitleBar.ResetBk ( 0 ) ;
		m_DlgLog.ResetBk ( 0 ) ;
	}

	CMyShellDlg::GetWindowRect ( rect ) ;
	m_BtnDropGoods.Init ( rect.left, rect.top, "DropGoods", 0, 0, "NULL", 0 ) ;
	m_BtnMainCombat.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnMainCombat.SetImages ( "MainCombat_Normal", "MainCombat_MoveIn", "MainCombat_MoveOut", "MainCombat_Checked", "MainCombat_UnChecked" ) ;
	m_BtnMainCombat.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 142256 ), 0xffffff ) ;
	m_BtnCapitulate.Init ( rect.left, rect.top, "CapitulateBtn", 0, 0, "NULL", 0 ) ;
	m_BtnCapitulate.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 142252 ), 0xffffff ) ;
	m_BtnDropGoods.EnableWindow ( false ) ;
	m_BtnCapitulate.EnableWindow ( false ) ;

	m_BtnData399568.Init ( rect.left, rect.top, "Vip-Sign", 0, 0, "NULL", 0 ) ;
	m_BtnData399568.EnableWindow ( false ) ;
	m_ImgData3993CC.Init ( rect.left, rect.top, "", 19, -1, "NULL" ) ;
	m_ImgData3993CC.EnableWindow ( false ) ;
	m_BtnData398BE0.Init ( rect.left, rect.top, "MindCompete_ReOpenBtn", 0, 0, "NULL", 0 ) ;
	m_BtnData398BE0.EnableWindow ( false ) ;
	m_BtnData398BE0.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 121014 ), 0xffffff ) ;
	CRect rectBtn ;
	::GetWindowRect ( m_BtnData398BE0.m_hWnd, rectBtn ) ;
	m_dwData39A038 = rectBtn.top - rect.top ;
	m_bInitSuc = true ;
	m_BtnData39893C.Init ( rect.left, rect.top, "alc_but_cb", 0, 0, "NULL", 0 ) ;
	m_BtnData398698.Init ( rect.left, rect.top, "alc_lkcb", 0, 0, "NULL", 0 ) ;
	m_BtnData3983F4.Init ( rect.left, rect.top, "alc_zoomOut", 0, 0, "NULL", 0 ) ;
	m_BtnData3964C0.Init ( rect.left, rect.top, "path_displayornot", 0, 0, "NULL", 2 ) ;
	m_BtnData39621C.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnData39621C.EnableWindow ( false ) ;
	m_dwData396208 = strtol ( GameDataSetQuery ()->GetStr ( 161559 ), NULL, 10 ) ;
	m_dwData39620C = strtol ( GameDataSetQuery ()->GetStr ( 161560 ), NULL, 10 ) ;
	m_BtnData39893C.EnableWindow ( false ) ;
	m_BtnData398698.EnableWindow ( false ) ;
	m_BtnData3983F4.EnableWindow ( false ) ;
	m_BtnData3964C0.EnableWindow ( false ) ;

	m_DlgLogin.Register ( CDlgLogin::IDD, this, 0, 0 ) ;
	m_DlgLogin.ShowWindow ( SW_SHOW ) ;
	m_DlgLogin.SetFocus() ;

	m_PrgData398328.Init ( rect.left, rect.top, "CorpsW_hx", 0, 100, 10, false, CPoint ( 0, 0 ) ) ;
	m_PrgData39825C.Init ( rect.left, rect.top, "CorpsW_lm", 0, 100, 10, false, CPoint ( 0, 0 ) ) ;
	m_PrgData398328.EnableWindow ( false ) ;
	m_PrgData39825C.EnableWindow ( false ) ;
	m_StcData397E68.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StcData397D18.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StcData397E68.EnableWindow ( false ) ;
	m_StcData397D18.EnableWindow ( false ) ;
	m_ImgData397B7C.Init ( rect.left, rect.top, "CorpsW_hxBG", 2, -1, "NULL" ) ;
	m_ImgData3979E0.Init ( rect.left, rect.top, "CorpsW_hxBG", 2, -1, "NULL" ) ;
	m_ImgData397B7C.EnableWindow ( false ) ;
	m_ImgData3979E0.EnableWindow ( false ) ;
	m_BtnData397FB8.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnData397FB8.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 161058 ), 0xffffff ) ;
	m_BtnData397FB8.EnableWindow ( false ) ;
	m_BtnData39773C.Init ( rect.left, rect.top, "CorpsW_jia_+", 0, 0, "NULL", 0 ) ;
	m_BtnData39773C.EnableWindow ( false ) ;
	m_BtnData397498.Init ( rect.left, rect.top, "hail_fellow_fx", 0, 0, "NULL", 0 ) ;
	m_BtnData397498.EnableWindow ( false ) ;
	m_BtnData396F50.Init ( rect.left, rect.top, "To_but_todolist", 0, 0, "NULL", 0 ) ;
	m_BtnData396F50.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 161245 ), 0xffffff ) ;
	m_BtnData396F50.EnableWindow ( false ) ;
	m_BtnData396A08.Init ( rect.left, rect.top, "equip_thelost", 0, 0, "NULL", 2 ) ;
	m_BtnData396A08.EnableWindow ( false ) ;
	m_BtnData396CAC.Init ( rect.left, rect.top, "con-antiquitymagic", 0, 0, "NULL", 2 ) ;
	m_BtnData396CAC.EnableWindow ( false ) ;
	m_BtnData396CAC.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 127520 ), 0xffffff ) ;
	m_BtnData396CAC.EnableWindow ( false ) ;
	m_BtnData396764.Init ( rect.left, rect.top, "con-antiquitymagic", 0, 0, "NULL", 2 ) ;
	m_BtnData396764.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 127804 ), 0xffffff ) ;

	int nOemId = 0 ;
	::IniDataGet ( "ini/oem.dat", "Oem", "Id", nOemId ) ;
	if ( nOemId == 1009 )
	{
		XlLoginStart ( m_stcBg.m_hWnd ) ;
		::BringWindowToTop ( m_stcBg.m_hWnd ) ;
	}

	return TRUE;
}

void CMyShellDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CMyShellDlg::Process ()
{
	if ( m_DlgLogin.m_bShow ) m_DlgLogin.TickRandKey () ;
	static DWORD s_dwLoginBegin = 0 ;
	if ( g_uStatus != _STATUS_LOGIN )
		s_dwLoginBegin = 0 ;
	else if ( s_dwLoginBegin != 0 && ::TimeGet () - s_dwLoginBegin >= 70000 )
	{
		g_uStatus = _STATUS_EXIT ;
		g_objEntrance.ClearMsg () ;
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 110092 ) ) ;
		g_objEntrance.AddMsg ( szMsg ) ;
		g_objNetwork.Destroy () ;
		s_dwLoginBegin = 0 ;
	}
	if ( m_DlgLogin.m_bShow ) m_DlgLogin.TickRandKey () ;

	switch ( g_uStatus )
	{
	case ( _STATUS_NONE ):
		{
			m_dwData3C4324 = 0 ;
			if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; }
			if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
			if ( m_DlgLogin.m_bShow )
			{
				m_DlgLogin.TickRandKey () ; m_DlgLogin.SetRandKey ( m_DlgLogin.GetRandKey () ) ;
				if ( !::IsWindowVisible ( m_hWnd ) )
				{
					CMyShellDlg::ShowWindow ( SW_SHOW ) ;
					CMyShellDlg::SetFocus () ;
				}
				m_DlgLogin.m_nRandKey = 0 ;
				return ;
			}
			BOOL bLoginData1288 = m_DlgLogin.m_bData1288 ;
			if ( !bLoginData1288 )
				break ;
			if (!BeginShow())
				break;

			if ( m_DlgRoleCreate.m_bShow )
				m_DlgRoleCreate.Show() ;
			CFlashStandIn::ShowScreens () ;
			if ( m_DlgConfirm.m_bShow )
				m_DlgConfirm.Show() ;

			::DXProcessSound(0, 0);

			EndShow ( ) ;
		}
		break ;

	case ( _STATUS_EXIT ):
		{
			m_DlgMain.WriteRecord();
			const char* pszMsg	=g_objEntrance.GetLastMsg();
			if (!pszMsg)
				break;
			::MessageBox(NULL, pszMsg, GameDataSetQuery()->GetStr ( 10050 ), MB_OK|MB_ICONERROR);
			g_uStatus	=_STATUS_NONE;
			g_objGameMsg.ClearMsg ( true ) ;
			m_DlgMain.SetData14777C ( 0 ) ;
			if ( m_DlgMain.GetSafeHwnd () )
				m_DlgMain.m_DlgChannel.OnChkAll () ;
			g_objGameMsg.DestroyLeaveWord() ;
			g_objGameMsg.DestroyWhisper() ;

			if (m_bLogin)
			{
				CMyShellDlg::CloseCurDlg ( 0, 0 ) ;
				if ( m_DlgMain.m_DlgCastleScene.m_bShow ) m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
				if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) m_DlgMain.m_DlgCorpsTotem.EnableWindow ( false ) ;
				g_objHero.m_ucData6394 = 0 ;
				::DXCloseAllMedia();
				::DXCloseAllSound();
			}
			if ( m_DlgMain.m_DlgItemLockTip.IsWindowEnabled () || m_DlgMain.m_DlgItemLockTip.m_bShow )
				m_DlgMain.m_DlgItemLockTip.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgTraderApply.IsWindowEnabled () || m_DlgMain.m_DlgTraderApply.m_bShow )
				m_DlgMain.m_DlgTraderApply.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgCardShow.IsWindowEnabled () || m_DlgMain.m_DlgCardShow.m_bShow )
				m_DlgMain.m_DlgCardShow.EnableWindow ( false ) ;
			HeroStatusTipsQuery()->Clear () ;
			RealmStatusTipsQuery()->Clear () ;
			m_DlgConfirm.EnableWindow ( false ) ;
			m_DlgCodeEnter.EnableWindow ( false ) ; m_DlgPwdCardActivate.EnableWindow ( false ) ;
			m_DlgMain.m_DlgOfflineExercise.EnableWindow ( false ) ;
			if ( m_BtnData396A08.IsWindowEnabled () )
				m_BtnData396A08.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgReturnClaim.m_bShow ) m_DlgMain.m_DlgReturnClaim.EnableWindow ( false ) ;
			g_bPickUp = false;
			SetCmd ( CMD_NORMAL ) ;
			ChaterInfoMgrQuery ()->Release () ;
			if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; } if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
			m_DlgLogin.ShowWindow ( SW_SHOW ) ;
			m_DlgLogin.SetFocus() ;
			m_DlgLogin.m_bLogin = false ;
			m_DlgLogin.m_dwLoginTime = TimeGet () ;
			if ( m_DlgMain.m_DlgIPlandin.m_bShow )
				m_DlgMain.m_DlgIPlandin.EnableWindow ( false ) ;
			if ( m_btData60 )
			{
				m_btData60 = 0 ;
				m_DlgEudemonName.EnableWindow ( false ) ;
			}
		}
		break ;
	case ( _STATUS_ACCOUNT ):
		{
			m_DlgLogin.SetRandKey ( m_DlgLogin.GetRandKey () ) ;
			CEncryptString strEmpty ;
			strEmpty.SetString ( "" ) ;
			char szBuf[32] = "" ;
#pragma push_macro("new")
#undef new
			CRc5_321216* pRc5 = ::new ( std::nothrow ) CRc5_321216 ;
#pragma pop_macro("new")
			if ( pRc5 )
			{
				pRc5->Rc5InitKey ( RC5PASSWORD_KEY ) ;
				strEmpty.GetRc5String ( pRc5, szBuf, 32 ) ;
				delete pRc5 ;
			}
			m_DlgLogin.m_nRandKey = 0 ; m_DlgLogin.SetRandKey ( m_DlgLogin.GetRandKey () ) ;
			GameScreenMsg(GameDataSetQuery()->GetStr ( 10051 ), false ) ;
			if ( m_DlgConfirm.m_bShow )
				m_DlgConfirm.Show () ;
			EndShow () ;
			m_DlgLogin.m_nRandKey = 0 ;
			m_dwData396204 = 0 ;
			m_DlgLogin.SetRandKey ( m_DlgLogin.GetRandKey () ) ;
			g_objNetwork.ProcessNetMsg();
			m_DlgLogin.m_nRandKey = 0 ;
		}
		break;
	case ( _STATUS_LOGIN ):
		{
			m_DlgLogin.TickRandKey () ;
			m_bWait = false ;
			m_nData17BD08 = 0 ;
			if ( s_dwLoginBegin == 0 )
				s_dwLoginBegin = ::TimeGet () ;
			char szMsg[256];
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 10052 ) ) ;
			if ( !m_DlgLogin.LoginGame () )
			{
				m_DlgLogin.TickRandKey () ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 110014 ) ) ;
				GameScreenMsg ( szMsg, false ) ;
				if ( m_DlgConfirm.m_bShow )
					m_DlgConfirm.Show () ;
				EndShow () ;
				break ;
			}
			m_DlgLogin.TickRandKey () ;
 			GameScreenMsg ( szMsg, false ) ;

			g_objNetwork.ProcessNetMsg();
			if ( m_DlgConfirm.m_bShow )
				m_DlgConfirm.Show () ;
			EndShow () ;
			CMyShellDlg::ProcessLoginAnswer () ;
		}
		break ;

	case ( _STATUS_REGISTER ):
		{
			BOOL bNetwork = g_objNetwork.ProcessNetMsg () ;
			if ( !BeginShow () )
				break ;
			CMyBitmap::ClearBuffer ( true, true, 0xff000000 ) ;
			if ( m_DlgPwdCardActivate.m_bShow ) m_DlgPwdCardActivate.Show () ;
			if ( m_DlgCodeEnter.m_bShow ) m_DlgCodeEnter.Show () ;
			if ( m_DlgConfirm.m_bShow )
			{
				if ( !bNetwork )
				{
					g_uStatus = _STATUS_REGISTER ;
					g_objEntrance.ClearMsg () ;
				}
				m_DlgConfirm.Show () ;
			}
			EndShow () ;
			CMyShellDlg::ProcessLoginAnswer () ;
		}
		break ;
	case ( _STATUS_MAINTAINROLE ):
		{
			g_objNetwork.ProcessNetMsg () ;

			const char* pszMsg	=g_objRegister.GetLastMsg();
			if ( pszMsg )
			{
				if ( 0 != stricmp(REPLAY_OK_STR, pszMsg ) )
				{
					g_uStatus = _STATUS_NONE ;
					m_DlgLogin.m_bLogin = false ;
					if ( m_DlgRoleCreate.m_pDlgRoleRegist )
					{
						m_DlgRoleCreate.m_pDlgRoleRegist->SetLoginError ( pszMsg ) ;
					}
				}
				else
				{
					if ( m_DlgRoleCreate.m_pDlgRoleRegist )
					{
						m_DlgRoleCreate.m_pDlgRoleRegist->RegSuccess () ;
					}
					CMyShellDlg::StartGame () ;

					m_bWait = true ;
					g_dwLastTime = TimeGet() ;
					s_dwRegistTime = ::GetTickCount () ;
					m_nData17BD08 = TimeGet () ;
					m_btData60 = 1 ;
				}
			}
			if ( m_bWait )
			{
				GameScreenMsg(GameDataSetQuery()->GetStr ( 10055 ), true ) ;
			}
		}
		break ;
	case ( _STATUS_WAITING ):
		{
			GameScreenMsg(GameDataSetQuery()->GetStr ( 10057 ), true ) ;
			g_objNetwork.ProcessNetMsg();
		}
		break;
	case ( _STATUS_NONE + 13 ):
		{
			if ( !BeginShow () )
				break ;
			CMyBitmap::ClearBuffer ( true, true, 0xff000000 ) ;
			m_DlgDifferentPlace.Show () ;
			m_DlgGmAppeal.Show () ;
			EndShow () ;
		}
		break ;
	case ( _STATUS_NONE + 7 ):
	case ( _STATUS_NONE + 14 ):
	case ( _STATUS_NONE + 15 ):
		{
			if ( BeginShow () )
			{
				CMyBitmap::ClearBuffer ( true, true, 0xff000000 ) ;
				if ( g_uStatus == _STATUS_NONE + 7 ) { if ( m_DlgRoleResume.m_bShow ) m_DlgRoleResume.Show () ; }
				else if ( g_uStatus == _STATUS_NONE + 14 ) GameScreenMsg ( GameDataSetQuery()->GetStr ( 161572 ), false ) ;
				else if ( m_DlgRoleResumeErr.m_bShow ) m_DlgRoleResumeErr.Show () ;
				EndShow () ;
				CMyShellDlg::ProcessLoginAnswer () ;
			}
			g_objNetwork.ProcessNetMsg () ;
		}
		break ;

	case ( _STATUS_NORMAL ):
		{
			if ( m_DlgRoleCreate.m_pDlgRoleRegist
					&& m_DlgRoleCreate.m_pDlgRoleRegist->IsWindowVisible ()
					&& s_dwRegistTime > 0
					&& ::GetTickCount () - s_dwRegistTime > 2000 )
			{
				s_dwRegistTime = 0 ;
				m_DlgRoleCreate.m_pDlgRoleRegist->ShowWindow ( SW_HIDE ) ;
				m_DlgRoleCreate.EnableWindow ( false ) ;
			}
			m_DlgLogin.m_bLogin = false ;
			if ( !m_dwData396204 )
				CMyShellDlg::StartGame () ;

			if ( g_objFontScale.m_bDisplayTitle )
			{
				if ( !m_pDlgMindCompete || !m_pDlgMindCompete->IsWindowVisible () )
				{
					g_objFontScale.m_strDisplayTitle = "" ;
					g_objFontScale.m_strDisplayTitle = "" ;
				}
			}
			g_objGameMap.ProcessTerrainLayer () ;

			BOOL bShow = BeginShow () ;
			GameShow ( bShow, m_btData60 == 0 ) ;
			if ( !bShow )
				break;
			CMyShellDlg::ProcessDayNight () ;

			if ( m_btData60 )
			{
				BOOL bDlg678Enabled = m_DlgEudemonName.IsWindowEnabled () ;
				if ( !bDlg678Enabled )
				{
					if ( m_DlgRoleCreate.m_pDlgRoleRegist )
						m_DlgRoleCreate.m_pDlgRoleRegist->ShowWindow ( SW_HIDE ) ;
					m_DlgRoleCreate.EnableWindow ( false ) ;
					m_DlgEudemonName.EnableWindow ( true ) ; m_DlgEudemonName.MoveWindow ( 0, 0, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), true ) ;
					m_DlgEudemonName.ArrangeTop () ; m_DlgEudemonName.SetFocus () ;
					CMyBitmap::ShowBlock ( 0, 0, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), 0xff000000 ) ;
					EndShow () ;
					break ;
				}
			}

			FeatureHubQuery ()->GetRealmSet ()->Show () ;
			if ( g_pScreenEffect )
			{
				int nWorldX = 0, nWorldY = 0 ;
				g_objGameMap.Screen2World ( 0, 0, nWorldX, nWorldY ) ;
				CMyPos posBg ;
				g_objGameMap.World2Bg ( nWorldX, nWorldY, posBg.x, posBg.y ) ;
				g_pScreenEffect->Process () ;
				g_pScreenEffect->Show ( posBg, -1 ) ;
			}

			char szText[256] ;
			sprintf ( szText, "%s－%s", m_DlgLogin.m_szGroupName, m_DlgLogin.m_szServerName ) ;
			g_objHero.ShowScrollText ( szText, 112, 1, 450, 0xFEA201, 0x3e000080 ) ;

			g_objHero.ShowHelpTips(100,75,CMyBitmap::GetScreenWidth () - 230,0xF7E38C,0x3e000080);
			g_objHero.QueryMateInTeam ()->Process () ;
			g_objHero.ProcessPetOrder () ;
			CMyDialog::ProcessRestore () ;
			CMyDialog::ProcessTasks () ;

			if ( m_BtnDropGoods.IsWindowEnabled () )
				m_BtnDropGoods.Show ( 0, 0 ) ;
			if ( m_BtnData39893C.IsWindowEnabled () )
				m_BtnData39893C.Show ( 0, 0 ) ;
			if ( m_BtnData398698.IsWindowEnabled () )
				m_BtnData398698.Show ( 0, 0 ) ;
			if ( m_BtnData3964C0.IsWindowEnabled () )
				m_BtnData3964C0.Show ( 0, 0 ) ;
			if ( m_BtnData39621C.IsWindowEnabled () )
				m_BtnData39621C.Show ( 0, 0 ) ;
			if ( m_BtnData39621C.IsWindowEnabled () )
			{
				CMyShellDlg::ShowCardNumber ( m_dwData396208, m_dwData39620C, FeatureHubQuery ()->GetEntry328Amount () ) ;
			}
			if ( m_BtnData3983F4.IsWindowEnabled () )
				m_BtnData3983F4.Show ( 0, 0 ) ;
			if ( m_BtnData396F50.IsWindowEnabled () )
				m_BtnData396F50.Show ( 0, 0 ) ;
			if ( m_BtnData396A08.IsWindowEnabled () )
				m_BtnData396A08.Show ( 0, 0 ) ;
			CorpsWarQuery ()->Show () ;
			CMyShellDlg::ShowCorpsWarWidgets () ;

			BOOL bDlg613Show = m_DlgMain.m_DlgCastleScene.m_bShow ;
			BOOL bDlg610Show = m_DlgMain.m_DlgCorpsTotem.m_bShow ;
			if ( !bDlg613Show && !bDlg610Show )
			{
				m_BtnMainCombat.EnableWindow ( true ) ;
				bool bEudemonRank5 = false ;
				int nAmount = g_objHero.GetListItemAmount ( 0 ) ;
				for ( int i = 0; i < nAmount; i ++ )
				{
					CItem* pItem = g_objHero.GetListItem ( i, 0 ) ;
					if ( pItem && pItem->m_pEudemonInfo && ( int ) pItem->m_pEudemonInfo->m_dwData274 >= 5 )
					{
						bEudemonRank5 = true ;
						break ;
					}
				}
				if ( g_objHero.GetLev () < 70 && !bEudemonRank5 )
				{
					if ( m_BtnData396764.IsWindowEnabled () )
						m_BtnData396764.EnableWindow ( false ) ;
				}
				else if ( !m_BtnData396764.IsWindowEnabled () )
					m_BtnData396764.EnableWindow ( true ) ;
			}
			else
			{
				m_BtnMainCombat.EnableWindow ( false ) ;
				m_BtnData396F50.EnableWindow ( false ) ;
				m_BtnData396CAC.EnableWindow ( false ) ;
				m_BtnData396764.EnableWindow ( false ) ;
			}
			BOOL bDlg464Show = m_DlgMain.m_DlgEudBook.m_bShow ;
			if ( !bDlg613Show && !bDlg610Show && !bDlg464Show )
			{
				if ( g_objGameMap.IsNotFlag200000 () && g_objHero.GetMagic ( 1013 ) )
				{
					if ( !m_BtnData397FB8.IsWindowEnabled () )
						m_BtnData397FB8.EnableWindow ( true ) ;
				}
			}
			else
			{
				if ( m_BtnData397FB8.IsWindowEnabled () )
					m_BtnData397FB8.EnableWindow ( false ) ;
				m_BtnData396F50.EnableWindow ( false ) ;
			}
			int nCompatible = 0 ;
			RoleDataQueryEx()->GetCompatible ( "10003", &nCompatible ) ;
			if ( nCompatible == 1
					&& g_objHero.QueryInstruct ()->HasInfoC8 ()
					&& !g_objHero.QueryInstruct ()->GetData88 ()
					&& !g_objGameMap.IsRegionFlag2000 () )
			{
				::PostCmd ( ::CMD_NORMAL + 862, 0 ) ;
				g_objHero.QueryInstruct ()->SetData88 ( 1 ) ;
			}
			if ( m_BtnData396764.IsWindowEnabled () )
				m_BtnData396764.Show ( 0, 0 ) ;
			m_BtnMainCombat.Show ( 0, 0 ) ;
			if ( m_BtnCapitulate.IsWindowEnabled () )
				m_BtnCapitulate.Show ( 0, 0 ) ;
			if ( m_ImgData3993CC.IsWindowEnabled () )
				m_ImgData3993CC.Show ( 0, 0 ) ;
			if ( m_BtnData399568.IsWindowEnabled () )
				m_BtnData399568.Show ( 0, 0 ) ;
			if ( m_BtnData398BE0.IsWindowEnabled () )
				m_BtnData398BE0.Show ( 0, 0 ) ;
			m_DlgMain.m_DlgMipmap.Show () ;
			m_DlgMain.m_DlgNorMsg.Show () ;
			m_DlgMain.SaveQuickBarTimed () ; m_DlgMain.ShowGameMsg () ;
			m_DlgMain.m_DlgCorpsTotem.Show () ; m_DlgMain.m_DlgCastleScene.Show () ;

			g_objGameMsg.Show ( false, true ) ;
			if ( m_DlgMain.m_DlgHead.m_bShow )
			{
				HeroStatusTipsQuery()->Process () ;
				if ( !m_DlgMain.m_DlgGroup.m_btShowType && !m_DlgMain.m_DlgGroup.m_GroupImg1.GetImageLoadState () ) RealmStatusTipsQuery()->Process () ;
			}
			CRealmSet* pRealmSet = FeatureHubQuery ()->GetRealmSet () ;
			if ( pRealmSet )
				pRealmSet->ShowSelectedDesc () ;
			g_objChatNotifyBar.Show () ;
			CounsellorQuery ()->ShowJump () ;
			FeatureHubQuery ()->ProcessAdvert () ;
			CMyDialog::ShowAll () ;
			m_DlgMain.ShowGainIcon () ;
			g_objHero.ShowMousePlayerTip () ;
			CMyShellDlg::ShowItem6288Faces () ;
			CMyShellDlg::ShowQueryTips () ;
			m_objNewsManager.Process () ;
			g_objHero.ShowRiseStarEffect () ;
			CSysTip* pSysTip = g_objHero.QuerySysTip () ;
			if ( pSysTip && pSysTip->IsShow () )
			{
				if ( pSysTip->IsNewText () )
					pSysTip->SetBeginTime ( ::TimeGet () ) ;
				int nAniX = strtol ( GameDataSetQuery()->GetStr ( 160194 ), NULL, 10 ) ;
				int nAniY = strtol ( GameDataSetQuery()->GetStr ( 160195 ), NULL, 10 ) ;
				pSysTip->ShowAni ( nAniX - 45, nAniY - 8, 1 ) ;
				pSysTip->ShowText () ;
			}

			ShowAniCursor(m_szCursorAni);

			if ( g_bPickUp )
				CMyShellDlg::ShowPickUpIcon () ;
			else if ( g_bMouseMoveIn )
				CMyShellDlg::ShowMsgDlg () ;

			if ( !g_bPickUp
					&& m_DlgMain.m_DlgImprove.m_ImproveImaGood.GetImageLoadState ()
					&& m_DlgMain.m_DlgImprove.m_pItemCopy )
			{
				CPoint pntMouse ;
				::GetCursorPos ( &pntMouse ) ;
				CRect rect ;
				::GetWindowRect ( m_DlgMain.m_DlgImprove.m_ImproveImaGood.m_hWnd, &rect ) ;
				if ( !::PtInRect ( &rect, pntMouse ) )
				{
					m_StaticPoint[0].x = 379 ;
					m_StaticPoint[0].y = 242 ;
					m_StaticPoint[0].x -= CMyShellDlg::ShowMessage ( m_DlgMain.m_DlgImprove.m_pItemCopy, 0, 1, true ) ;
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgImprove.m_GoodID, true ) ;
					if ( pItem )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, true ) ;
				}
			}

			if ( m_bLbuttonDown || m_bRbuttonDown)
			{
				CMyShellDlg::ProcessMouseHold() ;
			}

			CMyShellDlg::ShowUseItemEffect () ;
			g_objChatNotifyBar.ShowFrame () ;
			if ( m_btData60 && m_DlgEudemonName.IsWindowEnabled () ) { m_DlgEudemonName.ArrangeTop () ; m_DlgEudemonName.Show () ; }

			if ( g_objFontScale.m_bEnableFocus )
			{
				int nParentID, nID ;
				HWND hFocusWnd = g_objFontScale.GetFocusWnd ( &nParentID, &nID ) ;
				if ( hFocusWnd )
				{
					CRect rect ;
					::GetWindowRect ( hFocusWnd, &rect ) ;
					CMyShellDlg::ScreenToClient ( &rect ) ;
					CMyBitmap::ShowRect ( rect.left, rect.top, rect.right, rect.bottom, 0xffff0000 ) ;
					if ( nID )
					{
						CMyCombo& cobTalk = m_DlgMain.m_DlgTalk.m_TalkDataCob ;
						char szText[256] ;
						if ( g_objFontScale.m_bDisplayTitle )
						{
							char szOld[256] = "" ;
							strcpy ( szText, g_objFontScale.m_strDisplayTitle.c_str () ) ;
							int nSel = ( int ) strlen ( szText ) - 1 ;
							if ( szText[nSel] == ']' )
							{
								int i = nSel ;
								while ( i >= 0 && szText[i] != '[' )
									i -- ;
								nSel -= i ;
							}
							sprintf ( szText, "[%d-%d]:%s", nParentID, nID, g_objFontScale.m_strDisplayTitle.c_str () ) ;
							int nLen = ( int ) strlen ( szText ) ;
							cobTalk.GetWindowText ( szOld, 255 ) ;
							if ( strcmp ( szOld, szText ) != 0 )
							{
								cobTalk.SetWindowText ( szText ) ;
								::SendMessage ( cobTalk.m_hWnd, EM_SETSEL, nLen - nSel, nLen - 1 ) ;
								::SendMessage ( cobTalk.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
							}
						}
						else
						{
							sprintf ( szText, "/ResetGui %d %d", nParentID, nID ) ;
							char szOld[256] = "" ;
							cobTalk.GetWindowText ( szOld, 255 ) ;
							if ( strcmp ( szOld, szText ) != 0 )
								cobTalk.SetWindowText ( szText ) ;
						}
					}
				}
			}

			EndShow ( ) ;
		}
		break ;

	default:
		 break ;
	}
}

void CMyShellDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	BYTE btKeyState[256] ;
	if ( m_DlgConfirm.m_dwData0E8 && ( ::GetKeyboardState ( btKeyState ), ( btKeyState[VK_SHIFT] & 0x80 ) ) )
	{
		CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer ( PLAYER_INCLUDESELF ) ;
		if ( pPlayer == NULL || !pPlayer->IsPlayer () || pPlayer->GetSydicateID () == ID_NONE )
			return ;
		char szSyndicate[16] = "" ;
		strcpy ( szSyndicate, pPlayer->GetSyndicate () ) ;
		m_DlgConfirm.SetNameText ( szSyndicate ) ;
		return ;
	}
	CPlayer* pFocus = g_objPlayerSet.GetFocusPlayer ( PLAYER_NORMAL ) ;
	if ( m_DlgMain.m_DlgHatchBatch.m_bShow && m_DlgMain.m_DlgHatchBatch.TestList ( 1 ) )
		return ;

	CMyPos posQuery = g_objGameMsg.GetQueryPos ( 0 ) ;
	CRect rectQuery ( 0, posQuery.y, 20, posQuery.y + 20 ) ;

	if ( g_objGameMsg.m_szHoverName[0] != 0 )
	{
		if ( strcmp ( g_objGameMsg.m_szHoverName, "SYSTEM" ) != 0 )
		{
			m_DlgMain.m_DlgTalk.SetTalkName ( g_objGameMsg.m_szHoverName, MENU_TALK_CLICK ) ;
			switch ( g_objGameMsg.m_usHoverChannel )
			{
			case 2001:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
				return ;
			case 2003:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5004 ) ;
				return ;
			case 2004:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5005 ) ;
				return ;
			case 2006:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5007 ) ;
				return ;
			case 2007:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5001 ) ;
				return ;
			case 2009:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5003 ) ;
				return ;
			case 2017:
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5006 ) ;
				return ;
			default:
				return ;
			}
		}
		return ;
	}
	if ( ::PtInRect ( &rectQuery, point ) )
	{
		m_DlgMain.OpenPigeonQueue () ;
		return ;
	}
	if ( g_objGameMsg.m_nCompatible10000 )
	{
		posQuery = g_objGameMsg.GetQueryPos ( 1 ) ;
		rectQuery.SetRect ( 0, posQuery.y, 20, posQuery.y + 20 ) ;
		if ( ::PtInRect ( &rectQuery, point ) )
		{
			m_DlgMain.OpenDlg598 () ;
			return ;
		}
		::OffsetRect ( &rectQuery, 25, 0 ) ;
		if ( ::PtInRect ( &rectQuery, point ) )
		{
			int nChannel = m_DlgMain.m_DlgTalk.GetTalkChannel () ;
			if ( nChannel == 2017 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x23008 ) ;
				return ;
			}
			m_objNewsManager.KeepNews () ;
			m_DlgConfirm.SetConfirmDlg ( 315, GameDataSetQuery()->GetStr ( 143365 ) ) ;
			return ;
		}
	}
	if ( m_DlgMain.m_DlgEidolonRequest.GetDropList () && m_DlgMain.m_DlgEidolonRequest.TestDropList () == 1 )
		return ;
	if ( RoleDataQuery ()->IsTqLocal () )
	{
		g_objHero.Talk ( "CHECK", "LButtonDown On", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
		int nMouseX, nMouseY ;
		::MouseCheck ( nMouseX, nMouseY ) ;
		if ( abs ( point.x - nMouseX ) > 10 || abs ( nMouseY - point.y ) > 10 )
			g_objHero.Talk ( "CHECK", "Not Correct Mouse point", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
	}

	if ( strlen( g_objGameMsg.GetCaptureName () ) > 0 )
	{
		m_DlgMain.m_DlgTalk.SetTalkName ( g_objGameMsg.GetCaptureName (), S_CLICK ) ;
		if ( m_DlgMain.m_DlgTeleport.IsPicking () )
		{
			FeatureHubQuery ()->SetStr58 ( g_objGameMsg.GetCaptureName () ) ;
			CMyShellDlg::OnMyMessageEx ( 599, 1 ) ;
		}
		g_objGameMsg.SetCaptureName ( "" ) ;
		return ;
	}

	MSG_EXTRAINFO* pExtraInfo = g_objGameMsg.GetExtraInfo () ;
	if ( pExtraInfo )
	{
		switch ( pExtraInfo->dwData[0] )
		{
		case 1:
			m_DlgMain.OpenBidAuctionDlg ( 1 ) ;
			return ;
		case 2:
			CMyShellDlg::OpenNewsLink ( m_objNewsManager.m_strLink.c_str () ) ;
			return ;
		case 3:
			{
				const char* pszLink = g_objGameMsg.GetText68 ( pExtraInfo->dwData[1] ) ;
				if ( pszLink )
					CMyShellDlg::OpenNewsLink ( pszLink ) ;
			}
			return ;
		case 4:
			FeatureHubQuery ()->SendMsg1041Act2 ( pExtraInfo->dwData[1], pExtraInfo->strData.c_str (), g_objGameMsg.GetNote () ) ;
			return ;
		case 5:
			FeatureHubQuery ()->SendMsg1041Act1 ( pExtraInfo->dwData[1], pExtraInfo->strData.c_str (), g_objGameMsg.GetNote () ) ;
			return ;
		case 7:
			if ( g_objGameMap.GetType () & 0x100000 ) ::PostCmd ( 0x4AD, 161655 ) ;
			else FeatureHubQuery ()->SendNameE8 ( pExtraInfo->dwData[1] ) ;
			return ;
		default:
			return ;
		}
	}
	if ( g_objHero.QueryAutoRun ()->IsRunning () )
	{
		m_DlgConfirm.SetConfirmDlg ( 99, GameDataSetQuery()->GetStr ( 142505 ) ) ;
		m_bLbuttonDown = true ;
		return ;
	}
	if ( m_uCmd == CMD_LAY )
	{
		if ( !g_objHero.CanPlaceMousePlayer () )
			return ;
		g_objHero.FixMousePlayer () ;
		SetCmd ( CMD_NORMAL ) ;
		return ;
	}

	if ( pFocus && ( nFlags & MK_SHIFT ) && !pFocus->IsNpc () && !( pFocus->GetID () >= 4000000002u && pFocus->GetID () <= 4000079999u ) )
	{
		if ( pFocus->IsPlayer () )
			m_DlgMain.m_DlgTalk.SetTalkTarget ( pFocus ) ;
		int nFocusX, nFocusY ;
		pFocus->GetPos ( nFocusX, nFocusY ) ;
		g_objHero.Direction ( nFocusX, nFocusY ) ;
		return ;
	}
	if ( m_DlgDelay.m_bShow == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}

	if ( m_bIconFix )
	{
		m_bIconFix = false ;
		return ;
	}
	if ( m_dwData395E24 )
	{
		m_dwData395E24 = 0 ;
		return ;
	}

	m_bAutoMagicAtk = false ;
	CMyShellDlg::SetFocus();

	if (m_DlgMain.m_DlgEmotion.m_bShow)
	{
		m_DlgMain.m_DlgEmotion.EnableWindow (false);
		m_DlgMain.m_DlgAct.EnableWindow (false);
	}

	if (g_objHero.IsDead() && !g_objHero.TestStatus(USERSTATUS_GHOST))
		return;

	if (_STATUS_WAITING == g_uStatus)
		return;

	m_bAutoMagicAtk = false ;
	CMyShellDlg::SetFocus () ;
	MouseSet(point.x, point.y, 1);

	if ( m_dwData17BC18 != 0 || ( m_dwData17BC1C != 0 && m_uCmd == CMD_USEITEMTO ) )
	{
		if ( m_DlgMain.m_DlgGroup.GetMouseInMember () && !m_DlgMain.m_DlgGroup.IsWindowEnabled () )
		{
			this->PostMessage ( WM_MY_MESSAGE, 209 ) ;
			return ;
		}
		int nStr = 140750 ;
		if ( m_dwData17BC18 == 0 && m_dwData17BC1C != 0 )
			nStr = 140758 ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( nStr ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
	}
	if ( m_DlgMain.m_DlgHead.m_bShow )
	{
		if ( HeroStatusTipsQuery()->ProcessClick () )
			return ;
	}
	if ( RealmStatusTipsQuery()->ProcessClick () ) return ;
	if ( g_objChatNotifyBar.ProcessClick () ) return ;

	int nAmount = g_objHero.GetTeamMemberAmount();
	if (nAmount>1)
	{
		for(int i=0;i<nAmount-1;i++)
		{
			if (m_DlgMain.m_DlgGroup.m_ImgRect[i].PtInRect(point))
				return;
		}
	}

	if(g_objHero.TestStatus(USERSTATUS_GHOST))
	{
		if (m_uCmd == CMD_TEMJOIN)
		{
			DWORD dwNFlag = PLAYER_NORMAL;
			dwNFlag |= PLAYER_INCLUDEDEAD;
			CPlayer* pMember = g_objPlayerSet.GetFocusPlayer(dwNFlag);
			if (pMember && pMember->GetRoleType() == _ROLE_PLAYER)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10705), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				SetCmd ( CMD_NORMAL ) ;
				if (m_DlgMain.m_DlgGroup.m_bShow)
					m_DlgMain.m_DlgGroup.EnableWindow(false);
				return;
			}
		}
		int nPosX, nPosY;
		g_objGameMap.Mouse2Cell(point.x, point.y, nPosX, nPosY);
		g_objHero.Walk(nPosX, nPosY);
		CMyShellDlg::SetMouseMove(nPosX,nPosY);
		m_bLbuttonDown = true ;
		return;
	}

	DWORD dwFlag = PLAYER_NORMAL;
	if ( m_uCmd == CMD_USEITEMTO )
	{
		CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
		if ( pItem && pItem->IsMedicaEudRelive () )
			dwFlag |= PLAYER_INCLUDEDEAD ;
	}

	CPlayer* pTarget = pFocus;
	if (pTarget == NULL && m_uCmd == CMD_USEITEMTO && m_DlgMain.m_DlgGroup.GetMouseInMember())
	{
		pTarget = g_objPlayerSet.GetPlayer(m_DlgMain.m_DlgGroup.GetMouseInMember(), false);
		if (pTarget )
		{
			CItem* pItem = g_objHero.GetItem(m_IconRealID, true);
			if (pItem)
			{
				g_objHero.UseItem(pItem->GetID(),pTarget->GetID());
				SetCmd ( CMD_NORMAL ) ;
				return;
			}
		}
	}

	if (pTarget && (pTarget->GetRoleType() == _ROLE_CALL_PET || pTarget->GetRoleType() == _ROLE_MONSTER || pTarget->GetRoleType() == _ROLE_PLAYER || pTarget->GetRoleType() == _ROLE_HERO))
	{
		if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		int nTargetX, nTargetY;
		pTarget->GetPos(nTargetX, nTargetY);

		switch(m_uCmd)
		{
		case CMD_NORMAL:
		case CMD_ATK:
			{
				int nPosX, nPosY ;
				g_objGameMap.Mouse2Cell ( point.x, point.y, nPosX, nPosY ) ;
				g_objGameMap.IsRegionFlag80 () ;
				CMyPos posClick = { nPosX, nPosY } ;
				if ( m_uCmd == CMD_NORMAL && g_objGameMap.TestRegionType ( posClick, 0x80 ) )
				{
					if ( g_objHero.GetCommandType () == 21 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61168 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					CMyShellDlg::PlaySoundEvent ( 10001 ) ;
					if ( g_objHero.GetCommandType() == _COMMAND_RUN)
					{
						CMyPos posTarget = {nPosX, nPosY};
						g_objHero.AddStep(posTarget);
					}
					else
						g_objHero.Run(nPosX, nPosY, false);
					CMyShellDlg::SetMouseMove(nPosX,nPosY);
					if (m_DlgTask.m_bShow)
						m_DlgTask.EnableWindow(false);
					m_bLbuttonDown = true ;
					break ;
				}
			}
			if (nFlags&MK_CONTROL)
			{
				if ( g_objHero.GetPk () >= 1000 && ( pTarget->IsPlayer () || pTarget->IsPet () ) )
				{
					if ( !pTarget->TestStatus ( USERSTATUS_CRIME ) && !pTarget->TestStatus ( USERSTATUS_DARKRED ) )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 146090 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
						break ;
					}
				}
				if ( RoleDataQuery ()->IsTqLocal () )
					g_objHero.Talk ( "CHECK", "Shell Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
				if ( pTarget->IsPlayer () && g_objHero.TestStatus ( USERSTATUS_DATA62 ) && g_objHero.QueryNobility ()->GetData54 () )
				{
					OBJID idTarget = pTarget->GetID () ;
					g_objHero.MagicAttack ( g_objHero.QueryNobility ()->GetData54 (), idTarget, true, 0 ) ;
					break ;
				}
				g_objHero.LockAttack ( pTarget, true, true, true ) ;
				break ;
			}
			if ( ( nFlags & MK_SHIFT ) && !pTarget->IsNpc () && !( pTarget->GetID () >= 4000000002u && pTarget->GetID () <= 4000079999u ) )
			{
				m_DlgMain.m_DlgTalk.SetTalkTarget ( pTarget ) ;
				g_objHero.Direction ( nTargetX, nTargetY ) ;
				break ;
			}
			{
				MapItemInfo* pMapItem = NULL;
				CMyPos ItemPos = { 0, 0 } ;
				if ( !g_bPickUp && (pMapItem = g_objGameMap.GetFocusMapItem (ItemPos)) != NULL )
				{
					CMyShellDlg::PickMapItem ( pMapItem, ItemPos.x, ItemPos.y ) ;
					break ;
				}
			}
			if ( g_objHero.GetPkMode () == PKMODE_MONSTERONLY && pTarget->GetID () > _IDMAX_NPC && pTarget->GetID () < 4001000000u )
				break ;
			if ( pTarget->TestStatus ( USERSTATUS_DIE ) )
				break ;
			if ( g_objHero.GetPk () >= 1000 && ( pTarget->IsPlayer () || pTarget->IsPet () ) )
			{
				if ( !pTarget->TestStatus ( USERSTATUS_CRIME ) && !pTarget->TestStatus ( USERSTATUS_DARKRED ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 146090 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					break ;
				}
			}
			if ( RoleDataQuery ()->IsTqLocal () )
				g_objHero.Talk ( "CHECK", "Shell Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
			if ( ( pTarget->IsPlayer () || pTarget->IsPet () || pTarget->IsMonster () ) && g_objHero.TestStatus ( USERSTATUS_DATA62 )
				&& g_objHero.QueryNobility ()->GetData54 () )
			{
				OBJID idTarget = pTarget->GetID () ;
				g_objHero.MagicAttack ( g_objHero.QueryNobility ()->GetData54 (), idTarget, false, 0 ) ;
				break ;
			}
			g_objHero.LockAttack ( pTarget, false, true, true ) ;
			break;
		case CMD_TRADE:
			{
				if ( pTarget->IsPlayer() )
				{
					if (pTarget->IsDead())
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10713), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					else if ( pTarget->TestStatus ( USERSTATUS_SORB_REFLECT ) )
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142249), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					else
						g_objHero.ApplyTrade ( pTarget ) ;
				}
			}
			break ;
		case CMD_TEMJOIN:
			if ( pTarget->IsPlayer() )
			{
				if (pTarget->IsDead())
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100066), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
					g_objHero.TeamApplyJion ( pTarget->GetID () ) ;
			}
			break ;
		case CMD_TEMINVITE:
			if ( pTarget->IsPlayer() )
			{
				if (pTarget->IsDead())
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100066), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
					g_objHero.TeamInvite ( pTarget->GetID () ) ;
			}
			break ;
		case CMD_FACJOIN:
			if ( pTarget->IsPlayer())
			{
				if (pTarget->IsDead())
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100066), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				}
				else if ( pTarget->GetSydicateID () == ID_NONE )
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160284), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				}
				else if ( pTarget->GetSyndicateRank () < 880 )
				{
					char msg[256]="";
					strcpy ( msg, GameDataSetQuery()->GetStr ( 160285 ) ) ;
					g_objGameMsg.AddMsg(msg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				}
				else if ( pTarget->GetSyndicateRank () >= 880 )
				{
					char msg[256]="";
					sprintf(msg, GameDataSetQuery()->GetStr(160286), pTarget->GetName(), pTarget->GetSyndicate());
					g_objGameMsg.AddMsg(msg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					g_objHero.SyndicateApplyJoin ( pTarget->GetID () ) ;
				}
				m_DlgMain.OnMainFaction();
			}
			break ;
		case CMD_FACINVITE:
		case CMD_DATA29:
			if ( pTarget->IsPlayer () )
			{
				char msg[256]="";
				const char* pszMsg = NULL ;
				if (pTarget->IsDead())
					pszMsg = GameDataSetQuery()->GetStr(100066) ;
				else if ( pTarget->GetSydicateID () != ID_NONE )
				{
					if ( pTarget->GetSydicateID () == g_objHero.GetSydicateID () )
						pszMsg = GameDataSetQuery()->GetStr(160281) ;
					else
						pszMsg = GameDataSetQuery()->GetStr(160282) ;
				}
				else
				{
					g_objHero.SyndicateApplyInvite ( pTarget->GetID () ) ;
					sprintf ( msg, GameDataSetQuery()->GetStr(160297), pTarget->GetName (), g_objHero.GetSyndicate () ) ;
					pszMsg = msg ;
				}
				g_objGameMsg.AddMsg(pszMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				if ( m_uCmd == CMD_FACINVITE )
					m_DlgMain.OnMainFaction();
			}
			break ;
		case CMD_MPCCOURT:
			g_objHero.Court(pTarget);
			break;
		case CMD_DIVORCE:
			g_objHero.Divorce(pTarget);
			break;
		case CMD_FRDMAKE:
		case CMD_DATA28:
			if ( g_objHero.IsDead () )
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61090), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
			else
				g_objHero.MakeFriend ( pTarget->GetID (), m_uCmd == CMD_FRDMAKE ? 0 : 1 ) ;
			break;
		case CMD_FRDBREAK:
			g_objHero.BreakOffFriend(pTarget->GetID(), 0);
			break;
		case CMD_NPCEQUIP:
			g_objHero.m_objPlayerDummy.LockDummy ( pTarget->GetID (), 0, 0 ) ;
			break ;
		case CMD_TEACHERREQ:
			if (pTarget->IsPlayer())
			{
				if (pTarget->IsDead ())
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10775), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
				{
					OBJID idTeacher = ID_NONE ;
					int nData = 0 ;
					if ( FeatureHubQuery ()->GetTeacherInfo ( &idTeacher, &nData ) )
					{
						char msg[256] = "" ;
						if ( idTeacher == pTarget->GetID () )
						{
							sprintf ( msg, GameDataSetQuery()->GetStr ( 161170 ), pTarget->GetName () ) ;
							m_DlgConfirm.SetConfirmDlg ( 545, msg, pTarget->GetID () ) ;
						}
						else
						{
							sprintf ( msg, GameDataSetQuery()->GetStr ( 161171 ), nData ) ;
							m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, msg, 0 ) ;
						}
					}
					else
					{
						int nHeroLev = g_objHero.GetLev () ;
						if ( !FeatureHubQuery ()->CheckLevelGap ( nHeroLev, pTarget->GetLev (), 1 ) )
							g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161172), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
						else
							g_objHero.TeacherApply(pTarget->GetID());
					}
				}
			}
			break;
		case CMD_STUDENTREQ:
			if (pTarget->IsPlayer())
			{
				if (pTarget->IsDead ())
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10775), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
				{
					int nHeroLev = g_objHero.GetLev () ;
					if ( !FeatureHubQuery ()->CheckLevelGap ( nHeroLev, pTarget->GetLev (), 0 ) )
					{
						DWORD dwLimit = strtol ( GameDataSetQuery()->GetStr ( 161244 ), NULL, 10 ) ;
						if ( dwLimit == 0 )
							dwLimit = 50 ;
						int nGap = 0 ;
						if ( g_objHero.GetLev () >= dwLimit && g_objHero.GetLev () <= 89 )
							nGap = 30 ;
						else if ( g_objHero.GetLev () >= 90 && g_objHero.GetLev () <= 99 )
							nGap = 20 ;
						else if ( g_objHero.GetLev () >= 100 )
							nGap = 10 ;
						char msg[256] = "" ;
						sprintf ( msg, GameDataSetQuery()->GetStr ( 161173 ), nGap ) ;
						g_objGameMsg.AddMsg(msg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					}
					else
						g_objHero.StudentApply(pTarget->GetID());
				}
			}
			break;
		case CMD_USEITEMTO:
		case CMD_DATA35:
			CMyShellDlg::UseItemTo ( pTarget ) ;
			return ;
		case CMD_ADDALLY:
			if ( pTarget->IsPlayer () )
			{
				OBJID idSyn = pTarget->GetSydicateID () ;
				char msg[256] = "" ;
				if ( (int)g_objHero.m_setData2640.size () >= 5 )
				{
					strcpy ( msg, GameDataSetQuery()->GetStr ( 160256 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, msg, 0 ) ;
				}
				else if ( g_objHero.HasSynRecord2640 ( idSyn ) )
				{
					strcpy ( msg, GameDataSetQuery()->GetStr ( 160257 ) ) ;
					g_objGameMsg.AddMsg(msg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				}
				else if ( pTarget->IsDead () || pTarget->IsGhost () )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160258), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->GetSyndicateRank () != 1000 )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160259), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->GetSyndicateRank () == 1000 )
				{
					char szDelay[256] ;
					strcpy ( szDelay, GameDataSetQuery()->GetStr ( 160303 ) ) ;
					DWORD dwDelay = atoi ( szDelay ) ;
					DWORD dwLast = g_objHero.m_dwData2660 ;
					if ( ::TimeGet () - dwLast < dwDelay )
					{
						char szMsg[256] = "" ;
						strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160304 ) ) ;
						g_objGameMsg.AddMsg(szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					}
					else
					{
						g_objHero.AddAllySyn(pTarget->GetID());
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160295), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
						g_objHero.m_dwData2660 = ::TimeGet () ;
						SetCmd ( CMD_NORMAL ) ;
						m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ; m_DlgMain.m_DlgCastleScene.Refresh ( 0, 0 ) ;
						m_DlgMain.m_DlgCastleScene.OnBtnDiplomacy () ;
					}
				}
			}
			break;
		case CMD_FLOWER:
			if ( pTarget->IsPlayer () )
			{
				if ( pTarget->GetSex () == 2 )
				{
					if ( m_IconRealID != ID_NONE && g_objHero.GetSex () == 1 )
					{
						CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
						if ( pItem == NULL )
							break ;
						char szMsg[255] = "" ;
						char szName[255] = "" ;
						strcpy ( szName, pTarget->GetName () ) ;
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142231 ), pItem->GetName (), szName ) ;
						m_DlgConfirm.SetConfirmDlg ( 82, szMsg, pTarget->GetID () ) ;
					}
					else
						g_objHero.SendAction262E ( pTarget->GetID () ) ;
				}
				else
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(141908), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
			}
			break ;
		case CMD_COMBAT:
			if ( pTarget->IsPlayer () )
			{
				if ( pTarget->IsDead () )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142247), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->TestStatus ( USERSTATUS_CRIME ) )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142248), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->TestStatus ( USERSTATUS_SORB_REFLECT ) )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142251), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142259), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					g_objHero.SendCombat ( pTarget->GetID () ) ;
				}
			}
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xBF, 0x10F ) ;
			break ;
		case CMD_DATA25:
			if ( pTarget->IsPlayer () )
			{
				if ( pTarget->IsDead () )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100066), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->GetDataDD8 ()->usData == 100 )
					g_objHero.Send2051Action2 ( pTarget->GetID () ) ;
				else
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129058), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
			}
			break ;
		case CMD_DATA26:
			if ( pTarget->IsPlayer () )
			{
				if ( pTarget->IsDead () )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100066), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->GetDataDD8 ()->idLink == g_objHero.GetDataDD8 ()->idLink && pTarget->GetDataDD8 ()->usData == 50 )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129207), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( pTarget->GetDataDD8 ()->idLink != 0 && pTarget->GetDataDD8 ()->usData != 50 )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129057), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
					g_objHero.Send2051Action4 ( pTarget->GetID () ) ;
			}
			break ;
		case CMD_DATA27:
			if ( pTarget->IsPlayer () )
			{
				OBJID idSyn = pTarget->GetSydicateID () ;
				char msg[256] = "" ;
				if ( idSyn == ID_NONE )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160263), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( g_objHero.HasSynRecord2640 ( idSyn ) )
				{
					strcpy ( msg, GameDataSetQuery()->GetStr ( 160264 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, msg, 0 ) ;
				}
				else if ( g_objHero.HasSynRecord2650 ( idSyn ) )
				{
					strcpy ( msg, GameDataSetQuery()->GetStr ( 160265 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, msg, 0 ) ;
				}
				else
				{
					sprintf ( msg, GameDataSetQuery()->GetStr ( 160266 ), pTarget->GetSyndicate () ) ;
					m_DlgConfirm.SetConfirmDlg ( 502, msg, pTarget->GetID () ) ;
				}
			}
			break ;
		case CMD_DATA30:
		case CMD_DATA31:
			if ( pTarget->IsPlayer () )
			{
				if ( pTarget->IsDead () )
				{
					char msg[256] = "" ;
					sprintf ( msg, GameDataSetQuery()->GetStr ( 160935 ), pTarget->GetName () ) ;
					g_objGameMsg.AddMsg(msg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				}
				else
				{
					DWORD dwLev = pTarget->GetLev () ;
					if ( g_objHero.GetLev () < dwLev + 20 )
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160936), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					else if ( m_uCmd == CMD_DATA30 )
					{
						OBJID idTarget = pTarget->GetID () ;
						g_objHero.QueryInstruct ()->SendMsgName96 ( idTarget ) ;
						g_objHero.QueryInstruct ()->SetFlag ( 4, 1 ) ;
					}
					else if ( m_uCmd == CMD_DATA31 )
					{
						if ( pTarget->GetSydicateID () != ID_NONE && strcmp ( g_objHero.GetSyndicate (), pTarget->GetSyndicate () ) == 0 )
						{
							if ( g_objHero.QueryInstruct ()->IsNameIn ( pTarget->GetName () ) )
								g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161060), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
							else
							{
								OBJID idTarget = pTarget->GetID () ;
								g_objHero.QueryInstruct ()->SendMsgName97 ( idTarget ) ;
								g_objHero.QueryInstruct ()->SetFlag ( 8, 1 ) ;
							}
						}
						else
							g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160937), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
					}
				}
			}
			break ;
		case CMD_DATA32:
			g_objHero.ApplyContact ( pTarget->GetName () ) ;
			break ;
		}

		SetCmd ( CMD_NORMAL ) ;
		return;
	}
	else
	{
		if (m_uCmd == CMD_TEMINVITE)
		{
			DWORD dwNFlag = PLAYER_NORMAL;
			dwNFlag |= PLAYER_INCLUDEDEAD;
			CPlayer* pMember = g_objPlayerSet.GetFocusPlayer(dwNFlag);
			if (pMember && pMember->GetRoleType() == _ROLE_PLAYER && pMember->IsDead())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10703), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				if (m_DlgMain.m_DlgGroup.m_bShow)
					m_DlgMain.m_DlgGroup.EnableWindow(false);
				return;
			}
		}
		if (m_uCmd == CMD_TEMJOIN )
		{
			DWORD dwNFlag = PLAYER_NORMAL;
			dwNFlag |= PLAYER_INCLUDEDEAD;
			CPlayer* pMember = g_objPlayerSet.GetFocusPlayer(dwNFlag);
			if (pMember && pMember->GetRoleType() == _ROLE_PLAYER && pMember->IsDead())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10704), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				if (m_DlgMain.m_DlgGroup.m_bShow)
					m_DlgMain.m_DlgGroup.EnableWindow(false);
				return;
			}
		}

		int nPosX, nPosY;
		g_objGameMap.Mouse2Cell(point.x, point.y, nPosX, nPosY);

		if ( nFlags&MK_SHIFT )
		{
			MapItemInfo* pMapItem = NULL;
			CMyPos posItem = { 0, 0 } ;

			if ( !g_bPickUp && (pMapItem = g_objGameMap.GetFocusMapItem (posItem)) != NULL )
			{
				CMyShellDlg::PickMapItem ( pMapItem, posItem.x, posItem.y ) ;
			}
			else
				g_objHero.Direction ( nPosX, nPosY ) ;
			return ;
		}
		else if ( nFlags&MK_CONTROL )
		{
			CMyPos posHero ;
			g_objHero.GetPos ( posHero ) ;
			if ( ( g_objGameMap.GetType () & 0x80000000 ) || g_objGameMap.TestRegionType ( posHero, 0x800000 ) )
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161339), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				return ;
			}
			if ( g_objHero.TestStatus ( USERSTATUS_DATA62 ) )
				g_objHero.Jump ( nPosX, nPosY ) ;
			else if ( CounsellorQuery ()->GetActiveByKind ( 2 ) )
			{
				if ( g_objHero.IsFlying () )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146042), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else if ( m_DlgMain.m_DlgXp.m_btBoothType )
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127808), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false);
				else
					CounsellorQuery ()->Jump ( nPosX, nPosY ) ;
			}
		}
		else
		{
			MapItemInfo* pMapItem = NULL;
			CMyPos posItem = { 0, 0 } ;

			CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer();
			if ( g_bPickUp )
			{
				switch ( m_PickUpDlgID )
				{
				case 21:
					CMyShellDlg::DropMapItem ( point.x, point.y, 0 ) ;
					break;
				case 59:
					CMyShellDlg::DropMapItem ( point.x, point.y, 2 ) ;
					break;
				case 51:
					g_bPickUp = false ;
					m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip();
					break ;
				case 3:
					g_bPickUp = false ;
					break ;
				case 82:
					CMyShellDlg::SetQUseInfo ( 0, -1 ) ;
					break ;
				default:
					break ;
				}
				return ;
			}
			else if ( !g_bPickUp && (pMapItem = g_objGameMap.GetFocusMapItem (posItem)) != NULL )
			{
				CMyShellDlg::PickMapItem ( pMapItem, posItem.x, posItem.y ) ;
				return ;
			}
			else if ( !g_bPickUp && pPlayer)
			{
				if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					return ;
				}
				if ( CMD_DELNPC == m_uCmd )
				{
					SetCmd ( CMD_NORMAL ) ;
					g_objHero.DelNpc ( pPlayer->GetID () ) ;
					return ;
				}
				if ( pPlayer->IsNpc () || ( pPlayer->GetID () >= 4000000002u && pPlayer->GetID () <= 4000079999u )
					|| ( pPlayer->IsPet () && !g_objHero.GetPetRole ( pPlayer->GetID () ) ) )
				{
					if ( m_uCmd == CMD_NPCEQUIP )
						SetCmd ( CMD_NORMAL ) ;
				}
				if ( g_objHero.IsTradeActive () && m_DlgMain.m_DlgTrade.m_bShow )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10026 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					return ;
				}

				switch(pPlayer->GetRoleType())
				{
				case 1:
				case 3:
				case 4:
				case 6:
				case 15:
				case 2:
				case 7:
				case 27:
				case 29:
				case 30:
				case 47:
				case 48:
				case 123:
				case 126:
					{
						if ( pPlayer->GetRoleType () == 47 || pPlayer->GetRoleType () == 48 )
						{
							g_objHero.SetData1C60 ( pPlayer->GetID (), 0 ) ;
							g_objHero.QueryNobility ()->SendMsg1032Act10 () ;
						}
						if ( pPlayer->GetRoleType () == 126 )
							g_objHero.SetData1C68 ( pPlayer->GetID () ) ;
						if (g_objHero.GetData1C60() != pPlayer->GetID())
						{
							m_DlgMain.CloseCurDlg(0);
							m_DlgMain.CloseCurDlg(1);
							m_DlgMain.CloseCurDlg(2);
							m_DlgMain.CloseNpcDlg();
							if (m_DlgTask.m_bShow)
								m_DlgTask.EnableWindow(false);
						}
						if (!m_DlgTask.m_bShow)
							g_objHero.ActiveNpc(pPlayer->GetID(), 0);
					}
					break;
				case 16:
				case 33:
					if ( g_objHero.CanBooth ( pPlayer ) )
						{
							if (g_objHero.GetData1C60() != pPlayer->GetID())
							{
								m_DlgMain.CloseCurDlg(0);
								m_DlgMain.CloseCurDlg(1);
								m_DlgMain.CloseCurDlg(2);
								m_DlgMain.CloseNpcDlg();
								if (m_DlgTask.m_bShow)
									m_DlgTask.EnableWindow(false);
							}
							if (!m_DlgTask.m_bShow)
								g_objHero.ActiveNpc(pPlayer->GetID(), 0);
						}
					break;
				case 32:
					if ( m_DlgMain.m_DlgMonsterEvolve.m_bShow )
						m_DlgMain.m_DlgMonsterEvolve.EnableWindow ( false ) ;
					{
						if (g_objHero.GetData1C60() != pPlayer->GetID())
						{
							m_DlgMain.CloseCurDlg(0);
							m_DlgMain.CloseCurDlg(1);
							m_DlgMain.CloseCurDlg(2);
							m_DlgMain.CloseNpcDlg();
							if (m_DlgTask.m_bShow)
								m_DlgTask.EnableWindow(false);
						}
						if (!m_DlgTask.m_bShow)
							g_objHero.ActiveNpc(pPlayer->GetID(), 0);
					}
					break;
				case 127:
					FeatureHubQuery ()->SetData4AC ( pPlayer->GetID () ) ;
					g_objHero.ActiveNpc ( pPlayer->GetID (), 0 ) ;
					break ;
				case 5:
					g_objHero.ActiveNpc(pPlayer->GetID(), 0);
					break ;
				case 31:
					g_objHero.CollectRes(pPlayer->GetID());
					break;
				case 121:
					if (!m_DlgTask.m_bShow)
						g_objHero.ActiveNpc(pPlayer->GetID(), 0);
					break;
				case 9:
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10352), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					break ;
				case 10:
				case 26:
				case 124:
					{
						OBJID idWarSyn = ( pPlayer->GetRoleType () == 10 ) ? CorpsWarQuery ()->GetPoleId () : CorpsWarQuery ()->GetLandId () ;
						if ( g_objHero.GetSydicateID () != ID_NONE && idWarSyn == g_objHero.GetSydicateID () )
							{
								if (g_objHero.GetData1C60() != pPlayer->GetID())
								{
									m_DlgMain.CloseCurDlg(0);
									m_DlgMain.CloseCurDlg(1);
									m_DlgMain.CloseCurDlg(2);
									m_DlgMain.CloseNpcDlg();
									if (m_DlgTask.m_bShow)
										m_DlgTask.EnableWindow(false);
								}
								if (!m_DlgTask.m_bShow)
									g_objHero.ActiveNpc(pPlayer->GetID(), 0);
							}
						else
							{
								if ( RoleDataQuery ()->IsTqLocal () )
									g_objHero.Talk ( "CHECK", "Shell Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
								g_objHero.LockAttack ( pPlayer, true, true, true ) ;
							}
					}
					break ;
				case 14:
				case 34:
					{
						if ( pPlayer->GetID() == g_objHero.m_objBoothManager.GetID () )
						{
							g_objHero.QueryRole0x22 ( pPlayer->GetID () ) ;
							m_DlgMain.OpenBooth ( true ) ;
							if ( pPlayer->GetRoleType () == 34 )
							{
								m_DlgMain.m_DlgMpcBooth.OpenSignBooth () ;
								g_objHero.SetData1C60 ( 0, 0 ) ;
								return ;
							}
						}
						else
						{
							if ( m_DlgMain.m_DlgTrade.m_bShow || ( m_DlgMain.m_DlgNpcBooth.m_bShow && g_objHero.GetData1C60 () == g_objHero.m_objBooth.GetID () ) )
							{
								g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10398), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
							}
							else
							{
								if(g_objHero.m_objBooth.Open ( pPlayer->GetID() ))
								{
									m_DlgMain.OpenBooth ( false ) ;
									if ( pPlayer->GetRoleType () == 34 )
									{
										m_DlgMain.m_DlgNpcBooth.OpenSignBooth () ;
										g_objHero.SetData1C60 ( 0, 0 ) ;
										return ;
									}
								}
							}
						}
						g_objHero.SetData1C60 ( 0, 0 ) ;
					}
					break ;
				case 22:
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10354 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					break ;
				case 21:
					if ( pPlayer->GetLev () > g_objHero.GetLev () )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 64002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					else
						{
							if ( RoleDataQuery ()->IsTqLocal () )
								g_objHero.Talk ( "CHECK", "Shell Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
							g_objHero.LockAttack ( pPlayer, true, true, true ) ;
						}
					break ;
				case 24:
					{
						if ( RoleDataQuery ()->IsTqLocal () )
							g_objHero.Talk ( "CHECK", "Shell Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
						g_objHero.LockAttack ( pPlayer, true, true, true ) ;
					}
					break ;
				case 19:
					if ( !m_DlgMain.m_DlgDice.m_bShow)
						g_objHero.ActiveNpc(pPlayer->GetID(), 0);
					else
						m_DlgConfirm.SetConfirmDlg ( 19 ) ;
					break ;
				case 35:
				case 38:
					if ( m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.TestObj ( pPlayer->GetID () ) ) CMyShellDlg::OnMyMessageEx ( 585, pPlayer->GetID () ) ;
					break ;
				case 39:
				case 40:
					{
						int nPlayerX, nPlayerY ;
						pPlayer->GetPos ( nPlayerX, nPlayerY ) ;
						CMyPos posHero ;
						g_objHero.GetPos ( posHero ) ;
						int nDir = ( CGameMap::GetDirection ( nPlayerX, nPlayerY, posHero.x, posHero.y ) + 1 ) % 8 ;
						pPlayer->SetDir ( nDir ) ;
						pPlayer->SetActionCmd ( 190, nDir, 0, 0 ) ;
						if (m_DlgTask.m_bShow)
							m_DlgTask.EnableWindow(false);
						OBJID idUnit = pPlayer->GetID () ;
						CastleManagerQuery ()->TalkToUnit ( idUnit ) ;
						CastleManagerQuery ()->OpenTalk ( 1 ) ;
					}
					break ;
				case 111:
					g_objHero.Send2051Action25 ( pPlayer->GetID () ) ;
					break ;
				default:
					break ;
				}
				return ;
			}

			if ( !pPlayer && CMD_DELNPC == m_uCmd )
			{
				OBJID tempID = g_objGameMap.GetFocusTerrainNpc () ;
				if ( tempID != ID_NONE )
				{
					SetCmd ( CMD_NORMAL ) ;
					g_objHero.DelNpc ( tempID ) ;
					return ;
				}

			}

			if ( g_objHero.GetCommandType () == 21 )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61168 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			CMyShellDlg::PlaySoundEvent ( 10001 ) ;
			if ( g_objHero.GetCommandType() == _COMMAND_RUN)
			{
				CMyPos posTarget = {nPosX, nPosY};
				g_objHero.AddStep(posTarget);
			}
			else
				g_objHero.Run(nPosX, nPosY, false);
			CMyShellDlg::SetMouseMove(nPosX,nPosY);

			if (m_DlgTask.m_bShow)
			{
				m_DlgTask.EnableWindow(false);
			}
			m_bLbuttonDown = true ;
		}
		this->SendMessage ( WM_SETCURSOR, 0, 0 ) ;
	}

	CDialog::OnLButtonDown(nFlags, point);
}

LRESULT CMyShellDlg::OnMyMessage ( WPARAM wParam, LPARAM lParam )
{
	switch ( wParam )
	{
	case 267:
		if ( lParam >= 0 )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 142250 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 85, szMsg, 0 ) ;
		}
		else
			g_objHero.SendCombat5 ( g_objHero.m_idData54BC ) ;
		break ;
	case 272:
		CMyShellDlg::PlayItemSound ( 1, lParam, false ) ;
		break ;
	case 273:
		CMyShellDlg::PlayItemSound ( 2, lParam, false ) ;
		break ;
	case 274:
		CMyShellDlg::PlayItemTypeSound ( 3, lParam ) ;
		break ;
	case 275:
		CMyShellDlg::PlayItemSound ( 6, lParam, false ) ;
		break ;
	case 266:
		g_objHero.UseItem ( m_dwData17BCAC, m_dwData17BCA8 ) ;
		break ;
	case 265:
		{
			OBJID idItem = m_IconRealID ;
			if ( !idItem )
				break ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( !pItem )
				break ;
			g_objHero.UseItem ( pItem->GetID (), lParam ) ;
		}
		break ;
	case 255:
		g_objHero.SendAction25F3 () ;
		break ;
	case 224:
		{
			int nExeTime = m_DlgMain.m_DlgOfflineExercise.GetExeTime () ;
			char szMsg[255] ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141130 ), nExeTime / 60, nExeTime % 60 ) ;
			m_DlgConfirm.SetConfirmDlg ( 57, szMsg, 0 ) ;
		}
		break ;
	case 253:
		CMyShellDlg::SetCmd ( CMD_FLOWER ) ;
		m_IconRealID = 0 ;
		break ;
	case 252:
		g_objHero.m_dwData5338 = 0 ;
		break ;
	case 251:
		{
			g_objHero.m_dwData5338 = 0 ;
			switch ( g_objHero.GetData600C () )
			{
			case 1:		g_objHero.m_objEffect.Add ( "flower-red", 0, 0, 0, 0 ) ;	break ;
			case 2:		g_objHero.m_objEffect.Add ( "flower-white", 0, 0, 0, 0 ) ;	break ;
			default:	g_objHero.m_objEffect.Add ( "flower3", 0, 0, 0, 0 ) ;	break ;
			}
			CMyShellDlg::PlaySoundEvent ( 10114 ) ;
			CMsgAction msg ;
			MYASSERT(msg.Create(g_objHero.GetID(), 0, 0, 0, actionQueryCharmSort));
			msg.Send () ;
		}
		break ;
	case 500:
		g_objHero.QueryNobility ()->QueryRank ( 0 ) ;
		if ( g_objHero.GetLev () < 70 )
		{
			m_DlgMain.OpenDlg512 () ;
		}
		else
		{
			m_DlgMain.OpenDlg510 () ;
		}
		break ;
	case 501:
		if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
			m_DlgMain.m_DlgNobilityDonate.EnableWindow ( false ) ;
		g_objHero.QueryNobility ()->QueryRank ( 0 ) ;
		m_DlgMain.OpenDlg512 () ;
		break ;
	case 250:
		{
			WORD wState = g_objHero.m_wData5310 ;
			if ( lParam == 1 )
			{
				if ( wState == 2 )
					m_DlgMain.OpenInvest ( lParam ) ;
				else
					m_DlgMain.OpenInvest ( 4 ) ;
			}
			else if ( lParam == 2 )
			{
				if ( wState == 0 )
					m_DlgMain.OpenInvest ( lParam ) ;
				else
					m_DlgMain.OpenInvest ( 3 ) ;
			}
		}
		break ;
	case 249:
		if ( lParam == 0 )
		{
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141796 ), g_objHero.m_dwData52F8 ) ;
			m_DlgConfirm.SetConfirmDlg ( 78, szMsg, 0 ) ;
		}
		else
		{
			if ( g_objHero.GetMoney () < g_objHero.m_dwData52F8 )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141806 ) ) ;
			else
				g_objHero.SendAction25F1 () ;
		}
		break ;
	case 248:
		if ( lParam == 1 )
		{
			char szMsg[255] = "" ;
			unsigned __int64 u64Data = ( ( unsigned __int64 ) g_objHero.m_dwData5304 << 32 ) | g_objHero.m_dwData5300 ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141795 ), u64Data, g_objHero.m_str52E8.c_str () ) ;
			m_DlgConfirm.SetConfirmDlg ( 76, szMsg, 0 ) ;
		}
		else if ( lParam == -1 )
		{
			if ( g_objHero.m_dwData5314 )
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
				char szMsg[255] = "" ;
				if ( g_objHero.m_wData5310 == 0 )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141801 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
				else
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141802 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else
				g_objHero.SendAction25EC ( 1, 0 ) ;
		}
		else if ( lParam == 2 )
		{
			char szMsg[255] = "" ;
			char szEmoney[30] = "" ;
			char szMoney[30] = "" ;
			unsigned __int64 u64Data = ( ( unsigned __int64 ) g_objHero.m_dwData5304 << 32 ) | g_objHero.m_dwData5300 ;
			_ui64toa ( u64Data, szMoney, 10 ) ;
			double dEmoney = ( double ) ( __int64 ) u64Data * ( 1.0 / 73000 ) ;
			int nEmoney = ( int ) dEmoney ;
			if ( dEmoney - nEmoney > 1e-11 )
				dEmoney += 1.0 ;
			_itoa ( ( int ) dEmoney, szEmoney, 10 ) ;
			InsertComma ( szMoney ) ;
			InsertComma ( szEmoney ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141767 ), szMoney, szEmoney ) ;
			m_DlgConfirm.SetConfirmDlg ( 75, szMsg, 0 ) ;
		}
		break ;
	case 246:
		m_DlgMain.OpenBoothMoney ( lParam ) ;
		break ;
	case 247:
		if ( lParam == 0 )
		{
			unsigned __int64 u64Data = ( ( unsigned __int64 ) g_objHero.m_dwData5304 << 32 ) | g_objHero.m_dwData5300 ;
			DWORD dwEmoney = ( DWORD ) ( u64Data / 73000 ) ;
			if ( g_objHero.GetEmoney () < dwEmoney )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141798 ) ) ;
				break ;
			}
			char szMsg[255] = "" ;
			char szEmoney[30] = "" ;
			char szMoney[30] = "" ;
			_ui64toa ( u64Data, szMoney, 10 ) ;
			double dEmoney = ( double ) ( __int64 ) u64Data * ( 1.0 / 73000 ) ;
			int nEmoney = ( int ) dEmoney ;
			if ( dEmoney - nEmoney > 1e-11 )
				dEmoney += 1.0 ;
			_itoa ( ( int ) dEmoney, szEmoney, 10 ) ;
			InsertComma ( szMoney ) ;
			InsertComma ( szEmoney ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141768 ), szEmoney, szMoney ) ;
			m_DlgConfirm.SetConfirmDlg ( 77, szMsg, 0 ) ;
		}
		else
		{
			if ( g_objHero.m_dwData5314 )
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
				char szMsg[255] = "" ;
				if ( g_objHero.m_wData5310 == 0 )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141801 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
				else
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141802 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else
				g_objHero.SendAction25EC ( 0, 1 ) ;
		}
		break ;
	case 245:
		if ( g_objHero.m_dwData5314 )
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
			char szMsg[255] = "" ;
			if ( g_objHero.m_wData5310 == 0 )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141801 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
			else
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141802 ), pPlayer ? pPlayer->GetName () : GameDataSetQuery()->GetStr ( 161657 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		else
			g_objHero.SendAction25EC ( 0, 0 ) ;
		break ;
	case 244:
		if ( lParam == 0 )
		{
			char szNum[255] = "" ;
			char szMsg[255] = "" ;
			_ui64toa ( g_objHero.m_dwData52FC, szNum, 10 ) ;
			InsertComma ( szNum ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141758 ), szNum ) ;
			m_DlgConfirm.SetConfirmDlg ( 74, szMsg, 0 ) ;
		}
		else
		{
			WORD wState = g_objHero.m_wData5310 ;
			if ( wState == 0 )
				g_objHero.SendAction25ED ( 0 ) ;
			else if ( wState == 2 )
				g_objHero.SendAction25ED ( 1 ) ;
		}
		break ;
	case 243:
		if ( g_objHero.m_dwData62CC == 1 )
			::PostCmd ( ::CMD_NORMAL + 1002, 0 ) ;
		else
			m_DlgMain.OpenBoothInfo () ;
		break ;
	case 242:
		m_DlgMain.OpenBoothPurchase () ;
		break ;
	case 239:
		if ( lParam == 5 || lParam == 6 )
			g_objHero.QueryNobility()->SendMsg1032Act07 () ;
		else if ( lParam == 1 || lParam == 4 )
			g_objHero.SendAction25EE ( 1 ) ;
		else
			g_objHero.SendAction25EE ( 0 ) ;
		break ;
	case 240:
		m_DlgMain.OpenInvestMoney ( lParam + 300 ) ;
		break ;
	case 241:
		m_DlgMain.OpenInvestMoney ( lParam + 200 ) ;
		break ;
	case 236:
		if ( g_objHero.GetItemByIndex ( lParam, PACKAGE_PET ) )
			this->PostMessage ( WM_MY_MESSAGE, 159 ) ;
		break ;
	case 227:
		if ( lParam == 1 )
		{
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( !pItem )
			{
				int nPosition = m_DlgMain.m_DlgQuery.m_DlgEquip.GetPickUpPosition () ;
				pItem = g_objHero.GetEquipment ( nPosition ) ;
				if ( !pItem )
				{
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
			}
			char szName[255] = "" ;
			switch ( pItem->GetTypeID () % 10 - 1 )
			{
			case 0:
				sprintf ( szName, "%s%s", GameDataSetQuery()->GetStr ( 10130 ), pItem->GetName () ) ;
				break ;
			case 1:
				sprintf ( szName, "%s%s", GameDataSetQuery()->GetStr ( 10131 ), pItem->GetName () ) ;
				break ;
			case 2:
				sprintf ( szName, "%s%s", GameDataSetQuery()->GetStr ( 10132 ), pItem->GetName () ) ;
				break ;
			case 3:
				sprintf ( szName, "%s%s", GameDataSetQuery()->GetStr ( 10133 ), pItem->GetName () ) ;
				break ;
			default:
				sprintf ( szName, "%s", pItem->GetName () ) ;
				break ;
			}
			int nAddition = pItem->GetAddition () ;
			if ( nAddition > 0 )
			{
				char szAddition[64] ;
				sprintf ( szAddition, "(+%d)", nAddition ) ;
				strcat ( szName, szAddition ) ;
			}
			CItem* pTarget = g_objHero.GetItem ( g_objHero.m_dwData52B4, true ) ;
			if ( pTarget )
			{
				char szMsg[255] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( pTarget->IsMoonBoxEx () ? 142212 : 141415 ), szName ) ;
				m_DlgConfirm.SetConfirmDlg ( 65, szMsg, 0 ) ;
			}
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
		}
		else if ( lParam == -1 )
		{
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( !pItem )
				break ;
			g_objHero.SendItemAction3B ( g_objHero.m_dwData52B4, pItem->GetID () ) ;
			g_objHero.m_dwData52B4 = 0 ;
		}
		break ;
	case 226:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 64, GameDataSetQuery()->GetStr ( 141407 ), 0 ) ;
		else if ( lParam == 2 )
		{
			g_objHero.SendAction2626 ( g_objHero.m_dwData52B0 ) ;
			CMyShellDlg::SetQUseItemNum () ;
		}
		break ;
	case 307:
		m_DlgMain.OnMainEquip () ;
		break ;
	case 308:
		m_DlgMain.OnMainMagic () ;
		break ;
	case 293:
		m_DlgMain.OpenSetupBlackName ( g_objChatNotifyBar.GetBlackName () ) ;
		break ;
	case 534:
		if ( !m_pDlgMindCompete )
			break ;
		m_pDlgMindCompete->ShowWindow ( 1 ) ;
		m_pDlgMindCompete->EnableWindow ( 1 ) ;
		m_pDlgMindCompete->ArrangeTop () ;
		if ( lParam == 1 )
		{
			m_pDlgMindCompete->SetMini ( false ) ;
			m_DlgMain.m_DlgBoothAdBar.SlideClose ( 1 ) ;
		}
		else
		{
			m_pDlgMindCompete->SetMini ( true ) ;
			m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ;
		}
		break ;
	case 535:
		m_DlgMain.m_DlgBoothAdBar.EnableWindow ( true ) ; m_DlgMain.m_DlgBoothAdBar.ShowPage () ;
		if ( m_pDlgMindCompete )
		{
			m_pDlgMindCompete->ShowWindow ( 0 ) ;
			m_pDlgMindCompete->EnableWindow ( 0 ) ;
		}
		m_DlgMain.m_DlgBoothAdBar.SetMyBoothEnable ( m_pDlgMindCompete && m_pDlgMindCompete->GetHeight () > 0 ) ;
		if ( lParam == 1 )
			m_BtnData398BE0.EnableWindow ( true ) ;
		break ;
	case 556:
		::PostCmd ( ::CMD_NORMAL + 426, 1 ) ;
		m_BtnData398BE0.EnableWindow ( true ) ;
		break ;
	case 557:
		{
			BOOL bShow481 = m_DlgMain.m_DlgHatchBatch.m_bShow ;
			if ( bShow481 )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 350, 0 ) ;
				m_DlgMain.m_DlgHatchBatch.EnableWindow ( false ) ;
				break ;
			}
			g_objHero.SetData1C60 ( 99999, 0 ) ;
			g_objHero.SendEudPackageA () ;
		}
		break ;
	case 371:
		{
			g_objHero.QueryInstruct ()->SetData08 ( lParam ) ;
			CRect rect ;
			CPoint pt ;
			m_DlgMain.m_DlgHead.GetDlgRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_DlgMain.m_DlgHead.MoveWindow ( pt.x, lParam, rect.Width (), rect.Height (), false ) ;
			CPoint posButton ;
			if ( HeroStatusTipsQuery ()->GetButtonPos ( &posButton ) )
			{
				HeroStatusTipsQuery ()->MoveButton ( posButton.x, lParam + 74 ) ;
				HeroStatusTipsQuery ()->ArrangeTips () ;
			}
			CPoint posRealmButton ;
			if ( RealmStatusTipsQuery ()->GetButtonPos ( &posRealmButton ) )
			{
				RealmStatusTipsQuery ()->MoveButton ( posRealmButton.x, lParam + 175 ) ;
				RealmStatusTipsQuery ()->ArrangeTips () ;
			}
			m_DlgMain.m_DlgMonsterHeads.GetDlgRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_DlgMain.m_DlgMonsterHeads.MoveWindow ( pt.x, lParam, rect.Width (), rect.Height (), false ) ;
			int nTop = rect.Height () ;
			m_DlgMain.m_DlgMonsterTalent.GetDlgRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			nTop += lParam ;
			m_DlgMain.m_DlgMonsterTalent.MoveWindow ( pt.x, nTop, rect.Width (), rect.Height (), false ) ;
			m_BtnData39621C.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_BtnData39621C.MoveWindow ( pt.x, nTop, rect.Width (), rect.Height (), false ) ;
			m_dwData39A070 = lParam ;
			m_DlgMain.m_DlgMipmap.GetDlgRect ( rect ) ;
			int nMapHeight = rect.Height () ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_DlgMain.m_DlgMipmap.MoveWindow ( pt.x, lParam, rect.Width (), rect.Height (), false ) ;
			m_DlgMain.m_DlgPathFind.GetDlgRect ( rect ) ; pt = rect.TopLeft () ; ::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ; m_DlgMain.m_DlgPathFind.MoveWindow ( pt.x, nMapHeight + lParam, rect.Width (), rect.Height (), false ) ;
			m_DlgMain.m_DlgBoothTarget.GetDlgRect ( rect ) ; pt = rect.TopLeft () ; ::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ; m_DlgMain.m_DlgBoothTarget.MoveWindow ( pt.x, nMapHeight + lParam, rect.Width (), rect.Height (), false ) ;
			m_DlgMain.m_DlgCastleTaskBar.GetDlgRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_DlgMain.m_DlgCastleTaskBar.MoveWindow ( pt.x, lParam, rect.Width (), rect.Height (), false ) ;
			m_DlgMain.m_DlgBattleHint.GetDlgRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_DlgMain.m_DlgBattleHint.MoveWindow ( pt.x, ::strtol ( GameDataSetQuery()->GetStr ( 160938 ), NULL, 10 ) + lParam, rect.Width (), rect.Height (), false ) ;
			m_BtnData398698.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_BtnData398698.MoveWindow ( pt.x, nMapHeight + lParam, rect.Width (), rect.Height (), false ) ;
			nTop = rect.Height () + nMapHeight + lParam ;
			m_BtnData3964C0.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_BtnData3964C0.MoveWindow ( pt.x, nTop, rect.Width (), rect.Height (), false ) ;
			m_BtnData39893C.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_BtnData39893C.MoveWindow ( pt.x, lParam + 110, rect.Width (), rect.Height (), false ) ;
			m_BtnData3983F4.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_BtnData3983F4.MoveWindow ( pt.x, lParam + 115, rect.Width (), rect.Height (), false ) ;
			int nTop1 = strtol ( GameDataSetQuery()->GetStr ( 161094 ), NULL, 10 ) ;
			if ( !nTop1 )
				nTop1 = 87 ;
			int nTop2 = strtol ( GameDataSetQuery()->GetStr ( 161095 ), NULL, 10 ) ;
			if ( !nTop2 )
				nTop2 = 110 ;
			m_PrgData398328.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			nTop1 += lParam ;
			m_PrgData398328.MoveWindow ( pt.x, nTop1, rect.Width (), rect.Height (), false ) ;
			m_PrgData39825C.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			nTop2 += lParam ;
			m_PrgData39825C.MoveWindow ( pt.x, nTop2, rect.Width (), rect.Height (), false ) ;
			m_StcData397E68.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_StcData397E68.MoveWindow ( pt.x, nTop1, rect.Width (), rect.Height (), false ) ;
			m_StcData397D18.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_StcData397D18.MoveWindow ( pt.x, nTop2, rect.Width (), rect.Height (), false ) ;
			m_ImgData397B7C.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_ImgData397B7C.MoveImage ( pt.x, nTop1, rect.Width (), rect.Height (), false ) ;
			m_ImgData3979E0.GetWindowRect ( rect ) ;
			pt = rect.TopLeft () ;
			::ScreenToClient ( CMyShellDlg::GetSafeHwnd (), &pt ) ;
			m_ImgData3979E0.MoveImage ( pt.x, nTop2, rect.Width (), rect.Height (), false ) ;
			g_objGameMsg.SetShowOffsetX ( lParam ) ;
			g_objHero.SetData5F48 ( lParam ) ;
			g_objHero.SetData17C4 ( lParam ) ;
			m_dwScale = 128 - lParam * 19 / 100 ;
			g_objGameMap.SetScale ( m_dwScale, false ) ;
		}
		break ;
	case 292:
		if ( m_uCmd == 0x15 )
		{
			CItem* pItem = g_objHero.GetItem ( g_objHero.GetMap1884ByClass ( "PlantEudSminar" ), true ) ;
			if ( !pItem )
				break ;
			char szName[255] = "" ;
			ItemTypeInfo infoType ;
			if ( !CItem::s_ItemData.GetItemTypeInfo ( lParam, infoType ) )
				break ;
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			strcpy ( szName, infoType.szName.GetString () ) ;
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142304 ), pItem->GetName (), szName ) ;
			m_DlgConfirm.SetConfirmDlg ( 92, szMsg, lParam ) ;
		}
		break ;
	case 290:
		{
			OBJID idItem = g_objHero.GetMap1884ByClass ( "PlantEudSminar" ) ;
			if ( !g_objHero.GetItem ( idItem, true ) )
				break ;
			TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( lParam ) ;
			if ( pInfo && ( int ) pInfo->dwLevel >= 70 )
			{
				g_objHero.SendItemAction42 ( idItem, lParam ) ;
				if ( m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.PlayGrowth ( lParam, 0 ) ;
			}
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142306 ) ) ;
		}
		break ;
	case 291:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127580 ) ) ;
				break ;
			}
			g_objHero.SendItemAction41 ( lParam ) ;
			if ( m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.PlayGrowth ( ( pItem->GetData318 () + 106600 ) * 10, 1 ) ;
		}
		break ;
	case 289:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127580 ) ) ;
				break ;
			}
			g_objHero.SendItemAction40 ( lParam ) ;
			if ( m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.PlayGrowth ( ( pItem->GetTypeID () % 100 + 107100 ) * 10, 1 ) ;
		}
		break ;
	case 223:
		if ( lParam == 1 )
			m_DlgConverge.EnableWindow ( true ) ;
		else if ( lParam == 2 )
			m_DlgMain.OpenSetupMonster () ;
		break ;
	case 218:
		m_DlgConfirm.SetConfirmDlg ( 58, NULL, lParam ) ;
		break ;
	case 217:
		{
			if ( g_objHero.IsDead () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120170 ) ) ;
				break ;
			}
			if ( g_objHero.GetTeamMemberAmount () == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120171 ) ) ;
				break ;
			}
			CItem* pItem = NULL ;
			for ( int i = 0; i < g_objHero.GetItemAmount ( PACKAGE_BAG ); i ++ )
			{
				CItem* pBagItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
				if ( pBagItem && pBagItem->GetTypeID () == 810011 )
				{
					pItem = pBagItem ;
					break ;
				}
			}
			if ( !pItem )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120132 ) ) ;
				break ;
			}
			if ( g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120133 ) ) ;
				break ;
			}
			if ( g_objHero.GetData1268 () >= 1 && lParam != 1 )
			{
				m_DlgConfirm.SetConfirmDlg ( 56, NULL, 1 ) ;
				break ;
			}
			CMsgItem msg ;
			if ( msg.Create ( pItem->GetID (), ITEMACT_SUPERBALL ) )
			{
				g_objHero.m_ucTeamExpFlags &= ~2 ;
				msg.Send () ;
			}
		}
		break ;
	case 215:
		if ( lParam > 0 )
		{
			int nStr = 141108 ;
			if ( lParam == 1 )
				nStr = 141108 ;
			else if ( lParam == 2 )
				nStr = 141109 ;
			char szMsg[255] ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( nStr ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 55, szMsg, lParam ) ;
		}
		else
			g_objHero.UseItem ( m_IconRealID, 0 ) ;
		break ;
	case 0:
		CMyShellDlg::OnExit ( lParam ) ;
		break ;
	case 27:
		if ( lParam == 1 )
		{
			if ( m_DlgMain.m_DlgNpcBooth.m_bBuyListed )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 520, szMsg, 0 ) ;
				break ;
			}
			m_DlgConfirm.SetConfirmDlg ( 53, NULL, m_DlgMain.m_DlgNpcBooth.GetBuyEmoney () ) ;
			break ;
		}
		if ( lParam == 8 )
		{
			if ( m_DlgMain.m_DlgBoothAdBar.m_bSelListed )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 429, szMsg, 0 ) ;
				break ;
			}
			m_DlgConfirm.SetConfirmDlg ( 430, NULL, m_DlgMain.m_DlgBoothAdBar.GetSelEmoney () ) ;
			break ;
		}
		if ( lParam == 2 )
		{
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			m_DlgShopAmount.SetCount ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount ) ;
			m_DlgShopAmount.Open () ;
			break ;
		}
		if ( lParam == -1 )
		{
			m_DlgMain.m_DlgNpcBooth.BuyCurItem () ;
			break ;
		}
		if ( lParam == -8 )
		{
			m_DlgMain.m_DlgBoothAdBar.BuySelItem () ;
			break ;
		}
		if ( lParam == -2 )
		{
			BOOL bDlgData1F4334 = m_DlgMain.m_DlgStoneShop.m_bShow ;
			BOOL bDlgData1899C8 = m_DlgMain.m_DlgHatchBatch.m_bShow ;
			if ( !bDlgData1F4334 && !bDlgData1899C8 && m_DlgMain.m_DlgNpcBuy.m_bShow && g_objHero.GetData1C60 () != 1352 )
				break ;
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			m_DlgMain.m_DlgStoneShop.m_pBuyItem = NULL ;
			if ( bDlgData1899C8 )
			{
				g_objHero.BuyItem ( pItem->GetTypeID (), m_DlgMain.m_DlgStoneShop.m_nBuyAmount, g_objHero.GetData1C60 (), 2 ) ;
				break ;
			}
			if ( bDlgData1F4334 )
			{
				UCHAR ucMode = ( UCHAR )m_DlgShopAmount.GetPayMode () ;
				g_objHero.BuyItem ( pItem->GetTypeID (), m_DlgMain.m_DlgStoneShop.m_nBuyAmount, 0, ucMode ) ;
				break ;
			}
			g_objHero.BuyItem ( pItem->GetTypeID (), m_DlgMain.m_DlgStoneShop.m_nBuyAmount, 0, 2 ) ;
			break ;
		}
		if ( lParam == 3 )
		{
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			m_DlgShopAmount.SetItemType ( pItem->GetTypeID () ) ;
			BOOL bDlgData1899C8 = m_DlgMain.m_DlgHatchBatch.m_bShow ;
			if ( bDlgData1899C8 )
				m_DlgShopAmount.SetConfirm ( 0x197, pItem->GetName (), ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount & 0xFFFF ) | 0x30000 ) ;
			else
				m_DlgShopAmount.SetConfirm ( 0x42, pItem->GetName (), ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount & 0xFFFF ) | 0x30000 ) ;
			break ;
		}
		if ( lParam == -3 )
		{
			int nAmount = atoi ( m_DlgShopAmount.m_szText ) ;
			if ( nAmount > m_DlgMain.m_DlgStoneShop.m_nBuyAmount )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 5 ) ;
				break ;
			}
			m_DlgMain.m_DlgStoneShop.m_nBuyAmount = nAmount ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 2 ) ;
			break ;
		}
		if ( lParam == 103 )
			break ;
		if ( lParam == 4 )
		{
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			m_DlgShopAmount.SetItemType ( pItem->GetTypeID () ) ;
			m_DlgShopAmount.SetConfirm ( 0x42, pItem->GetName (), ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount & 0xFFFF ) | 0x40000 ) ;
			break ;
		}
		if ( lParam == -4 )
		{
			int nAmount = atoi ( m_DlgShopAmount.m_szText ) ;
			if ( nAmount > m_DlgMain.m_DlgStoneShop.m_nBuyAmount )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 6 ) ;
				break ;
			}
			m_DlgMain.m_DlgStoneShop.m_nBuyAmount = nAmount ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 2 ) ;
			break ;
		}
		if ( lParam == 104 )
			break ;
		if ( lParam == 5 )
		{
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			if ( m_DlgShopAmount.m_bShow ) m_DlgShopAmount.EnableWindow ( false ) ;
			BOOL bDlgData1899C8 = m_DlgMain.m_DlgHatchBatch.m_bShow ;
			m_DlgConfirm.SetConfirmDlg ( bDlgData1899C8 ? 408 : 67, pItem->GetName (), ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount & 0xFFFF ) | 0x10000 ) ;
			break ;
		}
		if ( lParam == -5 )
		{
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 3 ) ;
			break ;
		}
		if ( lParam == 6 )
		{
			CItem* pItem = m_DlgMain.m_DlgStoneShop.m_pBuyItem ;
			if ( !pItem )
				break ;
			if ( m_DlgShopAmount.m_bShow ) m_DlgShopAmount.EnableWindow ( false ) ;
			m_DlgConfirm.SetConfirmDlg ( 67, pItem->GetName (), ( m_DlgMain.m_DlgStoneShop.m_nBuyAmount & 0xFFFF ) | 0x20000 ) ;
			break ;
		}
		if ( lParam == -6 )
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 27, 4 ) ;
		break ;
	case 150:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 46, NULL, lParam ) ;
		else if ( lParam == 2 )
			m_DlgConfirm.SetConfirmDlg ( 46, m_DlgMain.m_DlgEnemyFriend.GetCurName (), 2 ) ;
		break ;
	case 151:
		if ( lParam == 1 )
		{
			CMyShellDlg::PlaySoundEvent ( 10003 ) ;
			m_DlgMain.m_DlgEnemyFriend.LeaveTeacher () ;
		}
		else if ( lParam == 2 )
		{
			CMyShellDlg::PlaySoundEvent ( 10004 ) ;
			m_DlgMain.m_DlgEnemyFriend.DismissStudent () ;
		}
		break ;
	case 206:
		if ( !m_dwData17BC1C )
			break ;
		if ( m_uCmd == CMD_USEITEMTO )
			break ;
		if ( lParam == 1 )
		{
			if ( m_DlgMain.m_DlgTrade.m_bShow )
				m_DlgMain.m_DlgTrade.OnTradeCloseb () ;
			gpDlgShell->CloseCurDlg ( 0, 1 ) ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.CloseCurDlg ( 3 ) ;
			g_objHero.SendAction2614 ( 1 ) ;
		}
		else if ( lParam == 2 )
			g_objHero.SendAction2614 ( 0 ) ;
		m_dwData17BC1C = 0 ;
		break ;
	case 208:
		switch ( lParam )
		{
		case -3:
		case -2:
		case -1:
			m_DlgMain.m_DlgImprove.InsertGem ( true ) ;
			break ;
		case 1:
			m_DlgConfirm.SetConfirmDlg ( 49, NULL, 1 ) ;
			break ;
		case 2:
			m_DlgConfirm.SetConfirmDlg ( 49, NULL, 2 ) ;
			break ;
		case 3:
			m_DlgConfirm.SetConfirmDlg ( 49, NULL, 3 ) ;
			break ;
		}
		break ;
	case 213:
		{
			OBJID idMember = m_DlgMain.m_DlgGroup.GetGroupImgID ( lParam ) ;
			if ( !idMember )
				break ;
			TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID ( idMember ) ;
			if ( !pInfo )
				break ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5004 ) ;
			m_DlgMain.m_DlgTalk.SetTalkName ( pInfo->szName, MENU_TALK_CLICK ) ;
		}
		break ;
	case 209:
		if ( m_dwData17BC18 && m_uCmd == CMD_USEITEMTO )
		{
			OBJID idMember = m_DlgMain.m_DlgGroup.GetMouseInMember () ;
			if ( idMember )
			{
				CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
				if ( pItem )
				{
					g_objHero.SendAction2615 ( idMember, pItem->GetID () ) ;
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					m_dwData17BC18 = 0 ;
				}
			}
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140750 ) ) ;
		}
		if ( m_dwData17BC1C && m_uCmd == CMD_USEITEMTO )
		{
			OBJID idMember = m_DlgMain.m_DlgGroup.GetMouseInMember () ;
			if ( idMember )
			{
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID ( idMember ) ;
				if ( pInfo && pInfo->dwHp <= 0 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140751 ) ) ;
					break ;
				}
				CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
				if ( !pItem )
					break ;
				g_objHero.SendAction2613 ( idMember, pItem->GetID () ) ;
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				m_dwData17BC18 = 0 ;
			}
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140750 ) ) ;
		}
		break ;
	case 212:
		if ( lParam > 0 )
			m_DlgConfirm.SetConfirmDlg ( 51, GameDataSetQuery()->GetStr ( 140856 ), 0 ) ;
		else
			m_DlgMain.m_DlgMonsterExpCrystal.ResetItem () ;
		break ;
	case 211:
		{
			CPet* pPet = ( CPet* ) g_objHero.GetPetRole ( g_objHero.m_dwData5258 ) ;
			if ( !pPet )
				break ;
			if ( lParam == 1 )
				g_objHero.SendItemAction36 ( 1, g_objHero.m_dwData5254, pPet->GetID () ) ;
			else if ( lParam == 2 )
			{
				CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
				if ( !pItem )
					break ;
				if ( pItem->GetAmountLimit () + g_objHero.m_wData523C > g_objHero.GetLev () + 9 )
				{
					char szMsg[255] ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140872 ), pItem->GetMonsterName () ) ;
					m_DlgConfirm.SetConfirmDlg ( 52, szMsg, 3 ) ;
				}
				else
					g_objHero.SendItemAction36 ( 2, g_objHero.m_dwData5254, pPet->GetID () ) ;
			}
			else if ( lParam == 3 )
				g_objHero.SendItemAction36 ( 2, g_objHero.m_dwData5254, pPet->GetID () ) ;
		}
		break ;
	case 35:
		if ( lParam > 0 )
			m_DlgConfirm.SetConfirmDlg ( 47, NULL, lParam ) ;
		else if ( lParam == -1 )
			m_DlgMain.m_DlgTrade.OnTradeCloseb () ;
		break ;
	case 207:
		m_DlgMain.OpenMonsterDetail ( lParam ) ;
		break ;
	case 263:
		m_DlgMain.ShowPigeonQueue3 () ;
		break ;
	case 262:
		m_DlgMain.OpenPigeonQueue2 ( ( BYTE ) LOWORD ( lParam ), HIWORD ( lParam ) ) ;
		break ;
	case 259:
		m_DlgConfirm.SetConfirmDlg ( 81, "", lParam ) ;
		break ;
	case 286:
		m_DlgMain.OpenDlg466 ( lParam ) ;
		break ;
	case 285:
		if ( lParam == 0 )
			m_DlgConfirm.SetConfirmDlg ( 93, NULL, 0 ) ;
		else
			g_objHero.Contribute2051 ( lParam ) ;
		break ;
	case 391:
		if ( lParam == 0 )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 176 ;
			m_DlgMain.m_DlgCorpsDonate.EnableWindow ( true ) ; m_DlgMain.m_DlgCorpsDonate.OpenDonate () ;
		}
		else if ( !m_DlgMain.m_DlgCorpsDonate.m_bMoney )
		{
			if ( ( DWORD ) lParam > g_objHero.GetEmoney () )
				break ;
			if ( g_objHero.GetSyndicateEmoney () >= 0x7FFFFFFF )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 170012 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else if ( g_objHero.GetSyndicateEmoney () + lParam > 0x7FFFFFFF )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 170013 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else
				g_objHero.SynContributeEmoney ( lParam ) ;
		}
		else if ( lParam < 1000 )
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160292 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		else if ( ( DWORD ) lParam <= g_objHero.GetMoney () )
		{
			if ( g_objHero.GetSyndicateFund () >= 100000000000i64 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160305 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else if ( g_objHero.GetSyndicateFund () + ( __int64 ) lParam > 100000000000i64 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160306 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else
				g_objHero.SynContribute ( lParam ) ;
		}
		break ;
	case 260:
		{
			BYTE btAdNo = m_DlgMain.m_DlgPigeonQueue2.m_btAdNo ;
			BYTE btState = m_DlgMain.m_DlgPigeonQueue2.GetState () ;
			g_objHero.SendRecordAction2631 ( m_DlgMain.m_DlgPigeonQueue2.GetUrgentRow (), ( WORD ) lParam, btState == 6, btAdNo ) ;
			m_DlgMain.m_DlgPigeonQueue.SetResetOnPage ( 1 ) ;
			if ( m_DlgMain.m_DlgPigeonQueue3.m_bShow )
			{
				DWORD dwData1BC = m_DlgMain.m_DlgPigeonQueue2.m_dwData1BC ;
				g_objHero.SendRecordAction2634 ( 0, m_DlgMain.m_DlgPigeonQueue2.m_btAdNo, dwData1BC ) ;
			}
		}
		break ;
	case 231:
		if ( lParam == 0 )
		{
			IFeatureHub* pHub = FeatureHubQuery () ;
			m_DlgConfirm.SetConfirmDlg ( 70, pHub->FormatLinkName ( m_DlgMain.m_DlgAdEdit.GetSendText () ), 0 ) ;
		}
		else if ( g_objHero.GetLev () < 50 )
		{
			::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
			g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129272 ) ) ;
		}
		else
		{
			CMsgName msg ;
			if ( msg.Create ( 28, m_DlgMain.m_DlgAdEdit.GetSendText (), 0 ) )
			{
				msg.Send () ;
				if ( m_DlgMain.m_DlgPigeonQueue.m_bShow )
				{
					if ( m_DlgMain.m_DlgPigeonQueue.GetState () == 2 )
						g_objHero.SendAction25E3 ( m_DlgMain.m_DlgPigeonQueue.GetPage () ) ;
					else
						g_objHero.SendAction25E2 ( m_DlgMain.m_DlgPigeonQueue.GetPage () ) ;
				}
			}
		}
		break ;
	case 233:
		g_objHero.SendListRecordAction ( m_DlgMain.m_DlgPigeonQueue.GetUrgentRow (), ( WORD ) lParam ) ;
		m_DlgMain.m_DlgPigeonQueue.SetResetOnPage ( 1 ) ;
		break ;
	case 268:
		g_objHero.SendData11E4 ( ( OBJID ) lParam ) ;
		break ;
	case 232:
		m_DlgConfirm.SetConfirmDlg ( 71, "", lParam ) ;
		break ;
	case 234:
		if ( lParam == 0 || lParam == ( LPARAM ) m_DlgMain.m_DlgMonsterTalent.GetMonster () )
			m_DlgMain.m_DlgMonsterTalent.EnableWindow ( false ) ;
		break ;
	case 235:
		CMyShellDlg::SetQUseInfo ( lParam, -2 ) ;
		break ;
	case 230:
		m_DlgMain.OpenMonsterTalent ( ( MonsterTalentRec* )lParam ) ;
		break ;
	case 204:
		if ( lParam == 1 )
			m_DlgMain.m_DlgSetup.m_DlgSChat.SetChannelStatusAll () ;
		else if ( lParam == 2 )
			m_DlgMain.m_DlgNorMsg.LayoutButtons ( 1 ) ;
		else
		{
			m_DlgMain.m_DlgNorMsg.m_bChannelShow = !m_DlgMain.m_DlgChannel.m_bShow ;
			m_DlgMain.m_DlgChannel.EnableWindow ( !m_DlgMain.m_DlgChannel.m_bShow ) ;
		}
		break ;
	case 1:
		if ( g_uStatus == _STATUS_ACCOUNT || g_uStatus == _STATUS_LOGIN )
		{
			CMyShellDlg::OnExit ( 0 ) ;
			break ;
		}
		if ( ( m_DlgLogin.m_bShow && !m_bExit ) || lParam != 0 )
		{
			CMyShellDlg::RealExit () ;
			break ;
		}
		if ( m_DlgRoleCreate.m_pDlgRoleRegist && m_DlgRoleCreate.m_pDlgRoleRegist->IsWindowVisible () )
		{
			m_DlgRoleCreate.m_pDlgRoleRegist->SetExit () ;
			break ;
		}
		{
			BOOL bVisible = m_DlgRoleCreate.IsWindowVisible () ;
			m_bExit = true ;
			if ( bVisible )
				m_DlgConfirm.SetConfirmDlg ( 22, NULL, 0 ) ;
			else
				::PostCmd ( ::CMD_NORMAL + 627, 1 ) ;
		}
		break ;
	case 129:
		if ( lParam == 0 )
		{
			if ( m_DlgRoleCreate.IsWindowVisible () )
			{
				CMyShellDlg::RealExit () ;
				break ;
			}
			if ( g_uStatus == _STATUS_ACCOUNT || g_uStatus == _STATUS_LOGIN )
			{
				CMyShellDlg::RealExit () ;
				break ;
			}
			if ( m_DlgDelay.m_bShow )
				break ;
			m_DlgMain.SaveQuickBar () ;
			m_DlgDelay.SetMode ( 0 ) ;
			m_DlgDelay.SetType ( 0 ) ;
			m_DlgDelay.EnableWindow ( true ) ;
			m_DlgMain.SetData14777C ( 1 ) ;
			CMyShellDlg::CloseCurDlg ( 0, 0 ) ;
			if ( m_DlgMain.m_DlgSetup.m_bShow == 1 )
				m_DlgMain.OnMainSetup () ;
		}
		else if ( lParam == 1 )
		{
			if ( m_DlgDelay.m_bShow )
				break ;
			m_DlgMain.SaveQuickBar () ;
			m_DlgDelay.SetMode ( 0 ) ;
			m_DlgDelay.SetType ( 1 ) ;
			m_DlgDelay.EnableWindow ( true ) ;
			m_DlgMain.SetData14777C ( 1 ) ;
			CMyShellDlg::CloseCurDlg ( 0, 0 ) ;
			if ( m_DlgMain.m_DlgSetup.m_bShow == 1 )
				m_DlgMain.OnMainSetup () ;
		}
		else if ( lParam == 2 )
		{
			ChaterInfoMgrQuery ()->Release () ;
			m_DlgDelay.EnableWindow ( false ) ;
			m_DlgMain.SetData14777C ( 0 ) ;
			m_DlgMain.m_DlgLay.CloseDlg () ;
			m_DlgMain.WriteRecord () ;
			CMyShellDlg::RealExit () ;
		}
		else if ( lParam == 3 )
		{
			CMyShellDlg::ReturnToLogin () ;
			m_DlgLogin.ShowWindow ( SW_SHOW ) ;
			m_DlgLogin.SetFocus () ;
		}
		break ;
	case 4:
		{
			char szDir[MAX_PATH] ;
			char szFile[MAX_PATH] ;
			::GetCurrentDirectory ( MAX_PATH, szDir ) ;
			strcpy ( szFile, szDir ) ;
			const char* pszExe = "\\Play.exe" ;
			if ( lParam )
				pszExe = "\\AutoPatch.exe" ;
			strcat ( szFile, pszExe ) ;
			PROCESS_INFORMATION pi ;
			memset ( &pi, 0, sizeof ( pi ) ) ;
			STARTUPINFO si ;
			memset ( &si, 0, sizeof ( si ) ) ;
			si.cb = sizeof ( si ) ;
			char szCmdLine[] = "blacknull" ;
			if ( ::CreateProcessA ( szFile, szCmdLine, NULL, NULL, FALSE, 0, NULL, szDir, &si, &pi ) )
			{
				::CloseHandle ( pi.hThread ) ;
				::CloseHandle ( pi.hProcess ) ;
			}
			CMyShellDlg::RealExit () ;
		}
		break ;
	case 130:
		m_bExit = false ;
		if ( !m_bLogin )
		{
			if ( m_DlgLogin.m_bShow && !m_DlgLogin.IsWindowEnabled () )
			{
				if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; }
				if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
				m_DlgLogin.ShowWindow ( SW_SHOWNORMAL ) ;
				m_DlgLogin.SetFocus () ;
				DXSetSoundVolume ( 75 ) ;
			}
			else if ( m_DlgRoleCreate.m_bShow )
			{
				m_DlgRoleCreate.EnableWindow ( true ) ;
				m_DlgRoleCreate.SetFocus () ;
			}
		}
		break ;
	case 9:
		m_DlgRoleCreate.EnableWindow ( false ) ;
		m_DlgConfirm.SetConfirmDlg ( 25, NULL, 0 ) ;
		break ;
	case 2:
		if ( !m_bExit )
		{
			CMyShellDlg::GetParent()->ShowWindow ( SW_SHOWMINIMIZED ) ;
			m_DlgTitleBar.ShowWindow ( SW_HIDE ) ;
			if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ;
		}
		break ;
	case 68:
		CMyShellDlg::ShowHelpDlg ( lParam ) ;
		break ;
	case 3:
		if ( lParam == 1 )
		{
			m_DlgMain.ClearQuickBar () ;
			break ;
		}
		DXSetSoundVolume ( 75 ) ;
		m_DlgRoleCreate.EnableWindow ( true ) ;
		m_DlgRoleCreate.ResetPos () ;
		if ( m_DlgRoleCreate.m_pDlgRoleRegist )
		{
			char szAccount[128] = "" ;
			char szPassword[128] = "" ;
			m_DlgLogin.m_strAccount.GetString ( szAccount, 128 ) ;
			m_DlgLogin.m_strPassword.GetString ( szPassword, 128 ) ;
			m_DlgRoleCreate.m_pDlgRoleRegist->SetAcnAndPsw ( szAccount, szPassword ) ;
		}
		m_DlgRoleCreate.SetFocus () ;
		break ;
	case 7:
		if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; }
		if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
		m_DlgLogin.ShowWindow ( SW_SHOW ) ;
		m_DlgLogin.SetFocus () ;
		m_DlgLogin.ResetLogin () ;
		break ;
	case 8:
		CMyShellDlg::CreateRole ( ( BYTE ) lParam ) ;
		break ;
	case 5:
		if ( m_bLogin )
			m_DlgMain.CloseCurDlg ( 1 ) ;
		break ;
	case 168:
		if ( m_DlgTask.m_bShow )
			m_DlgTask.EnableWindow ( false ) ;
		break ;
	case 81:
		m_DlgMain.OpenMonsterList1 ( 1 ) ;
		break ;
	case 518:
		m_DlgMain.CloseCurDlg ( 0 ) ;
		break ;
	case 177:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 33, NULL, g_objHero.GetID () ) ;
		break ;
	case 175:
		m_DlgMain.OpenMonsterEvolve ( 1, 0 ) ;
		m_DlgMain.m_DlgMonsterEvolve.SelectMonster ( lParam ) ;
		break ;
	case 219:
		if ( g_objHero.GetMoney () >= 100000 )
			m_DlgMain.m_DlgGemInlay.BackoutGem () ;
		else
		{
			m_DlgConfirm.SetConfirmDlg ( 58, NULL, 3 ) ;
			m_DlgConfirm.SetButtons ( 0 ) ;
		}
		break ;
	case 176:
		if ( lParam )
			m_DlgMain.m_DlgMonster.CancelRename () ;
		else
			m_DlgMain.m_DlgMonster.RenameMonster ( m_DlgConfirm.GetConfirmText () ) ;
		break ;
	case 254:
		if ( lParam > 0 )
		{
			m_DlgMain.m_DlgMonsterDropStar2.EnableWindow ( true ) ;
			m_DlgMain.m_DlgMonsterDropStar2.SetMonster ( lParam - 1, 1 ) ;
		}
		else if ( lParam == -1 )
			m_DlgMain.m_DlgMonsterMorph.ResetMinor () ;
		else
			m_DlgMain.m_DlgMonsterMorph.m_bChecked = true ;
		break ;
	case 203:
		if ( lParam > 0 )
		{
			if ( lParam == 101 || lParam == 103 )
			{
				m_DlgMain.m_DlgMonsterMorph.SendMorph () ;
				m_DlgMain.m_DlgMonsterMorph.EnableWindow ( false ) ;
			}
			else
				m_DlgMain.m_DlgMonsterMorph.CheckWarning () ;
		}
		else
		{
			if ( lParam == -101 || lParam == -103 )
			{
				m_DlgMain.m_DlgMonsterMorph.OnBtnClose () ;
				m_DlgConfirm.SetConfirmDlg ( 45, m_DlgMain.m_DlgMonsterMorph.GetStoneName (), 102 ) ;
			}
			else
				m_DlgMain.m_DlgMonsterMorph.ResetMinor () ;
		}
		break ;
	case 181:
		m_DlgConfirm.SetConfirmDlg ( 39, NULL, 0 ) ;
		break ;
	case 182:
		m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.ForgetSkill () ;
		break ;
	case 183:
		m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.ClearForget () ;
		break ;
	case 179:
		m_DlgMain.m_DlgTalk.SetTalkName ( m_DlgMain.m_DlgMsg.m_szCurName, MENU_TALK_CLICK ) ;
		break ;
	case 171:
		{
			if ( m_DlgMain.m_DlgEmotion.m_nTarget == 0 )
				m_DlgMain.m_DlgTalk.InsertEmotion ( lParam ) ;
			else if ( m_DlgMain.m_DlgEmotion.m_nTarget == 1 )
			{
				m_DlgMain.m_DlgMsgSend.InsertEmotion ( lParam ) ;
			}
			else if ( m_DlgMain.m_DlgEmotion.m_nTarget == 2 )
			{
				m_DlgMain.m_DlgAdEdit.InsertFace ( lParam ) ;
			}
			if ( m_DlgMain.m_DlgEmotion.m_bShow )
			{
				m_DlgMain.m_DlgEmotion.EnableWindow ( false ) ;
				m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
			}
		}
		break ;
	case 169:
		{
			if ( m_DlgMain.m_DlgEmotion.m_bShow
				&& ( ( lParam == 0 && m_DlgMain.m_DlgEmotion.m_nTarget == 0 ) || ( lParam > 0 && m_DlgMain.m_DlgEmotion.m_nTarget == 1 ) ) )
			{
				m_DlgMain.m_DlgEmotion.EnableWindow ( false ) ;
				m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
				break ;
			}
			if ( m_DlgLog.IsWindowVisible () )
				m_DlgLog.ShowWindow ( SW_HIDE ) ;
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
			m_DlgMain.m_DlgEmotion.EnableWindow ( true ) ;
			if ( lParam <= 0 )
			{
				m_DlgMain.m_DlgEmotion.m_nTarget = 0 ;
				m_DlgMain.m_DlgAct.EnableWindow ( true ) ;
				break ;
			}
			if ( m_DlgMain.m_DlgAct.m_bShow )
				m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
			CRect rect ;
			m_DlgMain.m_DlgEmotion.GetDlgRect ( rect ) ;
			int nPosX = HIWORD ( lParam ) ;
			int nPosY = LOWORD ( lParam ) ;
			CRect rcDlg ;
			::SetRect ( rcDlg, nPosX, nPosY, nPosX - rect.left + rect.right, nPosY - rect.top + rect.bottom ) ;
			CMyShellDlg::ScreenToClient ( rcDlg ) ;
			m_DlgMain.m_DlgEmotion.MoveWindow ( rcDlg, TRUE ) ;
			m_DlgMain.m_DlgEmotion.m_nTarget = 1 ;
		}
		break ;
	case 10:
		m_DlgMain.OnShellEnter () ;
		break ;
	case 13:
		m_MsgDlgPnt.x = LOWORD ( lParam ) ;
		m_MsgDlgPnt.y = HIWORD ( lParam ) ;
		break ;
	case 11:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = 11 ;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case 15:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = 15 ;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case 17:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = 17 ;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case 12:
		g_bMouseMoveIn = false ;
		if ( !m_bExpShow )
		{
			g_objGameMap.SetExpColor ( 0 ) ;
			g_objGameMap.SetShowExpFlag ( false ) ;
		}
		break ;
	case 14:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = 14 ;

		if (0xFF000000 == (0xFF000000 & lParam))
		{
			if (m_dwProgressNumber != (0xFFFFFF & lParam))
			{
				m_dwProgressNumber = 0xFFFFFF & lParam;
				m_bProgressHold = true;
				m_HoldX = 0;
				m_HoldY = 0;
			}

			else
			{
				m_bProgressHold = false;
			}

			lParam &= 0xFFFFFF;
		}
		m_btStaticID = ( BYTE ) lParam ;
		break ;
	case 725:
		m_DlgMain.m_DlgMonsterMorph.ClearMaskAsk () ;
		break ;
	case 722:
		if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
		{
			m_DlgMain.m_DlgNobilityDonate.m_EditDonation.SetWindowText ( "" ) ;
			m_DlgMain.m_DlgNobilityDonate.m_EditDonation.SetFocus () ;
		}
		else if ( m_DlgMain.m_DlgNobilityList.m_bShow )
		{
			m_DlgMain.m_DlgNobilityList.m_EditDonation.SetWindowText ( "" ) ;
			m_DlgMain.m_DlgNobilityList.m_EditDonation.SetFocus () ;
		}
		break ;
	case 729:
	case 730:
		{
			char szUrl[256] = "" ;
			if ( RoleDataQueryEx ()->GetCompatibleText ( "20010", szUrl, 256 ) && szUrl[0] )
				::ShellExecute ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		break ;
	case 733:
		if ( m_DlgMain.m_DlgSeizeEquip.m_bShow )
		{
			FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 2, ( short ) lParam ) ;
			if ( pInfo && pInfo->pItem )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 190031 ), pInfo->dwData8, pInfo->szName ) ;
				m_DlgConfirm.SetConfirmDlg ( 803, szMsg, pInfo->dwData2C ) ;
			}
		}
		break ;
	case 734:
		FeatureHubQuery ()->SendSeizedOp ( 2, lParam ) ;
		if ( m_DlgMain.m_DlgSeizeEquip.m_bShow )
		{
			m_DlgMain.m_DlgSeizeEquip.QueryPage () ;
		}
		break ;
	case 735:
		if ( m_DlgMain.m_DlgSeizeEntry.m_bShow )
			m_DlgMain.m_DlgSeizeEntry.EnableWindow ( false ) ;
		break ;
	case 18:
		CMyShellDlg::OnIconPickUp ( lParam ) ;
		break ;
	case 19:
		CMyShellDlg::OnIconDrop ( lParam ) ;
		break ;
	case 24:
		m_IconTypeID = lParam ;
		break ;
	case 452:
		m_DlgMain.m_DlgCoatTrade.SetNewType ( lParam ) ;
		break ;
	case 185:
		if ( lParam == 10 )
			m_DlgConfirm.SetConfirmDlg ( 16, NULL, 0 ) ;
		else if ( lParam == 20 )
		{
			m_DlgMain.m_DlgTaskInfo.EnableWindow ( false ) ;
			g_objHero.SendTaskAction7 ( m_DlgMain.m_DlgTaskInfo.m_idTask ) ;
		}
		break ;
	case 237:
		{
			BYTE btIndex = m_DlgMain.m_DlgGroupInfo.m_btMenuIndex ;
			OBJID idMember = btIndex ? m_DlgMain.m_DlgGroupInfo.m_idMember[btIndex - 1] : 0 ;
			if ( g_objHero.GetID () == idMember )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61169 ) ) ;
				break ;
			}
			btIndex = m_DlgMain.m_DlgGroupInfo.m_btMenuIndex ;
			if ( !btIndex || !m_DlgMain.m_DlgGroupInfo.m_idMember[btIndex - 1] )
				break ;
			btIndex = m_DlgMain.m_DlgGroupInfo.m_btMenuIndex ;
			idMember = btIndex ? m_DlgMain.m_DlgGroupInfo.m_idMember[btIndex - 1] : 0 ;
			TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID ( idMember ) ;
			if ( pInfo )
				m_DlgMain.m_DlgTalk.SetTalkName ( pInfo->szName, MENU_TALK_CLICK ) ;
			m_DlgMain.m_DlgTalk.PostMessage ( WM_MY_MESSAGE, 5000, 5002 ) ;
		}
		break ;
	case 184:
		{
			BYTE btIndex = m_DlgMain.m_DlgGroup.GetMenuIndex () ;
			OBJID idMember = m_DlgMain.m_DlgGroup.GetGroupImgID ( btIndex - 1 ) ;
			switch ( lParam )
			{
			case 1:
				g_objHero.MakeFriend ( idMember, 0 ) ;
				break ;
			case 2:
				if ( !g_objHero.m_objPlayerDummy.LockDummy ( idMember, 0, 0 ) )
					g_objHero.SendAction266D ( idMember ) ;
				break ;
			case 3:
				{
					TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID ( idMember ) ;
					if ( pInfo )
						m_DlgMain.m_DlgTalk.SetTalkName ( pInfo->szName, MENU_TALK_CLICK ) ;
					m_DlgMain.m_DlgTalk.PostMessage ( WM_MY_MESSAGE, 5000, 5002 ) ;
				}
				break ;
			case 4:
				g_objHero.TeamAction21 ( idMember ) ;
				break ;
			case 5:
				g_objHero.TeamKickOut ( idMember ) ;
				break ;
			}
		}
		break ;
	case 25:
		m_IconMousePnt.x = HIWORD ( lParam ) ;
		m_IconMousePnt.y = LOWORD ( lParam ) ;
		break ;
	case 20:
		CMyShellDlg::OnIconTrade ( lParam ) ;
		break ;
	case 21:
		if ( !g_bPickUp )
		{
			CMyShellDlg::OnIconUse ( lParam ) ;
		}
		break ;
	case 23:
		CMyShellDlg::OnIconQUse ( lParam ) ;
		break ;
	case 22:
		if ( g_objHero.GetData1C60 () != 1998 && g_objHero.GetData1C60 () != 1997 )
		{
			CMyShellDlg::OnIconBuy ( lParam ) ;
			break ;
		}
		{
			CItem* pItem = g_objShop.GetItemByTypeID ( lParam ) ;
			if ( !pItem )
				break ;
			if ( ( DWORD ) g_objHero.GetSex () != pItem->GetSexRequried () )
				break ;
			char szMsg[256] = "" ;
			char szPrice[16] = "" ;
			sprintf ( szPrice, "%u", pItem->GetPrice () ) ;
			if ( g_objHero.GetData11D8 () )
			{
				DWORD dwPrice = pItem->GetPrice () ;
				if ( dwPrice > 0x8000000 )
					dwPrice = dwPrice / 10 * 7 ;
				else
					dwPrice = dwPrice * 7 / 10 ;
				sprintf ( szPrice, "%u", dwPrice ) ;
			}
			::InsertComma ( szPrice ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127217 ), szPrice, pItem->GetName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 422, szMsg, lParam ) ;
		}
		break ;
	case 157:
		m_DlgMain.m_DlgMonsterHeads.SetMonsterHeads ( lParam ) ;
		break ;
	case 161:
		{
			CItem* pItem = g_objHero.GetPackage2ItemByIndex ( lParam ) ;
			if ( !pItem || pItem->GetPackageType () != PACKAGE_EGG )
				break ;
			if ( g_objHero.GetItemAmount ( PACKAGE_EGG ) >= g_objHero.GetPackageLimit ( PACKAGE_EGG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10699 ) ) ;
				m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.ReSumePickUp () ;
				break ;
			}
			g_objHero.CheckOutItem2 ( pItem->GetID () ) ;
		}
		break ;
	case 160:
		{
			CItem* pItem = g_objHero.GetPackageItemByIndex ( lParam ) ;
			if ( !pItem || pItem->GetPackageType () != PACKAGE_EGG )
				break ;
			if ( g_objHero.GetPackageType () != PACKAGE_EUDEMON_BROODER
					&& g_objHero.GetPackageType () != 80
					&& g_objHero.GetPackageType () != 70
					&& g_objHero.GetPackageType () != 120 )
				break ;
			if ( g_objHero.GetItemAmount ( PACKAGE_EGG ) >= g_objHero.GetPackageLimit ( PACKAGE_EGG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10699 ) ) ;
				m_DlgMain.m_DlgMonsterHatch.m_GridEggs.ReSumePickUp () ;
				break ;
			}
			g_objHero.CheckOutItem ( pItem->GetID () ) ;
		}
		break ;
	case 164:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
		{
			if ( m_DlgMain.m_DlgCastleScene.m_bShow ) m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
			m_DlgConfirm.SetConfirmDlg ( 36, NULL, 0 ) ;
		}
		break ;
	case 162:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
		{
			if ( m_DlgMain.m_DlgCastleScene.m_bShow ) m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160255 ) ) ;
			CMyShellDlg::SetCmd ( CMD_ADDALLY ) ;
		}
		break ;
	case 166:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
		{
			g_objHero.AddAllySyn ( lParam ) ;
		}
		break ;
	case 387:
		if ( g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) )
			g_objHero.ClearAllySyn ( lParam ) ;
		break ;
	case 80:
		{
			CPet* pPet = g_objHero.GetPetByItem ( lParam ) ;
			if ( !pPet || m_uCmd != CMD_USEITEMTO )
			{
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				break ;
			}
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( !pItem )
				break ;
			if ( pItem->IsMedicaAttribute () )
			{
				CItem* pPetItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
				if ( !g_objHero.GetPetRole ( pPet->GetID () ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127018 ) ) ;
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
				if ( ( pPetItem && pPetItem->IsMonsterDie () ) || pPetItem->GetWarGhostExp () <= 0 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127019 ) ) ;
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
				if ( pPetItem->GetAmountLimit () > 1 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127020 ) ) ;
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
				BYTE btGem1 = pPetItem->GetGem1 () ;
				if ( btGem1 == 5 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127021 ) ) ;
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
				m_DlgMain.m_DlgAffinity.SetAffinityItem ( pItem->GetID (), pPet->GetID (), btGem1 ) ;
				this->PostMessage ( WM_MY_MESSAGE, 228, 1 ) ;
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				break ;
			}
			else if ( pItem->IsExpcrystal () )
			{
				CItem* pPetItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
				if ( pPetItem )
				{
					BOOL bAsk = false ;
					CMyPos posHero ;
					g_objHero.GetPos ( posHero ) ;
					if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
					{
						if ( !g_objHero.GetPetByItemID ( pPetItem->GetID () ) )
						{
							for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
							{
								OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
								if ( pPetItem->GetID () == idPetItem )
								{
									g_objHero.UnAttachEudemon ( idPetItem ) ;
									break ;
								}
							}
							if ( ( int ) ( g_objHero.GetPetItemAmount () + g_objHero.m_setPetInfo.size () ) >= ( int ) g_objHero.m_dwMaxPetCall )
							{
								CPet* pPetCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
								if ( pPetCalled )
									g_objHero.KillEudenmon ( pPetCalled->GetItemID () ) ;
								else
									g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
							}
							g_objHero.CallEudenmon ( pPetItem->GetID (), 0 ) ;
						}
						bAsk = true ;
					}
					else if ( g_objHero.GetPetRole ( pPet->GetID () ) )
						bAsk = true ;
					else
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110000 ) ) ;
					if ( bAsk )
					{
						if ( ( int ) g_objHero.GetLev () < 20 )
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140864 ) ) ;
						else if ( ( int ) pPetItem->GetAmountLimit () - ( int ) g_objHero.GetLev () >= 3 )
						{
							char szMsg[255] ;
							sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140868 ), pPetItem->GetMonsterName () ) ;
							g_objGameMsg.AddMsg ( szMsg ) ;
						}
						else if ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () <= 0 )
						{
							char szMsg[255] ;
							sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140865 ), pPetItem->GetMonsterName () ) ;
							g_objGameMsg.AddMsg ( szMsg ) ;
						}
						else
						{
							g_objHero.m_dwData5254 = pItem->GetID () ;
							char szMsg[256] = "" ;
							sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140858 ), pPetItem->GetMonsterName () ) ;
							m_DlgConfirm.SetConfirmDlg ( 50, szMsg, 0 ) ;
							g_objHero.m_dwData5258 = pPet->GetID () ;
							CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
							break ;
						}
					}
				}
				g_bPickUp = false ;
				if ( m_PickUpDlgID == 21 )
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				break ;
			}
			else if ( pItem->IsMedicaEletric () || pItem->IsMedicaEudRelive () )
			{
				m_dwData17BCA8 = pPet->GetID () ;
				m_dwData17BCAC = pItem->GetID () ;
				CMyShellDlg::UseItemToEudemon ( pItem, pPet ) ;
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				break ;
			}
			else if ( pItem->IsEudLock () )
			{
				CItem* pPetItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
				char szMsg[256] = "" ;
				if ( !pPetItem )
				{
					CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
					break ;
				}
				int nStr = 0 ;
				if ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () <= 0 )
					nStr = 160142 ;
				else if ( !g_objHero.GetPetByItemID ( pPetItem->GetID () ) )
					nStr = 160143 ;
				else if ( !g_objHero.GetPetByItem ( pPetItem->GetID () ) )
					nStr = 160144 ;
				if ( nStr )
				{
					memset ( szMsg, 0, sizeof ( szMsg ) ) ;
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( nStr ) ) ;
					g_objGameMsg.AddMsg ( szMsg ) ;
					g_bPickUp = false ;
					if ( m_PickUpDlgID == 21 )
						m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					break ;
				}
				char szName[255] = "" ;
				strcpy ( szName, pPetItem->GetMonsterName () ) ;
				if ( pPetItem->GetData2E4 ( 7 ) & 2 )
					m_DlgConfirm.SetConfirmDlg ( 113, szName, pPetItem->GetID () ) ;
				else
					m_DlgConfirm.SetConfirmDlg ( 112, szName, pPetItem->GetID () ) ;
				m_DlgMain.m_DlgMonster.m_dwData15C = pItem->GetID () ;
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				break ;
			}
			else if ( pItem->IsAddEudRebornTimes () )
			{
				if ( g_objHero.GetItem ( pPet->GetItemID (), true ) )
					g_objHero.UseItem ( pItem->GetID (), pPet->GetID () ) ;
			}
			else
				g_objHero.UseItem ( pItem->GetID (), pPet->GetID () ) ;
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
		}
		break ;
	case 173:
		m_DlgMain.m_DlgMonsterHeads.CallMonster ( lParam ) ;
		m_DlgMain.m_DlgMonsterHeads.AddCallMonster ( lParam ) ;
		break ;
	case 174:
		m_DlgMain.m_DlgMonsterHeads.DelCallMonster ( lParam ) ;
		break ;
	case 229:
		m_DlgMain.OpenGodBless ( ( BYTE ) lParam ) ;
		break ;
	case 228:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 68, NULL, 0 ) ;
		else
			m_DlgMain.OpenAffinity () ;
		break ;
	case 79:
		CMyShellDlg::OnMonsterChoose ( lParam ) ;
		break ;
	case 143:
		m_DlgMain.m_DlgAnnounceInfo.SetInfoMode ( 0 ) ;
		break ;
	case 29:
		CMyShellDlg::OnMpcGoodsClose ( ) ;
		break ;
	case 30:
		m_DlgConfirm.SetConfirmDlg ( 5, NULL, 0 ) ;
		break ;
	case 158:
		if ( lParam > 0 )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( lParam - 1, PACKAGE_PET ) ;
			if ( !pItem )
				break ;
			m_DlgConfirm.SetConfirmDlg ( 38, pItem->GetMonsterName (), 0 ) ;
		}
		else if ( lParam == -1 )
		{
			if ( m_DlgConfirm.m_bShow )
			{
				if ( m_DlgConfirm.GetConfirmType () == 72 || m_DlgConfirm.GetConfirmType () == 72 )
					m_DlgConfirm.EnableWindow ( false ) ;
			}
			int nIndex = m_DlgMain.m_DlgMonster.m_iCurMonster ;
			CItem* pItem = g_objHero.GetItemByIndex ( nIndex, PACKAGE_PET ) ;
			if ( !pItem )
				break ;
			if ( g_objHero.HasIdData1A30 ( pItem ) )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127314 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
				break ;
			}
			if ( g_objHero.GetPetByItem ( pItem->GetID () ) && ( pItem->GetData2E4(7) & 1 ) )
			{
				m_DlgConfirm.SetConfirmDlg ( 69, GameDataSetQuery()->GetStr ( 141611 ), nIndex ) ;
				break ;
			}
			if ( m_DlgMain.m_DlgMonsterDropStar.IsWindowEnabled () )
				m_DlgMain.m_DlgMonsterDropStar.EnableWindow ( false ) ;
			m_DlgMain.m_DlgMonsterDrop.EnableWindow ( true ) ;
			m_DlgMain.m_DlgMonsterDrop.SetMonster ( nIndex ) ;
		}
		else if ( lParam == -2 )
		{
			int nIndex = m_DlgMain.m_DlgMonster.m_iCurMonster ;
			if ( m_DlgMain.m_DlgMonsterDrop.IsWindowEnabled () )
				m_DlgMain.m_DlgMonsterDrop.EnableWindow ( false ) ;
			m_DlgMain.m_DlgMonsterDropStar.EnableWindow ( true ) ;
			m_DlgMain.m_DlgMonsterDropStar.SetMonster ( nIndex, 0 ) ;
		}
		break ;
	case 159:
		if ( lParam == 0 )
			m_DlgMain.m_DlgMonster.DropMonster () ;
		break ;
	case 26:
		m_DlgMain.m_uCurLDlgID = -1 ;
		m_bIconFix = false ;
		if ( m_uCmd != CMD_DATA33 && m_uCmd != CMD_DATA34 && m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow( false ) ;
		if ( g_bPickUp && m_PickUpDlgID == 20 )
		{
			CMyShellDlg::OnIconDrop ( 58 ) ;
			g_bPickUp = false ;
		}
		m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
		break ;
	case 336:
		m_DlgMain.m_uCurLDlgID = -1 ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		if ( g_bPickUp && m_PickUpDlgID == 137 )
		{
			CMyShellDlg::OnIconDrop ( 58 ) ;
			g_bPickUp = false ;
		}
		m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
		break ;
	case 31:
		if ( m_uCmd == CMD_TRADE )
		{
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 191, 198 ) ;
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			break ;
		}
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10065 ) ) ;
		CMyShellDlg::SetCmd ( CMD_TRADE ) ;
		break ;
	case 32:
		if ( !m_DlgMain.m_DlgTrade.m_bShow )
			g_objHero.AcceptTrade ( ) ;
		break ;
	case 350:
		m_DlgMain.m_DlgMonster.SetContrast ( 0 ) ;
		if ( m_DlgShopAmount.m_bShow ) { m_DlgShopAmount.EnableWindow ( false ) ; break ; }
	case 451:
		if ( m_DlgConfirm.m_bShow )
			m_DlgConfirm.EnableWindow ( false ) ;
		break ;
	case 351:
		m_DlgMain.m_DlgHatchBatch.SetDrag ( lParam, 1 ) ; m_DlgMain.m_DlgHatchBatch.SetMain ( lParam ) ;
		break ;
	case 33:
		if ( m_DlgMain.m_uCurLDlgID == 22 )
			m_DlgMain.m_uCurLDlgID = -1 ;
		{
			if ( m_DlgMain.m_DlgTrade.GetTradeOk () == 1 )
			{
				m_DlgMain.m_DlgTrade.SetTradeOk ( 0 ) ;
				if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
					m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
			}
			else if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		}
		if ( m_DlgMain.m_DlgMonster.m_bShow )
			m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMonster.SetTrade ( 0 ) ;
		break ;
	case 144:
		{
			if (m_DlgMain.m_DlgQuery.m_bShow && m_DlgMain.m_DlgQuery.m_btCurChildDlgID == 3)
			{
				m_DlgMain.m_DlgQuery.EnableWindow(false);
			}
			else
			{
				if (m_DlgMain.m_DlgQuery.m_bShow)
				{
					m_DlgMain.m_DlgQuery.PopupCurChk();
					m_DlgMain.m_DlgQuery.m_btCurChildDlgID = 3;
					m_DlgMain.m_DlgQuery.m_ChkTSkill.SetCheckValue(1);
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetTeamMagicSkill();
				}
				else
				{
					m_DlgMain.CloseCurDlg(1);
					m_DlgMain.CloseCurDlg(2);
					m_DlgMain.m_uCurRDlgID = 4;
					m_DlgMain.m_DlgQuery.EnableWindow();
					m_DlgMain.m_DlgQuery.PopupCurChk();
					m_DlgMain.m_DlgQuery.m_btCurChildDlgID = 3;
					m_DlgMain.m_DlgQuery.m_ChkTSkill.SetCheckValue(1);
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetTeamMagicSkill();
				}
			}
		}
		break;
	case 40:
		m_DlgMain.m_uCurMDlgID = -1 ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		if ( m_DlgConfirm.m_bShow && m_DlgConfirm.GetConfirmType () == 49 )
			m_DlgConfirm.EnableWindow ( false ) ;
		break ;
	case 84:
		m_DlgMain.m_uCurMDlgID = -1 ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
		break ;
	case 101:
		m_DlgMain.OpenTaskUpItem ( ( UCHAR ) lParam ) ;
		break;
	case 107:
		m_DlgMain.m_DlgPlayerTaskUp.SetTaskSetOk(lParam);
		break;
	case 202:
		if ( lParam == 101 )
			m_DlgConfirm.SetConfirmDlg ( 45, m_DlgMain.m_DlgMonsterMorph.GetStoneName (), 101 ) ;
		else if ( lParam == 103 )
			m_DlgConfirm.SetConfirmDlg ( 45, m_DlgMain.m_DlgMonsterMorph.GetStoneName (), 103 ) ;
		else
			m_DlgConfirm.SetConfirmDlg ( 45, NULL, lParam ) ;
		break ;
	case 103:
		if (!m_DlgMain.m_DlgPlayerTaskView.m_bShow)
		{
			m_DlgMain.CloseCurDlg(2);
			m_DlgMain.m_DlgPlayerTaskView.EnableWindow(true);
			m_DlgMain.m_uCurRDlgID = 9;
		}
		break;
	case 104:
		if (m_DlgMain.m_DlgPlayerTaskView.m_bShow)
		{
			m_DlgMain.m_DlgPlayerTaskView.EnableWindow(false);
			m_DlgMain.m_uCurRDlgID = -1;
		}
		break;
	case 105:
		if (!m_DlgMain.m_DlgPlayerTaskList.m_bShow)
		{
			m_DlgMain.CloseCurDlg(2);
			m_DlgMain.m_uCurRDlgID = 7;
			m_DlgMain.m_DlgPlayerTaskList.EnableWindow(true);
			m_DlgMain.OpenTaskList(m_DlgMain.m_DlgPlayerTaskList.m_nListKind);
		}
		break;
	case 102:
		m_DlgMain.m_uCurRDlgID = -1;
		m_DlgMain.m_DlgMpcGoods.SetGridContain();
		break;
	case 93:
		if ( !m_DlgMain.m_DlgMpcBooth.m_bShow )
			break ;
		m_DlgMain.m_DlgMpcBooth.EnableWindow ( false ) ;
	case 41:
		m_DlgMain.m_uCurLDlgID = -1 ;
		break ;
	case 528:
		{
			BOOL bShow602 = m_DlgBoothAdvertise.m_bShow ;
			if ( bShow602 )
				break ;
			m_DlgBoothAdvertise.EnableWindow ( true ) ; m_DlgBoothAdvertise.SetMode ( 0, 0 ) ;
		}
		break ;
	case 529:
		m_DlgConfirm.SetConfirmDlg ( 426, NULL, 0 ) ;
		break ;
	case 89:
		if ( m_DlgMain.m_DlgMpcBooth.m_bShow )
		{
			m_DlgMain.m_DlgMpcBooth.EnableWindow ( false ) ;
			m_DlgMain.m_uCurLDlgID = -1 ;
		}
		if ( m_DlgMain.m_DlgHawk.m_bShow )
			m_DlgMain.m_DlgHawk.EnableWindow ( false ) ;
		m_DlgMain.m_DlgXp.ShowWindow ( SW_HIDE ) ;
		g_objHero.m_objBooth.Close () ;
		g_objHero.m_objBoothManager.SetActive ( false ) ;
		g_objHero.m_objBoothManager.Close () ;
		g_objHero.Emotion ( _ACTION_STANDBY ) ;
		m_DlgMain.OpenDlg597 ( 2 ) ;
		m_DlgMain.m_DlgXp.SetBooth ( false ) ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		if ( g_objHero.TestStatus ( ShellStatusLow ( 0x20 ) ) )
		{
			m_DlgMain.m_DlgXp.SetFlyDescent ( 1 ) ;
		}
		break ;
	case 97:
		g_objHero.m_objBooth.Close () ;
		break ;
	case 69:
		if ( lParam == 3 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129901 ) ) ;
			CMyShellDlg::SetCmd ( CMD_DATA28 ) ;
			break ;
		}
		if ( lParam != 0 )
			break ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10345 ) ) ;
		CMyShellDlg::SetCmd ( CMD_FRDMAKE ) ;
		break ;
	case 70:
		{
			char strName[_MAX_NAMESIZE] = "" ;
			m_DlgMain.m_DlgEnemyFriend.GetListName ( lParam, strName ) ;
			if ( strlen ( strName ) == 0 )
			{
				std::string str = m_DlgMain.m_DlgMsgReceive.GetMsgReceiveName () ;
				strcpy ( strName, str.c_str () ) ;
			}
			m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( strName ) ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
			m_DlgMain.m_DlgMsgReceive.EnableWindow ( false ) ;
		}
		break ;
	case 71:
		if ( m_DlgMain.m_DlgMsgSend.m_bShow )
			break ;
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.CloseCurDlg ( 2 ) ;
		m_DlgMain.m_uCurMDlgID = 35 ;
		m_DlgMain.m_DlgMsgSend.EnableWindow () ;
		{
			char strFriendName[16] ;
			int nMode = lParam / 1000 ;
			if ( nMode == 2 || nMode == 4 || nMode == 6 )
				m_DlgMain.m_DlgEnemyFriend.GetListName ( lParam % 1000, strFriendName ) ;
			else if ( nMode == 1 )
				strcpy ( strFriendName, m_DlgMain.m_DlgMsg.m_szCurName ) ;
			m_DlgMain.m_DlgMsgSend.SetTargetFriend ( strFriendName, ( BYTE ) nMode ) ;
		}
		break ;
	case 72:
		if ( m_DlgMain.m_DlgEnemyFriend.GetCurIndex () >= 0 )
			m_DlgConfirm.SetConfirmDlg ( 6, m_DlgMain.m_DlgEnemyFriend.GetCurName (), m_DlgMain.m_DlgEnemyFriend.m_iShowMode ) ;
		break ;
	case 49:
		CMyShellDlg::PlaySoundEvent ( 10005 ) ;
		m_DlgMain.m_DlgEnemyFriend.DeleteFriend ( lParam ) ;
		break ;
	case 50:
		g_objHero.AcceptFriend ( lParam, 0 ) ;
		break ;
	case 482:
		g_objHero.AcceptFriend ( lParam, 1 ) ;
		break ;
	case 483:
		if ( m_DlgMain.m_DlgKnightage.m_bShow )
			break ;
		m_DlgMain.OnMainFaction () ;
		break ;
	case 516:
		CMyShellDlg::OnIconBuy ( lParam ) ;
		break ;
	case 51:
		m_DlgMain.m_DlgTalk.DeleteTalkTarget () ;
		break ;
	case 42:
		if ( lParam == 100 )
		{
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = 87 ;
			m_DlgMain.m_DlgGroupInfo.SetViewMode ( 0 ) ;
			m_DlgMain.m_DlgGroupInfo.EnableWindow ( !m_DlgMain.m_DlgGroupInfo.m_bShow ) ;
		}
		else if ( lParam == 200 )
		{
			if ( m_DlgMain.m_DlgGroupInfo.m_bShow )
				m_DlgMain.CloseCurDlg ( 2 ) ;
		}
		else if ( lParam == 300 )
		{
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = 87 ;
			m_DlgMain.m_DlgGroupInfo.SetViewMode ( 1 ) ;
			m_DlgMain.m_DlgGroupInfo.EnableWindow ( !m_DlgMain.m_DlgGroupInfo.m_bShow ) ;
		}
		break ;
	case 43:
		CMyShellDlg::SetCmd ( CMD_TEMJOIN ) ;
		break ;
	case 44:
		CMyShellDlg::SetCmd ( CMD_TEMINVITE ) ;
		break ;
	case 47:
		m_DlgConfirm.SetConfirmDlg ( 33, NULL, lParam ) ;
		break ;
	case 48:
		if ( lParam == 1 )
		{
			g_objHero.SendMsg1119Action2 () ;
			break ;
		}
		m_DlgMain.m_DlgGroupInfo.EnableWindow ( false ) ;
		m_DlgMain.m_DlgGroup.TeamDismiss () ;
		break ;
	case 45:
		g_objHero.TeamAgreeApply () ;
		break ;
	case 46:
		if ( lParam == 10 )
			g_objHero.SendMsg1119Action1 () ;
		else
			g_objHero.TeamAcceptInvite () ;
		break ;
	case 277:
		g_objHero.Send2051Action3 ( lParam ) ;
		break ;
	case 278:
		g_objHero.Send2051Action5 ( lParam ) ;
		break ;
	case 36:
		m_DlgConfirm.SetConfirmDlg ( 7, NULL, 0 ) ;
		break ;
	case 38:
		if ( m_DlgLog.IsWindowVisible () )
			m_DlgLog.ShowWindow ( SW_HIDE ) ;
		break ;
	case 37:
		if ( m_DlgLog.IsWindowVisible () )
		{
			m_DlgLog.ShowWindow ( SW_HIDE ) ;
			break ;
		}
		if ( m_DlgMain.m_DlgEmotion.m_bShow )
		{
			m_DlgMain.m_DlgEmotion.EnableWindow ( false ) ;
			m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
		}
		m_DlgMain.m_DlgSetup.EnableWindow ( false ) ;
		{
			CRect rect ;
			CMyShellDlg::GetWindowRect ( rect ) ;
			m_DlgLog.MoveWindow ( rect.left + ( rect.Width () - 504 ) / 2,
								   rect.top + ( rect.Height () - 348 ) / 2,
								   504,
								   348 ,false) ;
			m_DlgLog.ShowWindow ( SW_SHOW ) ;
		}
		if ( lParam )
		{
			m_DlgLog.SelectChannel ( lParam ) ;
		}
		break ;
	case 34:
		m_bAlt = lParam ;
		if ( m_bAlt == 0 )
			g_objGameMap.ResetViewPos () ;
		break ;
	case 28:
		if ( lParam == 4 )
		{
			if ( m_bIconFix )
				m_bIconFix = false ;
			break ;
		}
		if ( g_bPickUp )
			break ;
		m_bIconFix = true ;
		m_dwData395E24 = 0 ;
		if ( m_DlgMain.m_DlgQuery.m_btCurChildDlgID != 0 || !m_DlgMain.m_DlgQuery.IsWindowEnabled () )
			m_DlgMain.OnMainEquip () ;
		if ( ( int ) g_objHero.GetData6298 ()->GetData () >= 4 )
			m_DlgMain.OnMainGood () ;
		if ( lParam == 106 )
		{
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.OnMainGood () ;
			m_bIconFix = 106 ;
		}
		break ;
	case 74:
		if ( m_nScreenMode != lParam )
			CMyShellDlg::SetScreenMode ( ( BYTE ) lParam, false ) ;
		break ;
	case 152:
		if (!m_DlgMain.m_DlgMonsterHatch.m_bShow)
			m_DlgMain.OpenHatchDlg(lParam, PACKAGE_EUDEMON_BROODER);
		break;
	case 153:
		if (!m_DlgMain.m_DlgMonsterStorage.m_bShow)
			m_DlgMain.OpenMonsterDepot(lParam, 0);
		break;
	case 154:
		if (!m_DlgMain.m_DlgMonsterImprove.m_bShow)
			m_DlgMain.OpenMonsterImpDlg(1);
		break;
	case 155:
		if (!m_DlgMain.m_DlgMonsterImprove.m_bShow)
			m_DlgMain.OpenMonsterImpDlg(0);
		break;
	case 78:
		{
			CMagic* pMagic = g_objHero.GetMagic ( lParam ) ;
			if ( lParam == 0 && m_XpID != 0 )
			{
				BOOL bQUse = true ;
				CMagic* pXpMagic = g_objHero.GetMagic ( m_XpID ) ;
				if ( !pXpMagic || ( pXpMagic->m_infoMagicType.dwFlags & 4 ) )
					bQUse = false ;
				m_XpID = 0 ;
				m_IconTypeID = m_DlgMain.m_infoXpQUse.nCell ;
				m_PickUpDlgID = 999 ;
				if ( bQUse )
					CMyShellDlg::SetQUseInfo ( 0, g_nQUseXpCell ) ;
				m_DlgMain.m_infoXpQUse.nPos = 0 ;
				m_DlgMain.m_infoXpQUse.dwType = 0 ;
				m_DlgMain.m_infoXpQUse.dwData = 0 ;
				m_DlgMain.m_infoXpQUse.nCell = 0 ;
				m_DlgMain.m_infoXpQUse.nPageCell = 0 ;
				m_DlgMain.m_DlgXp.m_objEffect.Clear () ;
				break ;
			}
			if ( !g_objHero.TestNotJumping () )
				break ;
			m_XpID = lParam ;
			if ( !pMagic )
				break ;
			if ( g_objHero.TestStatus ( ShellStatusLow ( 0x20 ) ) )
				g_objHero.SendMountAction84 () ;
			if ( pMagic->m_infoMagicType.dwActionSort == 74 )
			{
				CMyPos posHero ;
				g_objHero.GetPos ( posHero ) ;
				if ( ( g_objGameMap.GetType () & 0x80000000 ) || g_objGameMap.TestRegionType ( posHero, 0x800000 ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110142 ) ) ;
					break ;
				}
			}
			for ( int i = 0; i < g_objHero.GetXpSkillAmount (); i++ )
			{
				if ( pMagic->GetIDType () == m_XpID )
				{
					if ( !g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
					{
						g_objHero.m_dwCheckWordCopy = 0xA3C9F ;
						g_objHero.BurstXp ( m_XpID ) ;
						m_DlgMain.m_DlgXp.ChooseXp ( m_XpID ) ;
						m_DlgMain.m_XpPrg.DelEffect ( "" ) ;
						break ;
					}
					if ( pMagic->TestTarget ( MAGIC_TARGET_NONE ) && pMagic->m_infoMagicType.dwActionSort != MAGICSORT_LINE )
					{
						g_objHero.MagicAttack ( m_XpID, g_objHero.GetID () ) ;
						break ;
					}
				}
			}
			m_EffectExItemPos.x = CMyBitmap::GetScreenWidth () - 60 ;
			m_EffectExItemPos.y = CMyBitmap::GetScreenHeight () - 220 ;
			m_EffectExItem.Clear () ;
			m_EffectExItem.Add ( "interface046", 0, 0, 0, 0 ) ;
			if ( pMagic->m_infoMagicType.dwFlags & 4 )
				break ;
			m_IconTypeID = m_XpID ;
			m_PickUpDlgID = 999 ;
			CMyShellDlg::SetQUseInfo ( 0, g_nQUseXpCell ) ;
		}
		break ;
	case 55:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160289 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 12, szMsg, 0, 1 ) ;
		}
		break ;
	case 1164:
		m_DlgConfirm.SetConfirmDlg ( 35, NULL, g_objHero.m_idLastSynAlly ) ;
		break ;
	case 56:
		m_DlgConfirm.SetConfirmDlg ( 9, NULL, 0 ) ;
		break ;
	case 57:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () >= 880 )
		{
			if ( m_DlgMain.m_DlgKnightage.m_bShow )
			{
				m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
				m_DlgMain.m_uCurRDlgID = -1 ;
			}
			CMyShellDlg::SetCmd ( CMD_FACINVITE ) ;
			break ;
		}
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160307 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		break ;
	case 539:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () >= 880 )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			if ( m_DlgMain.m_DlgCastleScene.m_bShow )
			{
				m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
				m_DlgMain.m_uCurRDlgID = -1 ;
			}
			CMyShellDlg::SetCmd ( CMD_DATA29 ) ;
			break ;
		}
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160307 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		break ;
	case 283:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 94, "", lParam ) ;
		else
		{
			g_objHero.Send2051Action21 ( m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.GetSelMemberId () ) ;
		}
		break ;
	case 327:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 116, "", lParam ) ;
		else
		{
			g_objHero.Send2051Action7 ( m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.GetSelMemberId () ) ;
		}
		break ;
	case 58:
		if ( !m_DlgMain.m_DlgKnightage.m_bShow )
			break ;
		if ( g_objHero.GetSydicateID () )
		{
			m_DlgMain.OnMainFaction () ;
			break ;
		}
		m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
		m_DlgMain.m_uCurRDlgID = -1 ;
		CMyShellDlg::SetCmd ( CMD_FACJOIN ) ;
	case 53:
		m_DlgMain.OnMainFaction () ;
		break ;
	case 279:
		if ( m_DlgMain.m_DlgKnightage.m_bShow )
		{
			m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
			m_DlgMain.m_uCurRDlgID = -1 ;
		}
		CMyShellDlg::SetCmd ( CMD_DATA25 ) ;
		break ;
	case 284:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 95, NULL, 0 ) ;
		else
		{
			g_objHero.Send2051Action8 () ;
			m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
		}
		break ;
	case 280:
		if ( m_DlgMain.m_DlgKnightage.m_bShow )
		{
			m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
			m_DlgMain.m_uCurRDlgID = -1 ;
		}
		CMyShellDlg::SetCmd ( CMD_DATA26 ) ;
		break ;
	case 281:
		if ( lParam == 0 && g_objHero.GetDataDD8 ()->usData != 50 )
			m_DlgConfirm.SetConfirmDlg ( 409, NULL, 0 ) ;
		else
			g_objHero.Send2051Action6 () ;
		break ;
	case 282:
		{
			char szName[16] = "" ;
			if ( !m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.GetMemberName ( m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_nCurSelMember, szName ) )
				break ;
			m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( szName ) ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5007 ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		}
		break ;
	case 59:
		m_DlgConfirm.SetConfirmDlg ( 8, NULL, 0 ) ;
		break ;
	case 63:
		g_objHero.SyndicateAcceptInvite () ;
		break ;
	case 64:
		g_objHero.SynDicateAcceptJoin () ;
		break ;
	case 66:
		CMyShellDlg::PlaySoundEvent ( 10006 ) ;
		g_objHero.LeaveSyndicate () ;
		break ;
	case 67:
		if ( ( USHORT ) g_objHero.GetSyndicateRank () >= 920 )
		{
			char szName[16] = "" ;
			BOOL bName = m_DlgMain.m_DlgCorpsMemberList.GetMemberName ( m_DlgMain.m_DlgCorpsMemberList.m_nSel, szName ) ;
			if ( bName )
				g_objHero.KickoutSynMember ( szName ) ;
			break ;
		}
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160307 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		break ;
	case 146:
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10345 ) ) ;
		CMyShellDlg::SetCmd ( CMD_TEACHERREQ ) ;
		break;
	case 147:
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10345 ) ) ;
		CMyShellDlg::SetCmd ( CMD_STUDENTREQ ) ;
		break;
	case 148:
		g_objHero.m_bData11C1 = 1 ;
		g_objHero.AgreeTeacherApply();
		break;
	case 149:
		g_objHero.m_bData11C1 = 1 ;
		g_objHero.AgreeStudentApply();
		break;
	case 82:
		m_bDlgMove = !m_bDlgMove ;
		if ( m_bDlgMove )
			CMyShellDlg::SetTimer ( 1000, 100, NULL ) ;
		else
			CMyShellDlg::KillTimer ( 1000 ) ;
		CMyShellDlg::GetParent()->GetWindowRect ( m_InitDlgRect ) ;
		break ;
	case 65:
		if ( lParam )
		{
			int xPos, yPos ;
			g_objHero.GetScrPos ( xPos, yPos ) ;
			g_objHero.DropMoney ( lParam, xPos, yPos ) ;
		}
		break ;
	case 86:
		{
			char strFriendName[16] = "" ;
			char strTime[32] = "" ;
			char strTxt[1024] = "" ;
			BYTE btType = 0 ;
			int nMode = lParam / 1000 ;
			if ( nMode == 1 )
			{
				strcpy ( strFriendName, m_DlgMain.m_DlgMsg.m_szCurName ) ;
				btType = 1 ;
			}
			else if ( nMode == 7 )
			{
				const char* pszName = g_objChatNotifyBar.GetTalkName () ;
				strcpy ( strFriendName, pszName ) ;
				if ( !g_objGameMsg.GetLeaveWordByIndexName ( 0, strFriendName, strTxt, strTime, 0 ) )
					break ;
				btType = 2 ;
			}
			else if ( nMode == 4 )
			{
				g_objGameMsg.GetLeaveWordByIndex ( 0, strFriendName, strTxt, strTime, 0 ) ;
				btType = 4 ;
			}
			else if ( nMode == 5 )
			{
				const char* pszName = g_objChatNotifyBar.GetTalkName () ;
				strcpy ( strFriendName, pszName ) ;
				if ( !g_objGameMsg.GetLeaveWordByIndexName ( 0, strFriendName, strTxt, strTime, 1 ) )
					break ;
				btType = 5 ;
			}
			else if ( nMode == 6 )
			{
				strcpy ( strFriendName, m_DlgMain.m_DlgEnemyFriend.GetCurName () ) ;
				btType = 6 ;
			}
			else
			{
				int nList = 0 ;
				switch ( m_DlgMain.m_DlgEnemyFriend.m_iShowMode )
				{
				case 0:
					btType = 2 ;
					break ;
				case 3:
					btType = 4 ;
					break ;
				case 4:
					btType = 6 ;
					nList = 2 ;
					break ;
				}
				if ( lParam != -1 )
					m_DlgMain.m_DlgEnemyFriend.GetListName ( lParam, strFriendName ) ;
				else if ( !g_objGameMsg.GetLeaveWordByIndex ( 0, strFriendName, strTxt, strTime, nList ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10691 ) ) ;
					break ;
				}
				if ( g_objGameMsg.GetLeaveWordAmountByName ( strFriendName, nList ) <= 0 )
					break ;
				if ( !m_DlgMain.m_DlgEnemyFriend.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 2 ) ;
					m_DlgMain.m_uCurRDlgID = 5 ;
					m_DlgMain.m_DlgEnemyFriend.EnableWindow ( true ) ;
				}
				if ( m_DlgMain.m_DlgEnemyFriend.m_DlgSchoolList.m_bShow )
					m_DlgMain.m_DlgEnemyFriend.m_DlgSchoolList.EnableWindow ( false ) ;
				if ( m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.m_bShow )
					m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.EnableWindow ( false ) ;
			}
			m_DlgMain.m_DlgMsgReceive.SetType ( btType ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 36 ;
			m_DlgMain.m_DlgMsgReceive.SetMsgReceiveName ( strFriendName ) ;
			m_DlgMain.m_DlgMsgReceive.EnableWindow () ;
		}
		break ;
	case 87:
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurMDlgID = 35 ;
			m_DlgMain.m_DlgMsgSend.EnableWindow () ;
			BYTE btType = m_DlgMain.m_DlgMsgReceive.m_btType ;
			if ( btType == 2 || btType == 4 )
			{
				if ( m_DlgMain.m_DlgEnemyFriend.m_DlgSchoolList.m_bShow )
					m_DlgMain.m_DlgEnemyFriend.m_DlgSchoolList.EnableWindow ( false ) ;
				if ( m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.m_bShow )
					m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.EnableWindow ( false ) ;
			}
			if ( lParam == NULL )
				break ;
			if ( strcmp ( g_objHero.GetName (), ( char* ) lParam ) == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61170 ) ) ;
				break ;
			}
			m_DlgMain.m_DlgMsgSend.SetTargetFriend ( ( char* ) lParam, btType ) ;
			delete ( char* ) lParam ;
		}
		break ;
	case 88:
		if ( m_DlgMain.m_DlgEnemyFriend.m_bShow && m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 0 )
			m_DlgMain.m_DlgEnemyFriend.SetFriendList () ;
		break ;
	case 91:
		{
			if ( g_objHero.GetMoney () < g_objHero.m_dwData52F8 )
			{
				WORD wState = g_objHero.m_wData5310 ;
				if ( wState != 0 && ( wState != 2 || ( USHORT ) g_objHero.GetSyndicateRank () != 1000 ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141718 ) ) ;
					break ;
				}
			}
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) ;
			if ( pPlayer == NULL )
				break ;
			if ( !g_objHero.m_objBoothManager.IsActive () )
				g_objHero.LockBooth ( pPlayer ) ;
			g_objHero.m_objBoothManager.SetData04 ( pPlayer->GetData13E8 () ) ;
		}
		break ;
	case 90:
		{
			if ( g_objHero.m_objBoothManager.GetItemAmount () >= 20 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10692 ) ) ;
				break ;
			}
			if ( g_objHero.HasPetItem ( m_DlgMain.m_DlgMpcBooth.m_nCurRealID ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110019 ) ) ;
				break ;
			}
			CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgMpcBooth.m_nCurRealID, true ) ;
			if ( !pItem )
				break ;
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActive ( pItem->GetID () ) ;
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 2 ), 0 ) ;
				break ;
			}
			if ( pItem->GetData2E4 ( 7 ) & 8 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160242 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				break ;
			}
			if ( pItem->GetData28 () > 0 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x22F64 ) ;
				break ;
			}
			if ( pInfo )
			{
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 644, pInfo->nType / 10 ) ;
				break ;
			}
			if ( pItem->TestStatus ( 0x40 ) )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x1F10E ) ;
				break ;
			}
			if ( g_objHero.HasIdData1A30 ( pItem ) )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127317 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
				break ;
			}
			if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127636 ), 0 ) ;
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				break ;
			}
			if ( pItem->IsEquipment () && ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) ) )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161430 ), 0 ) ;
				break ;
			}
			m_DlgCost.SetItemID ( m_DlgMain.m_DlgMpcBooth.m_nCurRealID ) ;
		}
		break ;
	case 92:
		{
			CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgMpcBooth.m_nCurRealID, true ) ;
			if ( !pItem )
				break ;
			if ( ( pItem->GetData2E4 ( 7 ) & 1 ) && pItem->GetAmountLimit () < 10 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x2292D ) ;
				break ;
			}
			if ( pItem->GetData2E4 ( 7 ) & 8 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160242 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				break ;
			}
			if ( g_objHero.HasIdData1A30 ( pItem ) )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127317 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
				break ;
			}
			g_objHero.m_objBoothManager.AddItem ( pItem->GetID (), lParam, true, m_DlgCost.IsPointPrice () ) ;
		}
		break ;
	case 96:
		if ( m_DlgMain.m_DlgBoothReckon.m_bShow ) m_DlgMain.m_DlgBoothReckon.EnableWindow ( false ) ;
		if ( !m_DlgMain.m_DlgHawk.m_bShow )
		{
			m_DlgMain.m_DlgHawk.EnableWindow() ;
		}
		break ;
	case 100:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) ;
			if ( pPlayer != NULL )
				g_objHero.Marriage ( pPlayer ) ;
		}
		break ;
	case 108:
		m_DlgMain.m_DlgOther.ShowWindow ( SW_HIDE ) ;
		CMyShellDlg::SetCmd ( CMD_DELNPC ) ;
		break ;
	case 109:
		if ( CMD_NPCEQUIP == m_uCmd )
		{
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			break ;
		}
		CMyShellDlg::SetCmd ( CMD_NPCEQUIP ) ;
		if ( m_DlgMain.m_DlgNpcEquip.m_bShow )
			m_DlgMain.m_DlgNpcEquip.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgMonster.m_bShow && m_DlgMain.m_DlgMonster.m_nListType == 1 )
			m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		break ;
	case 115:
		m_bExpShow = ( m_bExpShow + 1 ) % 5 ;
		if ( m_bExpShow )
			m_bData17BBEC = true ;
		else
			m_bData17BBEC = false ;
		g_objGameMap.SetShowExpFlag ( m_bData17BBEC ) ;
		g_objGameMap.SetExpColor ( m_bExpShow - 1 ) ;
		break ;
	case 110:
		{
			CItem* pItem = g_objHero.GetItem( lParam ) ;
			if ( pItem )
			{
				g_objHero.SellItem ( pItem->GetID () ) ;
			}
		}
		break ;
	case 111:
		{
			CItem* pItem = g_objHero.GetItem ( lParam ) ;
			if ( pItem )
			{
				if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 0x1F296 ) ;
					break ;
				}
				if ( !g_objHero.DropItem ( pItem->GetID (), m_dwData17BBE4, m_dwData17BBE8 ) )
					CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
			}
		}
		break ;
	case 114:
		m_bShiftDown = lParam ;
		break ;
	case 116:
		g_objHero.m_objDiceManager.Open ( lParam, true ) ;
		break ;
	case 117:
		g_objHero.m_objDiceManager.Close ( true ) ;
		break ;
	case 118:
		m_DlgMain.m_DlgDiceList.EnableWindow ( !m_DlgMain.m_DlgDiceList.m_bShow ) ;
		break ;
	case 120:
		m_DlgMain.m_DlgEnemyFriend.DeleteEnemy () ;
		break ;
	case 121:
		if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
			m_DlgMain.m_DlgEnemyFriend.EnableWindow ( false ) ;
		break ;
	case 119:
		m_DlgConfirm.SetConfirmDlg( 20, NULL, 0 ) ;
		break ;
	case 122:
		if ( m_DlgMain.m_DlgDiceList.m_bShow )
			m_DlgMain.m_DlgDiceList.EnableWindow ( false ) ;
		break ;
	case 73:
		m_DlgMain.m_DlgEnemyFriend.EnableWindow () ;
		break ;
	case 124:
		m_DlgTitleBar.ResetBk ( lParam ) ;
		m_DlgLog.ResetBk ( lParam ) ;
		break ;
	case 125:
		CMyShellDlg::OpenInsHelpDlg () ;
		break ;
	case 126:
		if ( strcmp ( GameDataSetQuery()->GetStr ( 10367 ), "" ) != 0 )
			::ShellExecute(m_hWnd, NULL, GameDataSetQuery()->GetStr ( 10367 ), NULL, NULL, SW_SHOW );
		break ;
	case 128:
		{
			BulletinTitleInfo* pBulletInfo = g_objHero.m_objBulletin.GetListLine ( lParam ) ;
			if ( pBulletInfo )
			{
				m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( pBulletInfo->szName ) ;
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
				m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
			}
		}
		break ;
	case 131:
		m_DlgConfirm.SetConfirmDlg( 23, NULL, 0 ) ;
		break ;
	case 133:
		m_DlgConfirm.SetConfirmDlg( 24, NULL, lParam ) ;
		break ;
	case 135:
		m_DlgRoleCreate.EnableWindow() ;
		break ;
	case 136:
		{
			OBJID id = LOWORD( lParam ) ;
			int nNum = HIWORD( lParam ) ;
			g_objHero.SplitItem( id, nNum ) ;
		}
		break ;
	case 180:
		m_DlgMain.OpenMsgDlg () ;
		break ;
	case 140:
		break;
	case 141:
		CMyShellDlg::OpenMipmap();
		break;
	case 142:
		CMyShellDlg::OpenBigmap();
		break;
	case 178:
		if ( m_DlgMain.m_DlgTaskInfo.m_bShow )
			m_DlgMain.m_DlgTaskInfo.EnableWindow ( false ) ;
		m_DlgMain.m_DlgTaskLog.EnableWindow ( false ) ;
		break ;
	case 186:
		m_DlgMain.m_DlgNpcEquip.m_ChkPet.SetCheckValue ( 0 ) ;
		break ;
	case 187:
		m_DlgMain.m_DlgMonsterNewTalent.SendNewTalent () ;
		m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMonsterNewTalent.EnableWindow ( false ) ;
		break ;
	case 225:
		{
			int nCur = m_DlgMain.m_DlgMonster.GetCurMonster () ;
			CItem* pItem = g_objHero.GetListItem ( nCur, lParam ) ;
			if ( !pItem )
				break ;
			DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo ( pItem->GetData27C (), 0 ) ;
			if ( !pInfo )
				break ;
			m_DlgMain.m_DlgMonster.m_pImgCrown[nCur % 4]->AddImageEffect ( pInfo->setStr[0].c_str (), true, true ) ;
			if ( m_DlgMain.m_DlgMonster.m_DlgMonsterDetail.m_bShow )
				m_DlgMain.m_DlgMonster.m_DlgMonsterDetail.m_ImgCrown.AddImageEffect ( pInfo->setStr[0].c_str (), true, true ) ;
			else if ( m_DlgMain.m_DlgMonster.m_DlgMonsterDetail2.m_bShow )
				m_DlgMain.m_DlgMonster.m_DlgMonsterDetail2.m_ImgCrown.AddImageEffect ( pInfo->setStr[0].c_str (), true, true ) ;
		}
		break ;
	case 188:
		m_DlgMain.m_DlgMonsterNewLife.SendNewLife () ;
		m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMonsterNewLife.EnableWindow ( false ) ;
		break ;
	case 189:
		m_DlgMain.m_DlgSpecialRepair.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		break ;
	case 190:
		m_DlgMain.m_DlgMarketRepair.EnableWindow ( false ) ;
		m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		break ;
	case 191:
		switch ( lParam )
		{
		case 271:
			m_BtnMainCombat.SetCheck ( 0 ) ;
			break ;
		case 115:
		case 121:
			m_DlgMain.m_BookBtn.SetCheck ( 0 ) ;
			break ;
		case 192:
			m_DlgMain.m_QueryBtn.SetCheck ( 0 ) ;
			break ;
		case 193:
			m_DlgMain.m_GoodBtn.SetCheck ( 0 ) ;
			break ;
		case 194:
			m_DlgMain.m_MagicBtn.SetCheck ( 0 ) ;
			break ;
		case 195:
			m_DlgMain.m_MonsterBtn.SetCheck ( 0 ) ;
			break ;
		case 196:
			m_DlgMain.m_FactionBtn.SetCheck ( 0 ) ;
			break ;
		case 197:
			m_DlgMain.m_FriendBtn.SetCheck ( 0 ) ;
			break ;
		case 198:
			if ( m_DlgMain.m_dwData100 )
			{
				ChaterInfoMgrQuery ()->ToggleShow () ;
			}
			if ( g_objGameMap.IsMapTypeFlag400000 () )
			{
				if ( !CMyShellDlg::IsCastleButtonsEnabled () ) CMyShellDlg::ToggleCastleButtons () ;
			}
			m_DlgMain.m_ChatBtn.SetCheck ( 0 ) ;
			CMyDialog::BeginRestore () ;
			break ;
		case 199:
			m_DlgMain.m_GroupBtn.SetCheck ( 0 ) ;
			break ;
		case 200:
			m_DlgMain.m_TaskBtn.SetCheck ( 0 ) ;
			break ;
		case 201:
			m_DlgMain.m_SetupBtn.SetCheck ( 0 ) ;
			break ;
		}
		break ;
	case 238:
		if ( lParam >= 72 && lParam <= 73 )
			gpDlgShell->m_DlgConfirm.SetConfirmDlg ( lParam, NULL, 0 ) ;
		break ;
	case 222:
		if ( lParam == 9999 )
		{
			CRect rect ;
			m_DlgMain.m_DlgNorMsg.GetDlgRect ( rect ) ;
			MSGAREA_INFO* pInfo = g_objGameMsg.GetAreaInfo ( 2 ) ;
			if ( !pInfo )
				break ;
			g_objGameMsg.SetShowLines ( ( rect.Height () - 45 ) / ( pInfo->wFontHeight + 6 ) ) ;
		}
		else
			m_DlgMain.m_DlgNorMsg.SetShowBk ( lParam > 0 ) ;
		break ;
	case 256:
		{
			OBJID idOldType = m_IconTypeID ;
			DWORD dwOldQUseType = m_DlgMain.m_infoXpQUse.dwType ;
			m_DlgMain.m_infoXpQUse.dwType = 2 ;
			m_IconTypeID = 3000 ;
			m_DlgMain.m_RightBox0.InsertIcon ( 1, g_nQUseXpCell, 3000, g_nQUseXpCell, 2, false ) ;
			MagicTypeInfo infoMagic ;
			if ( CMagic::s_objMagicData.GetMagicTypeInfo ( m_IconTypeID, 0, infoMagic ) )
			{
				if ( strcmp ( infoMagic.szExtra, "NULL" ) != 0 )
				{
					CPoint pnt = m_DlgMain.m_RightBox0.GetGridPnt ( 1, g_nQUseXpCell ) ;
					m_EffectExItemPos.x = pnt.x ;
					m_EffectExItemPos.y = pnt.y ;
					m_EffectExItem.Clear () ;
					m_EffectExItem.Add ( infoMagic.szExtra, 0, 0, 0, 0 ) ;
				}
			}
			CMyShellDlg::SetQUseInfo ( g_nQUseXpCell, 0 ) ;
			m_IconTypeID = idOldType ;
			m_DlgMain.m_infoXpQUse.dwType = dwOldQUseType ;
		}
		break ;
	case 257:
		if ( !m_DlgMain.m_DlgBillboardAdd.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 118 ;
			m_DlgMain.m_DlgBillboardAdd.EnableWindow ( true ) ;
			m_DlgMain.m_DlgBillboardAdd.ArrangeTop () ;
			m_DlgMain.m_DlgBillboardAdd.m_wBoardIndex = ( WORD ) lParam ;
		}
		else if ( ( WORD ) lParam != m_DlgMain.m_DlgBillboardAdd.m_wBoardIndex )
			m_DlgMain.m_DlgBillboardAdd.ClearEdit () ;
		break ;
	case 258:
		{
			char szName[40] = "" ;
			strcpy ( szName, m_DlgMain.m_DlgBillboardList.m_szSelName ) ;
			m_DlgMain.m_DlgTalk.SetTalkName ( szName, MENU_TALK_CLICK ) ;
		}
		break ;
	case 264:
		m_DlgMain.m_DlgPigeonQueue3.EnableWindow ( false ) ;
		break ;
	case 269:
		if ( m_DlgMain.m_DlgBillboardAdd.m_bShow )
			m_DlgMain.m_DlgBillboardAdd.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgPigeonQueue2.m_bShow )
			m_DlgMain.m_DlgPigeonQueue2.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgPigeonQueue3.m_bShow )
			m_DlgMain.m_DlgPigeonQueue3.EnableWindow ( false ) ;
		m_DlgMain.m_DlgGroup.ResetRgn () ;
		break ;
	case 270:
		m_DlgMain.m_DlgGroup.SetButtonRgn () ;
		break ;
	case 276:
		if ( lParam == 0 )
		{
			char szName[40] = "" ;
			strcpy ( szName, m_DlgCourtship.m_szName ) ;
			m_DlgMain.m_DlgTalk.SetTalkName ( szName, MENU_TALK_CLICK ) ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		}
		else if ( lParam == 1 )
		{
			char szWords[255] = "" ;
			strcpy ( szWords, GameDataSetQuery()->GetStr ( 160048 ) ) ;
			char szName[40] = "" ;
			strcpy ( szName, m_DlgCourtship.m_szName ) ;
			if ( szName != NULL )
				g_objHero.Talk ( szName, szWords, "", 0xFFFFFF, _TXTATR_PRIVATE, _TXT_NORMAL ) ;
		}
		else if ( lParam == 2 )
		{
			char szWords[255] = "" ;
			strcpy ( szWords, GameDataSetQuery()->GetStr ( 160049 ) ) ;
			char szName[40] = "" ;
			strcpy ( szName, m_DlgCourtship.m_szName ) ;
			if ( szName != NULL )
				g_objHero.Talk ( szName, szWords, "", 0xFFFFFF, _TXTATR_PRIVATE, _TXT_NORMAL ) ;
		}
		break ;
	case 313:
		m_DlgMain.m_DlgPigeonQueue2.Refresh () ; m_DlgMain.m_DlgPigeonQueue3.Refresh () ;
		break ;
	case 294:
		if ( !m_DlgMain.m_DlgMonsterBook.m_bShow )
		{
			m_DlgMain.m_DlgMonsterBook.Open () ;
			m_DlgMain.m_uCurMDlgID = 115 ;
		}
		break ;
	case 295:
		{
			BOOL bShow464 = m_DlgMain.m_DlgEudBook.m_bShow ;
			if ( !bShow464 )
			{
				m_DlgMain.m_DlgEudBook.Open () ;
				m_DlgMain.m_uCurMDlgID = 121 ;
			}
		}
		break ;
	case 296:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 86, NULL, 0 ) ;
		else if ( lParam == 2 )
		{
			BOOL bMonster = m_DlgMain.m_DlgMonster.CanEvolveAll2 () ;
			if ( !bMonster )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160114 ) ) ;
				m_DlgMain.m_DlgMonster.EnableWindow ( true ) ;
				break ;
			}
			int nAmount = (int)m_DlgMain.m_DlgMonster.m_setData128.size () ;
			BOOL bIdent = FALSE ;
			for ( int i = 0; i < nAmount; i++ )
			{
				CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgMonster.m_setData128[i], true ) ;
				if ( pItem && pItem->GetData2AC () )
				{
					bIdent = TRUE ;
					break ;
				}
			}
			if ( bIdent )
				m_DlgConfirm.SetConfirmDlg ( 87, "", 1 ) ;
			else
				m_DlgConfirm.SetConfirmDlg ( 87, "", 0 ) ;
		}
		break ;
	case 297:
		{
			CMyPos posHero ;
			g_objHero.GetPos ( posHero ) ;
			if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
			{
				m_DlgMain.m_DlgMonster.StartEvolveAll () ;
			}
		}
		break ;
	case 287:
		m_DlgMain.OpenDlg465 ( HIWORD ( lParam ), LOWORD ( lParam ) ) ;
		break ;
	case 288:
	case 205:
		m_DlgMain.OpenRolePotency ( HIWORD ( lParam ), LOWORD ( lParam ) ) ;
		break ;
	case 302:
		m_DlgMain.OpenDlg472 ( lParam ) ;
		break ;
	case 304:
		m_DlgMain.OpenDlg462 ( lParam ) ;
		break ;
	case 305:
		m_DlgMain.OpenDlg474 () ;
		break ;
	case 306:
		m_DlgMain.m_DlgEudPurchasePost.SelectType ( lParam ) ;
		break ;
	case 303:
		m_DlgMain.OpenDlg473 ( lParam ) ;
		break ;
	case 299:
		if ( lParam == 115 || lParam == 121 )
			m_DlgMain.m_BookBtn.SetCheck ( 1 ) ;
		break ;
	case 300:
		m_DlgMain.OpenDlg470 ( lParam ) ;
		break ;
	case 414:
		{
			char szMsg[128] = "" ;
			ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
			ISynTotem* pTotem2 = g_objHero.QuerySynTotem () ;
			DWORD dwFund = ( DWORD ) pTotem->GetActiveFund () / 10000 ;
			int nActive = pTotem2->GetDataB0 () ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129328 ), nActive, dwFund ) ;
			m_DlgConfirm.SetConfirmDlg ( 509, szMsg, lParam ) ;
		}
		break ;
	case 432:
		if ( lParam >= 0 )
		{
			ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
			OBJID idEudemon = m_DlgTotemPotency.GetEudemon () ;
			pTotem->SendAction2676 ( idEudemon, lParam ) ;
			if ( m_DlgMain.m_DlgCorpsTotemDetail.m_bShow ) { g_objHero.QuerySynTotem ()->SendAction2670 ( m_DlgMain.m_DlgCorpsTotemDetail.m_idEudemon, m_DlgMain.m_DlgCorpsTotemDetail.m_nPage ) ; m_DlgMain.m_DlgCorpsTotem.m_bHighlight = true ; }
			if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) { m_DlgMain.m_DlgCorpsTotem.m_bHighlight = true ; g_objHero.QuerySynTotem ()->SendAction266F ( m_DlgMain.m_DlgCorpsTotem.m_nType ) ; }
		}
		break ;
	case 484:
		if ( m_DlgConfirm.m_bShow && m_DlgConfirm.GetConfirmType () == 416 )
			m_DlgConfirm.EnableWindow ( false ) ;
		break ;
	case 415:
		{
			g_objHero.QuerySynTotem ()->SendAction2672 ( lParam ) ;
			DWORD dwData23E4 = m_DlgMain.m_DlgCorpsTotem.m_nType ;
			g_objHero.QuerySynTotem ()->SendAction266F ( dwData23E4 ) ;
			if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) { m_DlgMain.m_DlgCorpsTotem.Highlight ( RoleDataQueryEx ()->GetTotemPole ( lParam ) ) ; m_DlgMain.m_DlgCorpsTotem.m_bHighlight = true ; }
		}
		break ;
	case 301:
		m_DlgMain.OpenDlg465 ( 1, lParam ) ;
		break ;
	case 309:
		m_DlgMain.m_DlgMonster.SetCheckIn ( 0 ) ;
		break ;
	case 311:
		if ( lParam == 1 )
		{
			m_DlgMain.m_DlgEudPurchaseEdit.ConfirmQuash () ;
		}
		else
			m_DlgConfirm.SetConfirmDlg ( 110, NULL, 0 ) ;
		break ;
	case 430:
		{
			DWORD dwData23E4 = m_DlgMain.m_DlgCorpsTotem.m_nType ;
			m_DlgTotemPotency.m_dwTotemKey = dwData23E4 ;
			SynTotemEudemon* pEudemon = g_objHero.QuerySynTotem ()->FindEudemon ( dwData23E4, lParam ) ;
			if ( !pEudemon )
				break ;
			char szMsg[512] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129339 ), pEudemon->dwData10 ) ;
			m_DlgConfirm.SetConfirmDlg ( 415, szMsg, lParam ) ;
		}
		break ;
	case 431:
		{ DWORD dwData23E4 = m_DlgMain.m_DlgCorpsTotem.m_nType ; m_DlgTotemPotency.m_dwTotemKey = dwData23E4 ; m_DlgTotemPotency.SetEudemon ( lParam ) ; }
		break ;
	case 310:
		{
			if ( !m_DlgMain.m_DlgTrade.m_bShow )
				break ;
			BYTE btTrade = m_DlgMain.m_DlgTrade.m_TradeGriMpc.GetShowFrame () ;
			if ( btTrade == 1 )
				break ;
			if ( g_objHero.GetHeroTradeItemAmount () >= 48 )
				break ;
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			BOOL bData1A30 = g_objHero.HasIdData1A30 ( pItem ) ;
			CFriend* pFriend = g_objHero.GetFriend ( g_objHero.m_objTrade.GetLastApplyPlayerId (), 1 ) ;
			char szMsg[256] = "" ;
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				break ;
			}
			if ( bData1A30 )
			{
				if ( !pFriend )
				{
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127316 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 446, szMsg, g_objHero.m_objTrade.GetLastApplyPlayerId () ) ;
					CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					break ;
				}
				if ( pFriend->GetData08 () > 0 )
				{
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127316 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
					CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					break ;
				}
			}
			if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) || pItem->TestMonopolyItem ( _MONOPOLY_NOT_SELL ) )
			{
				if ( pItem->m_dwData390 )
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10673 ) ) ;
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				break ;
			}
			if ( ( pItem->GetData2E4 ( 7 ) & 1 ) && pItem->GetAmountLimit () < 10 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x2292E ) ;
				break ;
			}
			if ( ( pItem->GetData2E4 ( 7 ) & 8 ) && !g_objHero.IsFriend1NoData08 ( g_objHero.m_objTrade.GetLastApplyPlayerId () ) )
			{
				char szText[128] = "" ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 160241 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szText, 0 ) ;
				break ;
			}
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				break ;
			}
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActive ( pItem->GetID () ) ;
			if ( g_objHero.HasPetItem ( lParam ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110018 ) ) ;
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				break ;
			}
			if ( pItem->GetData28 () > 0 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x22F60 ) ;
				break ;
			}
			if ( pInfo )
			{
				CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 644, pInfo->nType / 10 ) ;
				break ;
			}
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.m_objTrade.GetLastApplyPlayerId (), false ) ;
			if ( pPlayer )
			{
				if ( ( int ) pItem->GetData2B0 () / 100 >= 20 && pPlayer->GetLev () < 70 && !g_objHero.TestFriendData08 ( g_objHero.m_objTrade.GetLastApplyPlayerId () ) )
				{
					char szText[128] = "" ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 160514 ), ( int ) pItem->GetData2B0 () / 100 ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szText, 0 ) ;
					break ;
				}
				g_objHero.AddHeroTradeItem ( pItem ) ;
			}
			else
			{
				g_objHero.QuitTrade () ;
				if ( !g_objHero.IsTradeActive () )
					g_objHero.CloseTrade ( false ) ;
			}
		}
		break ;
	case 314:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[64] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 96, szName, 0 ) ;
		}
		break ;
	case 315:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[64] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 96, szName, 1 ) ;
		}
		break ;
	case 316:
		if ( lParam == 0 )
			m_DlgMain.m_DlgMonster.UseExpball ( 1 ) ;
		else if ( lParam == 1 )
			m_DlgMain.m_DlgMonster.UseExpball ( 2 ) ;
		else if ( lParam == 2 )
			m_DlgMain.m_DlgMonster.UseExpball ( 7 ) ;
		break ;
	case 312:
		m_DlgShopAmount.EnableWindow ( false ) ;
		if ( m_DlgConfirm.m_bShow && m_DlgConfirm.GetConfirmType () == 54 )
			m_DlgConfirm.EnableWindow ( false ) ;
		break ;
	case 317:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[64] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 98, szName, 0 ) ;
		}
		break ;
	case 438:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szMsg[256] = "" ;
			int nDataF8 = m_DlgMain.m_DlgMonster.m_dwDataF8 ;
			if ( nDataF8 == 5 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160419 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 514, szMsg, 0 ) ;
			}
			else if ( nDataF8 == 6 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160427 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 514, szMsg, 1 ) ;
			}
		}
		break ;
	case 439:
		{
			int nDataF8 = m_DlgMain.m_DlgMonster.m_dwDataF8 ;
			if ( nDataF8 == 5 )
			{
				if ( ( ( int ) g_objHero.GetData6298 ()->GetData () > 0 && g_objHero.TestEmoney ( 29, true ) )
					|| g_objHero.TestEmoney ( 500, true ) )
				{
					m_DlgMain.m_DlgMonster.UseExpball ( 5 ) ;
				}
			}
			else if ( nDataF8 == 6 )
			{
				if ( ( ( int ) g_objHero.GetData6298 ()->GetData () > 0 && g_objHero.TestEmoney ( 19, true ) )
					|| g_objHero.TestEmoney ( 500, true ) )
				{
					m_DlgMain.m_DlgMonster.UseExpball ( 6 ) ;
				}
			}
		}
		break ;
	case 318:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[64] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 98, szName, 1 ) ;
		}
		break ;
	case 319:
		if ( lParam == 0 )
			m_DlgMain.m_DlgMonster.UseExpball ( 3 ) ;
		else if ( lParam == 1 )
			m_DlgMain.m_DlgMonster.UseExpball ( 4 ) ;
		else if ( lParam == 2 )
			m_DlgMain.m_DlgMonster.UseExpball ( 8 ) ;
		break ;
	case 320:
		if ( lParam == 0 )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160139 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		else if ( lParam == 1 )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160140 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 321:
		{
			DWORD dwData1BC = m_DlgMain.m_DlgPigeonQueue2.m_dwData1BC ;
			g_objHero.SendRecordAction2634 ( 0, m_DlgMain.m_DlgPigeonQueue2.m_btAdNo, dwData1BC ) ;
		}
		break ;
	case 322:
		if ( !g_objHero.GetPetByItem ( lParam, 0 ) )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160144 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		else
		{
			DWORD dwData15C = m_DlgMain.m_DlgMonster.m_dwData15C ;
			g_objHero.SendItemAction69 ( lParam, dwData15C ) ;
		}
		break ;
	case 323:
		if ( !g_objHero.GetPetByItem ( lParam, 0 ) )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160144 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		else
		{
			DWORD dwData15C = m_DlgMain.m_DlgMonster.m_dwData15C ;
			g_objHero.SendItemAction6A ( lParam, dwData15C ) ;
		}
		break ;
	case 324:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			m_DlgConfirm.SetConfirmDlg ( 114, pItem->GetMonsterName (), 0 ) ;
		}
		break ;
	case 325:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			m_DlgConfirm.SetConfirmDlg ( 115, pItem->GetMonsterName (), 0 ) ;
		}
		break ;
	case 326:
		if ( !m_DlgMain.m_DlgMonster.m_bShow )
			m_DlgMain.m_DlgMonster.EnableWindow ( true ) ;
		break ;
	case 328:
		{
			IPkGame* pPkGame = g_objHero.QueryPkGame () ;
			if ( pPkGame->CanJoin () )
				pPkGame->Join () ;
			else
				::PostCmd ( ::CMD_NORMAL + 197, 0x22C4D ) ;
		}
		break ;
	case 329:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_DlgMonsterScore.EnableWindow ( true ) ;
		m_DlgMain.m_DlgMonsterScore.InsertMonster ( m_DlgMain.m_DlgMonster.GetCurMonsterID (), m_DlgMain.m_DlgMonster.m_nListType, lParam ) ;
		break ;
	case 330:
		if ( lParam == 0 )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160141 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 111, szMsg, 0 ) ;
		}
		else if ( lParam == 1 || lParam == 2 )
		{
			OBJID idMonster = m_DlgMain.m_DlgMonsterScore.m_idMonster ;
			if ( !idMonster )
				break ;
			DWORD dwFirst = 1 ;
			switch ( m_DlgMain.m_DlgMonsterScore.m_nSource )
			{
			case 1:		dwFirst = 2 ;	break ;
			case 4:		dwFirst = 3 ;	break ;
			case 5:		dwFirst = 4 ;	break ;
			}
			g_objHero.SendAction261A ( idMonster, 1, dwFirst ) ;
		}
		break ;
	case 331:
		m_DlgMain.ToggleDlg477 () ;
		break ;
	case 583:
		CMyShellDlg::ToggleMonsterHeads () ;
		break ;
	case 332:
		{
			BYTE btXp = m_DlgMain.m_DlgXp.m_btBoothType ;
			if ( btXp )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142503 ) ) ;
				break ;
			}
			int nPosX = 0 ; int nPosY = 0 ; const char* pszDest = "" ;
			if ( lParam == 0 )
				{ nPosX = m_DlgMain.m_DlgPathFind.m_nDestX ; nPosY = m_DlgMain.m_DlgPathFind.m_nDestY ; pszDest = m_DlgMain.m_DlgPathFind.m_strDest.c_str () ; }
			else
			{
				if ( !m_DlgMain.m_DlgMpcBooth.m_bShow )
					m_DlgMain.m_DlgBoothTarget.EnableWindow ( false ) ;
				nPosX = m_DlgMain.m_DlgBoothTarget.m_nPosX ; nPosY = m_DlgMain.m_DlgBoothTarget.m_nPosY ;
				pszDest = m_DlgMain.m_DlgBoothTarget.m_strName.c_str () ;
			}
			g_objHero.QueryAutoRun ()->Start ( nPosX, nPosY, pszDest, true ) ;
		}
		break ;
	case 333:
		g_objHero.QueryAutoRun ()->Stop () ;
		break ;
	case 335:
		{
			std::string strName ;
			switch ( lParam )
			{
			case 48:
				strName = m_DlgMain.m_DlgEnemyFriend.m_strTalkName ;
				break ;
			case 87:
				strName = m_DlgMain.m_DlgGroupInfo.m_strTalkName ;
				break ;
			case 136:
				strName = m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_strSelName ;	break ;
			case 184:
				strName = m_DlgMain.m_DlgCorpsMemberList.GetSelName () ;	break ;
			}
			if ( strName.length () > 0 )
			{
			m_DlgMain.m_DlgTalk.SetTalkName ( strName.c_str (), MENU_TALK_CLICK ) ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
			}
		}
		break ;
	case 334:
		m_DlgMain.m_DlgExpBall.m_nMode = 1 ;
		break ;
	case 337:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.EnableWindow ( false ) ;
		m_DlgMain.m_uCurMDlgID = 141 ;
		m_DlgMain.m_DlgEudWanted.EnableWindow ( true ) ;
		break ;
	case 338:
		if ( m_DlgMain.m_DlgEudWanted.m_bShow ) m_DlgMain.m_DlgEudWanted.EnableWindow ( false ) ;
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.m_uCurLDlgID = 125 ;
		m_DlgMain.m_DlgEudPurchase.EnableWindow ( true ) ; m_DlgMain.m_DlgEudPurchase.ChangeState ( 1 ) ;
		if ( !m_DlgMain.m_DlgMonster.m_bShow )
			m_DlgMain.OnMainMonster () ;
		break ;
	case 339:
		if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.EnableWindow ( false ) ;
		g_objHero.QueryEudPurchase ( 1, 0, 1 ) ;
		break ;
	case 340:
		if ( m_DlgMain.m_DlgEudWanted.m_bShow ) m_DlgMain.m_DlgEudWanted.EnableWindow ( false ) ;	if ( m_DlgMain.m_DlgEudPurchase.m_bShow ) m_DlgMain.m_DlgEudPurchase.EnableWindow ( false ) ;
		m_DlgMain.OpenDlg467 () ;
		break ;
	case 343:
		m_DlgConfirm.SetConfirmDlg ( 401, "dot", lParam ) ;
		break ;
	case 341:
		m_DlgConfirm.SetConfirmDlg ( 400, NULL, lParam ) ;
		break ;
	case 344:
		g_objHero.SendPackage78Action4 ( lParam, 13 ) ;
		break ;
	case 342:
		g_objHero.SendPackage78Action4 ( lParam, 13 ) ;
		break ;
	case 457:
		m_DlgMain.m_DlgHatchBatch.SendIdentify ( 2 ) ;
		break ;
	case 458:
		m_DlgMain.m_DlgHatchBatch.SendIdentify ( 3 ) ;
		break ;
	case 454:
		{
			char szName[64] = "" ;
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( lParam, infoType ) )
				sprintf ( szName, "%s", infoType.szName.GetString () ) ;
			m_DlgConfirm.SetConfirmDlg ( 417, szName, lParam ) ;
		}
		break ;
	case 347:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 404, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 348:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 405, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 558:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 435, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 559:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 436, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 560:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 437, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 561:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 438, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 349:
		if ( lParam )
			m_DlgConfirm.SetConfirmDlg ( 406, NULL, lParam ) ;
		else
		{
			m_DlgMain.m_DlgHatchBatch.SendHatch () ;
		}
		break ;
	case 352:
		m_DlgConfirm.SetConfirmDlg ( 119, NULL, 0 ) ;
		break ;
	case 353:
		{
			OBJID idItem = m_DlgMain.m_DlgTrusteeMorph.GetItemID () ;
			if ( !idItem )
				break ;
			g_objHero.CheckOutItem ( idItem ) ;
		}
	case 355:
		m_DlgMain.OpenDlg483 ( g_objHero.GetData1C60 (), 90 ) ;
		break ;
	case 354:
		{
			OBJID idItem = m_DlgMain.m_DlgTrusteeMorph.GetItemID () ;
			g_objHero.SendEudPackageAction5 ( idItem ) ;
			m_DlgMain.m_uCurLDlgID = 144 ;
			m_DlgMain.m_DlgTrusteeMorph.EnableWindow ( true ) ; m_DlgMain.m_DlgTrusteeMorph.Refresh () ;
		}
		break ;
	case 356:
		{
			OBJID idItem = m_DlgMain.m_DlgTrusteeship.GetSelItem () ;
			g_objHero.SendEudPackageAction5 ( idItem ) ;
			m_DlgMain.m_DlgTrusteeMorph.m_dwSelLimit = m_DlgMain.m_DlgTrusteeship.GetSelLimit () ;
		}
		break ;
	case 357:
		{
			OBJID idItem = m_DlgMain.m_DlgTrusteeship.GetSelItem () ;
			g_objHero.SendEudPackageAction5 ( idItem ) ;
		}
		break ;
	case 358:
		{
			char szMsg[255] = "" ;
			char szName[64] ;
			const char* pszName = m_DlgMain.m_DlgSetup.m_DlgSChat.m_szBlackName ;
			if ( !pszName )
				break ;
			strcpy ( szName, pszName ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160200 ), szName ) ;
			m_DlgConfirm.SetConfirmDlg ( 220, szMsg, 0 ) ;
		}
		break ;
	case 359:
		m_DlgMain.m_DlgSetup.m_DlgSChat.AddBlackNameConfirmed () ;
		break ;
	case 360:
		{
			char szName[255] = "" ;
			const char* pszName = m_DlgMain.m_DlgEidolonRank.m_infoQuery.szName ;
			if ( pszName )
				strcpy ( szName, pszName ) ;
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160222 ), szName ) ;
			m_DlgConfirm.SetConfirmDlg ( 221, szMsg, 0 ) ;
		}
		break ;
	case 361:
		{
			int nIndex = m_DlgMain.m_DlgEidolonRank.m_nIndex ;
			CItem* pItem = g_objHero.GetListItem ( nIndex, 0 ) ;
			if ( !pItem )
				break ;
			CPet* pPet = g_objHero.GetPetByItem ( pItem->GetID (), 0 ) ;
			if ( !pPet )
				break ;
			g_objHero.QueryRecordMap ()->Clear () ;
			int nData54 = 0 ;
			DWORD dwData3C = m_DlgMain.m_DlgEidolonRank.m_infoQuery.dwType ;
			std::string strData1 ;
			std::string strData2 ;
			m_DlgMain.m_DlgEidolonRank.GetQueryInfo ( &nData54, &dwData3C, strData1, strData2 ) ;
			if ( strData1.size () > 0 )
			{
				m_DlgMain.m_DlgEudemonRank.SetRankInfo ( nData54, dwData3C, strData1.c_str (), strData2.c_str () ) ;
				g_objHero.SendAction266B ( pPet->GetID (), ( USHORT ) dwData3C, nData54 > 100 ? 10 : 0 ) ;
			}
			m_DlgMain.m_DlgEudemonRank.m_idEudemon = pPet->GetID () ;
		}
		break ;
	case 362:
		if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.EnableWindow ( false ) ;
		m_DlgMain.OpenAucPackage ( g_objHero.GetData1C60 (), 1 ) ;
		if ( !m_DlgMain.m_DlgMonster.m_bShow )
			m_DlgMain.OnMainMonster () ;
		break ;
	case 394:
		{
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			char szMsg[255] = "" ;
			if ( !m_DlgMain.m_DlgEudBook.m_hWnd )
				break ;
			if ( m_DlgMain.m_DlgEudBook.GetPlantbook () == 0 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszType = m_DlgMain.m_DlgEudBook.GetTypeName () ;
				sprintf ( szMsg, pDataSet->GetStr ( 142305 ), m_DlgMain.m_DlgEudBook.GetItemName (), pszType ) ;
				m_DlgConfirm.SetConfirmDlg ( 411, szMsg, lParam ) ;
			}
			else if ( m_DlgMain.m_DlgEudBook.GetPlantbook () == 1 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 142301 ), m_DlgMain.m_DlgEudBook.GetTypeName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 413, szMsg, lParam ) ;
			}
			else
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 142302 ), m_DlgMain.m_DlgEudBook.GetTypeName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 413, szMsg, lParam ) ;
			}
		}
		break ;
	case 363:
		{
			char szMsg[255] = "" ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			sprintf ( szMsg, pDataSet->GetStr ( 129284 ), m_DlgMain.m_DlgEudBook.GetTypeName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 410, szMsg, lParam ) ;
		}
		break ;
	case 364:
		{
			if ( !g_objHero.TestEmoney ( 27, true ) )
			{
				g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129278 ) ) ;
				::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
				break ;
			}
			if ( m_DlgMain.m_DlgEudBook.m_hWnd && m_DlgMain.m_DlgEudBook.GetLevel () < 70 )
			{
				char szMsg[255] = "" ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 129283 ), m_DlgMain.m_DlgEudBook.GetTypeName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 412, szMsg, m_DlgMain.m_DlgEudBook.GetAskType () ) ;
				break ;
			}
			if ( !m_DlgMain.m_DlgEudBook.m_hWnd )
				break ;
			char szMsg[255] = "" ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			sprintf ( szMsg, pDataSet->GetStr ( 129285 ), m_DlgMain.m_DlgEudBook.GetTypeName () ) ;
			g_objHero.SetActionMessage ( szMsg ) ;
			::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
		}
		break ;
	case 365:
		g_objHero.SendAction266E ( 6000, lParam ) ;
		if ( m_DlgMain.m_DlgEudBook.GetSafeHwnd () && m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.PlayGrowth ( lParam, 1 ) ;
		break ;
	case 366:
		{
			OBJID idItem = m_DlgMain.m_DlgPetAnima.m_idChosen ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( !pItem )
				break ;
			if ( pItem->TestStatus ( 0x40 ) )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x1F14D ) ;
				break ;
			}
			CItem::EudemonInfo* pInfo = pItem->m_pEudemonInfo ;
			if ( pInfo && ( pInfo->m_usData2E4[7] & 8 ) && pInfo->m_dwData2C )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160311 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 506, szMsg, 0 ) ;
			}
			else
				m_DlgConfirm.SetConfirmDlg ( 222, NULL, 0 ) ;
		}
		break ;
	case 403:
		{
			OBJID idItem = m_DlgMain.m_DlgPetAnima.m_idChosen ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( !pItem )
				break ;
			CItem::EudemonInfo* pInfo = pItem->m_pEudemonInfo ;
			if ( pInfo && pInfo->m_dwData2C != 0 )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160309 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			else
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160308 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 505, szMsg, idItem ) ;
			}
		}
		break ;
	case 404:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			g_objHero.SendItemAction6D ( lParam ) ;
			if ( m_DlgMain.m_DlgPetAnima.m_bShow ) m_DlgMain.m_DlgPetAnima.EnableWindow ( false ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160316 ), pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 367:
		{
			OBJID idTarget = m_DlgMain.m_DlgPetAnima.m_idChosen ;
			CItem* pItem = g_objHero.GetItem ( idTarget, true ) ;
			if ( !pItem )
				break ;
			OBJID idBinder = g_objHero.GetMap1884ByClass ( "EudBinder" ) ;
			if ( !g_objHero.GetItem ( idBinder, true ) )
			{
				for ( int i = 0 ; i < g_objHero.GetItemAmount ( PACKAGE_BAG ) ; i++ )
				{
					CItem* pBagItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
					if ( pBagItem && pBagItem->IsEudBinder () )
					{
						idBinder = pBagItem->GetID () ;
						break ;
					}
				}
			}
			if ( g_objHero.GetItem ( idBinder, true ) )
			{
				g_objHero.SendItemAction6C ( idTarget, idBinder ) ;
				if ( m_DlgMain.m_DlgPetAnima.m_bShow ) m_DlgMain.m_DlgPetAnima.EnableWindow ( false ) ;
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160249 ), pItem->GetMonsterName () ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			else
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160247 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
		}
		break ;
	case 368:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160244 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 369:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160243 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 370:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160245 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 378:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160246 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 384:
		{
			char szMsg[256] = "" ;
			char szName[256] = "" ;
			const char* pszName = m_DlgConfirm.m_szText428 ;
			if ( pszName )
				strcpy ( szName, pszName ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160252 ), szName ) ;
			m_DlgConfirm.SetConfirmDlg ( 501, szMsg, 0 ) ;
		}
		break ;
	case 385:
		{
			g_objHero.ClearAntagonizeSyn ( m_DlgConfirm.m_szText428 ) ;
			m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCastleScene.Refresh ( 0, 0 ) ;
			m_DlgMain.m_DlgCastleScene.OnBtnDiplomacy () ;
		}
		break ;
	case 386:
		if ( g_objHero.IsDead () || g_objHero.IsGhost () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160253 ) ) ;
		else if ( ( int ) g_objHero.m_setData2650.size () >= 5 )
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160254 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		else
		{
			CMyShellDlg::SetCmd ( CMD_DATA27 ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160262 ) ) ;
		}
		break ;
	case 388:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) ;
			if ( !pPlayer )
				break ;
			char* pszSyn = pPlayer->GetSyndicate () ;
			if ( !pszSyn )
				break ;
			g_objHero.ClearAntagonizeSyn ( pszSyn ) ;
			CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 542, 0 ) ;
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCastleScene.Refresh ( 0, 0 ) ;
			m_DlgMain.m_DlgCastleScene.OnBtnDiplomacy () ;
		}
		break ;
	case 389:
		{
			char szMsg[256] = "" ;
			const char* pszName = m_DlgMain.m_DlgCorpsDiplomacy.m_strSynName.c_str () ;
			if ( !pszName )
				break ;
			if ( lParam == 0 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160268 ), pszName ) ;
				m_DlgConfirm.SetConfirmDlg ( 503, szMsg, 0 ) ;
			}
			else if ( lParam == 1 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160269 ), pszName ) ;
				m_DlgConfirm.SetConfirmDlg ( 503, szMsg, 1 ) ;
			}
		}
		break ;
	case 390:
		if ( lParam == 0 || lParam == 1 )
		{
			char* pszName = ( char* )m_DlgMain.m_DlgCorpsDiplomacy.m_strSynName.c_str () ;
			if ( !pszName )
				break ;
			if ( lParam == 0 )
				g_objHero.AddAntagonizeSyn ( pszName ) ;
			else
				g_objHero.SendSynName25 ( pszName ) ;
		}
		break ;
	case 379:
		m_DlgTask.ForceClose () ;
		if ( m_DlgMain.m_DlgPathFind.m_bShow ) m_DlgMain.m_DlgPathFind.EnableWindow ( false ) ;
		break ;
	case 380:
		if ( m_DlgMain.m_DlgEudBook.GetSafeHwnd () && m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.EnableWindow ( false ) ;
		break ;
	case 392:
		break ;
	case 393:
		break ;
	case 395:
		g_objHero.QuerySynTotem ()->SendDataArrayCC ( lParam ) ;
		if ( m_DlgMain.m_DlgTotemRegister.GetSafeHwnd () && m_DlgMain.m_DlgTotemRegister.m_bShow ) m_DlgMain.m_DlgTotemRegister.Reset () ;
		break ;
	case 396:
		{
			USHORT usRank = g_objHero.GetData1838 () ;
			OBJID idMember = g_objHero.GetData1834 () ;
			g_objHero.SendSynRank ( idMember, usRank ) ;
		}
		break ;
	case 498:
		{
			USHORT usRank = g_objHero.GetData1838 () ;
			OBJID idMember = g_objHero.GetData1834 () ;
			g_objHero.SendSyn89 ( idMember, usRank ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160547 ) ) ;
			if ( m_DlgMain.m_DlgSynAppoint.m_bShow )
				m_DlgMain.m_DlgSynAppoint.EnableWindow ( false ) ;
		}
		break ;
	case 397:
		{
			g_objHero.SendSyn7C ( 0, NULL ) ;
			if ( m_DlgMain.m_DlgSynOfficer.m_bShow )
			{
				g_objHero.SendName115 () ;
				m_DlgMain.m_DlgSynOfficer.EnableWindow ( false ) ;
			}
		}
		break ;
	case 399:
		if ( lParam == 1 )
		{
			char szMsg[255] = "" ;
			char* pszRank = CPlayer::GetRankName ( 990, g_objHero.GetDataEBC () ) ;
			const char* pszName = m_DlgMain.m_DlgCorpsMemberList.m_strTargetName.c_str () ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143168 ), pszName, pszRank ? pszRank : "unknow" ) ;
			m_DlgConfirm.SetConfirmDlg ( 304, szMsg, 0 ) ;
		}
		else if ( lParam == 2 )
		{
			char* pszData = g_objHero.GetDataED4 () ;
			if ( !pszData || strlen ( pszData ) == 0 )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143169 ), pszData ) ;
			m_DlgConfirm.SetConfirmDlg ( 302, szMsg, 0 ) ;
		}
		else if ( lParam == 3 )
		{
			char szMsg[256] = "" ;
			ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
			ISynTotem* pTotem2 = g_objHero.QuerySynTotem () ;
			int nPower = pTotem->GetTotemPower ( g_objHero.GetSyndicateRank () ) ;
			int nLev = g_objHero.GetLevTotal () - nPower ;
			nLev += pTotem2->GetTotemPower ( 200 ) ;
			char* pszRank = g_objHero.GetSynRankName () ;
			int nLevTotal = g_objHero.GetLevTotal () ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160705 ), nLevTotal, pszRank, nLev ) ;
			m_DlgConfirm.SetConfirmDlg ( 305, szMsg, 0 ) ;
		}
		else if ( lParam == 4 )
		{
			char szMsg[256] = "" ;
			ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
			ISynTotem* pTotem2 = g_objHero.QuerySynTotem () ;
			ISynTotem* pTotem3 = g_objHero.QuerySynTotem () ;
			int nPower = pTotem->GetTotemPower ( g_objHero.GetSyndicateRank () ) ;
			int nLev = g_objHero.GetLevTotal () - nPower ;
			nLev += pTotem2->GetTotemPower ( 200 ) ;
			int nPower3 = pTotem3->GetTotemPower ( g_objHero.GetSyndicateRank () ) ;
			int nLevTotal = g_objHero.GetLevTotal () ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161393 ), nLevTotal, nPower3, nLev ) ;
			m_DlgConfirm.SetConfirmDlg ( 528, szMsg, 0 ) ;
		}
		break ;
	case 401:
		{
			char* pszData566C = ( char* )m_DlgMain.m_DlgCorpsMemberList.m_strTargetName.c_str () ;
			g_objHero.SendSyn7C ( 0, pszData566C ) ;
		}
		break ;
	case 398:
		{
			OBJID idTarget = m_DlgMain.m_DlgCorpsMemberList.m_idTarget ;
			g_objHero.SendSyn7C ( idTarget, NULL ) ;
		}
		break ;
	case 402:
		g_objHero.SendSyn7E () ;
		break ;
	case 400:
		if ( lParam )
			g_objHero.SendSyn7B () ;
		else
			g_objHero.SendSyn7A () ;
		break ;
	case 405:
		CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 367, 0 ) ;
		break ;
	case 406:
		{
			if ( m_DlgConfirm.m_dwData17C && m_DlgConfirm.IsWindowEnabled () )
				m_DlgConfirm.EnableWindow ( false ) ;
		}
		break ;
	case 407:
		if ( lParam )
		{
			char szUrl[256] = "" ;
			RoleDataQueryEx ()->GetCompatibleText ( "20000", szUrl, 255 ) ;
			if ( szUrl[0] )
				::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		else
			m_DlgConfirm.SetConfirmDlg ( 507, NULL, 0 ) ;
		break ;
	case 372:
		if ( lParam )
		{
			::PostCmd ( ::CMD_NORMAL + 426, 1 ) ;
			g_objHero.QueryQuiz ()->SendAction10 () ;
			if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowEnabled () )
				m_pDlgMindCompete->StopFlash () ;
			g_objHero.QueryQuiz ()->SetData188 ( 0 ) ;
			g_objHero.QueryQuiz ()->SetData18C ( 0 ) ;
		}
		else
			m_DlgConfirm.SetConfirmDlg ( 508, NULL, 0 ) ;
		break ;
	case 420:
		m_DlgConfirm.SetConfirmDlg ( 510, NULL, 0 ) ;
		break ;
	case 421:
		m_DlgMain.m_DlgEudCheckIn.CancelRegister () ;
		break ;
	case 423:
		{
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( lParam ) ;
			if ( pInfo )
				g_objHero.SetSynLeader ( 1, pInfo->szName ) ;
		}
		break ;
	case 512:
		if ( lParam == 1 )
		{
			CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 373, 0 ) ;
			break ;
		}
		{
			char szMsg[255] = "" ;
			char szMap[255] = "" ;
			GameMapFileInfo* pInfo = GetGameMapFile ( g_objHero.GetInfo1510 ()->dwData38 ) ;
			if ( pInfo )
				strcpy ( szMap, pInfo->strName.c_str () ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127275 ), szMap ) ;
			m_DlgConfirm.SetConfirmDlg ( 434, szMsg, 0 ) ;
		}
		break ;
	case 373:
		{
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143232 ), g_objHero.GetData143C () ) ;
			m_DlgConfirm.SetConfirmDlg ( 306, szMsg, 0 ) ;
		}
		break ;
	case 517:
		if ( lParam )
		{
			CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 521, 0 ) ;
			IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
			pEntryMap->SendMsg2051Act1E ( g_objHero.GetRecord1C04 ()->dwData0C ) ;
		}
		else
			m_DlgConfirm.SetConfirmDlg ( 423, NULL, 0 ) ;
		break ;
	case 522:
		CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 521, 0 ) ;
		break ;
	case 521:
		{
			HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
			if ( !pRecord )
				break ;
			if ( ( ( int ) pRecord->dwData18 + 1 ) % 7 != 0 )
				break ;
			if ( g_objHero.GetData1BF4 () )
				break ;
			g_objHero.SetData1BF4 ( 1 ) ;
			char szName[64] = "item" ;
			CItem* pItem = g_objHero.GetItem1BFC () ;
			if ( pItem )
				sprintf ( szName, pItem->GetName () ) ;
			m_DlgOccupyNotice.EnableWindow ( true ) ;
			m_DlgOccupyNotice.ArrangeTop () ;
			DWORD dwData = CMyShellDlg::GetDayBonus ( pRecord->dwData18 + 1 ) ;
			m_DlgOccupyNotice.SetInfo ( pRecord->dwData18, szName, dwData ) ;
		}
		break ;
	case 520:
		if ( lParam )
		{
			CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 521, 0 ) ;
			IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
			pEntryMap->SendMsg2051Act1E ( g_objHero.GetRecord1C04 ()->dwData0C ) ;
			break ;
		}
		{
			HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
			if ( !pRecord )
				break ;
			DWORD dwData = CMyShellDlg::GetDayBonus ( pRecord->dwData18 ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127236 ), pRecord->dwData18, dwData ) ;
			m_DlgConfirm.SetConfirmDlg ( 425, szMsg, 0 ) ;
		}
		break ;
	case 374:
		if ( g_objHero.GetDataDD8 ()->usData != 100 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143225 ) ) ;
		else
		{
			g_objHero.Send2051Action26On () ;
			if ( m_DlgMain.m_DlgFamilyWar.m_bShow ) m_DlgMain.m_DlgFamilyWar.EnableWindow ( false ) ;
		}
		break ;
	case 375:
		m_DlgConfirm.SetConfirmDlg ( 307, GameDataSetQuery()->GetStr ( 143228 ), 0 ) ;
		break ;
	case 536:
		if ( lParam == 1 )
			m_DlgConfirm.SetConfirmDlg ( 431, NULL, 0 ) ;
		else if ( lParam == 2 )
			m_DlgConfirm.SetConfirmDlg ( 432, NULL, 0 ) ;
		else if ( lParam == 3 )
			m_DlgConfirm.SetConfirmDlg ( 433, NULL, 0 ) ;
		else if ( lParam == 4 )
		{
			IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
			pEntryMap->SendMsg2051Act20 ( g_objHero.GetData1440 () ) ;
			if ( m_DlgMain.m_DlgFamilyWar.m_bShow ) m_DlgMain.m_DlgFamilyWar.EnableWindow ( false ) ;
			g_objHero.Send2051Action25 ( g_objHero.GetData1C60 () ) ;
		}
		break ;
	case 537:
		{
			if ( m_DlgMain.m_DlgFamilyMaps.m_bShow )
				break ;
			IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
			if ( !pEntryMap )
				break ;
			pEntryMap->Clear () ;
			pEntryMap->SendMsg2051Act1B ( 1 ) ;
		}
		break ;
	case 376:
		m_DlgConfirm.SetConfirmDlg ( 308, GameDataSetQuery()->GetStr ( 143229 ), 0 ) ;
		break ;
	case 377:
		if ( g_objHero.GetDataDD8 ()->usData != 100 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143226 ) ) ;
		else
			g_objHero.Send2051Action26Off () ;
		break ;
	case 381:
		if ( lParam == 0 )
		{
			DWORD dwData0E0 = m_DlgCodeEnter.GetType () ;
			g_objHero.SendName53 ( dwData0E0 ) ;
		}
		else
		{
			m_DlgLogin.m_bLogin = false ;
			m_DlgLogin.ShowWindow ( SW_SHOW ) ;
			m_DlgLogin.SetFocus () ;
			m_DlgLogin.m_dwLoginTime = ::TimeGet () ;
			g_uStatus = _STATUS_NONE ;
		}
		break ;
	case 382:
		if ( lParam == 0 )
			m_DlgConfirm.SetConfirmDlg ( 310, GameDataSetQuery()->GetStr ( 143253 ), 0 ) ;
		else
		{
			g_objHero.SendAction2646One () ;
			m_DlgPwdCardActivate.EnableWindow ( false ) ;
		}
		break ;
	case 383:
		if ( lParam == 0 )
			m_DlgConfirm.SetConfirmDlg ( 311, GameDataSetQuery()->GetStr ( 143259 ), 0 ) ;
		else
		{
			m_DlgPwdCardActivate.EnableWindow ( true ) ;
			m_DlgPwdCardActivate.Reset ( 1 ) ;
		}
		break ;
	case 424:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160366 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 425:
		if ( m_DlgMain.m_DlgMonsterStorage.m_bShow )
		{
			if ( m_DlgMain.m_DlgMonsterStorage.m_nOpenMode == 1 && ( int ) g_objHero.GetData6298 ()->GetData () < 5 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160366 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			DWORD dwLimit = g_objHero.m_dwData62E8 ;
			if ( ( DWORD ) g_objHero.GetListItemAmount ( 2 ) < dwLimit )
				g_objHero.CheckInItem ( lParam ) ;
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160493 ) ) ;
		}
		break ;
	case 427:
		{
			char szMsg[256] = "" ;
			switch ( lParam )
			{
			case 70:
			case 80:
			case 100:
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160370 ), lParam + 10, lParam ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				break ;
			case 132:
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 146082 ), 0 ) ;
				break ;
			case 9999:
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160368 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				break ;
			}
		}
		break ;
	case 416:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 146083 ), 0 ) ;
		break ;
	case 417:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 146085 ), 0 ) ;
		break ;
	case 418:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 146086 ), 0 ) ;
		break ;
	case 428:
		m_DlgMain.OpenMonsterDepot ( g_objHero.GetData1C60 (), 1 ) ;
		break ;
	case 519:
		if ( lParam )
		{
			m_DlgMain.OpenDlg476 () ;
		}
		else
		{
			m_DlgMain.OpenDlg600 ( g_objHero.GetData6298 ()->GetData () ) ;
		}
		break ;
	case 433:
		{
			char szMsg[64] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160406 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 511, szMsg, 0 ) ;
		}
		break ;
	case 434:
		g_objHero.SendAction2674 () ;
		break ;
	case 435:
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurLDlgID = 150 ;
		m_DlgMain.m_uCurMDlgID = 150 ;
		if ( !m_DlgMain.m_DlgSynAppoint.m_bShow )
		{
			m_DlgMain.m_DlgSynAppoint.EnableWindow ( true ) ;
			m_DlgMain.m_DlgSynAppoint.m_idMember = lParam ;
			m_DlgMain.m_DlgSynAppoint.UpdateMember () ;
		}
		else
			m_DlgMain.m_DlgSynAppoint.UpdateMember () ;
		break ;
	case 507:
		if ( lParam )
			break ;
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurLDlgID = 150 ;
		m_DlgMain.m_uCurMDlgID = 150 ;
		m_DlgMain.m_DlgSynAppoint.EnableWindow ( true ) ;
		m_DlgMain.m_DlgSynAppoint.UpdateMember () ;
		break ;
	case 494:
		{
			if ( !m_DlgMain.m_DlgSynColonel.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurLDlgID = 164 ;
				m_DlgMain.m_uCurMDlgID = 164 ;
				m_DlgMain.m_DlgSynColonel.EnableWindow ( true ) ; m_DlgMain.m_DlgSynColonel.m_idMember = lParam ;
			}
			m_DlgMain.m_DlgSynColonel.Refresh () ;
		}
		break ;
	case 436:
		{
			if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
				break ;
			OBJID idTarget = m_DlgMain.m_DlgCorpsMemberList.m_idMember ;
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( idTarget ) ;
			if ( !pInfo )
				break ;
			int nValue = g_objHero.GetSpecialRankValue ( pInfo->usRank ) ;
			if ( g_objHero.GetEmoney () < ( DWORD ) nValue )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160411 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			else
				g_objHero.SendSyn88 ( idTarget ) ;
		}
		break ;
	case 437:
		{
			if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
				break ;
			OBJID idTarget = m_DlgMain.m_DlgCorpsMemberList.m_idMember ;
			char* pszName = NULL ;
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( idTarget ) ;
			if ( pInfo )
				pszName = pInfo->szName ;
			else
			{
				FEATUREHUB_ENTRY1BC* pEntry = FeatureHubQuery ()->FindEntry1BC ( idTarget ) ;
				if ( !pEntry )
					break ;
				pszName = pEntry->szData20 ;
			}
			g_objHero.SendSyn7C ( 0, pszName ) ;
		}
		break ;
	case 429:
		if ( m_DlgExitConfirm.m_bShow ) m_DlgExitConfirm.EnableWindow ( false ) ;
		break ;
	case 440:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160409 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 441:
		{
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( lParam ) ;
			if ( !pInfo )
				break ;
			char* pszRank = CPlayer::GetRankName ( pInfo->usRank, g_objHero.GetDataEBC () ) ;
			if ( !pszRank )
				break ;
			char* pszRank2 = CPlayer::GetRankName ( m_DlgMain.m_DlgSynAppoint.GetRank (), g_objHero.GetDataEBC () ) ;
			if ( !pszRank2 )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160426 ), pInfo->szName, pszRank, pszRank2 ) ;
			m_DlgConfirm.SetConfirmDlg ( 516, szMsg, 0 ) ;
		}
		break ;
	case 442:
		if ( m_DlgMain.m_DlgSynAppoint.m_bShow )
		{
			m_DlgMain.m_DlgSynAppoint.Appoint () ;
			break ;
		}
		if ( m_DlgMain.m_DlgSynColonel.m_bShow ) m_DlgMain.m_DlgSynColonel.SetRank () ;
		break ;
	case 445:
		m_DlgMain.m_uCurMDlgID = 153 ;
		m_DlgMain.m_DlgFamilyWarPrize.EnableWindow ( true ) ; m_DlgMain.m_DlgFamilyWarPrize.Refresh () ;
		break ;
	case 446:
		{
			char szUrl[256] = "" ;
			RoleDataQueryEx ()->GetCompatibleText ( "20003", szUrl, 255 ) ;
			if ( szUrl[0] )
				::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		break ;
	case 486:
		{
			int nType = 0 ;
			::IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType ) ;
			if ( !nType )
			{
				if ( strcmp ( GameDataSetQuery()->GetStr ( 160511 ), "" ) != 0 )
					::ShellExecuteA ( m_hWnd, NULL, GameDataSetQuery()->GetStr ( 160511 ), NULL, NULL, SW_SHOW ) ;
			}
			else
			{
				char szUrl[256] = "" ;
				if ( ::IniStrGet ( "./ini/oem.dat", "AccoutProtect", "PasswordProtectURL", szUrl ) && szUrl[0] )
					::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
			}
		}
		break ;
	case 485:
		{
			int nType = 0 ;
			::IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType ) ;
			if ( !nType )
			{
				if ( strcmp ( GameDataSetQuery()->GetStr ( 160512 ), "" ) != 0 )
					::ShellExecuteA ( m_hWnd, NULL, GameDataSetQuery()->GetStr ( 160512 ), NULL, NULL, SW_SHOW ) ;
			}
			else
			{
				char szUrl[256] = "" ;
				if ( ::IniStrGet ( "./ini/oem.dat", "AccoutProtect", "PhoneBinderURL", szUrl ) && szUrl[0] )
					::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
			}
		}
		break ;
	case 448:
		m_DlgMain.m_uCurMDlgID = 151 ;
		m_DlgMain.m_DlgFamilyMaps.EnableWindow ( true ) ; m_DlgMain.m_DlgFamilyMaps.Refresh () ;
		break ;
	case 447:
		m_DlgMain.m_uCurMDlgID = 152 ;
		m_DlgMain.m_DlgFamilyMaps2.EnableWindow ( true ) ; m_DlgMain.m_DlgFamilyMaps2.Refresh () ;
		break ;
	case 449:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[16] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 96, szName, 2 ) ;
		}
		break ;
	case 450:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			char szName[16] = "" ;
			strcpy ( szName, pItem->GetMonsterName () ) ;
			m_DlgConfirm.SetConfirmDlg ( 98, szName, 2 ) ;
		}
		break ;
	case 453:
		if ( lParam == 1 )
		{
			m_DlgMain.m_DlgCoatTrade.Confirm () ;
		}
		else if ( lParam == 2 )
		{
			m_DlgMain.m_DlgCoatTrade.SetEditable ( true ) ;
		}
		else
		{
			const char* pszText = m_DlgMain.m_DlgCoatTrade.GetConfirmText () ;
			m_DlgConfirm.SetConfirmDlg ( 416, pszText, 0 ) ;
		}
		break ;
	case 461:
		{
			if ( !m_DlgMain.m_DlgOfferTaxis.IsWindowEnabled () )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurLDlgID = 149 ;
				m_DlgMain.m_uCurMDlgID = 149 ;
				m_DlgMain.m_uCurRDlgID = 149 ;
				m_DlgMain.m_DlgOfferTaxis.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgOfferTaxis.ShowTopList ( lParam, 0 ) ;
		}
		break ;
	case 462:
		m_DlgMain.m_DlgContribute.m_nType = lParam ;
		break ;
	case 460:
		{
			BOOL bEnabled506 = m_DlgMain.m_DlgContributeRank.IsWindowEnabled () ;
			if ( !bEnabled506 )
			{
				m_DlgMain.m_uCurLDlgID = 160 ;
				m_DlgMain.m_DlgContributeRank.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgContributeRank.SetPage ( lParam ) ;
		}
		break ;
	case 465:
		m_DlgMain.ApplyTrade ( lParam ) ;
		break ;
	case 515:
		m_DlgMain.OpenDlg513 () ;
		break ;
	case 466:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160466 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 517, szMsg, lParam ) ;
		}
		break ;
	case 467:
		{
			char szCost[256] = "" ;
			strcpy ( szCost, GameDataSetQuery()->GetStr ( 160467 ) ) ;
			int nCost = atoi ( szCost ) ;
			if ( g_objHero.GetEmoney () < ( DWORD ) nCost )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160468 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				break ;
			}
			if ( m_DlgMain.m_DlgCastleScene.m_bShow ) m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgKnightage.m_bShow )
				m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
			if ( lParam )
			{
				const char* pszName = m_DlgMain.m_DlgCorpsDiplomacy.m_strSynName.c_str () ;
				if ( !pszName || !strlen ( pszName ) )
					break ;
				g_objHero.SendAction2678 () ;
				g_objHero.SendName110 ( pszName ) ;
				g_objHero.SendName133 ( pszName ) ;
			}
			else
				m_DlgConfirm.SetConfirmDlg ( 518, NULL, 0 ) ;
		}
		break ;
	case 468:
		{
			const char* pszName = m_DlgConfirm.m_szText428 ;
			if ( !pszName || !strlen ( pszName ) )
				break ;
			g_objHero.SendAction2678 () ;
			g_objHero.SendName110 ( pszName ) ;
			g_objHero.SendName133 ( pszName ) ;
		}
		break ;
	case 469:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160488 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 519, szMsg, 0 ) ;
		}
		break ;
	case 470:
		if ( m_DlgMain.m_DlgCastleScene.m_bShow ) m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) m_DlgMain.m_DlgCorpsTotem.EnableWindow ( false ) ;
		break ;
	case 471:
		if ( !m_DlgMain.m_DlgContribute.m_bShow ) m_DlgMain.m_DlgContribute.m_nType = lParam ;
		break ;
	case 472:
		{
			BOOL bShow612 = m_DlgMain.m_DlgCorpsMemberList.m_bShow ;
			BOOL bShow489 = m_DlgMain.m_DlgOfferTaxis.m_bShow ;
			const char* pszName = NULL ;
			if ( bShow612 )
				pszName = m_DlgMain.m_DlgCorpsMemberList.m_DlgFacState.m_szName ;
			else if ( bShow489 )
				pszName = m_DlgMain.m_DlgOfferTaxis.m_DlgFacState.m_szName ;
			else
				break ;
			if ( !pszName || !strlen ( pszName ) )
				break ;
			m_DlgMain.m_DlgTalk.SetTalkName ( pszName, S_CLICK ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		}
		break ;
	case 411:
		if ( RoleDataQuery ()->IsTqLocal () )
			g_objHero.Talk ( "CHECK", "Shell Call PickItem", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
		g_objHero.PickUpItem ( m_dwData396218, m_dwData396210, m_dwData396214 ) ;
		break ;
	case 475:
		m_DlgConfirm.SetConfirmDlg ( 53, NULL, m_DlgMain.m_DlgNpcBooth.GetBuyEmoney () ) ;
		break ;
	case 533:
		m_DlgConfirm.SetConfirmDlg ( 430, NULL, m_DlgMain.m_DlgBoothAdBar.GetSelEmoney () ) ;
		break ;
	case 477:
		CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 27, 3 ) ;
		break ;
	case 478:
		CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 27, 4 ) ;
		break ;
	case 479:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 523, szMsg, 0 ) ;
		}
		break ;
	case 532:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 428, szMsg, 0 ) ;
		}
		break ;
	case 480:
		{
			OBJID idItem = m_DlgMain.m_DlgNpcBooth.m_idBuyItem ;
			g_objHero.m_objBooth.BuyItem ( idItem, 0 ) ;
		}
		break ;
	case 531:
		{
			OBJID idItem = m_DlgMain.m_DlgBoothAdBar.m_idSelItem ;
			g_objHero.m_objBooth2.BuyItem ( idItem, 1 ) ;
		}
		break ;
	case 408:
		if ( lParam && g_objHero.IsTradeActive () && m_DlgMain.m_DlgTrade.m_bShow )
		{
			m_DlgMain.m_DlgTrade.SetMpcAgree () ;
		}
		break ;
	case 410:
		m_DlgConfirm.SetConfirmDlg ( 312, GameDataSetQuery()->GetStr ( 143350 ), 0 ) ;
		break ;
	case 409:
		{
			OBJID idItem = m_DlgMain.m_DlgNpcBooth.m_idBuyItem ;
			if ( g_objHero.m_objBooth.GetItem ( idItem ) )
				m_DlgConfirm.SetConfirmDlg ( 313, GameDataSetQuery()->GetStr ( 143301 ), idItem ) ;
		}
		break ;
	case 530:
		{
			OBJID idItem = m_DlgMain.m_DlgBoothAdBar.m_idSelItem ;
			if ( g_objHero.m_objBooth2.GetItem ( idItem ) )
				m_DlgConfirm.SetConfirmDlg ( 427, GameDataSetQuery()->GetStr ( 143301 ), idItem ) ;
		}
		break ;
	case 412:
		m_DlgConfirm.SetConfirmDlg ( 312, GameDataSetQuery()->GetStr ( 143302 ), 0 ) ;
		break ;
	case 413:
		m_DlgConfirm.SetConfirmDlg ( 312, GameDataSetQuery()->GetStr ( 143303 ), 0 ) ;
		break ;
	case 481:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160491 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 488:
		if ( g_objHero.m_ucData6394 )
		{
			m_DlgConfirm.m_bData0E4 = 1 ;
		}
		break ;
	case 489:
		if ( m_DlgMain.m_DlgContributeRank.m_bShow ) m_DlgMain.m_DlgContributeRank.EnableWindow ( false ) ;
		break ;
	case 473:
		m_DlgMain.OpenDlg599 () ;
		break ;
	case 474:
		m_objNewsManager.TalkNews () ;
		break ;
	case 513:
		if ( m_DlgMain.m_DlgHawk.m_bShow )
			m_DlgMain.m_DlgHawk.EnableWindow ( false ) ;
		m_DlgMain.OpenDlg597 ( lParam ) ;
		break ;
	case 514:
		{
			const char* pszName = g_objHero.m_strData63D8.c_str () ;
			const char* pszText = g_objHero.m_strData63C8.c_str () ;
			if ( !g_objHero.GetFriendByName ( pszName, 0 ) && !g_objHero.GetFriendByName ( pszName, 1 )
				&& g_objHero.GetLev () < 50 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143401 ) ) ;
				break ;
			}
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurMDlgID = 35 ;
			m_DlgMain.m_DlgMsgSend.EnableWindow ( true ) ;
			m_DlgMain.m_DlgMsgSend.SetTargetFriend ( pszName, 5 ) ;
			m_DlgMain.m_DlgMsgSend.SetMsgText ( pszText ) ;
		}
		break ;
	case 490:
		{
			DWORD dwData = 0 ;
			bool bFound = m_DlgMain.m_DlgInduct.TestDragonBall ( &dwData ) ;
			if ( bFound )
			{
				g_objHero.SendItemAction71 () ;
				break ;
			}
			m_DlgMain.m_DlgInduct.EnableWindow ( true ) ;
			m_DlgMain.m_DlgInduct.m_nBuy = dwData ;
			m_DlgMain.m_DlgInduct.SetState ( 1 ) ;
		}
		break ;
	case 491:
		{
			DWORD dwData = 0 ;
			bool bFound = m_DlgMain.m_DlgInduct.TestDragonBall ( &dwData ) ;
			if ( bFound )
			{
				g_objHero.SendItemAction71 () ;
				break ;
			}
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160538 ) ) ;
		}
		break ;
	case 492:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160536 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 493:
		if ( m_DlgMain.m_DlgInduct.m_bShow )
			m_DlgMain.m_DlgInduct.EnableWindow ( false ) ;
		break ;
	case 496:
		{
			HeroRecord63AC* pRecord = g_objHero.FindRecord63AC ( lParam ) ;
			if ( !pRecord )
				break ;
			char szMsg[256] = "" ;
			char* pszRank = CPlayer::GetRankName ( 603, g_objHero.GetDataEBC () ) ;
			if ( !pszRank )
				break ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160555 ), pRecord->strName.c_str (), pszRank ) ;
			m_DlgConfirm.SetConfirmDlg ( 525, szMsg, 0 ) ;
		}
		break ;
	case 497:
		{
			BOOL bShow522 = m_DlgMain.m_DlgSynName.m_bShow ;
			if ( bShow522 )
			{
				OBJID idTarget = m_DlgMain.m_DlgSynName.m_idMember ;
				g_objHero.SendSyn8C ( idTarget ) ;
				m_DlgMain.m_DlgSynName.EnableWindow ( false ) ;
				break ;
			}
			if ( m_DlgMain.m_DlgSynOfficer.m_bShow )
			{
				OBJID idTarget = m_DlgMain.m_DlgSynOfficer.m_idOfficer ;
				g_objHero.SendSyn8C ( idTarget ) ;
				m_DlgMain.m_DlgSynOfficer.EnableWindow ( false ) ;
			}
		}
		break ;
	case 499:
		if ( lParam )
			g_objHero.SendSyn8A () ;
		else
			g_objHero.SendSyn8B () ;
		break ;
	case 505:
		{
			if ( !m_DlgMain.m_DlgSynOfficer.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 166 ;
				m_DlgMain.m_DlgSynOfficer.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgSynOfficer.m_nMode = lParam ; m_DlgMain.m_DlgSynOfficer.Refresh () ;
		}
		break ;
	case 495:
		{
			if ( !m_DlgMain.m_DlgSynName.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurRDlgID = 165 ;
				m_DlgMain.m_DlgSynName.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgSynName.SetRank ( ( USHORT )lParam ) ;
		}
		break ;
	case 506:
		g_objHero.SendSyn8D () ;
		break ;
	case 508:
		if ( strcmp ( GameDataSetQuery()->GetStr ( 160601 ), "" ) != 0 )
			::ShellExecuteA ( m_hWnd, NULL, GameDataSetQuery()->GetStr ( 160601 ), NULL, NULL, SW_SHOW ) ;
		break ;
	case 504:
		if ( strcmp ( GameDataSetQuery()->GetStr ( lParam ), "" ) != 0 )
			::ShellExecuteA ( m_hWnd, NULL, GameDataSetQuery()->GetStr ( lParam ), NULL, NULL, SW_SHOW ) ;
		if ( g_objHero.QuerySynPrompt ()->IsPromptEmpty () )
		{
			if ( m_DlgMain.m_DlgSynPrompt.m_bShow ) m_DlgMain.m_DlgSynPrompt.EnableWindow ( false ) ;
		}
		break ;
	case 502:
		if ( !g_objHero.QuerySynPrompt ()->IsPromptEmpty () )
			g_objHero.QuerySynPrompt ()->PostPrompt () ;
		else
		{
			m_DlgMain.m_DlgSynPrompt.EnableWindow ( false ) ;
		}
		break ;
	case 509:
		{
			char szMsg[256] = "" ;
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szMsg, pDataSet->GetStr ( 160591 ), pszRank ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 503:
		if ( !m_DlgMain.m_DlgOfficerDatum.m_bShow ) m_DlgMain.m_DlgOfficerDatum.EnableWindow ( true ) ; m_DlgMain.m_DlgOfficerDatum.Refresh () ;
		break ;
	case 510:
		CWnd::GetFocus () ;
		break ;
	case 511:
		m_DlgMain.m_DlgTotemRegister.EnableWindow ( true ) ;
		break ;
	case 538:
		{
			if ( !m_DlgMain.m_DlgContribute.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 177 ;
				m_DlgMain.m_DlgContribute.EnableWindow ( true ) ; m_DlgMain.m_DlgContribute.SetMode ( lParam ) ;
			}
			else
			{
				m_DlgMain.m_DlgContribute.EnableWindow ( false ) ;
			}
		}
		break ;
	case 541:
		{
			BOOL bShow486 = m_DlgMain.m_DlgTotemRegister.m_bShow ;
			if ( !bShow486 )
			{
				m_DlgMain.OpenMonsterDlg486 () ;
				break ;
			}
			m_DlgMain.m_DlgTotemRegister.EnableWindow ( false ) ;
			m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		}
		break ;
	case 542:
		{
			BOOL bShow608 = m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ;
			if ( !bShow608 )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 180 ;
				m_DlgMain.m_DlgCorpsDiplomacy.EnableWindow ( true ) ; m_DlgMain.m_DlgCorpsDiplomacy.SetMode ( 0 ) ;
			}
			else
			{
				m_DlgMain.m_DlgCorpsDiplomacy.EnableWindow ( false ) ;
			}
		}
		break ;
	case 543:
		{
			char szMsg[256] = "" ;
			ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
			ISynTotem* pTotem2 = g_objHero.QuerySynTotem () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			DWORD dwFund = ( DWORD ) pTotem->GetActiveFund () / 10000 ;
			int nData = pTotem2->GetDataB0 () ;
			sprintf ( szMsg, pDataSet->GetStr ( 129327 ), nData, dwFund ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 544:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurMDlgID = 182 ;
		m_DlgMain.m_DlgEudCheckIn.SetMode ( 5 ) ;
		break ;
	case 546:
		m_DlgMain.m_DlgCorpsTotemDetail.m_idEudemon = lParam ; m_DlgMain.m_DlgCorpsTotemDetail.m_nType = m_DlgMain.m_DlgCorpsTotem.m_nType ; m_DlgMain.m_DlgCorpsTotemDetail.m_nMode = 1 ;
		break ;
	case 540:
		{
			BOOL bShow605 = m_DlgMain.m_DlgTotemTips.m_bShow ;
			if ( !bShow605 )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 179 ;
				m_DlgMain.m_DlgTotemTips.EnableWindow ( true ) ; m_DlgMain.m_DlgTotemTips.SetPage ( lParam ) ;
			}
			else
			{
				m_DlgMain.m_DlgTotemTips.EnableWindow ( false ) ;
			}
		}
		break ;
	case 547:
		m_DlgMain.m_DlgCorpsMemberList.m_wRank = ( WORD ) lParam ;
		g_objHero.m_wData6464 = ( WORD ) lParam ;
		if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
			g_objHero.SendName114 () ;
		break ;
	case 548:
		{
			BOOL bShow609 = m_DlgMain.m_DlgCorpsRankChart.m_bShow ;
			if ( !bShow609 )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 185 ;
				m_DlgMain.m_DlgCorpsRankChart.EnableWindow ( true ) ; m_DlgMain.m_DlgCorpsRankChart.SetMode ( lParam ) ;
			}
			else
			{
				m_DlgMain.m_DlgCorpsRankChart.EnableWindow ( false ) ;
			}
		}
		break ;
	case 550:
		{
			DWORD dwPole = RoleDataQueryEx ()->GetTotemPole ( lParam ) ;
			if ( m_DlgMain.m_DlgCorpsTotem.GetSafeHwnd () && m_DlgMain.m_DlgCorpsTotem.m_bShow )
				m_DlgMain.m_DlgCorpsTotem.Highlight ( dwPole ) ;
		}
		break ;
	case 524:
		m_DlgMain.OpenMonsterList1 ( 4 ) ;
		break ;
	case 525:
		m_DlgMain.OpenMonsterList1 ( 5 ) ;
		break ;
	case 526:
		if ( m_DlgMain.m_DlgMonster.m_bShow )
		{
			m_DlgMain.m_DlgMonster.SetContrast ( lParam ) ;
			m_DlgMain.m_DlgMonster.SetMonsterList () ;
		}
		break ;
	case 551:
		g_objHero.ClearRankList () ;
		g_objHero.SendNameRank ( lParam, g_dwHistoryPage ) ;
		m_DlgMain.m_DlgRoseRank.m_nPage = g_dwHistoryPage ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurMDlgID = 186 ;
		m_DlgMain.m_DlgRoseRank.EnableWindow ( true ) ;
		if ( lParam == 1000 )
			m_DlgMain.m_DlgRoseRank.SetMode ( 0 ) ;
		else if ( lParam == 2000 )
			m_DlgMain.m_DlgRoseRank.SetMode ( 1 ) ;
		break ;
	case 553:
		if ( lParam == 0 || lParam == 1 || lParam == 4 || lParam == 7 )
		{
			if ( !m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.OnMainMonster () ;
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
		}
		else if ( lParam == 2 || lParam == 3 )
		{
			if ( !m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.OnMainMonster () ;
		}
		break ;
	case 554:
		if ( m_DlgMain.m_DlgOfferTaxis.m_bShow ) m_DlgMain.m_DlgOfferTaxis.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsRankChart.m_bShow ) m_DlgMain.m_DlgCorpsRankChart.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsMemberList.m_bShow ) m_DlgMain.m_DlgCorpsMemberList.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgEudCheckIn.m_bShow ) m_DlgMain.m_DlgEudCheckIn.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsTotemDetail.m_bShow ) m_DlgMain.m_DlgCorpsTotemDetail.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ) m_DlgMain.m_DlgCorpsDiplomacy.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgTotemTips.m_bShow ) m_DlgMain.m_DlgTotemTips.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgContribute.m_bShow ) m_DlgMain.m_DlgContribute.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsDonate.m_bShow ) m_DlgMain.m_DlgCorpsDonate.EnableWindow ( false ) ;	if ( m_DlgMain.m_DlgContributeRank.m_bShow ) m_DlgMain.m_DlgContributeRank.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsAffiche.m_bShow ) m_DlgMain.m_DlgCorpsAffiche.EnableWindow ( false ) ;
		break ;
	case 607:
		m_DlgMain.m_DlgEnemyFriend.EnableWindow ( true ) ;
		m_DlgMain.m_DlgEnemyFriend.m_ContactListChk.SetCheckValue ( 1 ) ;
		m_DlgMain.m_DlgEnemyFriend.OnEnemyBtnContact () ;
		break ;
	case 608:
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10345 ) ) ;
		CMyShellDlg::SetCmd ( CMD_DATA32 ) ;
		break ;
	case 609:
		m_DlgConfirm.SetConfirmDlg ( 445, m_DlgMain.m_DlgEnemyFriend.GetCurName (), lParam ) ;
		break ;
	case 610:
		g_objHero.DelContact ( lParam, true ) ;
		break ;
	case 611:
		m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( m_DlgMain.m_DlgEnemyFriend.GetCurName () ) ;
		m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
		m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		m_DlgMain.m_DlgMsgReceive.EnableWindow ( false ) ;
		break ;
	case 612:
		{
			CMsgName msg ;
			if ( msg.Create ( 202, "", 0 ) )
			{
				msg.Send () ;
				g_objHero.QueryTeamSearch ()->ClearPlayer () ;
				m_DlgMain.m_DlgTeamPrompt.EnableWindow ( false ) ; m_DlgMain.m_DlgTeamList.EnableWindow ( false ) ;
			}
		}
		break ;
	case 613:
		{
			CMsgName msg ;
			if ( msg.Create ( 203, "", 0 ) )
			{
				msg.Send () ;
				g_objHero.QueryTeamSearch ()->ClearTeam () ;
				m_DlgMain.m_DlgTeamPrompt.EnableWindow ( false ) ;
				m_DlgMain.m_DlgTeamSearch.EnableWindow ( false ) ;
			}
		}
		break ;
	case 614:
		m_DlgMain.m_DlgTeamPrompt.EnableWindow ( lParam ) ;
		break ;
	case 615:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
			if ( pInfo && pInfo->m_dwData2C != 0 )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127482 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 453, szMsg, lParam ) ;
			}
			else
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160308 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 505, szMsg, lParam ) ;
			}
		}
		break ;
	case 627:
		m_DlgCost.EnableWindow ( lParam ) ;
		break ;
	case 636:
		if ( lParam >= 1000 )
		{
			DWORD dwDataE8 = m_DlgMain.m_DlgCandidate.GetChosen () ;
			DWORD dwDataE4 = m_DlgMain.m_DlgCandidate.GetKind () ;
			FeatureHubQuery ()->SendMsg1040Act2 ( dwDataE8, dwDataE4 ) ;
		}
		else
		{
			char szMsg[256] = "" ;
			int nKind = m_DlgMain.m_DlgCandidate.GetKind () ;
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetInfoByIndex ( lParam ) ;
			if ( !pInfo )
				break ;
			if ( pInfo->nType != 0 )
			{
				const char* pszKind = CounsellorQuery ()->GetKindName ( nKind ) ;
				const char* pszOwn = CounsellorQuery ()->GetKindName ( pInfo->nType / 10 ) ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127414 ), pInfo->strName.c_str (), pszOwn, pszKind ) ;
			}
			else
			{
				COUNSELLOR_INFO* pActive = CounsellorQuery ()->GetActiveByKind ( nKind ) ;
				if ( pActive )
				{
					const char* pszKind = CounsellorQuery ()->GetKindName ( pActive->nType / 10 ) ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127415 ), pActive->strName.c_str (), pszKind, pInfo->strName.c_str () ) ;
				}
				else
				{
					const char* pszKind = CounsellorQuery ()->GetKindName ( nKind ) ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127416 ), pInfo->strName.c_str (), pszKind ) ;
				}
			}
			m_DlgConfirm.SetConfirmDlg ( 450, szMsg, lParam ) ;
		}
		break ;
	case 637:
		if ( lParam >= 1000 )
		{
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( lParam - 1000 ) ;
			if ( !pInfo )
				break ;
			FeatureHubQuery ()->SendMsg1040Act3 ( pInfo->idEudemon ) ;
		}
		else
		{
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( lParam ) ;
			if ( !pInfo )
				break ;
			char szMsg[256] = "" ;
			const char* pszKind = CounsellorQuery ()->GetKindName ( lParam ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127423 ), pInfo->strName.c_str (), pszKind ) ;
			m_DlgConfirm.SetConfirmDlg ( 452, szMsg, lParam ) ;
		}
		break ;
	case 638:
		if ( lParam == -1 )
		{
			CounsellorQuery ()->ClearInfo () ;
			if ( m_DlgMain.m_DlgCandidate.m_bShow )
			{
				m_DlgMain.m_DlgCandidate.SetPage ( 1 ) ;
				m_DlgMain.m_DlgCandidate.ClearList () ;
			}
			if ( m_DlgConfirm.m_bShow )
				m_DlgConfirm.EnableWindow ( false ) ;
		}
		else if ( lParam == 0 )
		{
			if ( m_DlgMain.m_DlgCandidate.m_bShow )
				m_DlgMain.m_DlgCandidate.SetAppoint ( false ) ;
		}
		else
		{
			m_DlgMain.m_DlgCandidate.SetPage ( 1 ) ;
			m_DlgMain.m_DlgCandidate.SetKind ( lParam ) ;
			m_DlgMain.m_DlgCandidate.SetAppoint ( true ) ;
		}
		break ;
	case 639:
		if ( lParam != -1 )
			break ;
		if ( m_DlgMain.m_DlgCounsellor.m_bShow ) m_DlgMain.m_DlgCounsellor.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCandidate.m_bShow )
			m_DlgMain.m_DlgCandidate.EnableWindow ( false ) ;
		break ;
	case 640:
		if ( m_DlgMain.m_DlgCounsellor.m_bShow ) { m_DlgMain.m_DlgCounsellor.ClearChoice ( lParam ) ; m_DlgMain.m_DlgCounsellor.UpdateSlots () ; }
		break ;
	case 642:
		{
			if ( lParam <= 0 )
				break ;
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( lParam ) ;
			if ( pInfo )
				g_objHero.SendAction263D ( pInfo->idEudemon ) ;
			char szMsg[255] = "" ;
			const char* pszKind = CounsellorQuery ()->GetKindName ( lParam ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160222 ), pszKind ) ;
			m_DlgConfirm.SetConfirmDlg ( 454, szMsg, lParam ) ;
		}
		break ;
	case 643:
		{
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( lParam ) ;
			if ( !pInfo )
				break ;
			if ( g_objHero.GetMoney () < 10000 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160231 ) ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
				break ;
			}
			g_objHero.QueryRecordMap ()->Clear () ;
			int nTime = pInfo->dwTime - 360000 ;
			std::string strData1 = "" ;
			std::string strData2 = GameDataSetQuery()->GetStr ( 160201 ) ;
			char szName[256] = "" ;
			DynamicRankInfo* pRank = RoleDataQuery ()->GetDynamicRankInfo ( lParam * 100 + 6000060 ) ;
			if ( !pRank )
				strcpy ( szName, "NULL" ) ;
			else
			{
				strncpy ( szName, GameDataSetQuery()->GetStr ( 146047 + lParam ), 256 ) ;
				UINT uLen = pRank->setStr[3].size () ;
				szName[uLen < 256 ? uLen : 256] = 0 ;
			}
			strData1 = szName ;
			if ( strData1.size () > 0 )
			{
				m_DlgMain.m_DlgEudemonRank.SetRankInfo ( nTime, 60, strData1.c_str (), strData2.c_str () ) ;
				g_objHero.SendAction266B ( pInfo->idEudemon, 60, nTime > 100 ? 10 : 0 ) ;
			}
			m_DlgMain.m_DlgEudemonRank.m_idEudemon = pInfo->idEudemon ;
		}
		break ;
	case 644:
		{
			char szMsg[256] = "" ;
			const char* pszKind = CounsellorQuery ()->GetKindName ( lParam ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127425 ), pszKind ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 641:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
			if ( pInfo && ( ( BYTE ) pInfo->m_usData2E4[7] & 8 ) && pInfo->m_dwData2C )
				g_objHero.SendItemAction77 ( pItem->GetID () ) ;
			if ( m_DlgMain.m_DlgPetAnima.m_bShow ) m_DlgMain.m_DlgPetAnima.EnableWindow ( false ) ;
		}
		break ;
	case 655:
		m_DlgMain.CloseCurDlg ( 0 ) ;
		if ( !m_DlgMain.m_DlgMonster.m_bShow )
			m_DlgMain.OnMainMonster () ;
		m_DlgMain.m_uCurMDlgID = 217 ;
		if ( !m_DlgMain.m_DlgStarBreed.m_bShow ) m_DlgMain.m_DlgStarBreed.EnableWindow ( true ) ;
		FeatureHubQuery ()->SendMsg1035Act7 ( g_objHero.GetID (), 0 ) ;
		break ;
	case 657:
		if ( lParam == -1 )
		{
			FeatureHubQuery ()->SendMsg1035Act6 () ;
			break ;
		}
		if ( lParam <= 0 || lParam >= 100 )
			break ;
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127582 ), ( 100 - lParam ) * 15 ) ;
			m_DlgConfirm.SetConfirmDlg ( 456, szMsg, 0 ) ;
		}
		break ;
	case 656:
		{
			char szMsg[256] = "" ;
			int nData = m_DlgMain.m_DlgStarBreed.GetStar () ;
			if ( lParam == 20 )
			{
				int nLevel = m_DlgMain.m_DlgStarBreed.GetProgress20 ( false ) ;	int nMax = nLevel < 80 ? nLevel + 20 : 100 ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127535 ), nData, nLevel, nMax ) ;
			}
			else if ( lParam == 21 )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127538 ), nData, 0, 100 ) ;
			else if ( lParam == 2120 )
			{
				int nLevel = m_DlgMain.m_DlgStarBreed.GetProgress20 ( false ) ;	int nMax = nLevel < 80 ? nLevel + 20 : 100 ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127569 ), 20, nLevel, nMax ) ;
			}
			else if ( lParam == 2021 )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127690 ), nData, 0, 100 ) ;
			m_DlgConfirm.SetConfirmDlg ( 455, szMsg, lParam ) ;
		}
		break ;
	case 659:
		{
			DWORD dwData1DC = m_DlgMain.m_DlgStarBreed.GetPetItemID () ;
			if ( m_DlgMain.m_DlgStarBreed.m_bShow ) m_DlgMain.m_DlgStarBreed.UpdateBars () ;
			if ( lParam == 20 || lParam == 2120 )
				FeatureHubQuery ()->SendMsg1035Act3 ( g_objHero.GetID (), dwData1DC ) ;
			else if ( lParam == 21 )
				FeatureHubQuery ()->SendMsg1035Act2 ( g_objHero.GetID (), dwData1DC ) ;
		}
		break ;
	case 664:
		{
			if ( m_DlgMain.m_DlgEmotion.m_bShow )
			{
				m_DlgMain.m_DlgEmotion.EnableWindow ( false ) ;
				m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
				break ;
			}
			if ( m_DlgLog.IsWindowVisible () )
				m_DlgLog.ShowWindow ( SW_HIDE ) ;
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
			m_DlgMain.m_DlgEmotion.EnableWindow ( true ) ;
			if ( lParam <= 0 )
				break ;
			if ( m_DlgMain.m_DlgAct.m_bShow )
				m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
			CRect rect ;
			m_DlgMain.m_DlgEmotion.GetDlgRect ( rect ) ;
			int nPosX = HIWORD ( lParam ) ;
			int nPosY = LOWORD ( lParam ) ;
			CRect rcDlg ;
			rcDlg.SetRect ( nPosX, nPosY, nPosX + rect.right - rect.left, nPosY - rect.top + rect.bottom ) ;
			CMyShellDlg::ScreenToClient ( rcDlg ) ;
			m_DlgMain.m_DlgEmotion.MoveWindow ( rcDlg, TRUE ) ;
			m_DlgMain.m_DlgEmotion.m_nTarget = 2 ;
		}
		break ;
	case 665:
		{
			if ( !m_DlgMain.m_DlgEnemyFriend.m_bShow )
				m_DlgMain.m_DlgEnemyFriend.EnableWindow ( true ) ;
			int nState = m_DlgMain.m_DlgEnemyFriend.GetShowMode () ;
			if ( nState == 1 )
				break ;
			m_DlgMain.m_DlgEnemyFriend.m_EnemyListChk.SetCheckValue ( 1 ) ;
			m_DlgMain.m_DlgEnemyFriend.SetTrackMode ( 1 ) ;
			m_DlgMain.m_DlgEnemyFriend.OnEnemyBtnEnemy () ;
		}
		break ;
	case 666:
		{
			if ( lParam == 0 )
			{
				m_DlgConfirm.SetConfirmDlg ( 457, NULL, 0 ) ;
				break ;
			}
			if ( lParam < 0 || lParam > atoi ( GameDataSetQuery()->GetStr ( 127639 ) ) )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127640 ), 0 ) ;
				break ;
			}
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127631 ), lParam ) ;
			DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 127629 ), NULL, 16 ) ;
			bool bAdd = m_DlgMain.m_DlgAdEdit.AddName ( szMsg ) ;
			if ( bAdd )
				FeatureHubQuery ()->SetEntry208 ( 2, lParam, szMsg, dwColor, 1 ) ;
		}
		break ;
	case 667:
		{
			CEnemy* pEnemy = g_objHero.GetEnemyByName ( m_DlgMain.m_DlgEnemyFriend.GetCurName () ) ;
			if ( !pEnemy )
				break ;
			DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 127630 ), NULL, 16 ) ;
			bool bAdd = m_DlgMain.m_DlgAdEdit.AddName ( pEnemy->GetName () ) ;
			if ( bAdd )
				FeatureHubQuery ()->SetEntry208 ( 3, pEnemy->GetID (), pEnemy->GetName (), dwColor, 1 ) ;
		}
		break ;
	case 668:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			if ( !m_DlgMain.m_DlgAdEdit.m_bShow )
				break ;
			DWORD dwColor = FeatureHubQuery ()->GetColor21C ( 0 ) ;
			char szMsg[256] = "" ;
			if ( pItem->IsEquipment () && !pItem->TestStatus ( 1 ) )
			{
				switch ( pItem->GetTypeID () % 10 )
				{
				case 1:
					dwColor = FeatureHubQuery ()->GetColor21C ( 1 ) ;
					sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 10130 ), pItem->GetName () ) ;
					break ;
				case 2:
					dwColor = FeatureHubQuery ()->GetColor21C ( 2 ) ;
					sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 10131 ), pItem->GetName () ) ;
					break ;
				case 3:
					dwColor = FeatureHubQuery ()->GetColor21C ( 3 ) ;
					sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 10132 ), pItem->GetName () ) ;
					break ;
				case 4:
					dwColor = FeatureHubQuery ()->GetColor21C ( 4 ) ;
					sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 10133 ), pItem->GetName () ) ;
					break ;
				default:
					sprintf ( szMsg, "%s", pItem->GetName () ) ;
					break ;
				}
			}
			else
				sprintf ( szMsg, "%s", pItem->GetName () ) ;
			if ( pItem->GetAddition () > 0 )
			{
				char szAdd[256] = "" ;
				sprintf ( szAdd, "(+%d)", pItem->GetAddition () ) ;
				strcat ( szMsg, szAdd ) ;
			}
			bool bAdd = m_DlgMain.m_DlgAdEdit.AddName ( szMsg ) ;
			if ( bAdd )
				FeatureHubQuery ()->SetEntry208 ( 0, lParam, szMsg, dwColor, 1 ) ;
		}
		break ;
	case 669:
		{
			CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
			if ( !pItem )
				break ;
			if ( !m_DlgMain.m_DlgAdEdit.m_bShow )
				break ;
			DWORD dwColor = FeatureHubQuery ()->GetColor21C ( 0 ) ;
			char szMsg[256] = "" ;
			char szRank[256] = "" ;
			if ( pItem->GetData278 () == 1 )
			{
				dwColor = FeatureHubQuery ()->GetColor21C ( 5 ) ;
				strcpy ( szRank, GameDataSetQuery()->GetStr ( 127628 ) ) ;
			}
			const char* pszRank = pItem->GetRankName () ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127634 ), pItem->GetMonsterName (), pszRank, szRank ) ;
			bool bAdd = m_DlgMain.m_DlgAdEdit.AddName ( szMsg ) ;
			if ( bAdd )
				FeatureHubQuery ()->SetEntry208 ( 1, lParam, szMsg, dwColor, 1 ) ;
		}
		break ;
	case 670:
		{
			const MarketTargetInfo* pInfo = RoleDataQueryEx ()->FindMarketTarget ( lParam ) ;
			if ( !pInfo )
				break ;
			g_objHero.QueryAutoRun ()->Start ( pInfo->nPosX, pInfo->nPosY, pInfo->strName.c_str (), true ) ;
		}
		break ;
	case 658:
		if ( lParam == -1 )
		{
			int nLevel = m_DlgMain.m_DlgStarBreed.GetProgress20 ( false ) ;
			if ( nLevel >= 85 )
				this->PostMessage ( WM_MY_MESSAGE, 658, nLevel + 1000 ) ;
			else
				this->PostMessage ( WM_MY_MESSAGE, 656, 20 ) ;
			break ;
		}
		{
			int nRate = lParam % 1000 ;
			if ( nRate <= 0 || nRate >= 100 )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127691 ), ( 100 - nRate ) * 15, nRate ) ;
			m_DlgConfirm.SetConfirmDlg ( 460, szMsg, lParam ) ;
		}
		break ;
	case 696:
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			if ( !m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.OnMainMonster () ;
			m_DlgMain.m_DlgMonster.SetData1E0 ( 1 ) ;
			BYTE ucDataE0 = m_DlgMain.m_DlgMonster.m_btMode ;
			if ( !ucDataE0 )
				m_DlgMain.m_DlgMonster.SetMonsterList () ;
			m_DlgMain.m_uCurMDlgID = 222 ;
			if ( !m_DlgMain.m_DlgEudemonOrb.m_bShow )	m_DlgMain.m_DlgEudemonOrb.EnableWindow ( true ) ;
			if ( m_DlgMain.m_DlgCounsellor.m_bShow ) m_DlgMain.m_DlgCounsellor.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgMonsterStorage.m_bShow )
				m_DlgMain.m_DlgMonsterStorage.EnableWindow ( false ) ;
		}
		break ;
	case 697:
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			if ( !m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.OnMainMonster () ;
			m_DlgMain.m_DlgMonster.SetData1E0 ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 222 ;
			if ( !m_DlgMain.m_DlgEudemonOrb.m_bShow )	m_DlgMain.m_DlgEudemonOrb.EnableWindow ( true ) ;	if ( m_DlgMain.m_DlgCounsellor.m_bShow ) m_DlgMain.m_DlgCounsellor.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgMonsterStorage.m_bShow )
				m_DlgMain.m_DlgMonsterStorage.EnableWindow ( false ) ;
			BOOL bFound = m_DlgMain.m_DlgEudemonOrb.SetItem ( lParam, -1 ) ;
			if ( !bFound )
				break ;
			m_DlgMain.m_DlgMonster.SetData1E4 ( lParam ) ;
			BYTE ucDataE0 = m_DlgMain.m_DlgMonster.m_btMode ;
			if ( !ucDataE0 )
				m_DlgMain.m_DlgMonster.SetMonsterList () ;
		}
		break ;
	case 698:
		if ( lParam == -1 )
		{
			if ( m_DlgMain.m_DlgEudemonOrb.m_bShow ) { OBJID idCall = m_DlgMain.m_DlgEudemonOrb.GetCallItem () ; m_DlgMain.m_DlgEudemonOrb.PutMaterial ( idCall, m_DlgMain.m_DlgEudemonOrb.GetFocusIndex () ) ; }
			break ;
		}
		m_DlgConfirm.SetConfirmDlg ( 461, GameDataSetQuery()->GetStr ( 127775 ), 0 ) ;
		break ;
	case 699:
		{
			BOOL bShow683 = m_DlgMain.m_DlgEudemonOrb.m_bShow ;
			if ( !bShow683 )
				m_DlgMain.m_DlgMonster.SetData1E0 ( 0 ) ;
			m_DlgMain.m_DlgMonster.SetData1E4 ( lParam ) ;
		}
		if ( m_DlgMain.m_DlgMonster.m_bShow )
		{
			BYTE ucDataE0 = m_DlgMain.m_DlgMonster.m_btMode ;
			if ( !ucDataE0 )
				m_DlgMain.m_DlgMonster.SetMonsterList () ;
		}
		break ;
	case 700:
		{
			BOOL bShow683 = m_DlgMain.m_DlgEudemonOrb.m_bShow ;
			if ( !bShow683 )
				break ;
			OBJID idSource = m_DlgMain.m_DlgEudemonOrb.GetPetItem () ;
			if ( !g_objHero.GetItemBySource ( idSource, 0 ) )
				break ;
			char szMsg[256] = "" ;
			int nAmount = m_DlgMain.m_DlgEudemonOrb.GetNeedLevel ( lParam ) ;
			BOOL bData = m_DlgMain.m_DlgEudemonOrb.GetNeedType ( lParam ) ;
			if ( !bData )
			{
				if ( !nAmount )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127792 ) ) ;
				else
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127794 ), nAmount ) ;
			}
			else
			{
				if ( !nAmount )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127791 ) ) ;
				else
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127793 ), nAmount ) ;
			}
			char szText[256] = "" ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 127787 ) ) ;
			strcat ( szText, szMsg ) ;
			CMyShellApp::StringChange ( szText, 0 ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szText, 0 ) ;
		}
		break ;
	case 701:
		{
			CItem* pItem = g_objHero.GetItemBySource ( lParam, 0 ) ;
			if ( !pItem )
				break ;
			char szMsg[256] = "" ;
			int nMoney = 0 ;
			int nRate = 0 ;
			int nIndex = 0 ;
			int nData = pItem->GetData0B4 () ;
			if ( pItem->IsType9899 () )
			{
				CMyShellDlg::GetParent ()->PostMessage ( WM_MY_MESSAGE, 699, nIndex ) ;
				if ( nData < 300 )
				{	nMoney = 3500 ;	nRate = 70 ;	nIndex = 1 ;	}
				else if ( nData < 600 )
				{	nMoney = 4000 ;	nRate = 70 ;	nIndex = 2 ;	}
				else if ( nData < 900 )
				{	nMoney = 4500 ;	nRate = 70 ;	nIndex = 3 ;	}
				else if ( nData < 1000 )
				{	nMoney = 5500 ;	nRate = 70 ;	nIndex = 3 ;	}
			}
			else
			{
				if ( nData < 300 )
				{
					const char* pszText = GameDataSetQuery()->GetStr ( 127796 ) ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127789 ), 5, 50, pszText ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
					break ;
				}
				if ( nData < 600 )
				{	nIndex = 2 ;	nMoney = 2000 ;	nRate = 70 ;	}
				else if ( nData < 900 )
				{	nIndex = 3 ;	nMoney = 3500 ;	nRate = 70 ;	}
				else if ( nData < 1000 )
				{	nIndex = 3 ;	nMoney = 5500 ;	nRate = 70 ;	}
			}
			const char* pszText = GameDataSetQuery()->GetStr ( 127795 + nIndex ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127788 ), nMoney / 100, nRate, pszText ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case 702:
		{
			if ( g_objHero.GetEmoney () < 29 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 127801 ) ;
				break ;
			}
			if ( ( UINT ) g_objHero.QueryInstruct ()->GetMask90Digit ( 6 ) >= 9 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 127807 ) ;
				break ;
			}
			CMagic* pMagic = g_objHero.GetMagic ( lParam ) ;
			if ( !pMagic )
				break ;
			DWORD dwLevel = pMagic->GetLevel () ;
			DWORD dwExp = pMagic->GetExp () ;
			MagicTypeInfo infoMagic ;
			int nNeed = pMagic->GetData5A8 () ;
			if ( !nNeed )
				break ;
			int nValue = dwExp * nNeed / pMagic->GetNextLevelExp () + 600 ;
			while ( nValue >= nNeed )
			{
				nValue -= nNeed ;
				dwLevel++ ;
				CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->GetIDType (), dwLevel, infoMagic ) ;
				if ( !infoMagic.dwExpRequired || !infoMagic.dwData5A8 )
				{
					nNeed = 0 ;
					break ;
				}
				nNeed = infoMagic.dwData5A8 ;
			}
			char szMsg[256] = "" ;
			if ( !nNeed )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127803 ) ) ;
			else
			{
				double dPercent = ( double ) nValue * 100.0f / ( double ) nNeed ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127802 ), dwLevel + 1, dPercent ) ;
			}
			m_DlgConfirm.SetConfirmDlg ( 462, szMsg, pMagic->GetIDType () ) ;
		}
		break ;
	case 703:
		FeatureHubQuery ()->SendNameF8 ( lParam ) ;
		break ;
	case 704:
		{
			char szName[256] = "" ;
			m_DlgMain.m_DlgExePeople.GetSelName ( szName ) ;
			m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( szName ) ;
			m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		}
		break ;
	case 705:
		m_DlgMain.m_DlgExePeople.EnableWindow ( m_DlgMain.m_DlgExePeople.m_bShow ? false : true ) ;
		break ;
	case 706:
		if ( lParam == -1 )
		{
			::PostCmd ( ::CMD_NORMAL + 486, -1 ) ;
			FeatureHubQuery ()->SendNameF3 () ;
			break ;
		}
		m_DlgConfirm.SetConfirmDlg ( 463, GameDataSetQuery()->GetStr ( 127736 ), 0 ) ;
		break ;
	case 708:
		m_DlgConfirm.SetConfirmDlg ( 464, GameDataSetQuery()->GetStr ( 127741 ), lParam ) ;
		break ;
	case 707:
		m_DlgMain.SetData14777C ( 0 ) ;
		if ( lParam == -1 )
			FeatureHubQuery ()->SendNameFB () ;
		else
			m_DlgDelay.EnableWindow ( false ) ;
		g_objHero.ClrStatus ( USERSTATUS_CANNOTMOVE ) ;
		break ;
	case 709:
		m_DlgConfirm.SetConfirmDlg ( 902, GameDataSetQuery()->GetStr ( 161422 ), lParam ) ;
		break ;
	case 710:
		m_DlgConfirm.SetConfirmDlg ( 901, GameDataSetQuery()->GetStr ( 161422 ), 0 ) ;
		break ;
	case 711:
		{
			int nAmount = FeatureHubQuery ()->GetEntry2F8Amount () ;
			for ( int i = 0 ; i < nAmount ; i++ )
			{
				CItem* pItem = g_objHero.GetItem ( FeatureHubQuery ()->GetEntry2F8ByIndex ( i ), false ) ;
				if ( pItem && pItem->IsRecommendEquipment () )
				{
					IFeatureHub* pHub = FeatureHubQuery () ;
					pHub->SendItem120 ( pItem->GetID (), 0 ) ;
				}
			}
		}
		break ;
	case 712:
		if ( lParam )
			FeatureHubQuery ()->SendItem120 ( lParam, 0 ) ;
		break ;
	case 16:
	case 39:
	case 52:
	case 54:
	case 60:
	case 61:
	case 62:
	case 75:
	case 76:
	case 77:
	case 85:
	case 98:
	case 99:
	case 106:
	case 112:
	case 113:
	case 123:
	case 127:
	case 134:
	case 137:
	case 138:
	case 139:
	case 145:
	case 261:
	case 345:
	case 346:
	case 419:
		break ;
	default:
		CMyShellDlg::OnMyMessageEx ( wParam, lParam ) ;
		break ;
	}
	return 0 ;
}

void CMyShellDlg::OnTimer(UINT_PTR nIDEvent)
{
	if ( nIDEvent == 1000 )
	{
		if ( m_bDlgMove )
			CMyShellDlg::MoveDlg( ) ;
		return ;
	}

	static DWORD dwTicks = 0;
	dwTicks ++;

	if ( m_DlgLogin.m_bShow )
		m_DlgLogin.TickRandKey () ;
	if ( g_uStatus == _STATUS_NORMAL )
	{
		if (GetParent() && GetParent()->IsIconic())
		{
			if (dwTicks%5 != 0)
				return;
		}
		else
		{
			HWND hWnd = ::GetForegroundWindow () ;
			if (GetParent() && hWnd != GetParent()->m_hWnd
					&& dwTicks%3 != 0)
				return;
		}
	}

	static volatile bool bInLoop = false;
	if (nIDEvent == 1 && !bInLoop)
	{
		bInLoop = true;
		try
		{
			CMyShellDlg::Process () ;
		}
		catch ( _EXCEPTION_POINTERS e )
		{
			::DumpError ( e.ExceptionRecord, e.ContextRecord, NULL ) ;
		}
		bInLoop = false;
	}	if ( m_DlgLogin.m_bShow ) m_DlgLogin.TickRandKey () ;
	CDialog::OnTimer(nIDEvent);
}

void CMyShellDlg::ShowUseItemEffect ()
{
	CMyPos pPosWorld,pPosBg;
	g_objGameMap.Screen2World(m_EffectExItemPos.x,m_EffectExItemPos.y , pPosWorld.x, pPosWorld.y);
	g_objGameMap.World2Bg(pPosWorld.x, pPosWorld.y, pPosBg.x, pPosBg.y );
	m_EffectExItem.Process();
	m_EffectExItem.Show(pPosBg.x, pPosBg.y, NULL);
}

void CMyShellDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ( ::PtInRect ( &m_DlgMain.m_rcMsg, point ) && !m_DlgMain.m_DlgMsgReceive.m_bShow && g_objGameMsg.GetLeaveWordAmount ( 0 ) )
		this->PostMessage ( WM_MY_MESSAGE, 86, 4000 ) ;

	m_bLbuttonDown = false ;
	m_bRbuttonDown = false ;

	m_dwLastBtnDTime = 0 ;
	m_bAutoMagicAtk = false ;
	this->SendMessage ( WM_SETCURSOR, 0, 0 ) ;

	CDialog::OnLButtonUp(nFlags, point);
}

void CMyShellDlg::OpenNewsLink ( const char* pszLink )
{
	if ( pszLink == NULL || strlen ( pszLink ) == 0 )
		return ;
	std::vector<std::string>& setText = RoleDataQueryEx ()->GetNewsChannel ()->setText ;
	int nAmount = setText.size () ;
	for ( int i = 0; i < nAmount; i ++ )
	{
		if ( strstr ( pszLink, setText[i].c_str () ) )
		{
			CShellExecuteThread objThread ;
			objThread.Execute ( NULL, NULL, pszLink, NULL, NULL, SW_SHOW ) ;
			return ;
		}
	}
}

HBRUSH CMyShellDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CMyShellDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	BOOL bSetAni = false;
	switch ( m_uCmd )
	{
	case CMD_FRDMAKE:
	case CMD_DATA28:
	case CMD_DATA32:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData39618C.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_TEMJOIN:
	case CMD_TEMINVITE:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3961CC.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_FACJOIN:
	case CMD_FACINVITE:
	case CMD_DATA25:
	case CMD_DATA26:
	case CMD_DATA29:
		::SetCursor ( NULL ) ;
		SetCursorAni ( "FacCursor" ) ;
		bSetAni = true;
		break ;
	case CMD_TRADE:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData39619C.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_MPCCOURT:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3960DC.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_DELNPC:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3960EC.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_NPCEQUIP:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData39617C.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_TEACHERREQ:
	case CMD_STUDENTREQ:
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3961BC.c_str () ) ;
		bSetAni = true;
		break;
	case CMD_USEITEMTO:
	case CMD_DATA33:
	case CMD_DATA34:
		::SetCursor(NULL);
		SetCursorAni("GemCursor");
		bSetAni = true;
		break;
	case CMD_ADDALLY:
	case CMD_DATA27:
		::SetCursor(NULL);
		SetCursorAni ( m_strData3961AC.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_FLOWER:
		::SetCursor(NULL);
		SetCursorAni("Flower");
		bSetAni = true;
		break ;
	case CMD_COMBAT:
		::SetCursor(NULL);
		SetCursorAni("CombatCursor");
		bSetAni = true;
		break ;
	case CMD_DATA30:
	case CMD_DATA31:
		::SetCursor(NULL);
		SetCursorAni ( m_strData3961DC.c_str () ) ;
		bSetAni = true;
		break ;
	case CMD_DATA35:
		::SetCursor(NULL);
		SetCursorAni("ItemToPlayer");
		bSetAni = true;
		break ;
	default:
		SetCursorAni("");
		break ;
	}

	CPoint 	point;
	GetCursorPos(&point);
	CMyPos posMouse;
	::MouseCheck(posMouse.x, posMouse.y);

	CRect rect;
	CMyShellDlg::GetWindowRect(rect);
	posMouse.x +=rect.left;
	posMouse.y +=rect.top;

	if (point.x == posMouse.x && point.y == posMouse.y && !g_bPickUp && !m_bIconFix && !m_dwData395E24)
	{
		bSetAni |= CMyShellDlg::SetGameCursor();
	}
	if ( g_bPickUp )
	{
		::SetCursor ( NULL ) ;
		SetCursorAni("");
	}
	else if ( m_bIconFix )
	{
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3960FC.c_str () ) ;
	}
	else if ( m_dwData395E24 )
	{
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData39611C.c_str () ) ;
	}
	else if ( !bSetAni && m_DlgMain.m_DlgTeleport.IsPicking () )
	{
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData3961EC.c_str () ) ;
	}
	else if ((m_bLbuttonDown || m_bRbuttonDown) && bSetAni == false)
		::SetCursor( m_hCursorPointDown );
	else if (( m_bLbuttonHold || m_bRbuttonHold) && bSetAni == false)
		::SetCursor( m_hCursorPointDown );
	else if ( bSetAni == false)
		::SetCursor ( m_hCursorPoint ) ;
	return true ;
}

void CMyShellDlg::OnPaint()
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

HCURSOR CMyShellDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CMyShellDlg::ReturnToLogin ()
{
	if ( m_bLogin )
	{
		if ( m_DlgMain.m_DlgIPlandin.m_bShow )
			m_DlgMain.m_DlgIPlandin.EnableWindow ( false ) ;
		if ( m_btData60 )
		{
			m_btData60 = 0 ;
			m_DlgEudemonName.EnableWindow ( false ) ;
		}
		if ( m_DlgMain.m_DlgBillboardList.m_bShow )
		{
			m_DlgMain.m_DlgBillboardList.m_nData78 = 0 ;
			m_DlgMain.m_DlgBillboardList.EnableWindow ( false ) ;
		}
		if ( m_DlgMain.m_DlgCastleScene.m_bShow )
			m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) m_DlgMain.m_DlgCorpsTotem.EnableWindow ( false ) ;
		if ( m_BtnDropGoods.IsWindowEnabled () )
			m_BtnDropGoods.EnableWindow ( false ) ;
		if ( m_BtnData39621C.IsWindowEnabled () )
			m_BtnData39621C.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgReturnClaim.m_bShow ) m_DlgMain.m_DlgReturnClaim.EnableWindow ( false ) ;
		if ( m_BtnData396A08.IsWindowEnabled () )
			m_BtnData396A08.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgItemLockTip.IsWindowEnabled () || m_DlgMain.m_DlgItemLockTip.m_bShow )
			m_DlgMain.m_DlgItemLockTip.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgItemLockList.IsWindowEnabled () || m_DlgMain.m_DlgItemLockList.m_bShow )
			m_DlgMain.m_DlgItemLockList.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgTraderApply.IsWindowEnabled () || m_DlgMain.m_DlgTraderApply.m_bShow )
			m_DlgMain.m_DlgTraderApply.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCardShow.IsWindowEnabled () || m_DlgMain.m_DlgCardShow.m_bShow )
			m_DlgMain.m_DlgCardShow.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgExeSkillBook.m_bShow ) m_DlgMain.m_DlgExeSkillBook.EnableWindow ( false ) ;
		HeroStatusTipsQuery ()->Clear () ;
		RealmStatusTipsQuery ()->Clear () ;
		CastleManagerQuery ()->Reinit () ;
		ChaterInfoMgrQuery ()->Release () ;
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.CloseCurDlg ( 2 ) ;
		m_DlgMain.CloseNpcDlg () ;
		CMyShellDlg::CloseCurDlg ( 0, 1 ) ;
		m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		m_DlgMain.m_DlgTalk.m_TalkDataCob.SetWindowText ( "" ) ;
		m_DlgMain.WriteRecord () ;
		m_DlgMain.m_LeftBox0.RemoveIcon ( 0, 0, true ) ;
		m_DlgMain.m_RightBox0.RemoveIcon ( 0, 0, true ) ;
		m_DlgMain.m_nXpShow = 0 ;
		m_DlgMain.m_XpPrg.DelEffect ( "" ) ;
		m_DlgMain.m_DlgQuery.m_DlgSkill.m_bQueryCombie = 1 ;
		m_DlgMain.m_DlgLay.CloseDlg () ;
		m_EffectExItem.Clear () ;
		g_objHero.ClearCombieSkill () ;
		if ( g_objHero.GetTeamMemberAmount () )
			g_objHero.ClearTeamMember () ;
		g_objNetwork.Destroy () ;
		g_objGameMsg.ClearMsg ( true ) ;
		if ( m_DlgMain.GetSafeHwnd () && m_DlgMain.m_DlgChannel.GetSafeHwnd () )
			m_DlgMain.m_DlgChannel.OnChkAll () ;
		g_objGameMsg.DestroyLeaveWord () ;
		g_objGameMsg.DestroyWhisper () ;
		m_MagicID = 0 ;
		if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; }
		if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
		if ( m_DlgMain.m_DlgTeleportTimer.m_bShow ) m_DlgMain.m_DlgTeleportTimer.EnableWindow ( false ) ;
		m_DlgCodeEnter.EnableWindow ( false ) ;
		m_DlgPwdCardActivate.EnableWindow ( false ) ;
		g_uStatus = _STATUS_NONE ;
	}
	m_bExit = false ;
	m_bIconFix = false ;
	m_dwData395E24 = 0 ;
	g_bPickUp = false ;
	m_DlgRoleCreate.EnableWindow ( false ) ;
	m_DlgMain.ClearQuickBar () ;
	m_DlgDelay.EnableWindow ( false ) ;
	m_DlgMain.SetData14777C ( 0 ) ;
	g_objGameMap.Reset () ;
	g_objHero.Reset () ;
	::DXCloseAllMedia () ;
	::DXCloseAllSound () ;
	CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
}

void CMyShellDlg::PlayItemSound ( int nEvent, OBJID id, bool bType )
{
	if ( bType )
	{
		IRoleData* pRoleData = RoleDataQuery();
		const char* pszSound = pRoleData->GetItemSound(nEvent, id);
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
		return;
	}
	CItem* pItem = NULL;
	if ( id )
		pItem = g_objHero.GetItem ( id, true ) ;
	if ( pItem )
	{
		OBJID idType = pItem->GetTypeID () ;
		const char* pszSound = RoleDataQuery()->GetItemSound(nEvent, idType);
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
		return;
	}
	const char* pszSound = RoleDataQuery()->GetItemSound(nEvent, 0);
	RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

void CMyShellDlg::PlayItemTypeSound ( int nEvent, OBJID idType )
{
	if ( !idType )
		return;
	const char* pszSound = RoleDataQuery()->GetItemSound(nEvent, idType);
	RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

void CMyShellDlg::OpenInsHelpDlg()
{
	if (!m_DlgMain.m_DlgInsHelp.m_bShow)
	{
		m_DlgMain.CloseCurDlg(2);
		m_DlgMain.CloseCurDlg(1);
		m_DlgMain.m_uCurMDlgID = 34;
		m_DlgMain.m_DlgInsHelp.EnableWindow(true) ;
	}
	else
	{
		m_DlgMain.m_DlgInsHelp.EnableWindow(false);
		m_DlgMain.m_uCurMDlgID = -1;
	}
}

void CMyShellDlg::OpenMipmap()
{
	BOOL bShow = m_DlgMain.m_DlgMipmap.m_bShow;
	m_DlgMain.m_DlgMipmap.EnableWindow(!bShow);
}

void CMyShellDlg::OpenBigmap()
{
	BOOL bShow = m_DlgMain.m_DlgBigmap.m_bShow;
	if (!bShow)
	{
		m_DlgMain.CloseCurDlg(0);
		m_DlgMain.CloseCurDlg(1);
		m_DlgMain.CloseCurDlg(2);
		m_DlgMain.CloseCurDlg(3);
	}
	m_DlgMain.m_DlgBigmap.EnableWindow(!bShow);
}

void CMyShellDlg::OnMpcGoodsClose()
{
	m_DlgMain.m_DlgMpcGoods.EnableWindow( false ) ;
	if(m_bIconFix)
		m_bIconFix = false;
}

void CMyShellDlg::ProcessMouseHold()
{
	int nMouseX, nMouseY;
	::MouseCheck(nMouseX, nMouseY);
	int nPosX, nPosY;
	g_objGameMap.Mouse2Cell(nMouseX, nMouseY, nPosX, nPosY);
	BOOL bRun = true;
	if(!m_bLbuttonDown )
		bRun = false;
	if(g_objHero.TestStatus(USERSTATUS_GHOST))
		bRun = false;
	if(!g_objHero.QueryAutoRun()->IsRunning() && bRun)
	{
		g_objHero.Run(nPosX, nPosY, true);
	}
	if(!m_bLbuttonDown && g_objHero.GetProfession() == 30 && g_objHero.TestStatus(USERSTATUS_XPFULL) && !g_objHero.IsMagicAttackBusy())
		CMyShellDlg::AttackMagicXp();
}

void CMyShellDlg::OnIconUseGem(OBJID IdGem)
{
	CItem* pItem = g_objHero.GetItem(IdGem);
	if (pItem)
	{
		BOOL bUseSelf = pItem->TestTarget(TARGET_SELF);
		BOOL bUseUser = pItem->TestTarget(TARGET_USER);
		BOOL bUseNone = pItem->TestTarget(TARGET_NONE);
		if (( bUseSelf&& bUseUser) || bUseNone)
			g_objHero.UseItem(pItem->GetID());
		else
		{
			CMyShellDlg::SetCmd ( CMD_USEITEMTO ) ;
			m_IconRealID = pItem->GetID();
		}
	}
}

void CMyShellDlg::ShowAniCursor(char* szCursorAni)
{
	if (!szCursorAni && strlen(szCursorAni)<=0)
		return;
	IAni* pCursorAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, szCursorAni, EXIGENCE_IMMEDIATE ) ;
	if ( pCursorAni )
	{
		CPoint mousePnt;
		CRect rect;
		::GetCursorPos( &mousePnt );
		this->GetWindowRect( rect );
		mousePnt.x -= rect.left;
		mousePnt.y -= rect.top;

		int nAmount = pCursorAni->GetFrameAmount() ;
		int nFrame = (::TimeGet()/200)%nAmount;
		pCursorAni->Show ( nFrame,
					mousePnt.x,
					mousePnt.y);

		if ( m_uCmd == CMD_DATA26 || m_uCmd == CMD_DATA25 || m_uCmd == CMD_FACINVITE || m_uCmd == CMD_DATA29
			|| m_uCmd == CMD_FACJOIN || m_uCmd == CMD_DATA33 || m_uCmd == CMD_DATA34 )
		{
			if ( CMyDialog::s_bMouseMove )
				return ;
			char szTip[256] = "" ;
			if ( m_uCmd == CMD_DATA26 )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 129059 ) ) ;
			else if ( m_uCmd == CMD_DATA25 )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 129060 ) ) ;
			else if ( m_uCmd == CMD_FACINVITE || m_uCmd == CMD_DATA29 )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 160280 ) ) ;
			else if ( m_uCmd == CMD_FACJOIN )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 160283 ) ) ;
			else if ( m_uCmd == CMD_DATA33 )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 161418 ) ) ;
			else if ( m_uCmd == CMD_DATA34 )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 161442 ) ) ;
			if ( ( UINT )( strlen ( szTip ) * 7 + mousePnt.x ) > ( UINT )CMyBitmap::GetScreenWidth () )
				mousePnt.x = CMyBitmap::GetScreenWidth () - ( int )strlen ( szTip ) * 7 ;
			::ShowTipText ( szTip, mousePnt.x, mousePnt.y, ( int )( strlen ( szTip ) / 2 ) + 2, 0xFFFFFFFF, 0 ) ;
		}
		if ( m_dwData395E24 )
		{
			char szTip[256] = "" ;
			strcpy ( szTip, GameDataSetQuery()->GetStr ( 127623 ) ) ;
			if ( ( UINT )( strlen ( szTip ) * 7 + mousePnt.x ) > ( UINT )CMyBitmap::GetScreenWidth () )
				mousePnt.x = CMyBitmap::GetScreenWidth () - ( int )strlen ( szTip ) * 7 ;
			::ShowTipText ( szTip, mousePnt.x, mousePnt.y, ( int )( strlen ( szTip ) / 2 ) + 2, 0xFFFFFFFF, 0 ) ;
		}
	}
}

void CMyShellDlg::SetCursorAni(const char* szAni)
{
	strcpy(m_szCursorAni,szAni);
}

void CMyShellDlg::SetUseItemEffect(int x, int y, OBJID id)
{
	m_EffectExItemPos.x = x;
	m_EffectExItemPos.y = y;
	m_EffectExItem.Clear();
	ItemEffectInfo* pInfo = RoleDataQuery()->GetItemEffectInfo(id);
	if (pInfo)
		m_EffectExItem.Add(pInfo->strEffect0.c_str());
}

void CMyShellDlg::SetMouseMove(int nPosX, int nPosY)
{
	CMyPos posWorld;
	g_objGameMap.Cell2World(nPosX, nPosY, posWorld.x, posWorld.y);

	int nCellX,nCellY;
	g_objGameMap.World2Cell(posWorld.x,posWorld.y,nCellX,nCellY);
	unsigned short* pCellInfo = g_objGameMap.GetCell(nCellX, nCellY);

	if (pCellInfo !=NULL
		&&g_objGameMap.GetGroundMask(nCellX, nCellY) == 0)
	{
		C3DMapEffect* pEffect = C3DMapEffect::CreateNew(posWorld, "mouse");
		g_objGameMap.GetInteractiveLayer()->AddMapObj(pEffect);
	}
}

void CMyShellDlg::UseTeleportItem ( CItem* pItem )
{
	DWORD idMap = pItem->GetData318 () ;
	if ( idMap == 0 )
	{
		g_objHero.m_dwData52B0 = pItem->GetID () ;
		gpDlgShell->PostMessage ( WM_MY_MESSAGE, 226, 1 ) ;
		return ;
	}
	if ( idMap != g_objGameMap.GetID () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141408 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( g_objHero.TestStatus ( USERSTATUS_CRIME ) )
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110105 ), pItem->GetName () ) ;
		g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	g_objHero.SendAction2627 ( pItem->GetID () ) ;
}

BOOL CMyShellDlg::IsTeleportItem ( CItem* pItem )
{
	return pItem->IsMemoryStone () != 0 ;
}

void CMyShellDlg::PlaySoundEvent ( int nEvent )
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

int CMyShellDlg::m_nHotkeyValue [32] ;

HHOOK glhHook ;
CDlgMain* gpDlgMain = NULL ;
CMyShellDlg* gpDlgShell = NULL ;
DWORD	gdwLastTime = 0 ;
int		gnLastCode = 0 ;
LRESULT CALLBACK KeyBoardProc(int nCode,WPARAM wparam,LPARAM lparam)
{
	if ( gpDlgMain->m_DlgSetup.m_DlgHotkey.m_bShow
		&& ( int )::SendMessage ( gpDlgMain->m_DlgSetup.m_DlgHotkey.m_ListHotKeyM.m_hWnd, LB_GETCURSEL, 0, 0 ) >= 0
		&& ( ( wparam >= 48 && wparam <= 90 ) || ( wparam >= 112 && wparam <= 123 ) ) )
	{
		if ( !( lparam & 0x40000000 ) )
			return 0 ;
		MSG msg ;
		msg.hwnd	= gpDlgMain->m_DlgSetup.m_DlgHotkey.m_hWnd ;
		msg.message	= WM_KEYDOWN ;
		msg.wParam	= wparam ;
		msg.lParam	= lparam ;
		gpDlgMain->m_DlgSetup.m_DlgHotkey.PreTranslateMessage ( &msg ) ;
		return 1 ;
	}

	if ( wparam == 13 )
	{
		if ( !gpDlgShell->m_bLogin)
			return true ;
		if ( gpDlgShell->m_DlgLogin.m_bShow || CMyDialog::IsAnyCaptureKey () || ChaterInfoMgrQuery ()->CheckFocus () )
		{
			return CallNextHookEx(glhHook,nCode,13,lparam);
		}
		gpDlgMain->OnShellEnter () ;
		return true ;
	}

	if ( CMyDialog::IsAnyCaptureKey () && wparam != 27 )
	{
			if(wparam <112 || wparam >123)
				return CallNextHookEx(glhHook,nCode,wparam,lparam);
	}
	int nKey = strtol ( GameDataSetQuery()->GetStr ( 160225 ), NULL, 16 ) ;
	if ( nKey == 0 )
		nKey = 9 ;
	if ( (wparam < 16 ||
			( wparam > 18 && wparam < 37 ) ||
				( wparam > 40 && wparam < 48 ) ||
					( wparam > 90 && wparam < 112) ||
						wparam > 123 ) && wparam!= 27 && wparam != ( WPARAM )nKey && wparam != 44 )
		return CallNextHookEx(glhHook,nCode,wparam,lparam);

	BYTE btState[256] ;
	GetKeyboardState ( btState ) ;
	if ( ( btState[VK_SHIFT] & 0x80 ) && wparam == 53 )
		return true;
	int nModifier = ( btState[VK_MENU] >> 7 ) + ( btState[VK_SHIFT] >> 7 ) + ( btState[VK_CONTROL] >> 7 ) ;

	static BOOL bKeyUp = true ;
	if ( !bKeyUp )
	{
		if ( lparam & 0x80000000 )
		{
			bKeyUp = true ;
		}
	}

	if ( gnLastCode == wparam )
	{
		if ( ( TimeGet() - gdwLastTime ) < 200 )
				return CallNextHookEx(glhHook,nCode,wparam,lparam);
		else
			gdwLastTime = TimeGet() ;
	}
	else
	{
		gnLastCode = wparam ;
		gdwLastTime = TimeGet() ;
	}

	if (wparam == 27)
	{
		if ( g_objHero.IsTradeActive() )
		{
			g_objGameMsg.AddMsg( GameDataSetQuery()->GetStr( 10026 ) ) ;
			return true;
		}

		if ( g_bPickUp )
		{
			g_bPickUp = false ;
			gpDlgShell->OnIconDrop( 58 );
			return true;
		}
		if (gpDlgShell->CloseCurDlg ( 1, 1 ) && !gpDlgShell->m_DlgDelay.m_bShow)
		{
			FeatureHubQuery()->SendDataArrayD9 () ;
			CastleManagerQuery()->SendCmd29Zero () ;
			CastleManagerQuery()->SetData24C ( 0 ) ;
			gpDlgShell->m_bExit = true ;
			return true;
		}
	}
	else if ( wparam == ( WPARAM )nKey || ( wparam == 122 && nModifier == 0 ) )
	{
		CMyPos posHero ;
		g_objHero.GetPos ( posHero ) ;
		BOOL bEnabled464 = gpDlgShell->m_DlgMain.m_DlgEudBook.IsWindowEnabled () ;
		if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) && !bEnabled464 )
		{
			BOOL bState = ( g_objHero.QueryStateFlag ()->GetData08 () == 0 ) ;
			g_objHero.QueryStateFlag ()->SetData08 ( bState ) ;
			g_objHero.QueryStateFlag ()->SetState ( bState ) ;
		}
		return CallNextHookEx(glhHook,nCode,wparam,lparam);
	}
	else if ( ( wparam >= 48 && wparam <= 90 ) || ( wparam >= 112 && wparam <= 123 ) || wparam == 18 )
	{
		if ( gpDlgShell->ProcessHotkey ( wparam ) )
			return true ;
	}

	int nIndex = -1;
	int nHotKey = -1;
	switch ( wparam )
	{
	case 37:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkTarget ( SB_LEFT ) ;
			return true ;
		}
		break ;
	case 38:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkChannel ( SB_TOP ) ;
			return true ;
		}
		break ;
	case 39:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkTarget ( SB_RIGHT ) ;
			return true ;
		}
		break ;
	case 40:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkChannel ( SB_BOTTOM ) ;
			return true ;
		}
		break ;
	case 48:
		nIndex = 9 ;
		break ;
	case 49:
		nIndex = 0 ;
		break ;
	case 50:
		nIndex = 1 ;
		break ;
	case 51:
		nIndex = 2 ;
		break ;
	case 52:
		nIndex = 3 ;
		break ;
	case 53:
		nIndex = 4 ;
		break ;
	case 54:
		nIndex = 5 ;
		break ;
	case 55:
		nIndex = 6 ;
		break ;
	case 56:
		nIndex = 7 ;
		break ;
	case 57:
		nIndex = 8 ;
		break ;
	case 112:
		nHotKey = 1 ;
		break ;
	case 113:
		nHotKey = 2 ;
		break ;
	case 114:
		nHotKey = 3 ;
		break ;
	case 115:
		nHotKey = 4;
		break ;
	case 44:
	case 123:
		g_objGameMsg.AddMsg ( ( char* )GameDataSetQuery()->GetStr ( 10067 ) ) ;
		CMyBitmap::ScreenShot ( NULL ) ;
		gdwLastTime = TimeGet() ;
		gpDlgShell->ShowScreenShotEffect () ;
		return true ;
	}
	if ( nIndex != -1 )
	{
		CMyGrid* pGoodBox = NULL ;
		switch ( gpDlgMain->m_btLeftPage )
		{
		case 0:
			pGoodBox = &gpDlgMain->m_LeftBox0 ;
			break ;
		default:
			break ;
		}
		if ( pGoodBox == NULL )
		{
			OutputDebugString ( "物品当前页错误\t" ) ;
			return false ;
		}
		if ( pGoodBox->GetGridAble ( CPoint ( nIndex + 1, 1 ) ) )
		{
			LPARAM lParam = nIndex | pGoodBox->GetIconTypeID ( nIndex ) << 8 ;
			if ( bKeyUp )
			{
				gpDlgShell->OnIconQUse ( lParam ) ;
				bKeyUp = false ;
			}
		}
		return true;
	}
	if (nHotKey != -1)
	{
		if (gpDlgMain->m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_bShow
			|| (gpDlgMain->m_DlgQuery.m_DlgSkill.m_bShow
				&& (gpDlgMain->m_DlgQuery.m_btCurChildDlgID == 2 ||gpDlgMain->m_DlgQuery.m_btCurChildDlgID == 3)))
		{
			int nMagicIndex = gpDlgMain->m_DlgQuery.m_DlgSkill.GetMouseInMagicIndex();
			if (nMagicIndex)
			{
				gpDlgShell->m_PickUpDlgID = 29 ;
				gpDlgShell->m_IconTypeID = gpDlgMain->m_DlgQuery.m_DlgSkill.m_idPickSkill ;
				if ( gpDlgShell->m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 )
				{
					CLifeSkill* pLifeSkill = g_objHero.GetLifeSkill ( gpDlgShell->m_IconTypeID ) ;
					if ( !pLifeSkill->TestTarget ( 8 ) )
					{
						gpDlgShell->SetQUseInfo ( 0, nHotKey ) ;
						return CallNextHookEx(glhHook,nCode,wparam,lparam);
					}
				}
				else
				{
					int nAmount = g_objHero.GetMagicAmount () ;
					for ( int i = 0 ; i < nAmount ; i++ )
					{
						CMagic* pMagic = g_objHero.GetMagicByIndex ( i ) ;
						if ( pMagic->GetIDType () == gpDlgShell->m_IconTypeID
							&& !pMagic->TestTarget ( 8 )
							&& pMagic->m_infoMagicType.dwXp != 1 )
						{
							gpDlgShell->SetQUseInfo ( 0, nHotKey ) ;
							return CallNextHookEx(glhHook,nCode,wparam,lparam);
						}
					}
				}
			}
			else if ( gpDlgMain->m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetMouseMoveIndex () )
			{
				gpDlgMain->m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.SetMouseMoveIndex ( 0 ) ;
				gpDlgShell->m_PickUpDlgID = 77 ;
				gpDlgShell->m_IconTypeID = gpDlgMain->m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetMouseMoveTypeID () ;
				gpDlgShell->SetQUseInfo ( 0, nHotKey ) ;
				return CallNextHookEx(glhHook,nCode,wparam,lparam);
			}
		}
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgShell->AttackMagic ( nHotKey, true ) ;
		}
		else
		{
			gpDlgShell->AttackMagic ( nHotKey, false ) ;
		}
	}
	return CallNextHookEx(glhHook,nCode,wparam,lparam);
}

#include "MsgTalk.h"

void CMyShellDlg::ProcessDayNight ()
{
	DWORD dwNow = TimeGet () + m_dwDayOffset ;
	__int64 i64Now = dwNow ;
	char szDebug[256] = "" ;
	int nDebugY = 200 ;
	if ( FeatureHubQuery ()->GetData4B0 () )
	{
		static bool s_bLogged[6] ;
		sprintf ( szDebug, "颜色过渡: DayStarTick: %I64d, SunriseTime: %I64d, SunsetTime: %I64d, CurTime: %u", g_objHero.m_i64DayStart, g_objHero.m_i64SunRise, g_objHero.m_i64SunSet, dwNow ) ;
		CMyBitmap::ShowString ( 100, nDebugY, 0xFFFF0000, szDebug, NULL, 18, FALSE ) ;
		nDebugY = 220 ;
		const char* pszStage ;
		int nStage ;
		if ( i64Now < g_objHero.m_i64SunRise || i64Now >= g_objHero.m_i64SunSet + 2 * DAY_CHANGE_TIME )
		{
			pszStage = "颜色过渡: sunset+2T---0点---sunrise, 颜色为NightColor 夜晚" ;
			nStage = 0 ;
		}
		else if ( i64Now >= g_objHero.m_i64SunRise + 2 * DAY_CHANGE_TIME && i64Now < g_objHero.m_i64SunSet )
		{
			pszStage = "颜色过渡: sunrise+2T---sunset, 颜色为DayColor 白天" ;
			nStage = 1 ;
		}
		else if ( i64Now < g_objHero.m_i64SunRise + DAY_CHANGE_TIME )
		{
			pszStage = "颜色过渡: sunrise---sunrise+T, 颜色由NightColor---->DawnColor过渡" ;
			nStage = 2 ;
		}
		else if ( i64Now >= g_objHero.m_i64SunRise + DAY_CHANGE_TIME && i64Now < g_objHero.m_i64SunRise + 2 * DAY_CHANGE_TIME )
		{
			pszStage = "颜色过渡: sunrise+T---sunrise+2T, 颜色由DawnColor---->DayColor过渡" ;
			nStage = 3 ;
		}
		else if ( i64Now >= g_objHero.m_i64SunSet && i64Now < g_objHero.m_i64SunSet + DAY_CHANGE_TIME )
		{
			pszStage = "颜色过渡: sunset---sunset+T, 颜色由DayColor--->Nightfall Color过渡" ;
			nStage = 4 ;
		}
		else
		{
			pszStage = "颜色过渡: sunset+T---sunset+2T, 颜色由Nightfall Color--->NightColor过渡" ;
			nStage = 5 ;
		}
		CMyBitmap::ShowString ( 100, 220, 0xFFFF0000, pszStage, NULL, 18, FALSE ) ;
		if ( FeatureHubQuery ()->GetData4B0 () && !s_bLogged[nStage] )
		{
			WriteTimeLog ( "vtDay.log", pszStage ) ;
			s_bLogged[nStage] = true ;
		}
		if ( m_btDayColor )
			g_objGameMap.SetARGB ( m_dwDayColor ) ;
		if ( m_nDayMode == 1 )
		{
			g_objGameMap.SetARGB ( 0xFFFFFFFF ) ;
			return ;
		}
		else if ( m_nDayMode == 2 )
		{
			g_objGameMap.SetARGB ( 0xFF9999FF ) ;
			return ;
		}
	}

	GameMapFileInfo* pInfo = GetGameMapFile ( g_objGameMap.GetIDDoc () ) ;
	if ( pInfo == NULL )
	{
		m_dwData3C4324 = 0 ;
		return ;
	}

	char szSound[256] ;
	if ( g_objHero.m_i64SunRise != 0 && i64Now < g_objHero.m_i64SunRise + 60000 )
		m_btDayNotice[0] = 0 ;
	else if ( !m_btDayNotice[0] )
	{
		m_btDayNotice[0] = 1 ;
		RoleDataQuery ()->PlaySound ( pInfo->strDaySound.c_str (), 0, 100, 0, 0, 100 ) ;
		if ( FeatureHubQuery ()->GetData4B0 () )
		{
			nDebugY += 20 ;
			memset ( szSound, 0, sizeof ( szSound ) ) ;
			sprintf ( szSound, "Play Day Sound: %s, At Time: %u", pInfo->strDaySound.c_str (), g_objHero.m_i64SunRise + 60000 ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			WriteTimeLog ( "vtDay.log", "Play Day Sound" ) ;
		}
	}
	if ( g_objHero.m_i64DayStart != 0 && i64Now < g_objHero.m_i64DayStart + 300000 )
		m_btDayNotice[1] = 0 ;
	else if ( !m_btDayNotice[1] )
	{
		m_btDayNotice[1] = 1 ;
		RoleDataQuery ()->PlaySound ( pInfo->strNightSound.c_str (), 0, 100, 0, 0, 100 ) ;
		if ( FeatureHubQuery ()->GetData4B0 () )
		{
			nDebugY += 20 ;
			memset ( szSound, 0, sizeof ( szSound ) ) ;
			sprintf ( szSound, "Play Night Sound 1: %s, At Time: %u", pInfo->strNightSound.c_str (), g_objHero.m_i64DayStart + 300000 ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			WriteTimeLog ( "vtDay.log", "Play Night Sound 1" ) ;
		}
	}
	if ( g_objHero.m_i64DayStart != 0 && i64Now < g_objHero.m_i64DayStart + 3300000 )
		m_btDayNotice[2] = 0 ;
	else if ( !m_btDayNotice[2] )
	{
		m_btDayNotice[2] = 1 ;
		RoleDataQuery ()->PlaySound ( pInfo->strNightSound.c_str (), 0, 100, 0, 0, 100 ) ;
		if ( FeatureHubQuery ()->GetData4B0 () )
		{
			nDebugY += 20 ;
			memset ( szSound, 0, sizeof ( szSound ) ) ;
			sprintf ( szSound, "Play Night Sound 2: %s, At Time: %u", pInfo->strNightSound.c_str (), g_objHero.m_i64DayStart + 3300000 ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			WriteTimeLog ( "vtDay.log", "Play Night Sound 2" ) ;
		}
	}
	if ( g_objHero.m_i64DayStart != 0 && m_i64DayTime == 0 )
		m_i64DayTime = g_objHero.m_i64DayStart ;
	if ( g_objHero.m_i64DayStart != 0 && g_objHero.m_i64DayStart != m_i64DayTime )
	{
		m_i64DayTime = g_objHero.m_i64DayStart ;
		RoleDataQuery ()->PlaySound ( pInfo->strNightSound.c_str (), 0, 100, 0, 0, 100 ) ;
		if ( FeatureHubQuery ()->GetData4B0 () )
		{
			memset ( szSound, 0, sizeof ( szSound ) ) ;
			nDebugY += 20 ;
			sprintf ( szSound, "Play Night Sound 3: %s, At Time Zero", pInfo->strNightSound.c_str () ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			g_objGameMsg.AddMsg ( szSound ) ;
			WriteTimeLog ( "vtDay.log", "Play Night Sound 3: At Time Zero" ) ;
		}
	}

	if ( !pInfo->bSwitch )
	{
		m_dwData3C4324 = pInfo->dwDay ;
		return ;
	}
	if ( !g_objHero.m_bSceneColorDirty )
		return ;
	BOOL bRest ;
	m_dwData3C4324 = GetDayColor ( i64Now, g_objHero.m_i64SunRise, g_objHero.m_i64SunSet, pInfo->dwNight, pInfo->dwDawn, pInfo->dwDay, pInfo->dwNightFall, bRest ) ;
	if ( bRest )
		g_objHero.m_bSceneColorDirty = 0 ;
	if ( FeatureHubQuery ()->GetData4B0 () )
	{
		memset ( szSound, 0, sizeof ( szSound ) ) ;
		sprintf ( szSound, "CoverColor: %x", m_dwData3C4324 ) ;
		CMyBitmap::ShowString ( 100, nDebugY + 20, 0xFFFF0000, szSound, NULL, 18, FALSE ) ;
	}
	g_objGameMap.SetARGB ( gpDlgShell->m_dwData3C4324 ) ;
}

void CMyShellDlg::NextDayNightMode ()
{
	m_nDayMode = ( m_nDayMode + 1 ) % 3 ;
	if ( m_nDayMode == 0 )
		g_objHero.m_bSceneColorDirty = 1 ;
}

void CMyShellDlg::StartGame()
{
	m_DlgLogin.DestroyFlash () ;
	if ( m_DlgLogin.IsWindowVisible () )
		m_DlgLogin.ShowWindow ( SW_HIDE ) ;
	if ( !m_bLogin )
	{
		m_bLogin = true ;
		( ( CMyShellApp* )AfxGetApp () )->m_bLogin = m_bLogin ;

		CRect rect ;

		MSGAREA_INFO info ;
		info.pos.x = 20 ;
		info.pos.y = 620 ;
		info.strFont = GameDataSetQuery()->GetStr ( 10049 ) ;
		info.wFontWidth = 7 ;
		info.wFontHeight = 14 ;
		info.wArea = 2 ;
		g_objGameMsg.SetAreaInfo ( 2, info ) ;
		info.pos.x = 2 ;
		info.pos.y = 150 ;
		info.wArea = 1 ;
		g_objGameMsg.SetAreaInfo ( 1, info ) ;

		CMyPos pos;
		pos.x=20;
		pos.y=620;
		g_objGameMsg.SetNorAreaShowStates( pos, 715 ) ;
		g_objGameMsg.SetShowLines(5);
		g_objGameMsg.SetShowLinesEx(5,5) ;

		m_DlgTask.Register ( IDD_DIALOG_TASK, this, 0, 0 ) ;
		m_DlgTask.GetDlgRect( rect ) ;
		m_DlgTask.SetDlgPos( (CMyBitmap::GetScreenWidth () - 512)/2,
							  135,
							  480,
							  rect.Height() ) ;
		m_DlgTask.ShowWindow( SW_SHOW ) ;
		m_DlgTask.EnableWindow( false ) ;

		m_DlgMain.Register ( IDD_MAIN_DIALOG, this, 0, 0 ) ;
		m_DlgMain.GetDlgRect ( rect ) ;
		m_DlgMain.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width(),
							   CMyBitmap::GetScreenHeight () - rect.Height(),
							   rect.Width(),
							   rect.Height() ) ;
		m_DlgMain.ReSetDlgRgn(false);
		m_DlgMain.ShowWindow ( SW_SHOW ) ;

		m_DlgMain.m_DlgMipmap.EnableWindow() ;
		m_DlgMain.m_DlgTalk.EnableWindow() ;

		m_DlgMain.m_DlgGroup.SetGroupContain () ;
		m_DlgMain.m_DlgMonsterHeads.ResetCallMonster();
		m_DlgMain.m_DlgMonster.ResetMonsterDlg();
		m_DlgMain.m_DlgMonsterHeads.EnableWindow () ;

		CMyShellDlg::GetWindowRect ( rect ) ;
		CRect PrgRect ;

		m_DlgMain.m_DlgTalk.m_TalkSendBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[1] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_EmotionListBtn.GetWindowRect(PrgRect);
		m_StaticPoint[2] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_TalkClearBtn.GetWindowRect(PrgRect);
		m_StaticPoint[3] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_ViewEquipBtn.GetWindowRect(PrgRect);
		m_StaticPoint[4] = CPoint ( PrgRect.left - rect.left + 20, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_TalkPkChk.GetWindowRect(PrgRect);
		m_StaticPoint[5] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_TalkActBtn.GetWindowRect(PrgRect);
		m_StaticPoint[6] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_DlgTalk.m_HideGoodBox.GetWindowRect(PrgRect);
		m_StaticPoint[7] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_ExpPrg.GetWindowRect(PrgRect);
		m_StaticPoint[8] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;

		m_DlgMain.m_rcMsg.left = 20 ;
		m_DlgMain.m_rcMsg.top = CMyBitmap::GetScreenHeight () - 110 ;
		m_DlgMain.m_rcMsg.right = m_DlgMain.m_rcMsg.left + 20 ;
		m_DlgMain.m_rcMsg.bottom = m_DlgMain.m_rcMsg.top + 15 ;

		m_DlgMain.m_DlgGroup.m_GroupImg1.GetWindowRect(PrgRect);
		m_DlgMain.m_DlgGroup.m_ImgRect[0] = CRect (PrgRect.left - rect.left, PrgRect.top - rect.top,
			PrgRect.right - rect.left,PrgRect.bottom - rect.top);

		m_DlgMain.m_DlgGroup.m_GroupImg2.GetWindowRect(PrgRect);
		m_DlgMain.m_DlgGroup.m_ImgRect[1] = CRect (PrgRect.left - rect.left, PrgRect.top - rect.top,
			PrgRect.right - rect.left,PrgRect.bottom - rect.top);

		m_DlgMain.m_DlgGroup.m_GroupImg3.GetWindowRect(PrgRect);
		m_DlgMain.m_DlgGroup.m_ImgRect[2] = CRect (PrgRect.left - rect.left, PrgRect.top - rect.top,
			PrgRect.right - rect.left,PrgRect.bottom - rect.top);

		m_DlgMain.m_DlgGroup.m_GroupImg4.GetWindowRect(PrgRect);
		m_DlgMain.m_DlgGroup.m_ImgRect[3] = CRect (PrgRect.left - rect.left, PrgRect.top - rect.top,
			PrgRect.right - rect.left,PrgRect.bottom - rect.top);

		glhHook = SetWindowsHookEx ( WH_KEYBOARD,
									 KeyBoardProc,
									 NULL,
									 GetCurrentThreadId() );
		if ( glhHook != NULL )
		{
			gpDlgMain = &m_DlgMain ;
		}
		m_i64DayTime = 0 ;
		m_btDayColor = 0 ;
		m_btDayNotice[0] = 1 ;
		m_btDayNotice[1] = 1 ;
		m_btDayNotice[2] = 1 ;
		m_dwDayOffset = 0 ;
	}
	else
	{
		m_DlgMain.m_DlgGroup.SetGroupContain () ;
		m_DlgMain.m_DlgMonsterHeads.ResetCallMonster();
		m_DlgMain.m_DlgMonster.ResetMonsterDlg();
		m_DlgMain.m_DlgMonsterHeads.EnableWindow (true);
		m_DlgMain.m_DlgXp.ShowWindow(SW_HIDE);
		m_DlgMain.m_DlgXp.SetBooth ( false ) ;
	}
	m_DlgMain.m_DlgMipmap.EnableAlcBtn ( false ) ;
	CMyShellDlg::HideDlg607 () ;
	m_MagicID = 0 ;
	m_bAutoMagicAtk = false ;
	m_AutoMagicID = 0 ;
	m_AutoTargetID = 0 ;
	m_nDropIndex = 0 ;
	m_DlgMain.m_bReacord = false;
	m_PickUpDlgID = 0 ;
	if ( m_pDlgMindCompete ) m_pDlgMindCompete->SlideUp ( 1 ) ;
	if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.SlideClose ( 1 ) ;
	CMyShellDlg::PostMessage ( WM_MY_MESSAGE, 371, 0 ) ;
	m_DlgLogin.m_strPassword.SetString ( "" ) ;
	m_DlgLogin.SetVariable ( "VAR_LOGINPASS", "" ) ;
	m_dwData396204 = 1 ;
	if ( g_objHero.m_dwData63A4 )
	{
		HWND hWnd = ::FindWindowA ( "#32770", "TesterMate" ) ;
		if ( hWnd )
		{
			struct { DWORD dwData ; char szText[128] ; } info ;
			memset ( &info, 0, sizeof ( info ) ) ;
			info.dwData = g_objHero.m_dwData63A8 ;
			m_DlgLogin.m_strAccount.GetString ( info.szText, 127 ) ;
			COPYDATASTRUCT cds ;
			cds.dwData	= 2000 ;
			cds.cbData	= sizeof ( info ) ;
			cds.lpData	= &info ;
			::SendMessageA ( hWnd, WM_COPYDATA, 0, ( LPARAM )&cds ) ;
		}
	}
	m_DlgMain.m_DlgMonster.SetData301FC ( 1 ) ;
	m_DlgMain.m_DlgMonster.SetData30208 ( 0 ) ;
	m_DlgMain.m_dwData36DF64 = 0 ;
	CMyShellDlg::SetFocus () ;
}

void CMyShellDlg::CreateRole ( BYTE btRoleType )
{
	m_DlgRoleCreate.EnableWindow(true) ;
	m_DlgRoleCreate.SetFocus () ;
}

void CMyShellDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::s_bMouseMove = FALSE ;
	MouseSet(point.x, point.y, 0);
	if (!g_bPickUp && !m_bIconFix && !m_dwData395E24)
		CMyShellDlg::SetGameCursor();

	CDialog::OnMouseMove(nFlags, point);
}

BOOL CMyShellDlg::SetGameCursor()
{
	CMyPos Pos = { 0, 0 };
	if ( !g_bPickUp && g_objGameMap.GetFocusMapItem (Pos) != NULL )
	{
		::SetCursor ( NULL ) ;
		SetCursorAni ( m_strData39612C.c_str () ) ;
		return true ;
	}

	CPlayer* pTarget	=g_objPlayerSet.GetFocusPlayer( 0 );
	if ( pTarget == NULL )
	{
		CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet () ;
		if ( pRealmSet != NULL )
			pRealmSet->m_idSel = 0 ;
		return false ;
	}

	if ( pTarget->IsPlayer ()
			&& strcmp ( g_objHero.GetMate (), pTarget->GetName () ) == 0
			&& !pTarget->m_objEffect.TestEffect ( "interface017" ) )
	{
		pTarget->m_objEffect.Add ( "interface017", 0, 0, 0, 0 ) ;
	}

	if ( ( pTarget->IsNpc () || ( pTarget->GetID () >= 4000000002u && pTarget->GetID () <= 4000079999u ) )
					 && !pTarget->IsMonster()
					 &&	!g_bPickUp )
	{
		NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(pTarget->GetLook());
		if(pInfo && pInfo->bMouseSign)
		{
			switch ( pTarget->GetRoleType() )
			{
			case _ROLE_STONE_MINE:
				::SetCursor(NULL);
				SetCursorAni("StoneCursor");
				break;
			case _ROLE_SHOPKEEPER_NPC:
			case _ROLE_TASK_NPC:
			case 126:
				::SetCursor ( NULL ) ;
				SetCursorAni ( m_strData39616C.c_str () ) ;
				break ;
			case _ROLE_BOOTH_NPC:
			case _ROLE_BOOTH_FLAG_NPC:
			case 33:
			case 34:
				::SetCursor ( NULL ) ;
				SetCursorAni ( m_strData39615C.c_str () ) ;
				break ;
			case _ROLE_SYNFLAG_NPC:
			case 26:
			case 124:
				{
					::SetCursor(NULL);
					OBJID idWarSyn = ( pTarget->GetRoleType () == 10 ) ? CorpsWarQuery ()->GetPoleId () : CorpsWarQuery ()->GetLandId () ;
					if ( g_objHero.GetSydicateID () != ID_NONE && idWarSyn == g_objHero.GetSydicateID () )
						SetCursorAni("NpcCursor");
					else
						SetCursorAni("PkCursor");
				}
				break ;
			case _ROLE_WEAPONGOAL_NPC:
			case _ROLE_MAGICGOAL_NPC:
			case _ROLE_BOWGOAL_NPC:
				::SetCursor(NULL);
				SetCursorAni("PkCursor");
				break ;
			case 125:
				{
					::SetCursor(NULL);
					CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet () ;
					if ( pRealmSet != NULL )
						pRealmSet->m_idSel = pTarget->GetID () ;
				}
				break ;
			default:
				::SetCursor(NULL);
				SetCursorAni("NpcCursor");
				break ;
			}
		}
	}
	else if (pTarget->IsMonster() && m_uCmd != CMD_USEITEMTO)
	{
		::SetCursor(NULL);
		SetCursorAni("PkCursor");
	}
	else
	{
		if ( m_uCmd == CMD_NORMAL && !pTarget->IsMyPet())
		{
			switch ( g_objHero.GetPkMode () )
			{
			case 0:
			case 4:
				if ( !g_bPickUp )
				{
					::SetCursor( NULL ) ;
					SetCursorAni("PkCursor");
				}
				break ;
			case 2:
				if ( !g_objHero.IsTeamMember ( pTarget->GetID () )  && !g_bPickUp )
				{
					::SetCursor( NULL ) ;
					SetCursorAni("PkCursor");
				}
				break ;
			default:
				break ;
			}
		}
		else if ( m_uCmd == CMD_TEMJOIN || m_uCmd == CMD_TEMINVITE )
		{
			::SetCursor ( NULL ) ;
			SetCursorAni ( m_strData3961CC.c_str () ) ;
		}
	}
	return true ;
}

const int CHAR_WIDTH = 6 ;

struct SHELL_TIP_LINE
{
	DWORD		dwColor ;
	std::string	strText ;
} ;

static bool s_bLastSeconds = false ;

void CMyShellDlg::ShowTalentMsg ( OBJID idItem, DWORD idTalent )
{
	std::vector<SHELL_TIP_LINE> setLine ;
	SHELL_TIP_LINE infoLine ;
	char szText[256] = "" ;

	TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo ( idTalent ) ;
	if ( pInfo == NULL )
		return ;

	infoLine.dwColor = 0xFF00FF00 ;
	infoLine.strText = pInfo->strName ;
	setLine.push_back ( infoLine ) ;

	sprintf ( szText, GameDataSetQuery()->GetStr ( 127036 ), pInfo->wData4 ) ;
	infoLine.dwColor = 0xFFFFFF00 ;
	infoLine.strText = szText ;
	setLine.push_back ( infoLine ) ;

	CPet* pPet = g_objHero.GetPetByItem ( idItem, 0 ) ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem != NULL && pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 && ( WORD )pInfo->nData3[7] != 0 )
	{
		infoLine.dwColor = 0xFFFF0000 ;
		infoLine.strText = GameDataSetQuery()->GetStr ( 127037 ) ;
	}
	else
	{
		infoLine.dwColor = 0xFF0000FF ;
		if ( ( WORD )pInfo->nData3[7] == 0 )
			infoLine.strText = GameDataSetQuery()->GetStr ( 127038 ) ;
		else if ( ( WORD )pInfo->nData3[7] == 1 )
			infoLine.strText = GameDataSetQuery()->GetStr ( 127039 ) ;
	}
	setLine.push_back ( infoLine ) ;

	if ( pPet != NULL )
	{
		infoLine.dwColor = 0xFFFFFFFF ;
		int nTime = ( WORD )pInfo->nData2[8] - TimeGet () ;
		nTime += pPet->GetCoolDownTime ( ( USHORT )idTalent ) ;
		if ( nTime > 0 )
		{
			nTime /= 1000 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127040 ), nTime ) ;
			infoLine.strText = szText ;
			if ( nTime < 5000 && s_bLastSeconds )
				infoLine.dwColor = 0xFFFF0000 ;
			setLine.push_back ( infoLine ) ;
		}
	}

	infoLine.dwColor = 0xFFFFFFFF ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127041 ), ( WORD )pInfo->nData1[7] ) ;
	infoLine.strText = szText ;
	setLine.push_back ( infoLine ) ;

	infoLine.dwColor = 0xFFFFFFFF ;
	if ( ( DWORD )pInfo->nData3[3] > 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127042 ), pInfo->nData3[3] ) ;
		infoLine.strText = szText ;
		setLine.push_back ( infoLine ) ;
	}

	infoLine.dwColor = 0xFFFFFF00 ;
	std::vector<std::string> setNote ;
	SplitText ( pInfo->strNote, setNote ) ;
	for ( UINT i = 0; i < setNote.size (); i++ )
	{
		infoLine.strText = setNote[i] ;
		setLine.push_back ( infoLine ) ;
	}

	CMySize FontSize ;
	CMyBitmap::GetFontSize ( FontSize ) ;
	int nPosX, nPosY ;
	if ( m_dwMsgDlgOwner == 106 )
	{
		nPosX = m_MsgDlgPnt.x + 32 ;
		nPosY = m_MsgDlgPnt.y + 32 ;
	}
	else
	{
		nPosX = m_MsgDlgPnt.x - FontSize.iWidth * 20 / 2 ;
		nPosY = m_MsgDlgPnt.y - ( FontSize.iHeight + 2 ) * ( int )setLine.size () - FontSize.iHeight ;
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			CRect rect ( 0, 0, nWidth, nHeight ) ;
			pAni->ShowEx ( 0, nPosX, nPosY, &rect, FontSize.iWidth * 20 + 4, ( FontSize.iHeight + 2 ) * setLine.size () + 4 ) ;
		}
	}
	for ( UINT j = 0; j < setLine.size (); j++ )
		CMyBitmap::ShowString ( nPosX + 2, nPosY + ( FontSize.iHeight + 2 ) * j + 2, setLine[j].dwColor, setLine[j].strText.c_str () ) ;
}

void CMyShellDlg::ShowMsgDlg()
{
	static UINT uiDT;

	if (uiDT != m_uMsgDlgType)
	{
		m_bInJustNow = true;
		uiDT = m_uMsgDlgType;
	}

	switch ( m_uMsgDlgType )
	{
	case 11:
		{
			switch ( m_dwMsgDlgOwner )
			{
			case 63:
				{
					BOOL bMonsterData1E8 = m_DlgMain.m_DlgMonster.HasForgetFocus () ;
					if ( bMonsterData1E8 )
						break ;
					CItem* pItem = g_objHero.GetListItem ( m_DlgMain.m_DlgMonster.GetCurMonster (), 0 ) ;
					DWORD dwType = m_DlgMain.m_DlgMonster.m_GriSkill.GetIconTypeID ( m_DlgMain.m_DlgMonster.m_GriSkill.GetMouseMoveIndex () ) ;
					if ( pItem == NULL || !m_DlgMain.m_DlgMonster.m_bShow )
						break ;
					if ( dwType == 0 )
					{
						CMyShellDlg::ShowTextTip ( GameDataSetQuery()->GetStr ( 160088 ) ) ;
						return ;
					}
					if ( dwType == 255 )
					{
						CMyShellDlg::ShowTextTip ( GameDataSetQuery()->GetStr ( 160089 ) ) ;
						return ;
					}
					CMyShellDlg::ShowTalentMsg ( pItem->GetID (), dwType ) ;
				}
				break ;
			case 128:
				{
					CItem* pItem = g_objHero.GetListItem ( m_DlgMain.m_DlgMonsterStorage.GetCurMonster (), 0 ) ;
					DWORD dwType = m_DlgMain.m_DlgMonsterStorage.m_GriSkill.GetIconTypeID (
							m_DlgMain.m_DlgMonsterStorage.m_GriSkill.GetMouseMoveIndex () ) ;
					if ( pItem == NULL || !m_DlgMain.m_DlgMonsterStorage.m_bShow )
						break ;
					if ( dwType == 0 )
					{
						CMyShellDlg::ShowTextTip ( GameDataSetQuery()->GetStr ( 160088 ) ) ;
						return ;
					}
					if ( dwType == 255 )
					{
						CMyShellDlg::ShowTextTip ( GameDataSetQuery()->GetStr ( 160089 ) ) ;
						return ;
					}
					CMyShellDlg::ShowTalentMsg ( pItem->GetID (), dwType ) ;
				}
				break ;
			case 106:
				{
					DWORD dwType = m_DlgMain.m_DlgMonsterTalent.m_GriSkill.GetIconTypeID (
							m_DlgMain.m_DlgMonsterTalent.m_GriSkill.GetMouseMoveIndex () ) ;
					if ( m_DlgMain.m_DlgMonsterTalent.m_bShow )
						CMyShellDlg::ShowTalentMsg ( m_DlgMain.m_DlgMonsterTalent.GetMonster (), dwType ) ;
				}
				break ;
			case 82:
				{
					CMyGrid* pGrid = NULL ;
					if ( m_DlgMain.m_btRightPage == 0 )
						pGrid = &m_DlgMain.m_RightBox0 ;
					QUseInfo* pInfo = NULL ;
					for ( DWORD i = 0; i < m_DlgMain.m_deqQUse.size (); i++ )
					{
						pInfo = m_DlgMain.m_deqQUse[i] ;
						if ( pInfo != NULL && pInfo->dwType == 5 && pInfo->nPos == ( int )pGrid->GetMouseMoveIndex () )
							break ;
					}
					CMyShellDlg::ShowTalentMsg ( pInfo->dwData, ( DWORD )pInfo->nCell ) ;
				}
				break ;
			case 77:
				{
					DWORD dwIndex = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetMouseMoveIndex () ;
					DWORD dwRow = dwIndex ;
					if ( dwIndex > 5 )
						dwRow = dwIndex - 5 ;
					int nCell = ( dwRow - 1 ) * 5 ;
					if ( dwIndex == 0 )
						break ;
					if ( !m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetGridAbleByIndex ( nCell ) )
						break ;
					CMySize FontSize ;
					CMyBitmap::GetFontSize ( FontSize ) ;
					char strText[256] = "" ;
					int nLine = 1 ;
					sprintf ( strText, GameDataSetQuery()->GetStr ( 60003 ), dwIndex ) ;
					int nMagic1 = nCell + 1 ;
					if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic1 ) )
						nLine++ ;
					int nMagic2 = nCell + 2 ;
					if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic2 ) )
						nLine++ ;
					int nMagic3 = nCell + 3 ;
					if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic3 ) )
						nLine++ ;
					int nMagic4 = nCell + 4 ;
					if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic4 ) )
						nLine++ ;
					nLine += 2 ;

					int nPosY = m_MsgDlgPnt.y - FontSize.iHeight - 12 ;
					int nPosX = ( 36 - ( int )strlen ( strText ) * CHAR_WIDTH - 10 ) / 2 ;
					IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp != NULL )
						{
							int nHeight = pBmp->GetHeight () ;
							int nWidth = pBmp->GetWidth () ;
							CRect rect ( 0, 0, nWidth, nHeight ) ;
							pAni->ShowEx ( 0, m_MsgDlgPnt.x + nPosX, m_MsgDlgPnt.y - FontSize.iHeight - 1 - 17, &rect,
								strlen ( strText ) * CHAR_WIDTH + 20, ( FontSize.iHeight + 2 ) * nLine + 2 ) ;
						}
					}
					else
						RoleDataQuery()->ShowInfoBack ( m_MsgDlgPnt.x + nPosX, m_MsgDlgPnt.y - FontSize.iHeight - 1 - 17,
							strlen ( strText ) * CHAR_WIDTH + 20, ( FontSize.iHeight + 2 ) * nLine + 2 ) ;
					CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY, 0xffffff, strText ) ;

					MagicTypeInfo infoMagic ;
					nLine = 1 ;
					DWORD dwDelay = 0 ;
					OBJID idMagic = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic1 ) ;
					if ( idMagic )
					{
						CMagic::s_objMagicData.GetMagicTypeInfo ( idMagic, 0, infoMagic ) ;
						if ( infoMagic.dwDelay > dwDelay )
							dwDelay = infoMagic.dwDelay ;
						sprintf ( strText, "%s", infoMagic.szName ) ;
						CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY + ( FontSize.iHeight + 2 ) * nLine, 0xffffff, strText ) ;
						nLine++ ;
					}
					idMagic = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic2 ) ;
					if ( idMagic )
					{
						CMagic::s_objMagicData.GetMagicTypeInfo ( idMagic, 0, infoMagic ) ;
						if ( infoMagic.dwDelay > dwDelay )
							dwDelay = infoMagic.dwDelay ;
						sprintf ( strText, "%s", infoMagic.szName ) ;
						CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY + ( FontSize.iHeight + 2 ) * nLine, 0xffffff, strText ) ;
						nLine++ ;
					}
					idMagic = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic3 ) ;
					if ( idMagic )
					{
						CMagic::s_objMagicData.GetMagicTypeInfo ( idMagic, 0, infoMagic ) ;
						if ( infoMagic.dwDelay > dwDelay )
							dwDelay = infoMagic.dwDelay ;
						sprintf ( strText, "%s", infoMagic.szName ) ;
						CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY + ( FontSize.iHeight + 2 ) * nLine, 0xffffff, strText ) ;
						nLine++ ;
					}
					idMagic = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetIconTypeID ( nMagic4 ) ;
					if ( idMagic )
					{
						CMagic::s_objMagicData.GetMagicTypeInfo ( idMagic, 0, infoMagic ) ;
						if ( infoMagic.dwDelay > dwDelay )
							dwDelay = infoMagic.dwDelay ;
						sprintf ( strText, "%s", infoMagic.szName ) ;
						CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY + ( FontSize.iHeight + 2 ) * nLine, 0xffffff, strText ) ;
						nLine++ ;
					}
					sprintf ( strText, GameDataSetQuery()->GetStr ( 60002 ), dwDelay ) ;
					CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5, nPosY + ( FontSize.iHeight + 2 ) * nLine, 0xffffff, strText ) ;
				}
				break ;
			case 8:
				{
					DWORD dwIndex = m_DlgMain.m_DlgPlayerTaskUp.m_GridTaskItem.GetPickUpRealID () ;
					CItem* pItem = g_objHero.GetItem( dwIndex, true ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgPlayerTaskUp.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
				}
				break;
			case 9:
				{
					DWORD dwIndex = m_DlgMain.m_DlgPlayerTaskView.m_GridItem.GetMouseMoveIndex();
					if (g_objHero.m_infoTask.infoItem[dwIndex].idItemType
						&& m_DlgMain.m_DlgPlayerTaskView.m_bShow)
					{
						OBJID idTask = g_objHero.m_infoTask.idTask;
						OBJID idItemType = g_objHero.m_infoTask.infoItem[dwIndex].idItemType;
						CItem pTaskItem;
						if (pTaskItem.Create(idTask,idItemType))
							CMyShellDlg::ShowMessage ( &pTaskItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break;
			case 67:
				{
					DWORD dwIndex = m_DlgMain.m_DlgMonsterHatch.m_GridEggs.GetMouseMoveIndex();
					CItem* pItem = g_objHero.GetPackageItemByIndex(dwIndex);
					if (pItem != NULL && m_DlgMain.m_DlgMonsterHatch.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break;
			case 62:
				{
					DWORD dwIndex = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetPackage2ItemByIndex ( dwIndex ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 142:
				if ( !m_DlgConfirm.m_bShow )
				{
					CItem* pItem = g_objHero.GetPackageItem ( m_DlgMain.m_DlgHatchBatch.GetData2318 () ) ;
					if ( !pItem )
						pItem = g_objHero.GetItem ( m_DlgMain.m_DlgHatchBatch.GetData2318 (), true ) ;
					if ( !pItem )
						pItem = g_objHero.GetItem1C00 () ;
					if ( pItem && m_DlgMain.m_DlgHatchBatch.m_bShow )
					{
						if ( pItem->GetTypeID () % 10000000 / 10000 == 107 )
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
						else
							CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 69:
				{
					DWORD dwID = m_DlgMain.m_DlgMonsterImprove.GetSoulStoneID() ;
					CItem* pItem = g_objHero.GetItem(dwID, true) ;
					if ( pItem != NULL && m_DlgMain.m_DlgMonsterImprove.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break;
			case 20:
				{
					DWORD dwIndex = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetMouseMoveIndex () ;
					CItem* pItem = g_objShop.GetItem ( dwIndex ) ;
					if (pItem != NULL && m_DlgMain.m_DlgNpcBuy.m_bShow)
					{
						CRect rect ;
						m_DlgMain.m_DlgNpcBuy.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgNpcBuy.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 137:
				{ CItem* pItem = g_objShop.GetItemByTypeID ( m_DlgMain.m_DlgStoneShop.m_GriGoods.GetMouseMoveTypeID () ) ; if ( pItem != NULL && m_DlgMain.m_DlgStoneShop.m_bShow ) { CRect rect ; m_DlgMain.m_DlgStoneShop.GetDlgRect ( rect ) ; m_MsgDlgOwnerPnt = m_DlgMain.m_DlgStoneShop.m_Pnt ; m_MsgDlgOwnerPnt.x = rect.Width () + 281 ; CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 156:
				{ CItem* pItem = g_objShop.GetItemByTypeID ( m_DlgMain.m_DlgCoatTrade.m_GridCoat.GetMouseMoveTypeID () ) ; if ( pItem != NULL && m_DlgMain.m_DlgCoatTrade.m_bShow ) { CRect rect ; m_DlgMain.m_DlgCoatTrade.GetDlgRect ( rect ) ; m_MsgDlgOwnerPnt = m_DlgMain.m_DlgCoatTrade.m_Pnt ; m_MsgDlgOwnerPnt.x = rect.Width () + 281 ; CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 138:
			case 139:
			case 140:
				{ int nGrid = 0 ; if ( m_DlgMain.m_DlgStoneShop.GetMouseGrid ( &nGrid ) ) { CItem* pItem = g_objShop.GetItem ( m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetMouseMoveIndex () ) ; if ( pItem != NULL && m_DlgMain.m_DlgStoneShop.m_bShow ) { CRect rect ; m_DlgMain.m_DlgStoneShop.GetDlgRect ( rect ) ; m_MsgDlgOwnerPnt = m_DlgMain.m_DlgStoneShop.m_Pnt ; m_MsgDlgOwnerPnt.x = rect.Width () + 350 ; CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; } } }
				break ;
			case 59:
				{
					DWORD dwIndex = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpRealID() ;
					CItem* pItem = g_objHero.GetItem( dwIndex, true ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
				}
				break;
			case 21:
				{
					DWORD dwIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetItemByIndex ( dwIndex ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgMpcGoods.m_bShow &&  m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.IsWindowEnabled())
					{
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgMpcGoods.m_Pnt ;
						CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 46:
				{
					DWORD dwIndex = m_DlgMain.m_DlgNpcEquip.GetMouseMovePosition() ;
					CItem* pItem = g_objHero.m_objPlayerDummy.GetEquipment(dwIndex);
					if (pItem != NULL && m_DlgMain.m_DlgNpcEquip.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break;
			case 51:
				{
					DWORD dwIndex = m_DlgMain.m_DlgQuery.m_DlgEquip.GetMouseMovePosition() ;
					CItem *pItem = g_objHero.GetEquipment( dwIndex ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgQuery.m_DlgEquip.m_bShow)
					{
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgQuery.m_Pnt ;
						CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 74:
				{
					DWORD dwID = m_DlgMain.m_DlgAddAucItem.m_ImgAucItem.GetImageRealID();
					CItem* pItem = g_objHero.GetItem(dwID, true) ;
					if ( pItem != NULL && m_DlgMain.m_DlgAddAucItem.m_bShow)
					{
						if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 35 ) ;
						else
							CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break;
			case 220:
				{
					CItem *pItem = g_objHero.GetItem ( m_DlgMain.m_DlgItemLockList.GetFocusItemID (), false ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgItemLockList.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 221:
				{
					CItem *pItem = g_objHero.GetItem ( m_DlgMain.m_DlgItemLockTip.GetFocusItemID (), false ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgItemLockTip.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 163:
				if ( m_DlgMain.m_DlgCodeProAward.m_bShow ) { CItem objItem ; BOOL bShow = TRUE ; if ( m_DlgMain.m_DlgCodeProAward.m_ImgPwdPrize.IsMouseFocus () ) bShow = objItem.Create ( 1, 0xCB201 ) ; else if ( m_DlgMain.m_DlgCodeProAward.m_ImgPhonePrize.IsMouseFocus () ) bShow = objItem.Create ( 1, 0xCB202 ) ; if ( bShow ) CMyShellDlg::ShowMessage ( &objItem, 0, 1, false, -1, -1 ) ; }
				break ;
			case 224:
				if ( m_DlgMain.m_DlgFamilyPrize.m_bShow ) { HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ; if ( pRecord && g_objHero.GetData1440 () == pRecord->dwData0C && pRecord->dwData20 ) { CItem objItem ; if ( objItem.Create ( 1, pRecord->dwData20 ) ) CMyShellDlg::ShowMessage ( &objItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 225:
				if ( m_DlgMain.m_DlgFamilyPrize.m_bShow ) { HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ; if ( pRecord && g_objHero.GetData1440 () == pRecord->dwData0C && pRecord->dwData24 ) { CItem objItem ; if ( objItem.Create ( 1, pRecord->dwData24 ) ) CMyShellDlg::ShowMessage ( &objItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 236:
				if ( m_DlgMain.m_DlgVipLottery.m_bShow )
				{
					CItem objItem ;
					if ( objItem.Create ( 1, m_DlgMain.m_DlgVipLottery.m_idPrize ) )
						CMyShellDlg::ShowMessage ( &objItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 237:
				if ( m_DlgMain.m_DlgSeizeEntry.m_bShow )
				{
					FEATUREHUB_SEIZED* pInfo = NULL ;
					if ( m_DlgMain.m_DlgSeizeEntry.m_nMode == 0 )
						pInfo = FeatureHubQuery ()->GetSeized ( 4, ( short )m_DlgMain.m_DlgSeizeEntry.m_GriSeized.GetMouseMoveIndex () ) ;
					else if ( m_DlgMain.m_DlgSeizeEntry.m_nMode == 1 )
						pInfo = FeatureHubQuery ()->GetSeized ( 3, ( short )m_DlgMain.m_DlgSeizeEntry.m_GriAward.GetMouseMoveIndex () ) ;
					if ( pInfo && pInfo->pItem )
					{
						if ( pInfo->nData28 == 0 )
							CMyShellDlg::ShowMessage ( pInfo->pItem, 0, 1, false, -1, -1 ) ;
						else
							CMyShellDlg::ShowSeizedMoney ( pInfo, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
					}
				}
				break ;
			case 238:
				{
					FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 2, ( short )m_DlgMain.m_DlgSeizeEquip.m_GriEquip.GetMouseMoveIndex () ) ;
					if ( pInfo && m_DlgMain.m_DlgSeizeEquip.m_bShow )
					{
						if ( pInfo->nData28 == 0 && pInfo->pItem )
							CMyShellDlg::ShowMessage ( pInfo->pItem, 0, 1, false, -1, -1 ) ;
						else
							CMyShellDlg::ShowSeizedMoney ( pInfo, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
					}
				}
				break ;
			case 239:
				{
					FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 1, ( short )m_DlgMain.m_DlgSeizeAward.m_GriAward.GetMouseMoveIndex () ) ;
					if ( pInfo && pInfo->pItem && m_DlgMain.m_DlgSeizeAward.m_bShow )
					{
						if ( pInfo->nData28 == 0 )
							CMyShellDlg::ShowMessage ( pInfo->pItem, 0, 1, false, -1, -1 ) ;
						else
							CMyShellDlg::ShowSeizedMoney ( pInfo, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
					}
				}
				break ;
			case 103:
				{
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgGemInlay.GetMouseMoveId (), true ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgGemInlay.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 30:
				{
					DWORD dwID = m_DlgMain.m_DlgImprove.GetMouseMoveId() ;
					CItem* pItem = g_objHero.GetItem(dwID, true) ;
					if ( pItem != NULL && m_DlgMain.m_DlgImprove.m_bShow)
					{
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgImprove.m_Pnt ;
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 24:
				{
					DWORD dwIndex = m_DlgMain.m_DlgTrade.m_TradeGriMpc.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetHeroTradeItemByIndex ( dwIndex  ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgTrade.m_bShow)
					{
						CRect rect ;
						m_DlgMain.m_DlgTrade.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgTrade.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
						{
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
						}
						else
							CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 23:
				{
					DWORD dwIndex = m_DlgMain.m_DlgTrade.m_TradeGriNpc.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetPlayerTradeItemByIndex ( dwIndex ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgTrade.m_bShow)
					{
						CRect rect ;
						m_DlgMain.m_DlgTrade.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgTrade.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
						{
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
						}
						else
							CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 53:
				{
					DWORD dwID = m_DlgMain.m_DlgIdentify.GetIdentifyItemId();
					CItem* pItem = g_objHero.GetItem(dwID, true);
					if (pItem != NULL && m_DlgMain.m_DlgIdentify.m_bShow)
					{
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgIdentify.m_Pnt ;
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break;
			case 90:
				{
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgSpecialRepair.GetPickUpItemID (), true ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgIdentify.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 91:
				{
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgMarketRepair.m_idItem, true ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgIdentify.m_bShow )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 73:
				{
					CItem* pItem = g_objHero.GetAuctionItem();
					if (pItem != NULL && m_DlgMain.m_DlgBidAuction.m_bShow)
					{
						CRect rect ;
						m_DlgMain.m_DlgBidAuction.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgBidAuction.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 35 ) ;
						else
							CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break;
			case 155:
				{ CItem* pItem = g_objHero.GetItem1BF8 () ; if ( pItem != NULL && m_DlgMain.m_DlgFamilyWar.m_bShow ) { CRect rect ; m_DlgMain.m_DlgFamilyWar.GetDlgRect ( rect ) ; m_MsgDlgOwnerPnt = m_DlgMain.m_DlgFamilyWar.m_Pnt ; m_MsgDlgOwnerPnt.x = rect.Width () + 281 ; CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 171:
				{ CItem* pItem = g_objHero.GetItem1BFC () ; if ( pItem != NULL && m_DlgMain.m_DlgFamilyWar.m_bShow ) { CRect rect ; m_DlgMain.m_DlgFamilyWar.GetDlgRect ( rect ) ; m_MsgDlgOwnerPnt = m_DlgMain.m_DlgFamilyWar.m_Pnt ; m_MsgDlgOwnerPnt.x = rect.Width () + 281 ; CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; } }
				break ;
			case 170:
				{
					CItem* pItem = g_objHero.GetItem1BFC () ;
					if ( pItem != NULL && m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.m_bShow )
					{
						CRect rect ;
						m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 154:
				{
					CItem* pItem = g_objHero.GetItem1BF8 () ;
					if ( pItem != NULL && m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.m_bShow )
					{
						CRect rect ;
						m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 72:
				{
					OBJID idItem=0;
					if (m_DlgMain.m_DlgAucPackage.m_ImgMoneyItem.m_bMouseMove)
					{
						idItem = m_DlgMain.m_DlgAucPackage.m_ImgMoneyItem.GetImageRealID();
					}
					else
					{
						DWORD dwIndex = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetMouseMoveIndex();
						idItem = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetIconRealID(dwIndex);
					}
					if (idItem == 0)
						return;
					for(int i=0;i<g_objHero.GetPackageItemAmount();i++)
					{
						CItem* pItem = g_objHero.GetPackageItemByIndex(i);
						if (pItem != NULL && pItem->GetID() == idItem && m_DlgMain.m_DlgAucPackage.m_bShow)
						{
							if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
								CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
							else
								CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
							break;
						}
					}
				}
				break;
			case 201:
				{
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgEudemonRebirth.GetHoverItemID (), true ) ;
					if ( pItem != NULL )
						CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
				}
				break ;
			case 25:
				{
					DWORD dwIndex = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetPackageItemByIndex ( dwIndex ) ;
					if ( pItem != NULL && m_DlgMain.m_DlgDepot.m_bShow)
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 3:
				{
					CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_LeftBox0.GetPickUpRealID (), false ) ;
					if ( pItem != NULL )
						CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ;
				}
				break ;
			case 31:
				{
					CMyBitmap::ShowString ( m_MsgDlgPnt.x,
											m_MsgDlgPnt.y + 20,
											0xffff00,
											GameDataSetQuery()->GetStr ( 10068 ) ) ;
					CMyBitmap::ShowString ( m_MsgDlgPnt.x,
											m_MsgDlgPnt.y + 38,
											0xffff00,
											GameDataSetQuery()->GetStr ( 10069 ) ) ;
				}
				break ;
			case 37:
				{
					if (!m_DlgMain.m_DlgMpcBooth.m_bShow)
						break;
					int nIndex = m_DlgMain.m_DlgMpcBooth.GetMouseMoveIndex () ;
					if ( nIndex != -1 )
					{
						CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( nIndex ) ;
						if ( pItem )
						{
							CRect rect ;
							m_DlgMain.m_DlgMpcBooth.GetDlgRect ( rect ) ;
							m_MsgDlgOwnerPnt = m_DlgMain.m_DlgMpcBooth.m_Pnt ;
							m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
							if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
							{
								CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
							}
							else
								CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
						}
					}

				}
				break ;
			case 38:
				{
					if (!m_DlgMain.m_DlgNpcBooth.m_bShow)
						break;
					int nIndex = m_DlgMain.m_DlgNpcBooth.GetMouseMoveIndex () ;
					if ( nIndex != -1 )
					{
						CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( nIndex ) ;
						if ( pItem )
						{
							CRect rect ;
							m_DlgMain.m_DlgNpcBooth.GetDlgRect ( rect ) ;
							m_MsgDlgOwnerPnt = m_DlgMain.m_DlgNpcBooth.m_Pnt ;
							m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
							if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
							{
								CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
							}
							else
								CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
						}
					}
				}
				break ;
			case 173:
				if ( m_DlgMain.m_DlgBoothAdBar.m_bShow )
				{
					int nIndex = m_DlgMain.m_DlgBoothAdBar.HitTestItem () ;
					CItem* pItem = nIndex != -1 ? g_objHero.m_objBooth2.GetItemByIndex ( nIndex ) : NULL ;
					if ( pItem != NULL )
					{
						CRect rect ;
						m_DlgMain.m_DlgBoothAdBar.GetDlgRect ( rect ) ;
						m_MsgDlgOwnerPnt = m_DlgMain.m_DlgBoothAdBar.m_Pnt ;
						m_MsgDlgOwnerPnt.x = rect.Width () + 281 ;
						if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
							CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ;
						else
							CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
					}
				}
				break ;
			case 191:
				if ( m_DlgMain.m_DlgCastleManage.m_DlgCastleDecoration.m_bShow ) { OBJID idType = m_DlgMain.m_DlgCastleManage.m_DlgCastleDecoration.GetFocusType () ; CItem objItem ; if ( objItem.Create ( 911911, idType ) ) CMyShellDlg::ShowMessage ( &objItem, 0, 1, false, -1, -1 ) ; }
				break ;
			case 211:
				for ( OBJID idItem = m_DlgMain.m_DlgLostStore.m_GridItem.GetIconRealID ( m_DlgMain.m_DlgLostStore.m_GridItem.GetMouseMoveIndex () % 5 ), i = 0 ; idItem != 0 && ( int ) i < g_objHero.GetPackageItemAmount () ; i++ )
				{ CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ; if ( pItem != NULL && pItem->GetID () == idItem && m_DlgMain.m_DlgLostStore.m_bShow ) { if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 ) CMyShellDlg::ShowMonsterMsg ( pItem, m_MsgDlgPnt.x, m_MsgDlgPnt.y ) ; else CMyShellDlg::ShowMessage ( pItem, 0, 1, false, -1, -1 ) ; break ; } }
				break ;
			case 219:
				{
					CItem *pItem = FeatureHubQuery ()->GetItem2C4 ( m_DlgMain.m_DlgItemLockTip.GetFocusUnlock () ) ;
					if ( pItem != NULL )
						CMyShellDlg::ShowMessage ( pItem, -1, 1, false, -1, -1 ) ;
				}
				break ;
			default:
				break ;
			}

		}
		break ;
	case 14:
		{
			int nMsgLength = 0;
			char message[256] = "";
				switch ( m_btStaticID )
				{
				case 0:
					sprintf(message,GameDataSetQuery()->GetStr(61029));
					break ;
				case 1:
					sprintf(message,GameDataSetQuery()->GetStr(10732));
					break ;
				case 2:
					sprintf(message,GameDataSetQuery()->GetStr(61030));
					break ;
				case 3:
					sprintf(message,GameDataSetQuery()->GetStr(10734));
					break ;
				case 4:
					sprintf(message,GameDataSetQuery()->GetStr(61028));
					break ;
				case 5:
					sprintf(message,GameDataSetQuery()->GetStr(61037));
					break ;
				case 6:
					sprintf(message,GameDataSetQuery()->GetStr(61036));
					break ;
				case 7:
					if (!m_bExpShow)
					{
						g_objGameMap.SetExpColor ( 0 ) ;
						g_objGameMap.SetShowExpFlag(true);
					}
					return;
					break ;
				case 8:
					if ( CMyDialog::s_bMouseMove )
						return ;
					strcpy ( message, GameDataSetQuery()->GetStr ( 150003 ) ) ;
					break ;
				default:
					return ;
				}

				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);
			nMsgLength = strlen ( message ) ;

			static BYTE bSID;

			if (bSID != m_btStaticID)
			{
				m_bInJustNow = true;
				bSID = m_btStaticID;
			}

			if (nMsgLength <= 0)
				return;

			int nPosX, nPosY ;
			if ( m_btStaticID == 8 )
			{
				POINT pntMouse ;
				::GetCursorPos ( &pntMouse ) ;
				::ScreenToClient ( m_hWnd, &pntMouse ) ;
				nPosX = pntMouse.x + 16 ;
				nPosY = pntMouse.y - 24 ;
			}
			else
			{
				nPosX = m_StaticPoint[m_btStaticID + 1].x ;
				nPosY = m_StaticPoint[m_btStaticID + 1].y ;
			}

				if (m_bInJustNow)
				{
					m_dwInTime = TimeGet();
					m_bInJustNow = false;

					return;
				}

				else if (TimeGet() - m_dwInTime < 500)
				{
					return;
				}

				{
				CString s(message);
				int nIndex;

				if (-1 != (nIndex = s.Find('#')))
				{
					CString strLeft = s.Left(nIndex);
					CString strRight = s.Right(s.GetLength() - nIndex - 1);

					int nOffset = strLeft.GetLength() * CHAR_WIDTH/2-10;
					if ((nPosX - nOffset - 5) < 0) nOffset = nPosX - 5;

					IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp != NULL )
						{
							int nHeight = pBmp->GetHeight () ;
							int nWidth = pBmp->GetWidth () ;
							CRect rect ( 0, 0, nWidth, nHeight ) ;
							pAni->ShowEx ( 0, nPosX - nOffset - 5, nPosY -1 - 17, &rect,
								strLeft.GetLength()*CHAR_WIDTH + 10, FontSize.iHeight*2+1+ 10 ) ;
						}
					}
					else
						RoleDataQuery()->ShowInfoBack(nPosX - nOffset - 5,
							nPosY -1 - 17,
							strLeft.GetLength()*CHAR_WIDTH + 10,
							FontSize.iHeight*2+1+ 10) ;

					CMyBitmap::ShowString ( nPosX - nOffset,
						nPosY - 12,
						0xffffff,
						strLeft) ;

					CMyBitmap::ShowString ( nPosX - nOffset,
						nPosY + FontSize.iHeight - 12,
						0xffffff,
						strRight) ;
				}

				else if (-1 != (nIndex = s.Find('$')))
				{
					CString strLeft = s.Left(nIndex);
					CString strRight = s.Right(s.GetLength() - nIndex - 1);

					int nOffset = strLeft.GetLength() * CHAR_WIDTH/2-10;
					if ((nPosX - nOffset - 5) < 0) nOffset = nPosX - 5;

					IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp != NULL )
						{
							int nHeight = pBmp->GetHeight () ;
							int nWidth = pBmp->GetWidth () ;
							CRect rect ( 0, 0, nWidth, nHeight ) ;
							pAni->ShowEx ( 0, nPosX - nOffset - 5, nPosY -1 - 17, &rect,
								strLeft.GetLength()*CHAR_WIDTH + 10, FontSize.iHeight*2+1+ 10 ) ;
						}
					}
					else
						RoleDataQuery()->ShowInfoBack(nPosX - nOffset - 5,
							nPosY -1 - 17,
							strLeft.GetLength()*CHAR_WIDTH + 10,
							FontSize.iHeight*2+1+ 10) ;

					CMyBitmap::ShowString ( nPosX - nOffset,
						nPosY - 12,
						0xffffff,
						strLeft) ;

					CMyBitmap::ShowString ( nPosX - nOffset + CHAR_WIDTH *(strLeft.GetLength() - strRight.GetLength())/2,
						nPosY + FontSize.iHeight - 12,
						0xffff00,
						strRight) ;
				}

				else
				{
					int nOffset = nMsgLength * CHAR_WIDTH/2-10;
					if ((nPosX - nOffset - 5) < 0) nOffset = nPosX - 5;

					IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp != NULL )
						{
							int nHeight = pBmp->GetHeight () ;
							int nWidth = pBmp->GetWidth () ;
							CRect rect ( 0, 0, nWidth, nHeight ) ;
							pAni->ShowEx ( 0, nPosX - nOffset - 5, nPosY -1 - 7, &rect,
								nMsgLength*CHAR_WIDTH + 10, FontSize.iHeight+1+ 10 ) ;
						}
					}
					else
						RoleDataQuery()->ShowInfoBack(nPosX - nOffset - 5,
							nPosY -1 - 7,
							nMsgLength*CHAR_WIDTH + 10,
							FontSize.iHeight+1+ 10) ;

					CMyBitmap::ShowString ( nPosX - nOffset,
						nPosY - 2,
						0xffffff,
						message) ;

					if (0 == m_HoldX || 0 == m_HoldY)
					{
						m_HoldX = nPosX - nOffset;
						m_HoldY = nPosY - 3;
					}
				}
				}

			if ( m_btStaticID != 8 )
			{
				POINT point;
				GetCursorPos(&point);

				if (point.x > 760 || point.y < 668)
				{
					m_btStaticID = -1;
				}
			}
		}
		break ;
	case 15:
		{
			char strText[256]="" ;
			CMySize FontSize;
			CMyBitmap::GetFontSize(FontSize);
			if ( m_dwMsgDlgOwner > 0 && m_dwMsgDlgOwner <= 10 )
			{
				sprintf ( strText, GameDataSetQuery()->GetStr ( 60012 ), m_dwMsgDlgOwner ) ;

				int nPosX = (36 - (int)strlen(strText)*CHAR_WIDTH - 10 )/2 ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						CRect rect ( 0, 0, nWidth, nHeight ) ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x + nPosX, m_MsgDlgPnt.y - FontSize.iHeight-1 - 17, &rect,
							strlen(strText)*CHAR_WIDTH + 10, FontSize.iHeight + 1 + 10 ) ;
					}
				}
				else
					RoleDataQuery()->ShowInfoBack(m_MsgDlgPnt.x + nPosX,
						m_MsgDlgPnt.y - FontSize.iHeight-1 - 17,
						strlen(strText)*CHAR_WIDTH + 10,
						FontSize.iHeight + 1 + 10);

				CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5,
										m_MsgDlgPnt.y - FontSize.iHeight - 12,
										0xffffff,
										strText ) ;
			}
			else
			{
				CMagic* pMagic = g_objHero.GetMagic ( m_dwMsgDlgOwner ) ;
				if ( pMagic )
				{
					DWORD dwActionSort = pMagic->m_infoMagicType.dwActionSort ;
					if ( dwActionSort == 77 )
					{
						if ( g_objHero.IsFlying () && g_objGameMap.IsRegionFlag80 () )
							sprintf ( strText, GameDataSetQuery()->GetStr ( 220001 ) ) ;
						else if ( g_objHero.IsFlying () )
						{
							DWORD dwNow = ::TimeGet () ;
							int nLeft = ( int )( pMagic->m_infoMagicType.dwDuration * 1000 - dwNow ) ;
							nLeft += ( int )pMagic->GetLastUse () ;
							if ( nLeft < 0 )
								nLeft = 0 ;
							sprintf ( strText, GameDataSetQuery()->GetStr ( 110118 ), nLeft / 1000 ) ;
						}
						else if ( pMagic->GetData0C () + pMagic->m_infoMagicType.dwActiveTime * 1000 > ::TimeGet () )
						{
							if ( g_objGameMap.IsRegionFlag80 () )
								sprintf ( strText, GameDataSetQuery()->GetStr ( 220001 ) ) ;
							else
							{
								int nLeft = ( int )( pMagic->GetData0C () + pMagic->m_infoMagicType.dwActiveTime * 1000 - ::TimeGet () ) ;
								if ( nLeft < 0 )
									nLeft = 0 ;
								sprintf ( strText, GameDataSetQuery()->GetStr ( 110119 ), nLeft / 1000 ) ;
							}
						}
						else
							sprintf ( strText, GameDataSetQuery()->GetStr ( 110140 ), pMagic->m_infoMagicType.dwDuration ) ;
					}
					else if ( ( dwActionSort == 71 || dwActionSort == 28 || dwActionSort == 70 ) && pMagic->IsCountDown () )
					{
						DWORD dwMinute = 0, dwSecond = 0 ;
						pMagic->GetCountDownLeft ( dwMinute, dwSecond ) ;
						if ( dwMinute != 0 && dwSecond != 0 )
							sprintf ( strText, GameDataSetQuery()->GetStr ( 161483 ), pMagic->GetName (), dwMinute, dwSecond ) ;
						else if ( dwMinute == 0 && dwSecond != 0 )
							sprintf ( strText, GameDataSetQuery()->GetStr ( 161484 ), pMagic->GetName (), dwSecond ) ;
						else
							sprintf ( strText, "%s", pMagic->GetName () ) ;
					}
					else
						sprintf( strText, "%s", pMagic->GetName()) ;

					int nPosX = (36 - (int)strlen(strText)*CHAR_WIDTH - 10 )/2 ;
					IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp != NULL )
						{
							int nHeight = pBmp->GetHeight () ;
							int nWidth = pBmp->GetWidth () ;
							CRect rect ( 0, 0, nWidth, nHeight ) ;
							pAni->ShowEx ( 0, m_MsgDlgPnt.x + nPosX, m_MsgDlgPnt.y - FontSize.iHeight-1 - 17, &rect,
								strlen(strText)*CHAR_WIDTH + 10, FontSize.iHeight + 1 + 10 ) ;
						}
					}
					else
						RoleDataQuery()->ShowInfoBack(m_MsgDlgPnt.x + nPosX,
							m_MsgDlgPnt.y - FontSize.iHeight-1 - 17,
							strlen(strText)*CHAR_WIDTH + 10,
							FontSize.iHeight + 1 + 10);

					CMyBitmap::ShowString ( m_MsgDlgPnt.x + nPosX + 5,
											m_MsgDlgPnt.y - FontSize.iHeight - 12,
											0xffffff,
											strText ) ;
				}
			}
			break;
		}
	default:
		break;
	}
}

#define MK_TIP_TAG()	\
	{	\
		if ( bTagTurn )	\
			btLineTag[nMsgNum] = 20 + btTagFirst++ ;	\
		else	\
			btLineTag[nMsgNum] = 60 + btTagSecond++ ;	\
		bTagTurn = !bTagTurn ;	\
	}

const int	SEIZED_LINE_AMOUNT	= 6 ;
static int GetSeizedLines ( int nList, FEATUREHUB_SEIZED* pInfo, char szLine[SEIZED_LINE_AMOUNT][32], DWORD* pdwColor )
{
	memset ( szLine, 0, SEIZED_LINE_AMOUNT * 32 ) ;
	int nText[3] ;
	int nLine = SeizedLineTexts ( nList, pInfo->dwDataC, pInfo->dwData10, pInfo->dwData24, pInfo->pItem->TestData390 ( 0xFFFFFFFF ), nText, pdwColor ) ;
	for ( int i = 0; i < nLine; i++ )
	{
		const char* pszText = GameDataSetQuery()->GetStr ( nText[i] ) ;
		switch ( nText[i] )
		{
		case 190033:	sprintf ( szLine[i], pszText, pInfo->dwDataC ) ;		break ;
		case 190036:	sprintf ( szLine[i], pszText, pInfo->dwData8 ) ;		break ;
		case 190038:	sprintf ( szLine[i], pszText, 7 - pInfo->dwDataC ) ;	break ;
		case 190034:
		case 190039:
		case 190042:	sprintf ( szLine[i], pszText, pInfo->szName ) ;			break ;
		default:		sprintf ( szLine[i], pszText ) ;						break ;
		}
	}
	return nLine ;
}

int CMyShellDlg::ShowMessage ( CItem* pItem, int nItemNum, BOOL bShowDur, bool bAtStaticPnt, int nPosX, int nPosY )
{
	if (pItem == NULL)
		return 0 ;

	DWORD STRCOLOR_WHITE = 0xffffff;
	DWORD STRCOLOR_GREEN = 0x00ff00;
	DWORD STRCOLOR_YELLOW = 0xffff00;
	DWORD STRCOLOR_LYELLOW = 0xe8a900;
	DWORD STRCOLOR_BLUE  = 0x0080ff;
	DWORD STRCOLOR_RED = 0xff0000;
	DWORD STRCOLOR_ORANGE = 0xff8040;
	DWORD STRCOLOR_BRED	  = 0xff00ff;

	CMySize FontSize;
	CMyBitmap::GetFontSize(FontSize);
	int nMsgNum=0;
	char strMsg[32][256];
	char strAddtionLev[32]="";

	bool bOwnPos = false ;
	if ( nPosX == -1 && nPosY == -1 )
	{
		nPosX = m_MsgDlgPnt.x ;
		nPosY = m_MsgDlgPnt.y ;
	}
	else
		bOwnPos = true ;

	CPoint pMsgPos;

	DWORD strMsgColor[32];
	for(int i=0;i<32;i++)
		strMsgColor[i] = STRCOLOR_WHITE;

	BYTE btLineTag[32] ;
	bool bTagTurn = true ;
	BYTE btTagFirst = 0 ;
	BYTE btTagSecond = 0 ;

	static DWORD s_dwFlashTime = ::GetTickCount () ;

	char szMaskText[512] = "" ;
	int nIconWidth = 84 ;
	int nMaskLen = 0 ;
	if ( pItem->TestData390 ( 1 ) || pItem->TestData390 ( 0x1000000 ) )
	{
		strcpy ( szMaskText, GameDataSetQuery()->GetStr ( 170031 ) ) ;
		nMaskLen = strlen ( szMaskText ) ;
	}
	else if ( pItem->TestData390 ( 2 ) || pItem->TestData390 ( 0x2000000 ) )
	{
		strcpy ( szMaskText, GameDataSetQuery()->GetStr ( 170032 ) ) ;
		nMaskLen = strlen ( szMaskText ) ;
	}

	if ( pItem->TestStatus ( 0x40 ) )
	{
		strMsgColor[0] = STRCOLOR_RED ;
		strMsgColor[1] = STRCOLOR_RED ;
		strMsgColor[2] = STRCOLOR_RED ;
		for ( int k = 0; k < 3; k++ )
			sprintf ( strMsg[k], "%s", GameDataSetQuery()->GetStr ( 143308 + k ) ) ;
		nMsgNum = 3 ;
	}

	if (pItem->GetPackageType() == PACKAGE_EGG || pItem->GetPackageType()==PACKAGE_PET)
	{
		if ( 142 == m_dwMsgDlgOwner && pItem->GetTypeID () % 10000000 / 10000 == 107 && !bOwnPos )
		{
			CMyShellDlg::ShowMonsterMsg ( pItem, nPosX, nPosY ) ;
			return 0 ;
		}
		int nNameLine = nMsgNum ;
		sprintf(strMsg[nMsgNum++],"%s",pItem->GetName());

		if ( ( m_DlgMain.m_DlgMonsterHatch.m_bShow || m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_bShow )
				&& pItem->GetPackageType() == PACKAGE_EGG
				&& ( int )( pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ) >= 0
				&& pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 != 0 )
		{
			DWORD dwTime ;
			if ( ( int )( pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ) < 0 )
				dwTime = 0 ;
			else
				dwTime = pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ;
			DWORD dwHour = dwTime/3600;
			if ( dwHour <= 24 )
			{
				DWORD dwMinute = (dwTime%3600)/60;
				DWORD dwSecond = (dwTime%3600)%60;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10134));
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10135), dwHour,dwMinute,dwSecond);
				if ( dwTime / 60 == 0 )
				{
					static int s_nFlash = 0 ;
					if ( ::GetTickCount () - s_dwFlashTime > 200 )
					{
						s_dwFlashTime = ::GetTickCount () ;
						s_nFlash++ ;
					}
					if ( s_nFlash % 2 == 1 )
						strMsgColor[nMsgNum-1] = STRCOLOR_RED ;
				}
			}
		}

		int nMaxStrLen = 0;
		for(int n=0;n<nMsgNum;n++)
		{
			if ( n == nNameLine && strlen ( strMsg[n] ) + nMaskLen > nMaxStrLen )
				nMaxStrLen = strlen ( strMsg[n] ) + nMaskLen ;
			if (strlen(strMsg[n]) >nMaxStrLen)
				nMaxStrLen = strlen(strMsg[n]);
		}

		int nInfoLine = ShowItemInfo(pItem,0 ,0,nMaxStrLen,FALSE);
		if ( pItem->m_dwData390 )
			nInfoLine += ShowMaskInfo ( pItem->GetMaskText ( 6 ), 0, 0, nMaxStrLen, FALSE, 0xff0000 ) ;
		if (pItem->GetAvailabeTime() >0)
		{
			if ( 142 == m_dwMsgDlgOwner && !bOwnPos )
				pMsgPos.x = nPosX + 20 - 25;
			else
				pMsgPos.x = nPosX - 25;
			pMsgPos.y = nPosY - (nMsgNum+nInfoLine)*(FontSize.iHeight+2) - 35;
		}

		else if (37 == m_dwMsgDlgOwner && !bOwnPos)
		{
			int nX = nPosX - (nMaxStrLen*FontSize.iWidth+4)- 10;
			pMsgPos.x = nX + 5 - 3;
			pMsgPos.y = nPosY + 5 - 6;

			if (pMsgPos.x - 5 < 0) pMsgPos.x += nMaxStrLen * FontSize.iWidth + 52;
		}

		else
		{
			int nX = nPosX - (nMaxStrLen*FontSize.iWidth+4)- 10;
			if ( nX < 0 )
				nX = nPosX ;
			pMsgPos.x = nX + 6;
			pMsgPos.y = nPosY + 5 - 1;
		}

		if (nInfoLine>0)
		{
			m_dwData39607C = nMaxStrLen*FontSize.iWidth+4+5 ;
			m_dwData396080 = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10 ;
			if ( nPosX == -10000 && nPosY == -10000 )
				return 0 ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pAni != NULL )
			{
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				if ( pBmp != NULL )
				{
					int nHeight = pBmp->GetHeight () ;
					int nWidth = pBmp->GetWidth () ;
					CRect rect ( 0, 0, nWidth, nHeight ) ;
					pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth+4+5,
							(nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10 ) ;
				}
			}
			else
				RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
					nMaxStrLen*FontSize.iWidth+4+5,(nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10);
		}
		else
		{
			m_dwData39607C = nMaxStrLen*FontSize.iWidth+4+5 ;
			m_dwData396080 = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10 ;
			if ( nPosX == -10000 && nPosY == -10000 )
				return 0 ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pAni != NULL )
			{
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				if ( pBmp != NULL )
				{
					int nHeight = pBmp->GetHeight () ;
					int nWidth = pBmp->GetWidth () ;
					CRect rect ( 0, 0, nWidth, nHeight ) ;
					pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth+4+5,
							(nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10 ) ;
				}
			}
			else
				RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
					nMaxStrLen*FontSize.iWidth+4+5,(nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10);
		}

		for(int j=0;j<nMsgNum;j++)
		{
			CMyBitmap::ShowString(pMsgPos.x,pMsgPos.y+(FontSize.iHeight+2)*j,strMsgColor[j],strMsg[j]);
			if ( j == nNameLine && nMaskLen > 0 )
				CMyBitmap::ShowString ( pMsgPos.x + strlen ( strMsg[j] ) * FontSize.iWidth + 2, pMsgPos.y+(FontSize.iHeight+2)*j, 0xffff00, szMaskText ) ;
		}

		int nItemLine = ShowItemInfo(pItem,pMsgPos.x + 2,
			pMsgPos.y + nMsgNum*(FontSize.iHeight+2)+2,nMaxStrLen);
		if ( pItem->m_dwData390 )
			ShowMaskInfo ( pItem->GetMaskText ( 6 ), pMsgPos.x, pMsgPos.y + ( nItemLine + nMsgNum ) * ( FontSize.iHeight + 2 ) + 4, nMaxStrLen, TRUE, 0xff0000 ) ;
		return 0 ;
	}
	btLineTag[nMsgNum] = 0 ;
	int nNameLine = nMsgNum ;
	if ( pItem->IsEquipment () )
	{
		if (!pItem->TestStatus( _ITEM_STATUS_NOT_IDENT ))
		{
			switch(pItem->GetTypeID()%10)
			{
			case 1:
				strMsgColor[nMsgNum] = STRCOLOR_GREEN;
				sprintf(strMsg[nMsgNum++],"%s%s",GameDataSetQuery()->GetStr(10130),pItem->GetName());
				break;
			case 2:
				strMsgColor[nMsgNum] = STRCOLOR_BLUE;
				sprintf(strMsg[nMsgNum++],"%s%s",GameDataSetQuery()->GetStr(10131),pItem->GetName());
				break;
			case 3:
				strMsgColor[nMsgNum] = STRCOLOR_RED;
				sprintf(strMsg[nMsgNum++],"%s%s",GameDataSetQuery()->GetStr(10132),pItem->GetName());
				break;
			case 4:
				strMsgColor[nMsgNum] = STRCOLOR_ORANGE;
				sprintf(strMsg[nMsgNum++],"%s%s",GameDataSetQuery()->GetStr(10133),pItem->GetName());
				break;
			default:
				sprintf(strMsg[nMsgNum++],"%s",pItem->GetName());
				break;
			}
		}
		else
		{
			sprintf(strMsg[nMsgNum++],"%s",pItem->GetName());
		}
		if ( g_objHero.QueryInstruct ()->GetData74 () )
			sprintf ( strMsg[nMsgNum-1], "%s(%d)", strMsg[nMsgNum-1], pItem->GetTypeID () ) ;
	}
	else
	{
		if (pItem->GetPackageType() == PACKAGE_PET)
			sprintf(strMsg[nMsgNum++],"%s",pItem->GetMonsterName());
		else
			sprintf(strMsg[nMsgNum++],"%s",pItem->GetName());
	}

	float fWarGhostExp = ( float )( ( double )pItem->GetWarGhostExp () * 0.5 ) ;
	if (pItem->IsEquipment () && pItem->GetWarGhostLevel() >0 && ( int )pow ( ( double )fWarGhostExp, ( double )( 1.0f/3.0f ) )<=9 && pItem->GetWarGhostExp()>0)
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_BRED;
		sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10120),( int )pow ( ( double )fWarGhostExp, ( double )( 1.0f/3.0f ) ));
	}

	if (pItem->IsEquipment () && pItem->GetGemAtkType())
	{
		ItemTypeInfo pItemInfo;
		if (CItem::s_ItemData.GetItemTypeInfo(pItem->GetGemAtkType(),pItemInfo))
		{
			MK_TIP_TAG () ;
			strMsgColor[nMsgNum] = STRCOLOR_GREEN;
			sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10118),pItemInfo.szName.GetString());
		}
	}

	if (pItem->GetProfessionRequired())
	{
		btLineTag[nMsgNum] = 2 ;
		if (pItem->GetSexRequried())
		{
			if (g_objHero.GetSex() != pItem->GetSexRequried()
				|| g_objHero.GetProfession() != pItem->GetProfessionRequired())
			{
				strMsgColor[nMsgNum] = STRCOLOR_RED;
			}
			if(pItem->GetSexRequried() == 1)
				sprintf(strMsg[nMsgNum++],"%s%s%s",GameDataSetQuery()->GetStr ( 10081 ),
					GameDataSetQuery()->GetStr(10031),
					g_objHero.GetProfessionalName(pItem->GetProfessionRequired()));
			else
				sprintf(strMsg[nMsgNum++],"%s%s%s",GameDataSetQuery()->GetStr ( 10081 ),
				GameDataSetQuery()->GetStr(10030),
				g_objHero.GetProfessionalName(pItem->GetProfessionRequired()));

		}
		else
		{
			if (g_objHero.GetProfession() != pItem->GetProfessionRequired())
			{
				strMsgColor[nMsgNum] = STRCOLOR_RED;
			}
			sprintf(strMsg[nMsgNum++],"%s%s",GameDataSetQuery()->GetStr ( 10081 ),
				g_objHero.GetProfessionalName(pItem->GetProfessionRequired()));
		}
	}
	else
	{
		if (pItem->GetSexRequried())
		{
			if (g_objHero.GetSex() != pItem->GetSexRequried())
			{
				strMsgColor[nMsgNum] = STRCOLOR_RED;
			}
			MK_TIP_TAG () ;
			OBJID idSexStr = 0 ;
			if ( pItem->GetSexRequried () == 1 )
				idSexStr = 10031 ;
			else if ( pItem->GetSexRequried () == 2 )
				idSexStr = 10030 ;
			sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10085 ), GameDataSetQuery()->GetStr ( idSexStr ) ) ;
		}
	}

	if ( !pItem->TestStatus( _ITEM_STATUS_NONE ) )
	{
		if ( pItem->TestStatus( _ITEM_STATUS_NOT_IDENT ) )
		{
			MK_TIP_TAG () ;
			strMsgColor[nMsgNum] = STRCOLOR_RED;
			sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr ( 10412 )  ) ;

			if ( pItem->IsEquipment () && pItem->TestData340 ( 2 ) )
			{
				DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161480 ), NULL, 16 ) ;
				if ( dwColor == 0 )
					dwColor = 0xffffff ;
				strMsgColor[nMsgNum] = dwColor ;
				strMsgColor[nMsgNum+1] = dwColor ;
				strMsgColor[nMsgNum+2] = dwColor ;
				strMsgColor[nMsgNum+3] = dwColor ;
				OBJID idLine[4] = { 161424, 161425, 161426, 161427 } ;
				int nFirst = nMsgNum ;
				nMsgNum += 4 ;
				for ( int k = 0; k < 4; k++ )
					strcpy ( strMsg[nFirst + k], GameDataSetQuery()->GetStr ( idLine[k] ) ) ;
			}

			int nMaxStrLen = 0;
			for(int n=0;n<nMsgNum;n++)
			{
				if ( n == nNameLine && strlen ( strMsg[n] ) + nMaskLen > nMaxStrLen )
					nMaxStrLen = strlen ( strMsg[n] ) + nMaskLen ;
				if (strlen(strMsg[n]) >nMaxStrLen)
					nMaxStrLen = strlen(strMsg[n]);
			}
			int nInfoLine = ShowItemInfo(pItem,0 ,0,nMaxStrLen,FALSE);
			if ( pItem->m_dwData390 )
				nInfoLine += ShowMaskInfo ( pItem->GetMaskText ( 6 ), 0, 0, nMaxStrLen, FALSE, 0xff0000 ) ;
			int nX = nPosX + 35 + nMaxStrLen*FontSize.iWidth+4 + 84;
			int nBoxHeight = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 35;
			if ( nBoxHeight < 84 )
				nBoxHeight = 84 ;
			int nY = nPosY + nBoxHeight;
			if(nY < CMyBitmap::GetScreenHeight() - 40 && nX < CMyBitmap::GetScreenWidth() - 40)
			{
				pMsgPos.x = nPosX + 35;
				pMsgPos.y = nPosY + 35;
			}
			else if(nY < CMyBitmap::GetScreenHeight() - 40 && nX >= CMyBitmap::GetScreenWidth() - 40)
			{
				pMsgPos.x = nPosX - 35 - (nX - nPosX - 70);
				pMsgPos.y = nPosY + 35;
			}
			else if(nY >= CMyBitmap::GetScreenHeight() - 40 && nX >= CMyBitmap::GetScreenWidth() - 40)
			{
				pMsgPos.x = nPosX - 35 - (nX - nPosX - 70);
				pMsgPos.y = nPosY - 35 - (nY-nPosY - 70);
			}
			else
			{
				pMsgPos.x = nPosX + 35;
				pMsgPos.y = nPosY - 35 - (nY-nPosY - 70);
			}

			if (nInfoLine>0)
			{
				if ( pItem->IsEquipment () && pItem->TestData340 ( 4 ) )
					nInfoLine += 2 ;
				m_dwData39607C = nMaxStrLen*FontSize.iWidth+4 + 10 + 84 ;
				m_dwData396080 = (nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10 ;
				if ( nPosX == -10000 && nPosY == -10000 )
					return 0 ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						CRect rect ( 0, 0, nWidth, nHeight ) ;
						pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth+4 + 10 + 84,
								(nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10 ) ;
					}
				}
				else
					RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
							nMaxStrLen*FontSize.iWidth+4 + 10 + 84,
							(nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10);
			}
			else
			{
				int nBackHeight = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+ 10 ;
				if ( nBackHeight < 84 )
					nBackHeight = 84 ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						m_dwData396080 = nBackHeight ;
						m_dwData39607C = nMaxStrLen*FontSize.iWidth+4 + 10 + 84 ;
						if ( nPosX == -10000 && nPosY == -10000 )
							return 0 ;
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						CRect rect ( 0, 0, nWidth, nHeight ) ;
						pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth+4 + 10 + 84, nBackHeight ) ;
					}
				}
				else
				{
					m_dwData39607C = nMaxStrLen*FontSize.iWidth+4 + 10 + 84 ;
					m_dwData396080 = nBackHeight ;
					if ( nPosX == -10000 && nPosY == -10000 )
						return 0 ;
					RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
					nMaxStrLen*FontSize.iWidth+4 + 10 + 84, nBackHeight) ;
				}
			}

			IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( pItem->GetTypeID (), EXIGENCE_IMMEDIATE ) ;
			if ( pIcon != NULL )
				pIcon->Show ( 0, pMsgPos.x + 5, pMsgPos.y + 5 ) ;

			for(int j=0;j<nMsgNum;j++)
			{
				CMyBitmap::ShowString(pMsgPos.x + 2 + 84,pMsgPos.y+2+(FontSize.iHeight+2)*j,strMsgColor[j],strMsg[j]);
				if ( j == nNameLine && nMaskLen > 0 )
					CMyBitmap::ShowString ( pMsgPos.x + 2 + 84 + strlen ( strMsg[j] ) * FontSize.iWidth, pMsgPos.y+2+(FontSize.iHeight+2)*j,
							0xffff00, szMaskText ) ;
			}
			int nItemLine = ShowItemInfo(pItem,pMsgPos.x + 86,
				pMsgPos.y + nMsgNum*(FontSize.iHeight+2)+2,nMaxStrLen);
			if ( pItem->m_dwData390 )
				ShowMaskInfo ( pItem->GetMaskText ( 6 ), pMsgPos.x + 86, pMsgPos.y + ( nItemLine + nMsgNum ) * ( FontSize.iHeight + 2 ) + 4, nMaxStrLen, TRUE, 0xff0000 ) ;
			return 0 ;
		}
	}

	if (pItem->IsChipItem ())
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_YELLOW;
		sprintf( strMsg[nMsgNum++], GameDataSetQuery()->GetStr( 10519 ), pItem->GetMoneyItemPrice () ) ;
	}

	if ( pItem->GetPackageType() != PACKAGE_EGG && pItem->GetLevelRequired())
	{
		btLineTag[nMsgNum] = 1 ;
		if (g_objHero.GetLev()<pItem->GetLevelRequired())
		{
			strMsgColor[nMsgNum] = STRCOLOR_RED;
		}
		sprintf( strMsg[nMsgNum++], GameDataSetQuery()->GetStr( 10084 ), pItem->GetLevelRequired () ) ;
	}

	if (pItem->GetForceRequired())
	{
		MK_TIP_TAG () ;
		if (g_objHero.GetForce() < pItem->GetForceRequired())
		{
			strMsgColor[nMsgNum] = STRCOLOR_RED;
		}
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10086 ), pItem->GetForceRequired ()) ;
	}

	if (pItem->GetSpeedRequired())
	{
		MK_TIP_TAG () ;
		if (g_objHero.GetDex() < pItem->GetForceRequired())
		{
			strMsgColor[nMsgNum] = STRCOLOR_RED;
		}
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10087 ), pItem->GetSpeedRequired () ) ;
	}

	if (pItem->GetHealthRequired())
	{
		MK_TIP_TAG () ;
		if (g_objHero.GetHealth() < pItem->GetHealthRequired())
		{
			strMsgColor[nMsgNum] = STRCOLOR_RED;
		}
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10088 ), pItem->GetHealthRequired () ) ;
	}

	if (pItem->GetSoulRequired())
	{
		MK_TIP_TAG () ;
		if (g_objHero.GetSoul() < pItem->GetSoulRequired())
		{
			strMsgColor[nMsgNum] = STRCOLOR_RED;
		}
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10089 ), pItem->GetSoulRequired () ) ;
	}

	if (pItem->GetMaxAttack())
	{
		MK_TIP_TAG () ;
		sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10090),pItem->GetMinAttack(),pItem->GetMaxAttack());
	}

	if (pItem->GetDefense())
	{
		MK_TIP_TAG () ;
		sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10091),pItem->GetDefense());
	}

	if (pItem->GetMaxMagicAttack())
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_BLUE;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10094 ), pItem->GetMinMagicAttack(), pItem->GetMaxMagicAttack() );
	}

	if ( pItem->GetMagicDefence () )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_BLUE;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10093 ), pItem->GetMagicDefence () );
	}

	if (pItem->GetLife())
	{
		MK_TIP_TAG () ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10097 ), pItem->GetLife () );
	}

	if (pItem->GetMana())
	{
		MK_TIP_TAG () ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10098 ), pItem->GetMana () );
	}

	if ( pItem->IsEquipment () && ( pItem->GetGem1 () || pItem->GetGem2 () ) )
	{
		int nGemAmount = 0 ;
		if ( pItem->GetGem1 () )
			nGemAmount = 1 ;
		if ( pItem->GetGem2 () )
			nGemAmount++ ;
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = 0xff9600 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10138 ), nGemAmount ) ;
		if ( pItem->GetGem1 () != 0 && pItem->GetGem1 () != 0xff )
		{
			ItemTypeInfo infoGem ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( ( pItem->GetGem1 () + 103799 ) * 10, infoGem ) )
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xff9600 ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10139 ), 1, infoGem.szName.GetString () ) ;
				strMsgColor[nMsgNum] = 0xff9600 ;
				strcpy ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( ( pItem->GetGem1 () + 103799 ) * 10 ) ) ;
			}
		}
		if ( pItem->GetGem2 () != 0 && pItem->GetGem2 () != 0xff )
		{
			ItemTypeInfo infoGem ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( ( pItem->GetGem2 () + 103799 ) * 10, infoGem ) )
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xff9600 ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10139 ), 2, infoGem.szName.GetString () ) ;
				strMsgColor[nMsgNum] = 0xff9600 ;
				strcpy ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( ( pItem->GetGem2 () + 103799 ) * 10 ) ) ;
			}
		}
	}

	if ( pItem->m_dwData280[0] )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = 0x54ff00 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10141 ), pItem->m_dwData280[0] ) ;
	}
	if ( pItem->m_dwData280[1] )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = 0x54ff00 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10142 ), pItem->m_dwData280[1] ) ;
	}
	if ( pItem->m_dwData280[2] )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = 0x54ff00 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10143 ), pItem->m_dwData280[2] ) ;
	}
	if ( pItem->m_dwData280[3] )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = 0x54ff00 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10144 ), pItem->m_dwData280[3] ) ;
	}
	if ( pItem->m_dwData290 )
	{
		MK_TIP_TAG () ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10145 ), pItem->m_dwData290 ) ;
	}

	if ( ( pItem->IsEquipment () || pItem->IsKnowledgeGained () ) && strcmp ( "", pItem->m_szData294 ) != 0 )
	{
		btLineTag[nMsgNum] = 19 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10140 ), pItem->m_szData294 ) ;
	}

	if (pItem->GetDodge())
	{
		MK_TIP_TAG () ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10096 ), pItem->GetDodge () );
	}

	if (pItem->GetHitarte() && pItem->GetHitarte() / 10000 != 108)
	{
		MK_TIP_TAG () ;
		sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10119),pItem->GetHitarte());
	}

	if (pItem->GetAttackSpeed()
		&& pItem->GetSort() == ITEMSORT_WEAPON_SINGLE_HAND
		&& pItem->GetAttackSpeed() != 800)
	{
		MK_TIP_TAG () ;
		int nAtkSpeed = (800 - pItem->GetAttackSpeed())/10 ;
		if (nAtkSpeed > 0)
			sprintf(strMsg[nMsgNum++],"%s+%d",GameDataSetQuery()->GetStr(10100),nAtkSpeed);
		else
			sprintf(strMsg[nMsgNum++],"%s-%d",GameDataSetQuery()->GetStr(10100),abs(nAtkSpeed));
	}
	if (pItem->GetAtkRange())
	{
		MK_TIP_TAG () ;
		sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10099),pItem->GetAtkRange());
	}

	if (pItem->GetSort() == ITEMSORT_EXPEND
		|| ( pItem->GetSort () == 13 && ( pItem->GetSubType () / 10000 == 1 || pItem->GetSubType () / 10000 == 2 ) ) )
	{
		if (pItem->GetAmount() >1 && pItem->GetAmountLimit() > 1)
		{
			MK_TIP_TAG () ;
			sprintf( strMsg[nMsgNum++], GameDataSetQuery()->GetStr( 10544 ), pItem->GetAmount() ) ;
		}
	}
	else if ( pItem->GetSort () != ITEMSORT_WEAPON_DOUBLE_HAND )
	{
		if (pItem->GetAmountLimit()/100 > 0 )
		{
			MK_TIP_TAG () ;
			int nAmount = pItem->GetAmount () ;
			int nAmountLimit = pItem->GetAmountLimit () ;
			int nWarnAmount = nAmountLimit / 5 ;
			if ( nAmount < ( nWarnAmount < 1000 ? nWarnAmount : 1000 ) )
			{
				if ( nAmount <= 0 )
					strMsgColor[nMsgNum] = STRCOLOR_RED ;
				else
				{
					if ( nAmount < nAmountLimit / 5 || nAmount < 1000 )
						strMsgColor[nMsgNum] = 0xf6ff00 ;
					if ( nAmount < nAmountLimit / 10 || nAmount < 500 )
						strMsgColor[nMsgNum] = 0x700084 ;
				}
			}
			sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10101 ), nAmount/100, nAmountLimit/100 );
		}
	}

	if ( pItem->GetTypeData26C () && pItem->IsSoulDrug () )
	{
		MK_TIP_TAG () ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 127900 ), pItem->GetTypeData26C () ) ;
	}

	if ( pItem->IsEquipment () && pItem->TestData340 ( 2 ) )
	{
		DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161480 ), NULL, 16 ) ;
		if ( dwColor == 0 )
			dwColor = 0xffffff ;
		strMsgColor[nMsgNum] = dwColor ;
		strMsgColor[nMsgNum+1] = dwColor ;
		strMsgColor[nMsgNum+2] = dwColor ;
		strMsgColor[nMsgNum+3] = dwColor ;
		OBJID idLine[4] = { 161424, 161425, 161426, 161427 } ;
		int nFirst = nMsgNum ;
		nMsgNum += 4 ;
		for ( int k = 0; k < 4; k++ )
			strcpy ( strMsg[nFirst + k], GameDataSetQuery()->GetStr ( idLine[k] ) ) ;
	}

	BOOL b480Show = m_DlgMain.m_DlgStoneShop.m_bShow ;
	BOOL b504Show = m_DlgMain.m_DlgCoatTrade.m_bShow ;
	if ( m_DlgMain.m_DlgNpcBuy.m_bShow || m_DlgMain.m_DlgTrade.m_bShow || b480Show || b504Show || ( m_DlgMain.m_DlgCastleManage.m_bShow && m_DlgMain.m_DlgCastleManage.IsDecorationBuy () ) )
	{
		strMsgColor[nMsgNum] = STRCOLOR_YELLOW;
		btLineTag[nMsgNum] = 3 ;
		if ( nItemNum == 0 )
		{
			if ( !( g_objShop.GetShopType () & 4 ) )
			{
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10102 ), pItem->GetPrice () );
				if ( !( m_DlgMain.m_DlgCastleManage.m_bShow && m_DlgMain.m_DlgCastleManage.IsDecorationBuy () ) && g_objHero.GetData11D8 () && !( g_objShop.GetShopType () & 8 ) )
				{
					DWORD dwPrice = pItem->GetPrice () ;
					if ( dwPrice > 0x8000000 )
						dwPrice = dwPrice / 10 * 7 ;
					else
						dwPrice = dwPrice * 7 / 10 ;
					sprintf ( strMsg[nMsgNum], GameDataSetQuery()->GetStr ( 120128 ), dwPrice ) ;
					strMsgColor[nMsgNum] = 0x1ddf1 ;
					nMsgNum++ ;
				}
			}
		}
		else if (nItemNum == -1 || nItemNum >= 1)
		{
			if ( !( g_objShop.GetShopType () & 4 ) && !( g_objShop.GetShopType () & 0x10 ) && !pItem->m_dwData390
					&& !pItem->TestMonopolyItem (_MONOPOLY_NOT_SELL) )
			{
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10103 ), pItem->GetSellPrice () );
				if ( g_objHero.GetData11D8 () )
				{
					DWORD dwPrice = pItem->GetSellPrice () ;
					if ( dwPrice > 0x8000000 )
						dwPrice = dwPrice / 10 * 13 ;
					else
						dwPrice = dwPrice * 13 / 10 ;
					sprintf ( strMsg[nMsgNum], GameDataSetQuery()->GetStr ( 120129 ), dwPrice ) ;
					strMsgColor[nMsgNum] = 0x1ddf1 ;
					nMsgNum++ ;
				}
			}
		}
		if ( pItem->m_infoType.dwData188 && ( ( g_objShop.GetShopType () & 4 ) || ( g_objShop.GetShopType () & 0x10 ) ) )
		{
			sprintf ( strMsg[nMsgNum], GameDataSetQuery()->GetStr ( 141103 ), pItem->m_infoType.dwData188 ) ;
			strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
			nMsgNum++ ;
		}
	}

	if (nItemNum == -1 && m_bIconFix && pItem->IsEquipment () && pItem->GetSort() != ITEMSORT_EXPEND && pItem->GetAmount () > 0)
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_LYELLOW;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 10104 ), pItem->GetRepairCost () );
	}

	if (pItem->IsMonopolyItem() || pItem->TestMonopolyItem(_MONOPOLY_NOTDROP))
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_YELLOW;
		sprintf( strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10095));
	}
	if (pItem->TestMonopolyItem (_MONOPOLY_NOT_SELL))
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_YELLOW;
		sprintf( strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10675));
	}

	if ( !pItem->TestStatus( _ITEM_STATUS_NONE ) )
	{
		if ( pItem->TestStatus( _ITEM_STATUS_CANNOT_REPAIR ) )
		{
			MK_TIP_TAG () ;
			strMsgColor[nMsgNum] = 0xf600ff;
			sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr ( 10413 )  ) ;
		}
		else if ( pItem->TestStatus( _ITEM_STATUS_NEVER_DAMAGE ) )
		{
			MK_TIP_TAG () ;
			strMsgColor[nMsgNum] = STRCOLOR_GREEN;
			sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr ( 10414 )  ) ;
		}
	}

	if (pItem->GetAddition())
	{
		ItemAdditionInfo pAddtionInfo;
		sprintf(strAddtionLev,GameDataSetQuery()->GetStr(10122),pItem->GetAddition());
		if (CItem::s_ItemData.GetItemAdditionInfo(pItem->GetTypeID(),pItem->GetAddition(),pAddtionInfo))
		{
			if (pAddtionInfo.nLife)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf( strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10123),pAddtionInfo.nLife);
			}
			if (pAddtionInfo.nAttackMax)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10124),pAddtionInfo.nAttackMin,pAddtionInfo.nAttackMax);
			}
			if (pAddtionInfo.nDefense)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10125),pAddtionInfo.nDefense);
			}
			if (pAddtionInfo.nMAttackMax)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10126),pAddtionInfo.nMAttackMin,pAddtionInfo.nMAttackMax);
			}
			if (pAddtionInfo.nMDef)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10127),pAddtionInfo.nMDef);
			}
			if (pAddtionInfo.nDexterity)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10128),pAddtionInfo.nDexterity);
			}
			if (pAddtionInfo.nDodge)
			{
				MK_TIP_TAG () ;
				strMsgColor[nMsgNum] = 0xf600ff;
				sprintf(strMsg[nMsgNum++],GameDataSetQuery()->GetStr(10129),pAddtionInfo.nDodge);
			}
		}
	}

	if ( pItem->GetAmountLimit () / 100 > 0 && pItem->GetAmount () == 0 )
	{
		MK_TIP_TAG () ;
		strMsgColor[nMsgNum] = STRCOLOR_RED ;
		strcpy ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 110006 ) ) ;
	}

	if ( pItem->IsExpball () )
	{
		strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 140305 ), ( double )( int )pItem->GetData318 () * ( double )0.0001f ) ;
	}
	else if ( pItem->IsExpcrystal () )
	{
		strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 140870 ), pItem->GetData318 () ) ;
	}
	else if ( pItem->IsMemoryStone () )
	{
		if ( pItem->GetData318 () )
		{
			strMsgColor[nMsgNum] = 0xffbe04f3 ;
			GameMapFileInfo* pInfo = GetGameMapFile ( pItem->GetData318 () ) ;
			if ( pInfo != NULL )
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 141410 ), pInfo->strName.c_str (),
						pItem->GetWarGhostExp (), pItem->GetGemAtkType () ) ;
		}
	}
	else if ( pItem->IsMagicWafer () )
	{
		strMsgColor[nMsgNum] = 0xffbe04f3 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 129005 ), pItem->GetData318 () ) ;
	}
	else if ( pItem->IsPlantEudSminar () )
	{
		if ( pItem->GetData318 () )
		{
			char szName[255] = "" ;
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( ( pItem->GetData318 () + 106600 ) * 10, infoType ) )
			{
				strcpy ( szName, infoType.szName.GetString () ) ;
				strMsgColor[nMsgNum] = 0xffbe04f3 ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 142309 ), szName ) ;
			}
		}
	}
	else if ( pItem->IsChatEffect () )
	{
		int nYear = ( int )pItem->GetAvailabeTime () / 10000 ;
		int nMonth = ( int )pItem->GetAvailabeTime () / 100 % 100 ;
		int nDay = ( int )pItem->GetAvailabeTime () % 100 ;
		if ( pItem->IsChatEffectExpired () )
			strMsgColor[nMsgNum] = 0xfffa0000 ;
		else
			strMsgColor[nMsgNum] = 0xff0ac134 ;
		sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 142403 ), nYear, nMonth, nDay ) ;
	}
	else if ( pItem->TestKillCounting () )
	{
		const CMonsterInfo* pMonster = RoleDataQuery()->GetMonsterInfoByType ( pItem->GetWarGhostExp () ) ;
		if ( pMonster != NULL )
		{
			const MonsterFaceInfo* pFace = RoleDataQueryEx()->GetMonsterFaceInfo ( pMonster->dwReserved[2] ) ;
			if ( pFace != NULL )
			{
				strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 142521 ), pFace->strFace.c_str () ) ;
				DWORD dwKill = g_objHero.QueryMonsterFace ()->GetCount ( pMonster->dwReserved[2], FALSE ) ;
				if ( dwKill == ( DWORD )-1 )
					dwKill = pItem->GetData318 () ;
				strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
				dwKill -= pItem->GetData318 () ;
				if ( dwKill >= pItem->GetAvailabeTime () )
					dwKill = pItem->GetAvailabeTime () ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 142522 ), dwKill ) ;
				strMsgColor[nMsgNum] = STRCOLOR_WHITE ;
				sprintf ( strMsg[nMsgNum++], GameDataSetQuery()->GetStr ( 142523 ), pItem->GetAvailabeTime () ) ;
			}
		}
	}
	else if ( pItem->GetSort () == 15
			&& ( CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 3
				|| CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 4
				|| CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 5 ) )
		nIconWidth = 130 ;

	int nMaxStrLen = 0;
	for(int n=0;n<nMsgNum;n++)
	{
		if ( n == nNameLine )
		{
			if ( pItem->GetAddition () )
			{
				if ( strlen ( strMsg[n] ) + ( nMaskLen + strlen ( GameDataSetQuery()->GetStr ( 10122 ) ) ) > nMaxStrLen )
					nMaxStrLen = strlen ( strMsg[n] ) + ( nMaskLen + strlen ( GameDataSetQuery()->GetStr ( 10122 ) ) ) ;
			}
			else if ( strlen ( strMsg[n] ) + nMaskLen > nMaxStrLen )
				nMaxStrLen = strlen ( strMsg[n] ) + nMaskLen ;
		}
		if (strlen(strMsg[n]) >nMaxStrLen)
			nMaxStrLen = strlen(strMsg[n]);
	}

	int nInfoLine = ShowItemInfo(pItem,0 ,0,nMaxStrLen,FALSE);
	if ( pItem->m_dwData390 )
		nInfoLine += ShowMaskInfo ( pItem->GetMaskText ( 6 ), 0, 0, nMaxStrLen, FALSE, 0xff0000 ) ;
	if ( pItem->GetShopList () )
	{
		FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->FindSeized ( pItem->GetShopList (), pItem->GetID () ) ;
		if ( pInfo )
		{
			char szLine[SEIZED_LINE_AMOUNT][32] ;
			DWORD dwLineColor[4] ;
			int nLine = GetSeizedLines ( pItem->GetShopList (), pInfo, szLine, dwLineColor ) ;
			if ( szLine[4][4] != 0 )
				strcpy ( strAddtionLev, &szLine[4][4] ) ;
			for ( int nSeized = 0; nSeized < nLine; nSeized++ )
				nInfoLine += ShowMaskInfo ( szLine[nSeized], 0, 0, nMaxStrLen, FALSE, 0xff0000 ) ;
		}
	}
	if ( bAtStaticPnt )
	{
		pMsgPos.x = m_StaticPoint[0].x - nMaxStrLen*FontSize.iWidth - 44;
		pMsgPos.y = m_StaticPoint[0].y - 2;
	}
	else
	{
		int nX = nPosX - nMaxStrLen*FontSize.iWidth - nIconWidth - 14;
		int nBoxHeight = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10;
		if ( nBoxHeight < nIconWidth )
			nBoxHeight = nIconWidth ;
		int nY = nPosY + nBoxHeight;
		if(nY < CMyBitmap::GetScreenHeight() - 40 && nX >= 0)
		{
			if ( bOwnPos )
			{
				pMsgPos.x = nX + 5;
				pMsgPos.y = nPosY + 5;
			}
			else
			{
				switch(m_dwMsgDlgOwner)
				{
				case 30:case 73:
					pMsgPos.x = nX - 30;
					pMsgPos.y = nPosY - 30;
					break;
				case 37:
					pMsgPos.x = nX - 3;
					pMsgPos.y = nPosY - 2;
					break;
				default:
					pMsgPos.x = nX + 5;
					pMsgPos.y = nPosY + 5;
					break;
				}
			}
		}
		else if(nY < CMyBitmap::GetScreenHeight() - 40 && nX < 0)
		{
			if ( !bOwnPos && 37 == m_dwMsgDlgOwner )
			{
				pMsgPos.x = nPosX + 35 + 5;
				pMsgPos.y = nPosY - 2;
			}
			else
			{
				pMsgPos.x = nPosX + 35 + 5;
				pMsgPos.y = nPosY + 5;
			}
		}
		else if(nY >= CMyBitmap::GetScreenHeight() - 40 && nX >= 0)
		{
			pMsgPos.x = nX + 5;
			pMsgPos.y = nPosY + 35 - ((nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2) - 5;
		}
		else
		{
			pMsgPos.x = nPosX + 35 + 5;
			pMsgPos.y = nPosY + 35 - ((nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2) - 5;
		}
		if ( pMsgPos.x < 0 )
			pMsgPos.x = 0 ;
		if ( pMsgPos.y < 0 )
			pMsgPos.y = 0 ;
	}

	if (nInfoLine>0)
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp != NULL )
			{
				if ( pItem->IsEquipment () && pItem->TestData340 ( 4 ) )
					nInfoLine += 2 ;
				int nBackHeight = (nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10 ;
				if ( nBackHeight < nIconWidth )
					nBackHeight = nIconWidth ;
				m_dwData39607C = nMaxStrLen*FontSize.iWidth + nIconWidth + 14 ;
				m_dwData396080 = nBackHeight ;
				if ( nPosX == -10000 && nPosY == -10000 )
					return 0 ;
				int nHeight = pBmp->GetHeight () ;
				int nWidth = pBmp->GetWidth () ;
				CRect rect ( 0, 0, nWidth, nHeight ) ;
				pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth + nIconWidth + 14, nBackHeight ) ;
			}
		}
		else
		{
			m_dwData39607C = nMaxStrLen*FontSize.iWidth + 14 ;
			m_dwData396080 = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10 ;
			if ( nPosX == -10000 && nPosY == -10000 )
				return 0 ;
			RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
							nMaxStrLen*FontSize.iWidth+4 + 10,
							(nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10);
		}
	}
	else
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp != NULL )
			{
				int nBackHeight = (nMsgNum+nInfoLine)*(FontSize.iHeight+2) + 10 ;
				if ( nBackHeight < nIconWidth )
					nBackHeight = nIconWidth ;
				m_dwData39607C = nMaxStrLen*FontSize.iWidth + nIconWidth + 14 ;
				m_dwData396080 = nBackHeight ;
				if ( nPosX == -10000 && nPosY == -10000 )
					return 0 ;
				int nHeight = pBmp->GetHeight () ;
				int nWidth = pBmp->GetWidth () ;
				CRect rect ( 0, 0, nWidth, nHeight ) ;
				pAni->ShowEx ( 0, pMsgPos.x - 5, pMsgPos.y - 5, &rect, nMaxStrLen*FontSize.iWidth + nIconWidth + 14, nBackHeight ) ;
			}
		}
		else
		{
			m_dwData39607C = nMaxStrLen*FontSize.iWidth + 14 ;
			m_dwData396080 = (nMsgNum+nInfoLine)*(FontSize.iHeight+2)+2 + 10 ;
			if ( nPosX == -10000 && nPosY == -10000 )
				return 0 ;
			RoleDataQuery()->ShowInfoBack(pMsgPos.x - 5,	pMsgPos.y - 5,
				nMaxStrLen*FontSize.iWidth+4 + 10,
				(nMsgNum+nInfoLine)*(FontSize.iHeight+2)+ 10)  ;
		}
	}

	if ( pItem->IsExpball () )
		pItem->ShowExpBall ( pMsgPos.x + 5, pMsgPos.y + 5, 0, 0 ) ;
	else if ( pItem->IsPlantEudSminar () )
		pItem->ShowSeminar ( pMsgPos.x + 5, pMsgPos.y + 5, 0, 0 ) ;
	else if ( pItem->GetSort () == 15
			&& ( CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 3
				|| CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 4
				|| CastleManagerQuery ()->GetKind ( pItem->GetTypeID () % 100000 ) == 5 ) )
	{
		CastleUnitNameInfo* pNpcInfo = MyGameDataImpQuery ()->GetNpcInfo ( pItem->GetTypeID () / 10 % 1000 ) ;
		if ( pNpcInfo != NULL )
		{
			CMyPos posNpc = { pMsgPos.x + 5, pMsgPos.y + 5 } ;
			m_objSimpleRole.ShowNpc ( pNpcInfo->dwData1C, posNpc, 0, 0, 0, 1.0f ) ;
		}
	}
	else
	{
		IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( pItem->GetTypeID (), EXIGENCE_IMMEDIATE ) ;
		if ( pIcon != NULL )
			pIcon->Show ( 0, pMsgPos.x + 5, pMsgPos.y + 5 ) ;
	}

	for(int j=0;j<nMsgNum;j++)
	{
		CMyBitmap::ShowString(pMsgPos.x + nIconWidth + 2,pMsgPos.y+2+(FontSize.iHeight+2)*j,strMsgColor[j],strMsg[j]);
		if (j==nNameLine)
		{
			if ( nMaskLen > 0 )
				CMyBitmap::ShowString ( pMsgPos.x + nIconWidth + 2 + strlen ( strMsg[j] ) * FontSize.iWidth,
						pMsgPos.y+2+(FontSize.iHeight+2)*j, 0xffff00, szMaskText ) ;
			CMyBitmap::ShowString(pMsgPos.x + nIconWidth + 2 + ( strlen(strMsg[j]) + nMaskLen )*FontSize.iWidth,
				pMsgPos.y+2+(FontSize.iHeight+2)*j,0xf600ff,strAddtionLev);
		}
	}
	int nItemLine = ShowItemInfo(pItem,pMsgPos.x + nIconWidth + 2,
		pMsgPos.y + nMsgNum*(FontSize.iHeight+2)+2,nMaxStrLen);
	if ( pItem->m_dwData390 )
		nItemLine += ShowMaskInfo ( pItem->GetMaskText ( 6 ), pMsgPos.x + nIconWidth + 2, pMsgPos.y + ( nItemLine + nMsgNum ) * ( FontSize.iHeight + 2 ) + 4, nMaxStrLen, TRUE, 0xff0000 ) ;
	if ( pItem->GetShopList () )
	{
		FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->FindSeized ( pItem->GetShopList (), pItem->GetID () ) ;
		if ( pInfo )
		{
			char szLine[SEIZED_LINE_AMOUNT][32] ;
			DWORD dwLineColor[4] ;
			int nLine = GetSeizedLines ( pItem->GetShopList (), pInfo, szLine, dwLineColor ) ;
			for ( int nSeized = 0; nSeized < nLine; nSeized++ )
				nItemLine += ShowMaskInfo ( szLine[nSeized], pMsgPos.x + nIconWidth + 2, pMsgPos.y + ( nItemLine + nMsgNum ) * ( FontSize.iHeight + 2 ) + 4, nMaxStrLen, TRUE, dwLineColor[nSeized] ) ;
		}
	}
	return nMaxStrLen*FontSize.iWidth+4 + 10;
}
#undef MK_TIP_TAG

int CMyShellDlg::ShowItemInfo(CItem* pItem,int x, int y, int &nMaxLen,BOOL bCanShow)
{
	if(pItem != NULL)
	{
		char Static[256] = "" ;
		if ( strlen ( pItem->GetDesc () ) == 0 )
			return 0 ;
		strcpy(Static,pItem->GetDesc());

		if(!Static || strlen(Static)==0 || strcmp(Static,GameDataSetQuery()->GetStr(100122)) ==0 )
			return 0;

		if (nMaxLen<=16)
		{
			if (strlen(Static)>nMaxLen)
			{
				if (strlen(Static)>=16)
				{
					nMaxLen = 16;
				}
				else
				{
					nMaxLen = strlen(Static);
				}
			}
		}
		int nDescLine = 1 ;
		int nCharIndex[64];
		nCharIndex[0] = 0;

		int nSingle = 0;
		int nLineNum = 0;
		int i ;
		for ( i = 0; i < strlen ( Static ) && nDescLine < 63; i++ )
		{
			if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
			{
				nLineNum += 2;
				i++;
			}
			else
			{
				nSingle++;
				nLineNum++;
			}
			if ( nLineNum >= nMaxLen )
			{
				if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
				{
					for ( int j = i; j > i - nMaxLen; j-- )
					{
						if ( Static[j] == '~' )
						{
							i -= i - j;
							break;
						}
					}
				}
				if ( nSingle % 2 == 0 )
				{
					nSingle = 0;
					nLineNum = 0;
					nCharIndex[nDescLine] = i + 1;
					nDescLine++;
				}
				else
				{
					i -= nLineNum - nMaxLen;
					nCharIndex[nDescLine] = i +1 - ( nLineNum - nMaxLen );
					nSingle = 0;
					nLineNum = 0;
					nDescLine++;
				}
			}
		}
		if ( nSingle % 2 == 0 )
		{
			nCharIndex[nDescLine] = i + 1 ;
		}
		else
		{
			nCharIndex[nDescLine] = i ;
		}

		DWORD STRCOLOR_YELLOW = 0xffff00;
		int nPosX  = x;
		int nPosY  = y+2;
		int nLineDes = 0;
		CMySize psizeFont;
		CMyBitmap::GetFontSize(psizeFont);
		char strTemp[256]="" ;
		int nOffset = 0;
		for (i = 0; i < nDescLine; i++ )
		{
			strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
			strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';

			if (strlen(strTemp) > 0)
			{
				if (bCanShow)
				{
					CMyBitmap::ShowString (nPosX,
						nPosY + nOffset,
						STRCOLOR_YELLOW,
						CMyShellApp::StringChange ( strTemp, 1 ) ) ;
						nOffset += psizeFont.iHeight + 2;
				}
				nLineDes++;
			}
		}
		if ( bCanShow && pItem->IsEquipment () && pItem->TestData340 ( 4 ) )
		{
			DWORD dwColor = strtol ( GameDataSetQuery ()->GetStr ( 161479 ), NULL, 16 ) ;
			if ( dwColor == 0 )
				dwColor = 0xFFFFFF ;
			DWORD dwYear = 0, dwMonth = 0, dwDay = 0 ;
			pItem->GetDate340 ( &dwYear, &dwMonth, &dwDay ) ;
			char szDate[256] = "" ;
			sprintf ( szDate, GameDataSetQuery ()->GetStr ( 161447 ), pItem->GetName (), dwYear ) ;
			CMyBitmap::ShowString ( x, y + nOffset + 2, dwColor, szDate ) ;
			nOffset += psizeFont.iHeight + 2 ;
			sprintf ( szDate, GameDataSetQuery ()->GetStr ( 161448 ), dwMonth, dwDay ) ;
			CMyBitmap::ShowString ( x, y + nOffset + 2, dwColor, szDate ) ;
			nLineDes += 2 ;
		}
		return nLineDes;
	}
	return 0;
}

int CMyShellDlg::ShowMaskInfo ( const char* pszText, int x, int y, int& nMaxLen, BOOL bCanShow, DWORD dwColor )
{
	if ( pszText == NULL )
		return 0 ;
	char Static[512] = "" ;
	if ( strlen ( pszText ) == 0 )
		return 0 ;
	strcpy ( Static, pszText ) ;
	RemoveChar ( Static, '#' ) ;
	if ( !Static || strlen ( Static ) == 0 )
		return 0 ;

	if ( nMaxLen <= 16 )
	{
		if ( strlen ( Static ) > nMaxLen )
		{
			if ( strlen ( Static ) >= 16 )
				nMaxLen = 16 ;
			else
				nMaxLen = strlen ( Static ) ;
		}
	}
	int nDescLine = 1 ;
	int nCharIndex[64] ;
	nCharIndex[0] = 0 ;
	int nSingle = 0 ;
	int nLineNum = 0 ;
	int i ;
	for ( i = 0 ; i < strlen ( Static ) && nDescLine < 63 ; i++ )
	{
		if ( CMyBitmap::IsDBCSLeadByte ( Static, i ) )
		{
			nLineNum += 2 ;
			i++ ;
		}
		else
		{
			nSingle++ ;
			nLineNum++ ;
		}
		if ( nLineNum >= nMaxLen )
		{
			if ( strcmp ( GameDataSetQuery ()->GetVersionInfo (), "English" ) == 0 )
			{
				for ( int j = i ; j > i - nMaxLen ; j-- )
				{
					if ( Static[j] == ' ' )
					{
						i -= i - j ;
						break ;
					}
				}
			}
			if ( nSingle % 2 == 0 )
			{
				nSingle = 0 ;
				nLineNum = 0 ;
				nCharIndex[nDescLine] = i + 1 ;
				nDescLine++ ;
			}
			else
			{
				i -= nLineNum - nMaxLen ;
				nCharIndex[nDescLine] = i + 1 - ( nLineNum - nMaxLen ) ;
				nSingle = 0 ;
				nLineNum = 0 ;
				nDescLine++ ;
			}
		}
	}
	if ( nSingle % 2 == 0 )
		nCharIndex[nDescLine] = i + 1 ;
	else
		nCharIndex[nDescLine] = i ;

	int nLineDes = 0 ;
	CMySize psizeFont ;
	CMyBitmap::GetFontSize ( psizeFont ) ;
	char strTemp[256] = "" ;
	int nOffset = 0 ;
	for ( i = 0 ; i < nDescLine ; i++ )
	{
		strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] ) ;
		strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0' ;
		if ( strlen ( strTemp ) > 0 )
		{
			if ( bCanShow )
			{
				CMyBitmap::ShowString ( x, y + nOffset + 2, dwColor, CMyShellApp::StringChange ( strTemp, 1 ) ) ;
				nOffset += psizeFont.iHeight + 2 ;
			}
			nLineDes++ ;
		}
	}
	return nLineDes ;
}

void CMyShellDlg::OnIconPickUp(LPARAM lParam)
{
	m_PickUpDlgID = lParam ;
	switch ( lParam )
	{
	case 106:
		g_objHero.SendPetTalent ( m_DlgMain.m_DlgMonsterTalent.GetMonster (),
								  m_DlgMain.m_DlgMonsterTalent.m_GriSkill.GetPickUpTypeID (), 0 ) ;
		break ;
	case 80:
		m_IconTypeID = m_DlgMain.m_DlgMonsterNewTalent.m_GridTalent.GetPickUpTypeID () ;
		m_DlgMain.m_DlgMonsterNewTalent.SelectTalent ( m_IconTypeID ) ;
		break ;
	case 63:
		{
			if ( m_DlgMain.m_DlgMonster.m_nListType == 1 )
				break ;
			m_IconTypeID = m_DlgMain.m_DlgMonster.m_GriSkill.GetPickUpTypeID () ;
			TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo ( m_IconTypeID ) ;
			if ( pInfo == NULL || ( WORD )pInfo->nData3[7] != 1 )
				break ;
			g_bPickUp = true ;
			m_IconMousePnt = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetPickUpMousePnt () ;
			m_IconIndex = m_DlgMain.m_DlgMonster.m_GriSkill.GetPickUpIndex () ;
			m_btIconType = ICON_TYPE_PETTANTLE ;
			m_IconRealID = m_DlgMain.m_DlgMonster.m_GriSkill.GetPickUpRealID () ;
		}
		break ;
	case 81:
		m_IconTypeID = m_DlgMain.m_DlgMonsterNewTalent.m_GridSkill.GetPickUpTypeID () ;
		m_DlgMain.m_DlgMonsterNewTalent.SelectSkill ( m_IconTypeID ) ;
		break ;
	case 77:
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetPickUpIndex () ;
		m_btIconType = ICON_TYPE_SKILL ;
		m_IconRealID = m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.m_GridCombie.GetPickUpRealID () ;
		break ;
	case 82:
		if ( !g_bPickUp )
		{
			const char* pszSound = g_objFontScale.GetString ( this, CMyShellDlg::IDD, "SoundPickMainSkill" ) ;
			if ( pszSound && pszSound[0] != 0 )
				RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
			CMyGrid* pGrid = ( CMyGrid* )lParam ;
			if ( m_DlgMain.m_btRightPage == 0 )
				pGrid = &m_DlgMain.m_RightBox0 ;
			g_bPickUp = true ;
			m_IconMousePnt = pGrid->GetPickUpMousePnt () ;
			m_IconTypeID = pGrid->GetPickUpTypeID () ;
			m_IconIndex = pGrid->GetPickUpIndex () ;
			m_btIconType = pGrid->GetPickUpType () ;
			m_IconRealID = pGrid->GetPickUpRealID () ;
		}
		break ;
	case 3:
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_LeftBox0.GetPickUpMousePnt ( ) ;
		m_IconTypeID = m_DlgMain.m_LeftBox0.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_LeftBox0.GetPickUpIndex () ;
		m_btIconType = ICON_TYPE_ITEM ;
		m_IconRealID = m_DlgMain.m_LeftBox0.GetPickUpRealID() ;
		break ;
	case 61:
		if ( m_uCmd == CMD_USEITEMTO )
			break ;
		g_bPickUp = true;
		m_btIconType = ICON_TYPE_ITEM ;
		m_IconRealID = m_DlgMain.m_DlgMonster.GetCurMonsterID() ;
		m_DlgMain.m_DlgMonsterImprove.SetPickUpMonsterId(m_IconRealID);
		m_DlgMain.m_DlgMonsterEvolve.InsertMonster(m_IconRealID);
		m_DlgMain.m_DlgMonsterNewLife.InsertMonster(m_IconRealID);
		m_DlgMain.m_DlgMonsterNewTalent.InsertMonster(m_IconRealID);
		m_DlgMain.m_DlgAddAucItem.SetPickUpIcon(m_IconRealID);
		m_DlgMain.m_DlgEudSell.SetIconID ( m_IconRealID ) ;
		m_DlgMain.m_DlgTotemRegister.SetIconID ( m_IconRealID ) ;
		m_DlgMain.m_DlgEudPurchase.SetIconID ( m_IconRealID ) ;
		m_DlgMain.m_DlgMpcBooth.SetPickUpState(g_bPickUp,m_IconRealID);
		m_DlgMain.m_DlgHatchBatch.SetDrag ( m_IconRealID, 1 ) ;
		break;
	case 59:
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpRealID() ;
		m_btIconType = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.GetPickUpType () ;
		m_DlgMain.m_DlgAddAucItem.SetPickUpIcon(m_IconRealID);
		m_DlgMain.m_DlgMpcBooth.SetPickUpState(g_bPickUp,m_IconRealID);
		m_DlgMain.m_DlgHatchBatch.SetDrag ( m_IconRealID, 2 ) ;
		break;
	case 21:
		if ( m_bIconFix )
		{
			if ( lParam == 21 )
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp();
			CItem* RepairItem = g_objHero.GetItem ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID (), true ) ;
			if ( RepairItem == NULL )
				break ;
			if ( RepairItem->TestStatus ( 1 ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127645 ), 0x7D5, 0xFF0000, 0, 0 ) ;
				break ;
			}
			if ( RepairItem->GetAmount () == 0 )
			{
				CMyShellDlg::PlaySoundEvent ( 10116 ) ;
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110011 ), RepairItem->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, 0 ) ;
				break ;
			}
			if ( m_bIconFix == 106 )
			{
				if ( RepairItem->GetAmount () == RepairItem->GetAmountLimit () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160010 ), 0x7D5, 0xFF0000, 0, 0 ) ;
					break ;
				}
				OBJID idPetItem = FeatureHubQuery ()->GetData22C () ;
				DWORD dwTalent = FeatureHubQuery ()->GetData230 () ;
				if ( g_objHero.TestPetTalent ( idPetItem, dwTalent ) )
				{
					FeatureHubQuery ()->SendDataArrayE3 ( idPetItem, dwTalent, RepairItem->GetID (), 0, 0 ) ;
					m_bIconFix = false ;
					break ;
				}
				CPet* pPet = g_objHero.GetPetByItem ( idPetItem, 0 ) ;
				if ( pPet != NULL )
					pPet->SetCoolDown ( ( USHORT )dwTalent, ::TimeGet (), 1 ) ;
				m_bIconFix = false ;
				break ;
			}
			if ( !g_objPlayerSet.GetPlayer ( m_DlgMain.m_DlgNpcBuy.GetShopID (), false ) )
			{
				if ( ( int ) g_objHero.GetData6298 ()->GetData () < 4 )
					break ;
			}
			CMyShellDlg::PlaySoundEvent ( 10115 ) ;
			g_objHero.RepairItem ( RepairItem->GetID (), 0, m_DlgMain.m_DlgNpcBuy.GetShopID () ) ;
			break ;
		}
		if ( m_uCmd == CMD_USEITEMTO )
		{
			if ( lParam == 21 )
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp();
			if ( g_objHero.m_dwData52B4 == 0 )
				return ;
			OBJID idItem = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID () ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( !pItem->IsEquipment () )
				return ;
			CItem* pTarget = g_objHero.GetItem ( g_objHero.m_dwData52B4, true ) ;
			if ( pTarget == NULL || pItem == NULL )
				return ;
			if ( !CDlgEquip::TestEmbedGem ( pItem, pTarget ) )
				return ;
			m_IconRealID = idItem ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 227, 1 ) ;
			return ;
		}

		if ( m_dwData395E24 )
		{
			CItem* pItem = g_objHero.GetItem ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID (), true ) ;
			if ( pItem == NULL )
				break ;
			if ( pItem->TestStatus ( 1 ) )
			{
				OBJID idPetItem = FeatureHubQuery ()->GetData22C () ;
				DWORD dwTalent = FeatureHubQuery ()->GetData230 () ;
				if ( g_objHero.TestPetTalent ( idPetItem, dwTalent ) )
					FeatureHubQuery ()->SendDataArrayE3 ( idPetItem, dwTalent, pItem->GetID (), 0, 0 ) ;
				else
				{
					CPet* pPet = g_objHero.GetPetByItem ( idPetItem, 0 ) ;
					if ( pPet != NULL )
						pPet->SetCoolDown ( ( USHORT )dwTalent, ::TimeGet (), 1 ) ;
				}
			}
			else
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 133, 10025 ) ;
			if ( m_PickUpDlgID == 21 )
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp();
			m_dwData395E24 = 0 ;
			break ;
		}

		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID() ;
		m_btIconType = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpType () ;
		m_DlgMain.m_DlgEmbed.SetPickUpState(m_IconRealID) ;
		m_DlgMain.m_DlgGemInlay.SetPickUpItemID(m_IconRealID) ;
		m_DlgMain.m_DlgImprove.SetPickUpState(m_IconRealID);
		m_DlgMain.m_DlgMpcGoods.SetPickUpItemID( m_IconRealID ) ;
		m_DlgMain.m_DlgTaskUpItem.SetTaskUpItem( m_IconRealID ) ;
		m_DlgMain.m_DlgQuery.m_DlgEquip.SetPickUpItemID(m_IconRealID);
		m_DlgMain.m_DlgMpcBooth.SetPickUpState(g_bPickUp,m_IconRealID);
		m_DlgMain.m_DlgAddAucItem.SetPickUpIcon(m_IconRealID);
		m_DlgMain.m_DlgIdentify.SetPickUpItemID(m_IconRealID);
		m_DlgMain.m_DlgSpecialRepair.SetPickUpItemID(m_IconRealID);
		m_DlgMain.m_DlgMarketRepair.SetPickUpItemID(m_IconRealID);
		{
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( pItem != NULL && pItem->GetSort () == 14 )
			{
				m_DlgMain.m_DlgCoatTrade.SetPendingItem ( m_IconRealID ) ;
			}
		}
		break ;
	case 20:
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpTypeID () ;
		m_IconIndex =  m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID() ;
		m_btIconType = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpType () ;
		break ;
	case 137:
		g_bPickUp = true ; m_IconMousePnt = m_DlgMain.m_DlgStoneShop.m_GriGoods.GetPickUpMousePnt () ; m_IconTypeID = m_DlgMain.m_DlgStoneShop.m_GriGoods.GetPickUpTypeID () ; m_IconIndex = m_DlgMain.m_DlgStoneShop.m_GriGoods.GetPickUpIndex () ; m_IconRealID = m_DlgMain.m_DlgStoneShop.m_GriGoods.GetPickUpRealID () ; m_btIconType = m_DlgMain.m_DlgStoneShop.m_GriGoods.GetPickUpType () ;
		break ;
	case 138:
	case 139:
	case 140:
		{ int nGrid = 0 ; g_bPickUp = true ; if ( m_DlgMain.m_DlgStoneShop.GetMouseGrid ( &nGrid ) ) { m_IconMousePnt = m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetPickUpMousePnt () ; m_IconTypeID = m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetPickUpTypeID () ; m_IconIndex = m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetPickUpIndex () ; m_IconRealID = m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetPickUpRealID () ; m_btIconType = m_DlgMain.m_DlgStoneShop.m_pGriRecommend[nGrid]->GetPickUpType () ; } }
		break ;
	case 51:
		if ( m_bIconFix )
		{
			int nPos = m_DlgMain.m_DlgQuery.m_DlgEquip.GetPickUpPosition() ;
			CItem* RepairItem = g_objHero.GetEquipment(nPos) ;
			if ( RepairItem == NULL )
				break ;
			if ( RepairItem->GetAmount () == 0 )
			{
				CMyShellDlg::PlaySoundEvent ( 10116 ) ;
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110011 ), RepairItem->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, 0 ) ;
				break ;
			}
			if ( m_bIconFix == 106 )
			{
				if ( RepairItem->GetAmount () == RepairItem->GetAmountLimit () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160010 ), 0x7D5, 0xFF0000, 0, 0 ) ;
					break ;
				}
				OBJID idPetItem = FeatureHubQuery ()->GetData22C () ;
				DWORD dwTalent = FeatureHubQuery ()->GetData230 () ;
				if ( g_objHero.TestPetTalent ( idPetItem, dwTalent ) )
				{
					FeatureHubQuery ()->SendDataArrayE3 ( idPetItem, dwTalent, RepairItem->GetID (), 0, 0 ) ;
					m_bIconFix = false ;
					break ;
				}
				CPet* pPet = g_objHero.GetPetByItem ( idPetItem, 0 ) ;
				if ( pPet != NULL )
					pPet->SetCoolDown ( ( USHORT )dwTalent, ::TimeGet (), 1 ) ;
				m_bIconFix = false ;
				break ;
			}
			if ( !g_objPlayerSet.GetPlayer ( m_DlgMain.m_DlgNpcBuy.GetShopID (), false ) )
			{
				if ( ( int ) g_objHero.GetData6298 ()->GetData () < 4 )
					break ;
			}
			CMyShellDlg::PlaySoundEvent ( 10115 ) ;
			g_objHero.RepairItem ( RepairItem->GetID (), 0, m_DlgMain.m_DlgNpcBuy.GetShopID () ) ;
			break ;
		}
		if ( m_uCmd == CMD_USEITEMTO )
		{
			m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip () ;
			return ;
		}

		m_IconMousePnt = m_DlgMain.m_DlgQuery.m_DlgEquip.GetPickUpMousePnt() ;
		m_IconIndex = m_DlgMain.m_DlgQuery.m_DlgEquip.GetPickUpPosition() ;
		m_btIconType = ICON_TYPE_EQUIP ;
		g_bPickUp = true ;
		break ;
	case 67:
		{
			int nIndex = m_DlgMain.m_DlgMonsterHatch.m_GridEggs.GetPickUpIndex ();
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( nIndex ) ;
			if ( pOutItem != NULL )
			{
				if (pOutItem->GetPackageType() == PACKAGE_PET && g_objHero.GetItemAmount (PACKAGE_PET) >= g_objHero.GetPackageLimit (PACKAGE_PET) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10698 ), 0x7D5, 0xFF0000, 0, 0 ) ;
					m_DlgMain.m_DlgMonsterHatch.m_GridEggs.ReSumePickUp();
					return ;
				}
				else if (pOutItem->GetPackageType() == PACKAGE_EGG)
				{
					m_DlgMain.m_DlgMonsterHatch.m_GridEggs.ReSumePickUp();
					m_DlgConfirm.SetConfirmDlg(34,NULL,nIndex);
					return;
				}
				OBJID OutItemID = pOutItem->GetID () ;
				g_objHero.CheckOutItem ( OutItemID ) ;
			}
		}
		break;
	case 62:
		{
			int nIndex = m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.GetPickUpIndex ();
			CItem* pOutItem = g_objHero.GetPackage2ItemByIndex ( nIndex ) ;
			if ( pOutItem != NULL )
			{
				if (pOutItem->GetPackageType() == PACKAGE_PET && g_objHero.GetItemAmount (PACKAGE_PET) >= g_objHero.GetPackageLimit (PACKAGE_PET) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10698 ), 0x7D5, 0xFF0000, 0, 0 ) ;
					m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.ReSumePickUp();
					return ;
				}
				else if (pOutItem->GetPackageType() == PACKAGE_EGG)
				{
					m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.ReSumePickUp();
					m_DlgConfirm.SetConfirmDlg(37,NULL,nIndex);
					return;
				}
				CMyShellDlg::PlaySoundEvent ( 10007 ) ;
				g_objHero.CheckOutItem2 ( pOutItem->GetID () ) ;
			}
		}
		break;
	case 68:
		if ( m_bIconFix )
		{
			m_bIconFix = false ;
			break ;
		}
		g_bPickUp = true ;
		m_btIconType = ICON_TYPE_DEPOT ;
		m_IconIndex = m_DlgMain.m_DlgMonsterStorage.GetPickIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMonsterStorage.GetPickID () ;
		break;
	case 25:
		if ( m_bIconFix )
		{
			m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp();
			m_bIconFix = false ;
			break ;
		}
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpRealID() ;
		m_btIconType = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpType () ;
		break ;
	case 72:
		if ( m_bIconFix )
		{
			m_DlgMain.m_DlgAucPackage.m_GridAucitem.ReSumePickUp();
			m_bIconFix = false ;
			break ;
		}
		g_bPickUp = true ;
		m_IconMousePnt = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetPickUpRealID() ;
		m_btIconType = m_DlgMain.m_DlgAucPackage.m_GridAucitem.GetPickUpType () ;
		break;
	case 28:
		m_btIconType = ICON_TYPE_ACTION ;
		g_bPickUp = true ;
		break ;
	case 29:
		m_IconTypeID = m_DlgMain.m_DlgQuery.m_DlgSkill.m_idPickSkill ;
		if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 )
			m_btIconType = ICON_TYPE_LIFESKILL ;
		else
			m_btIconType = ICON_TYPE_SKILL ;
		g_bPickUp = true ;
		break ;
	case 66:
		m_IconTypeID = m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.m_nData64 ;
		m_btIconType = ICON_TYPE_SKILL ;
		g_bPickUp = true ;
		break ;
	}
	CRect rect ;
	CMyShellDlg::GetWindowRect ( rect ) ;
	switch ( lParam )
	{
	case 28:
		m_IconShowPnt.x = m_IconMousePnt.x - rect.left - 16;
		m_IconShowPnt.y = m_IconMousePnt.y - rect.top - 16;
		break ;
	default:
		m_IconShowPnt.x = m_IconMousePnt.x - rect.left ;
		m_IconShowPnt.y = m_IconMousePnt.y - rect.top ;
		break ;
	}
}

void CMyShellDlg::ShowPickUpIcon()
{
	if (!g_bPickUp)
		return;

	POINT mousePnt ;
	GetCursorPos ( &mousePnt ) ;
	mousePnt.x -=16;
	mousePnt.y -=16;
	switch ( m_btIconType )
	{
	case ICON_TYPE_DEPOT:
		{
			CItem *pItem = g_objHero.GetPackageItemByIndex( m_IconIndex ) ;
			if ( pItem != NULL )
			{
				CMyPos posMouse;
				::MouseCheck(posMouse.x, posMouse.y);
				pItem->ShowMiniItem( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
					m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ),false);
			}
		}
		break;
	case ICON_TYPE_EQUIP:
		{
			CItem *pItem = g_objHero.GetEquipment( m_IconIndex ) ;
			if ( pItem != NULL )
			{
				CMyPos posMouse;
				::MouseCheck(posMouse.x, posMouse.y);
				pItem->ShowMiniItem( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
									 m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ),false);
			}
		}
		break ;
	case ICON_TYPE_ITEM:
		{
			CItem* pItem = g_objHero.GetItem( m_IconRealID, true ) ;
			if ( pItem != NULL )
			{
				CMyPos posMouse;
				::MouseCheck(posMouse.x, posMouse.y);
				if ( pItem->IsExpball () )
					pItem->ShowExpBall ( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
										 m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ), 64, 64 ) ;
				else if ( pItem->IsPlantEudSminar () )
					pItem->ShowSeminar ( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
										 m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ), 64, 64 ) ;
				else
					pItem->ShowMiniItem( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
										 m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ),false);
			}
			else
				g_bPickUp = false ;
		}
		break ;
	case ICON_TYPE_SHOP:
		{
			CItem *pItem = g_objShop.GetItemByTypeID( m_IconTypeID ) ;
			if ( pItem != NULL )
			{
				CMyPos posMouse;
				::MouseCheck(posMouse.x, posMouse.y);
				pItem->ShowMiniItem( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
									 m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ),false);
			}
		}
		break ;
	case ICON_TYPE_ACTION:
		{
			char strName[32] ;
			sprintf ( strName, "ButtonA%d", m_IconTypeID ) ;
			IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													      strName,
														  EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
								m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
		}
		break ;
	case ICON_TYPE_SKILL:
		{
			char strName[32] ;
			sprintf ( strName, "MagicSkillType%d", m_IconTypeID ) ;
			if(m_IconTypeID != ID_NONE)
			{
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( g_strMagicAni,
													      strName,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni != NULL )
					ShowAni->Show ( 0,
									m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
									m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
			}
		}
		break ;
	case ICON_TYPE_LIFESKILL:
		if ( m_IconTypeID != ID_NONE )
		{
			char strName[32] ;
			sprintf ( strName, "%d", m_IconTypeID ) ;
			IAni* ShowAni = RoleDataQuery()->GetLifeSkillIcon ( strName, EXIGENCE_NORMAL ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
								m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
		}
		break ;
	case ICON_TYPE_XP:
		{
			char strName[32] ;
			sprintf ( strName, "MagicSkillType%d", m_IconTypeID ) ;
			IAni* ShowAni = GameDataSetQuery()->GetDataAni ( g_strMagicAni,
													      strName,
														  EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
								m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
		}
		break;
	case ICON_TYPE_PETTANTLE:
		{
			IAni* ShowAni = RoleDataQuery()->GetPetTantleIcon ( m_IconTypeID, EXIGENCE_NORMAL ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
								m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
		}
		break ;
	}
}

void CMyShellDlg::OnIconDrop( LPARAM lParam )
{
	switch ( lParam )
	{
	case 68:
		if ( m_PickUpDlgID == 61 )
		{
			if ( ( DWORD )g_objHero.GetListItemAmount ( 2 ) >= g_objHero.m_dwData62E8 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160493 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			g_objHero.CheckInItem ( m_IconRealID ) ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 59 )
		{
			if ( g_objHero.GetPackageItemAmount () >= 10 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10107 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			g_objHero.CheckInItem ( m_IconRealID ) ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 68 )
		{
			g_bPickUp = false ;
		}
		break ;
	case 142:
		if ( m_PickUpDlgID == 61 || m_PickUpDlgID == 59 )
		{
			if ( g_objHero.GetItem ( m_IconRealID, true ) == NULL )
			{
				g_bPickUp = false ;
				break ;
			}
			m_DlgMain.m_DlgHatchBatch.SetMain ( m_IconRealID ) ;
			CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 142 )
			g_bPickUp = false ;
		else
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110003 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		break ;
	case 67:
		if ( m_PickUpDlgID == 59 )
		{
			if ( g_objHero.GetPackageItemAmount () >= 5 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10860 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgMonster.m_DlgEidolonSac.ResetEggs () ;
				g_bPickUp = false ;
				return ;
			}
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem == NULL )
			{
				g_bPickUp = false ;
				return ;
			}
			BOOL bEnable = true ;
			if ( g_objHero.GetLev () < pItem->GetLevelRequired () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10808 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				bEnable = false ;
			}
			if ( pItem->GetProfessionRequired () != 0 && g_objHero.GetProfession () != pItem->GetProfessionRequired () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10808 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				g_bPickUp = false ;
				return ;
			}
			if ( bEnable )
				m_DlgMain.m_DlgMonsterHatch.AddEgg ( m_IconRealID ) ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 67 )
		{
			m_DlgMain.m_DlgMonsterHatch.m_GridEggs.ReSumePickUp () ;
			g_bPickUp = false ;
		}
		else
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110003 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		break ;
	case 62:
		if ( m_PickUpDlgID == 59 )
		{
			if ( g_objHero.GetPackage2ItemAmount () >= ( int )g_objHero.m_dwData4CD4 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10860 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgMonster.m_DlgEidolonSac.ResetEggs () ;
				g_bPickUp = false ;
				return ;
			}
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem == NULL )
			{
				g_bPickUp = false ;
				return ;
			}
			BOOL bEnable = true ;
			if ( g_objHero.GetLev () < pItem->GetLevelRequired () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10808 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				bEnable = false ;
			}
			if ( pItem->GetProfessionRequired () != 0 && g_objHero.GetProfession () != pItem->GetProfessionRequired () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10808 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				g_bPickUp = false ;
				return ;
			}
			if ( bEnable )
				m_DlgConfirm.SetConfirmDlg ( 40, NULL, m_IconRealID ) ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 62 )
		{
			m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriBrood.ReSumePickUp () ;
			g_bPickUp = false ;
		}
		break ;
	case 3:
	case 82:
		{
			CMyGrid* pGrid = NULL ;
			if ( m_PickUpDlgID == 21 || m_PickUpDlgID == 64 || m_PickUpDlgID == 3 )
			{
				if ( lParam == 82 )
					return ;
				if ( m_DlgMain.m_btLeftPage == 0 )
					pGrid = &m_DlgMain.m_LeftBox0 ;
				CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
				if ( pItem && CMyShellDlg::IsTeleportItem ( pItem ) )
				{
					for ( int i = 0; i < 1; i++ )
					{
						for ( int j = 0; j < 5; j++ )
						{
							if ( pGrid->GetIconRealID ( j ) == m_IconRealID )
							{
								pGrid->SetIconRealID ( j, -1 ) ;
								pGrid->RemoveIcon ( i + 1, j + 1 ) ;
							}
						}
					}
				}
				else
				{
					for ( int j = 0; j < 5; j++ )
					{
						if ( pGrid->GetGridAble ( CPoint ( j + 1, 1 ) ) && pGrid->GetIconTypeID ( j ) == m_IconTypeID )
						{
							pGrid->SetIconRealID ( j, -1 ) ;
							pGrid->RemoveIcon ( 1, j + 1 ) ;
							break ;
						}
					}
				}
			}
			else
			{
				if ( lParam == 3 )
					return ;
				if ( m_DlgMain.m_btRightPage == 0 )
					pGrid = &m_DlgMain.m_RightBox0 ;
				const char* pszSound = g_objFontScale.GetString ( this, CMyShellDlg::IDD, "SoundDropMainSkill" ) ;
				if ( pszSound && pszSound[0] != 0 )
					RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
			}
			if ( pGrid == NULL )
				return ;
			if ( m_PickUpDlgID == 21 )
			{
				g_bPickUp = false ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				if ( !g_objHero.GetItem ( m_IconRealID ) )
					return ;
				CPoint InsertLandR = pGrid->GetInsertLandR () ;
				int nIndex = pGrid->InsertIcon ( InsertLandR.y,
												 InsertLandR.x,
												 m_IconTypeID,
												 m_IconIndex,
												 ICON_TYPE_QUSE ) ;
				pGrid->SetIconRealID ( nIndex, m_IconRealID ) ;
				CMyShellDlg::SetQUseItemNum ( ) ;
				m_DlgMain.m_dwData36DF5C = 1 ;
			}
			else if ( m_PickUpDlgID == 3 )
			{
				g_bPickUp = false ;
				CPoint InsertLandR = pGrid->GetInsertLandR () ;
				int nIndex = pGrid->InsertIcon ( InsertLandR.y,
												 InsertLandR.x,
												 m_IconTypeID,
												 m_IconIndex,
												 ICON_TYPE_QUSE ) ;
				pGrid->SetIconRealID ( nIndex, m_IconRealID ) ;
				CMyShellDlg::SetQUseItemNum ( ) ;
				m_DlgMain.m_dwData36DF5C = 1 ;
			}
			else if ( m_PickUpDlgID == 29 || m_PickUpDlgID == 77 || m_PickUpDlgID == 82 || m_PickUpDlgID == 66 || m_PickUpDlgID == 63 )
			{
				m_DlgMain.m_dwData36DF58 = 1 ;
				MagicTypeInfo infoMagic ;
				g_bPickUp = false ;
				CPoint InsertLandR = pGrid->GetInsertLandR () ;
				int nIndex = pGrid->GetGridIndex ( InsertLandR ) ;
				CPoint LineAndRow = pGrid->GetLineAndRow ( CPoint ( -1000, 0 ) ) ;
				int nOldIndex = 0 ;
				for ( int i = 1; i <= LineAndRow.x; i++ )
				{
					for ( int j = 1; j <= LineAndRow.y; j++ )
					{
						if ( nIndex != ( i - 1 ) * LineAndRow.y + j
							&& pGrid->GetIconTypeID ( ( i - 1 ) * LineAndRow.y + j - 1 ) == m_IconTypeID )
						{
							pGrid->RemoveIcon ( i, j ) ;
							pGrid->DelIconEffect ( i, j, "", 1 ) ;
							nOldIndex = ( i - 1 ) * LineAndRow.y + j ;
							break ;
						}
					}
				}
				if ( m_PickUpDlgID == 63 || m_btIconType == ICON_TYPE_PETTANTLE )
				{
					pGrid->InsertIcon ( InsertLandR.y,
										InsertLandR.x,
										m_IconTypeID,
										m_DlgMain.m_btRightPage * g_nQUseAmount + nIndex,
										ICON_TYPE_PETTANTLE,
										false ) ;
				}
				else
				{
					BOOL bLifeSkill = false ;
					for ( UINT i = 0; i < m_DlgMain.m_deqQUse.size (); i++ )
					{
						QUseInfo* pInfo = m_DlgMain.m_deqQUse[i] ;
						if ( pInfo && pInfo->dwType == 6 && pInfo->nPos == nOldIndex )
						{
							bLifeSkill = true ;
							break ;
						}
					}
					if ( bLifeSkill )
					{
						pGrid->InsertIcon ( InsertLandR.y,
											InsertLandR.x,
											m_IconTypeID,
											m_DlgMain.m_btRightPage * g_nQUseAmount + nIndex,
											ICON_TYPE_LIFESKILL,
											false ) ;
					}
					else
					{
						pGrid->InsertIcon ( InsertLandR.y,
											InsertLandR.x,
											m_IconTypeID,
											m_DlgMain.m_btRightPage * g_nQUseAmount + nIndex,
											ICON_TYPE_SKILL,
											false ) ;
						if ( CMagic::s_objMagicData.GetMagicTypeInfo ( m_IconTypeID, 0, infoMagic ) )
						{
							if ( strcmp ( infoMagic.szExtra, "NULL" ) != 0 )
							{
								CPoint pnt = pGrid->GetGridPnt ( InsertLandR.y, InsertLandR.x ) ;
								m_EffectExItemPos.x = pnt.x ;
								m_EffectExItemPos.y = pnt.y ;
								m_EffectExItem.Clear () ;
								m_EffectExItem.Add ( infoMagic.szExtra, 0, 0, 0, 0 ) ;
							}
						}
					}
				}
				CMyShellDlg::SetQUseInfo ( m_DlgMain.m_btRightPage * g_nQUseAmount + nIndex, 0 ) ;
				m_DlgMain.ShowQuickBarCoolDown () ;
			}
		}
		break ;
	case 61:
		if ( m_PickUpDlgID == 68 )
		{
			g_bPickUp = false ;
			if ( g_objHero.GetItemAmount ( PACKAGE_PET ) >= g_objHero.GetPackageLimit ( PACKAGE_PET ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10698 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL )
				g_objHero.CheckOutItem ( pOutItem->GetID () ) ;
		}
		else if ( m_PickUpDlgID == 61 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
		}
		break ;
	case 59:
		if ( m_PickUpDlgID == 68 )
		{
			if ( g_objHero.GetItemAmount ( PACKAGE_EGG ) >= g_objHero.GetPackageLimit ( PACKAGE_EGG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10699 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				g_bPickUp = false ;
				return ;
			}
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL )
			{
				g_objHero.CheckOutItem ( pOutItem->GetID () ) ;
				g_bPickUp = false ;
			}
		}
		else if ( m_PickUpDlgID == 59 )
		{
			g_bPickUp = false ;
			m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.ReSumePickUp () ;
		}
		break ;
	case 92:
		{
			CPet* pPet = NULL ;
			if ( m_PickUpDlgID == 61 && ( pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ) != NULL && pPet->IsMyPet () )
			{
				m_DlgMain.m_DlgMonsterMorph.InsertItem ( m_IconRealID ) ;
				g_bPickUp = false ;
			}
			else
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
		}
		break ;
	case 217:
		if ( m_PickUpDlgID == 61 )
		{
			m_DlgMain.m_DlgStarBreed.SetPet ( m_IconRealID ) ;
			g_bPickUp = false ;
		}
		break ;
	case 222:
		if ( m_PickUpDlgID == 61 )
		{
			if ( m_DlgMain.m_DlgEudemonOrb.m_bShow )
			{
				m_DlgMain.m_DlgEudemonOrb.SetItem ( m_IconRealID, m_DlgMain.m_DlgEudemonOrb.GetFocusIndex () ) ;
			}
			g_bPickUp = false ;
		}
		break ;
	case 96:
		{
			CPet* pPet = NULL ;
			if ( m_PickUpDlgID == 61 && ( pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ) != NULL && pPet->IsMyPet () )
			{
				m_DlgMain.m_DlgPetHuanSheng.SetPet ( m_IconRealID ) ;
				g_bPickUp = false ;
			}
			else
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
		}
		break ;
	case 124:
	case 131:
		{
			if ( m_PickUpDlgID != 61 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			CPet* pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( pItem->TestStatus ( 0x40 ) )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x1F10E ) ;
				g_bPickUp = false ;
				break ;
			}
			if ( lParam == 124 && pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
				return ;
			}
			if ( pPet == NULL || !pPet->IsMyPet () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			if ( lParam == 124 )
			{
				if ( pItem && ( pItem->GetData2E4 ( 7 ) & 1 ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129204 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					return ;
				}
				m_DlgMain.m_DlgEudSell.InsertEudemon ( m_IconRealID ) ;
				g_bPickUp = false ;
				break ;
			}
			if ( pItem && pItem->GetTypeID () % 10 == 0 && pItem->GetData274 () == 0 )
			{
				g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129114 ) ) ;
				::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
				return ;
			}
			m_DlgMain.m_DlgEudPurchase.SetEudemonID ( m_IconRealID ) ;
			g_bPickUp = false ;
		}
		break ;
	case 147:
		{
			if ( m_PickUpDlgID != 61 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			CPet* pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( pItem != NULL && pItem->TestStatus ( 0x40 ) )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x1F14E ) ;
				g_bPickUp = false ;
				return ;
			}
			if ( pPet != NULL && pPet->IsMyPet () )
			{
				m_DlgMain.m_DlgTotemRegister.PutForward ( m_IconRealID ) ;
				g_bPickUp = false ;
				return ;
			}
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		break ;
	case 94:
		{
			CPet* pPet = NULL ;
			if ( m_PickUpDlgID == 61 && ( pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ) != NULL && pPet->IsMyPet () )
			{
				if ( !m_DlgMain.m_DlgMonsterScore.m_bFree )
				{
					if ( g_objHero.GetMoney () < 10000 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140150 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
						return ;
					}
					CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
					if ( ( int )pItem->GetData274 () <= 0 && pItem->GetTypeID () % 10 == 0 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140118 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
						return ;
					}
				}
				m_DlgMain.m_DlgMonsterScore.InsertMonster ( m_IconRealID, 0, 0 ) ;
				g_bPickUp = false ;
			}
			else
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
		}
		break ;
	case 97:
		m_DlgMain.m_DlgExpBall.DropItem ( m_IconRealID ) ;
		if ( m_PickUpDlgID == 21 )
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
		g_bPickUp = false ;
		break ;
	case 100:
		m_DlgMain.m_DlgMonsterMorph.InsertLuckItem ( m_IconRealID ) ;
		if ( m_PickUpDlgID == 21 )
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
		g_bPickUp = false ;
		break ;
	case 98:
		{
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem )
			{
				if ( pItem->IsExpball () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140854 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					g_bPickUp = false ;
					if ( m_PickUpDlgID == 21 )
						m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					return ;
				}
				if ( pItem->IsEquipment () )
				{
					int nStr = 0 ;
					if ( pItem->TestStatus ( 1 ) )
						nStr = 140869 ;
					else if ( pItem->GetAmount () > 0 )
						m_DlgMain.m_DlgMonsterExpCrystal.SetItem ( m_IconRealID ) ;
					else
						nStr = 140866 ;
					if ( nStr != 0 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( nStr ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				}
			}
			if ( m_PickUpDlgID == 21 )
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
			g_bPickUp = false ;
		}
		break ;
	case 108:
		if ( g_objHero.GetPetByItem ( m_IconRealID, 0 ) )
		{
			m_DlgMain.m_DlgSellToken.SetItem ( m_IconRealID, 0 ) ;
			g_bPickUp = false ;
		}
		else
		{
			if ( m_DlgMain.m_DlgSellToken.GetMode () == 1 )
				return ;
			if ( g_objHero.GetItem ( m_IconRealID ) )
			{
				m_DlgMain.m_DlgSellToken.SetItem ( m_IconRealID, 1 ) ;
				if ( m_PickUpDlgID == 21 )
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				g_bPickUp = false ;
			}
		}
		break ;
	case 21:
		if ( m_PickUpDlgID == 3 )
		{
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 20 )
		{
			g_bPickUp = false ;
			if ( g_objHero.GetData1C60 () != 0x7CE && g_objHero.GetData1C60 () != 0x7CD )
				CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			else
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 22, m_IconTypeID ) ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ReSumePickUp ( ) ;
			return ;
		}
		else if ( m_PickUpDlgID == 137 )
		{
			g_bPickUp = false ;
			CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ;
			return ;
		}
		else if ( m_PickUpDlgID == 138 || m_PickUpDlgID == 139 || m_PickUpDlgID == 140 )
		{
			g_bPickUp = false ;
			CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			if ( m_PickUpDlgID == 138 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend1.ReSumePickUp () ; else if ( m_PickUpDlgID == 139 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend2.ReSumePickUp () ; else m_DlgMain.m_DlgStoneShop.m_GriRecommend3.ReSumePickUp () ;
			return ;
		}
		else if ( m_PickUpDlgID == 21 )
		{
			g_bPickUp = false ;
			CPoint InsertLandR = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetInsertLandR () ;
			int nIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.InsertIcon( InsertLandR.y,
																		   InsertLandR.x,
																		   m_IconTypeID,
																		   m_IconIndex,
																		   ICON_TYPE_ITEM ) ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.SetIconRealID( nIndex, m_IconRealID ) ;
		}
		else if ( m_PickUpDlgID == 51 )
		{
			g_bPickUp = false ;
			g_objHero.UnequipItem( m_IconIndex ) ;
		}
		else if ( m_PickUpDlgID == 25 )
		{
			if ( g_objHero.GetItemAmount ( PACKAGE_BAG ) >= g_objHero.GetPackageLimit ( PACKAGE_BAG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp () ;
				g_bPickUp = false ;
				return ;
			}
			m_IconIndex = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpIndex () ;
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL && pOutItem->GetPackageType () == PACKAGE_BAG )
			{
				OBJID OutItemID = pOutItem->GetID () ;
				g_objHero.CheckOutItem ( OutItemID ) ;
				g_bPickUp = false ;
			}
			else
			{
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp () ;
				g_bPickUp = false ;
			}
		}
		else if ( m_PickUpDlgID == 72 )
		{
			if ( g_objHero.GetItemAmount ( PACKAGE_BAG ) >= g_objHero.GetPackageLimit ( PACKAGE_BAG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgAucPackage.m_GridAucitem.ReSumePickUp () ;
				return ;
			}
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL )
			{
				OBJID OutItemID = pOutItem->GetID () ;
				g_objHero.CheckOutItem ( OutItemID ) ;
				g_bPickUp = false ;
			}
		}
		break ;
	case 8:
		if ( m_PickUpDlgID == 21 || m_PickUpDlgID == 64 )
		{
			g_bPickUp = false ;
			if ( m_DlgMain.m_DlgPlayerTaskUp.m_bCreated )
			{
				if ( m_DlgMain.m_DlgPlayerTaskUp.CheckItem ( m_IconRealID ) )
				{
					CPoint InsertLandR = m_DlgMain.m_DlgPlayerTaskUp.m_GridTaskItem.GetInsertLandR () ;
					int nIndex = m_DlgMain.m_DlgPlayerTaskUp.m_GridTaskItem.InsertIcon ( InsertLandR.y,
																					  InsertLandR.x,
																					  m_IconTypeID,
																					  m_IconIndex,
																					  ICON_TYPE_ITEM ) ;
					m_DlgMain.m_DlgPlayerTaskUp.m_GridTaskItem.SetIconRealID ( nIndex, m_IconRealID ) ;
				}
				else
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10676 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				}
			}
			m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
		}
		break ;
	case 20:
		if ( m_PickUpDlgID == 21 || m_PickUpDlgID == 64 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem( m_IconRealID ) ;
			if ( pItem )
			{
				if ( pItem->TestStatus ( 0x40 ) )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127246 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( pItem->IsEquipment () && ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) ) )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161429 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 0x1F299 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( m_DlgMain.m_DlgNpcBuy.GetShopType4 () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					if ( m_PickUpDlgID == 21 )
						m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					return ;
				}
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if (pItem->TestMonopolyItem(_MONOPOLY_SELLCONFIRM)
				|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetAddition() >=4)
				|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetWarGhostLevel () >=9)
				|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->m_dwGemAtkType !=0 ))
				{
					m_DlgConfirm.SetConfirmDlg(15,NULL,pItem->GetID());
				}
				else if ( pItem->TestMonopolyItem ( _MONOPOLY_NOT_SELL ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					CMyShellDlg::PostMessage (WM_MY_MESSAGE, CMD_FLASHITEM);
				}
				else if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10671 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					CMyShellDlg::PostMessage (WM_MY_MESSAGE, CMD_FLASHITEM);
				}
				else
					g_objHero.SellItem ( pItem->GetID () ) ;
			}
		}
		else if ( m_PickUpDlgID == 20 )
		{
			g_bPickUp = false ;
			if (m_DlgMain.m_DlgNpcBuy.m_bShow)
				m_DlgMain.m_DlgNpcBuy.ReSetShop();
		}
		break ;
	case 137:
		if ( m_PickUpDlgID == 21 || m_PickUpDlgID == 64 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( pItem == NULL )
				break ;
			if ( pItem->TestStatus ( 0x40 ) )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127246 ), 0 ) ;
				return ;
			}
			if ( g_objShop.GetShopType () & 1 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				if ( m_PickUpDlgID == 21 )
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				return ;
			}
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( pItem->TestMonopolyItem ( _MONOPOLY_SELLCONFIRM )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetAddition () >= 4 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetWarGhostLevel () >= 9 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->m_dwGemAtkType != 0 ) )
			{
				m_DlgConfirm.SetConfirmDlg ( 15, NULL, pItem->GetID () ) ;
			}
			else if ( pItem->TestMonopolyItem ( _MONOPOLY_NOT_SELL ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
			}
			else if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10671 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
			}
			else
				g_objHero.SellItem ( pItem->GetID () ) ;
		}
		else if ( m_PickUpDlgID == 137 )
		{
			g_bPickUp = false ;
			if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ;
		}
		break ;
	case 138:
		if ( m_PickUpDlgID == 138 )
		{
			g_bPickUp = false ;
			m_DlgMain.m_DlgStoneShop.m_GriRecommend1.ReSumePickUp () ;
		}
		break ;
	case 139:
		if ( m_PickUpDlgID == 139 )
		{
			g_bPickUp = false ;
			m_DlgMain.m_DlgStoneShop.m_GriRecommend2.ReSumePickUp () ;
		}
		break ;
	case 140:
		if ( m_PickUpDlgID == 140 )
		{
			g_bPickUp = false ;
			m_DlgMain.m_DlgStoneShop.m_GriRecommend3.ReSumePickUp () ;
		}
		break ;
	case 24:
		if ( m_PickUpDlgID == 21 )
		{
			if ( g_objHero.GetHeroTradeItemAmount () >= 48 )
				return ;
			CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
			if ( !pItem )
				return ;
			g_bPickUp = false ;
			if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) )
			{
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10671 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( !pItem->IsEquipment () )
			{
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				CMyShellDlg::PlayItemSound ( 6, pItem->GetID (), false ) ;
				g_objHero.AddHeroTradeItem ( pItem ) ;
				return ;
			}
			OBJID idPlayer = g_objHero.m_objTrade.GetLastApplyPlayerId () ;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( idPlayer, false ) ;
			if ( pPlayer == NULL )
			{
				g_objHero.QuitTrade () ;
				if ( !g_objHero.IsTradeActive () )
					g_objHero.CloseTrade ( false ) ;
				return ;
			}
			if ( pItem->GetLevelRequired () >= pPlayer->GetLev () + 30 && pPlayer->GetLev () < 70 && !g_objHero.TestFriendData08 ( idPlayer ) )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160515 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				return ;
			}
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) )
			{
				std::string strHero = g_objHero.GetName () ;
				std::string strPlayer = pPlayer->GetName () ;
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( strstr ( strHero.c_str (), "[GM]" ) == NULL && strstr ( strHero.c_str (), "[PM]" ) == NULL
					&& !g_objHero.TestFriendData08 ( idPlayer ) )
				{
					g_bPickUp = false ;
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161428 ), 0 ) ;
					return ;
				}
				CMyShellDlg::PlayItemSound ( 6, pItem->GetID (), false ) ;
				g_objHero.AddHeroTradeItem ( pItem ) ;
				return ;
			}
			if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
			{
				CFriend* pFriend = g_objHero.GetFriend ( idPlayer, 1 ) ;
				if ( pFriend )
				{
					if ( pItem->m_dwData390 )
					{
						m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
						::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
						return ;
					}
					if ( pFriend->GetData08 () > 0 )
					{
						char szMsg[256] = "" ;
						strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127635 ) ) ;
						m_DlgConfirm.SetConfirmDlg ( 459, szMsg, 0 ) ;
						::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
						return ;
					}
					CMyShellDlg::PlayItemSound ( 6, pItem->GetID (), false ) ;
					g_objHero.AddHeroTradeItem ( pItem ) ;
					return ;
				}
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127635 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 459, szMsg, g_objHero.m_objTrade.GetLastApplyPlayerId () ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			CMyShellDlg::PlayItemSound ( 6, pItem->GetID (), false ) ;
			g_objHero.AddHeroTradeItem ( pItem ) ;
			return ;
		}
		else if (m_PickUpDlgID == 61)
		{
			if ( g_objHero.GetHeroTradeItemAmount () >= 48 )
				return ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
			if ( !pItem )
				return ;
			g_bPickUp = false ;
			if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) || pItem->TestMonopolyItem ( _MONOPOLY_NOT_SELL ) )
			{
				if ( pItem->m_dwData390 )
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10673 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( ( pItem->GetData2E4(7) & 1 ) && pItem->GetAmountLimit () < 10 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x2292E ) ;
				return ;
			}
			BOOL bData1A30 = g_objHero.HasIdData1A30 ( pItem ) ;
			CFriend* pFriend = g_objHero.GetFriend ( g_objHero.m_objTrade.GetLastApplyPlayerId (), 1 ) ;
			char szMsg[256] = "" ;
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActive ( pItem->GetID () ) ;
			if ( bData1A30 )
			{
				if ( !pFriend )
				{
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127316 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 446, szMsg, g_objHero.m_objTrade.GetLastApplyPlayerId () ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( pFriend->GetData08 () > 0 )
				{
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127316 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
			}
			if ( g_objHero.HasPetItem ( m_IconRealID ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110018 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( ( pItem->GetData2E4 ( 7 ) & 8 ) && !g_objHero.TestFriendData08 ( g_objHero.m_objTrade.GetLastApplyPlayerId () ) )
			{
				char szText[256] = "" ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 160241 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szText, 0 ) ;
				return ;
			}
			if ( pItem->GetData28 () > 0 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 0x22F60 ) ;
				return ;
			}
			if ( pInfo )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 644, pInfo->nType / 10 ) ;
				return ;
			}
			OBJID idPlayer = g_objHero.m_objTrade.GetLastApplyPlayerId () ;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( idPlayer, false ) ;
			if ( pPlayer == NULL )
			{
				g_objHero.QuitTrade () ;
				if ( !g_objHero.IsTradeActive () )
					g_objHero.CloseTrade ( false ) ;
				return ;
			}
			if ( ( int ) pItem->GetData2B0 () / 100 >= 20 && pPlayer->GetLev () < 70 && !g_objHero.TestFriendData08 ( idPlayer ) )
			{
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 160514 ), ( int ) pItem->GetData2B0 () / 100 ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szText, 0 ) ;
				return ;
			}
			g_objHero.AddHeroTradeItem ( pItem ) ;
			return ;
		}
		else if (m_PickUpDlgID == 59)
		{
			if (g_objHero.GetHeroTradeItemAmount() < 48)
			{
				CItem* pItem = g_objHero.GetItem ( m_IconRealID );
				if (pItem)
				{
					g_bPickUp = false;
					if (pItem->TestMonopolyItem (_NOT_MONOPOLY_DISAPPEAR)
						|| pItem->TestMonopolyItem(_MONOPOLY_NOT_SELL))
					{
						if ( pItem->m_dwData390 )
							m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
						else
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10673 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
						::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					}
					else if ( pItem->m_dwData390 )
					{
						m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 5 ), 0 ) ;
						::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					}
					else
					{
						g_objHero.AddHeroTradeItem ( pItem ) ;
					}
				}
			}
		}
		break ;
	case 51:
		if (m_PickUpDlgID == 21)
		{
			g_bPickUp = false;
		}
		break;
	case 58:
		g_bPickUp = false ;
		CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHPACKAGEITEM, NULL ) ;
		CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
		if ( m_DlgMain.m_DlgQuery.m_DlgEquip.m_bShow && m_PickUpDlgID == 51 )
			m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip () ;
		if (m_DlgMain.m_DlgNpcBuy.m_bShow)
				m_DlgMain.m_DlgNpcBuy.ReSetShop();
		if ( m_DlgMain.m_DlgStoneShop.m_bShow ) { if ( m_PickUpDlgID == 137 ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ; else if ( m_PickUpDlgID == 138 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend1.ReSumePickUp () ; else if ( m_PickUpDlgID == 139 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend2.ReSumePickUp () ; else if ( m_PickUpDlgID == 140 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend3.ReSumePickUp () ; }
		break ;
	case 25:
		if ( m_PickUpDlgID == 21 )
		{
			if ( g_objHero.GetPackageItemAmount () >= g_objHero.GetPackageMaxItemAmount () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10107 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				g_bPickUp = false ;
				return ;
			}
			CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ,PACKAGE_BAG) ;
			if ( pItem && pItem->GetID () == m_IconRealID )
			{
				if (pItem->TestMonopolyItem(_MONOPOLY_NOT_DISAPPEAR) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10674 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp ();
					g_bPickUp = FALSE;
				}
				else
				{
					g_objHero.CheckInItem ( pItem->GetID () ) ;
					g_bPickUp = false ;
				}
			}
		}
		else if (m_PickUpDlgID == 25)
		{
			m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp();
			g_bPickUp = false;
		}
		break ;
	case 28:
		{
			if ( g_bPickUp )
			{
				CPoint MousePnt ;
				CRect rect ;
				GetCursorPos ( &MousePnt ) ;
				m_DlgMain.m_LeftBox0.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( MousePnt ) )
				{
					MousePnt.x = MousePnt.x - rect.left ;
					MousePnt.y = MousePnt.y - rect.top ;
					MousePnt = m_DlgMain.m_LeftBox0.GetLineAndRow ( MousePnt ) ;
					m_DlgMain.m_LeftBox0.InsertIcon ( MousePnt.y,
													  MousePnt.x,
													  m_IconTypeID,
													  0,
													  ICON_TYPE_ACTION,
													  false ) ;
				}
				g_bPickUp = false ;
			}
		}
		break ;
	case 47:
		{
			if ( g_bPickUp )
			{
				CPoint MousePnt ;
				CRect rect ;
				GetCursorPos ( &MousePnt ) ;
				m_DlgMain.m_LeftBox0.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( MousePnt ) )
				{
					MousePnt.x = MousePnt.x - rect.left ;
					MousePnt.y = MousePnt.y - rect.top ;
					MousePnt = m_DlgMain.m_LeftBox0.GetLineAndRow ( MousePnt ) ;
					m_DlgMain.m_LeftBox0.InsertIcon ( MousePnt.y,
													  MousePnt.x,
													  m_IconTypeID,
													  0,
													  ICON_TYPE_XP,
													  false ) ;
				}
				g_bPickUp = false ;
			}
		}
		break ;
	case 116:
		m_DlgMain.m_DlgGetAward.DropItem ( m_IconRealID ) ;
		break ;
	case 143:
		{
			CPet* pPet = NULL ;
			if ( m_PickUpDlgID == 61 && ( pPet = g_objHero.GetPetByItem ( m_IconRealID, 0 ) ) != NULL && pPet->IsMyPet () )
			{
				m_DlgMain.m_DlgTrusteeship.PutIn ( m_IconRealID ) ;
				g_bPickUp = false ;
			}
			else
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
		}
		break ;
	case 218:
		if ( m_PickUpDlgID == 21 )
		{
			if ( !g_bPickUp )
				return ;
			g_bPickUp = false ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 668, m_IconRealID ) ;
		}
		else if ( m_PickUpDlgID == 61 )
		{
			if ( !g_bPickUp )
				return ;
			g_bPickUp = false ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 669, m_IconRealID ) ;
		}
		break ;
	case 29:
	case 32:
	case 64:
	case 72:
		break ;
	default:
		{
			int nMouseX, nMouseY;
			::MouseCheck(nMouseX, nMouseY);

			OBJID idItem = ID_NONE;
			if ( m_PickUpDlgID == 21 )
			{
				CItem* pItem = g_objHero.GetItemByIndex(m_IconIndex);
				if (pItem)
				{
					idItem = pItem->GetID();
					g_bPickUp = false ;
					g_objHero.DropItem(idItem, nMouseX, nMouseY);
				}
			}
			else if (m_PickUpDlgID == 25)
			{
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp();
				g_bPickUp = false;
			}
			else if (m_PickUpDlgID == 68)
			{
				g_bPickUp = false;
			}
		}
		break;
	}
}

void CMyShellDlg::OnIconTrade( LPARAM lParam)
{
	CPoint TradeLandR ;
	switch ( lParam )
	{
	case 3:
		{
			CMyGrid* pGoodBox = NULL ;
			if ( m_PickUpDlgID == 3 || m_PickUpDlgID == 21 )
			{
				if ( m_DlgMain.m_btLeftPage == 0 )
					pGoodBox = &m_DlgMain.m_LeftBox0 ;
				if ( pGoodBox == NULL )
				{
					OutputDebugString ( "物品当前页错误\t" ) ;
					return ;
				}
			}
			if ( m_PickUpDlgID == 3 )
			{
				g_bPickUp = false ;
				TradeLandR = pGoodBox->GetInsertLandR () ;
				pGoodBox->ChangeIcon( TradeLandR,
									  m_IconTypeID,
									  m_IconRealID,
									  m_IconIndex,
									  ICON_TYPE_QUSE ) ;
				CMyShellDlg::SetQUseItemNum ( ) ;
			}
			else if ( m_PickUpDlgID == 21 )
			{
				g_bPickUp = false ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				if ( g_objHero.GetItem ( m_IconRealID ) )
				{
					TradeLandR = pGoodBox->GetInsertLandR () ;
					pGoodBox->ChangeIcon( TradeLandR,
										  m_IconTypeID,
										  m_IconRealID,
										  m_IconIndex,
										  ICON_TYPE_QUSE ) ;
					CMyShellDlg::SetQUseItemNum ( ) ;
				}
			}
		}
		break ;
	case 59:
		if ( m_PickUpDlgID == ( UINT )lParam )
		{
			g_bPickUp = false ;
			m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_GriEggs.ReSumePickUp () ;
		}
		break ;
	case 21:
		if ( m_PickUpDlgID == 20 )
		{
			g_bPickUp = false ;
			CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ReSumePickUp () ;
		}
		else if ( m_PickUpDlgID == 137 )
		{
			g_bPickUp = false ;
			CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ;
		}
		else if ( m_PickUpDlgID == 138 || m_PickUpDlgID == 139 || m_PickUpDlgID == 140 )
		{
			g_bPickUp = false ;
			CMyShellDlg::OnIconBuy ( m_IconTypeID ) ;
			if ( m_PickUpDlgID == 138 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend1.ReSumePickUp () ; else if ( m_PickUpDlgID == 139 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend2.ReSumePickUp () ; else m_DlgMain.m_DlgStoneShop.m_GriRecommend3.ReSumePickUp () ;
		}
		else if ( m_PickUpDlgID == 21 )
		{
			TradeLandR = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetInsertLandR () ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ChangeIcon( TradeLandR,
															  m_IconTypeID,
															  m_IconRealID,
															  m_IconIndex,
															  ICON_TYPE_ITEM ) ;
			m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID () ;
			m_IconTypeID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpTypeID () ;
			m_IconIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpIndex () ;
			m_DlgMain.m_DlgEmbed.SetPickUpState(m_IconRealID);
			m_DlgMain.m_DlgGemInlay.SetPickUpItemID(m_IconRealID);
			m_DlgMain.m_DlgImprove.SetPickUpState(m_IconRealID);
			m_DlgMain.m_DlgTaskUpItem.SetTaskUpItem(m_IconRealID);
			m_DlgMain.m_DlgMpcGoods.SetPickUpItemID( m_IconRealID ) ;
			m_DlgMain.m_DlgQuery.m_DlgEquip.SetPickUpItemID(m_IconRealID);
			m_DlgMain.m_DlgIdentify.SetPickUpItemID(m_IconRealID);
			m_DlgMain.m_DlgSpecialRepair.SetPickUpItemID(m_IconRealID);
			m_DlgMain.m_DlgMarketRepair.SetPickUpItemID(m_IconTypeID);
		}
		else if ( m_PickUpDlgID == 51 )
		{
			g_objHero.UnequipItem( m_IconIndex ) ;
			g_bPickUp = false;
		}
		else if ( m_PickUpDlgID == 3 )
		{
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == 25 )
		{
			if ( g_objHero.GetItemAmount () >= g_objHero.GetPackageLimit ( PACKAGE_BAG ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp () ;
				g_bPickUp = false;
				return ;
			}
			m_IconIndex = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpIndex () ;
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL && pOutItem->GetPackageType() == PACKAGE_BAG)
			{
				OBJID OutItemID = pOutItem->GetID () ;
				g_objHero.CheckOutItem ( OutItemID ) ;
				g_bPickUp = false;
			}
		}
		break ;
	case 20:
		if ( m_PickUpDlgID == 21 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem( m_IconRealID ) ;
			if ( pItem )
			{
				if ( pItem->TestStatus ( 0x40 ) )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127246 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 0x1F299 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( m_DlgMain.m_DlgNpcBuy.GetShopType4 () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					return ;
				}
				if ( pItem->IsEquipment () && ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) ) )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161429 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if (pItem->TestMonopolyItem(_MONOPOLY_SELLCONFIRM)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetAddition() >=4)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetWarGhostLevel() >=9)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->m_dwGemAtkType !=0 ))
				{
					m_DlgConfirm.SetConfirmDlg(15,NULL,pItem->GetID());
				}
				else if (pItem->TestMonopolyItem(_MONOPOLY_NOT_SELL))
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					CMyShellDlg::PostMessage (WM_MY_MESSAGE, CMD_FLASHITEM);
				}
				else if (pItem->TestMonopolyItem (_NOT_MONOPOLY_DISAPPEAR))
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10671 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					CMyShellDlg::PostMessage (WM_MY_MESSAGE, CMD_FLASHITEM);
				}
				else
					g_objHero.SellItem ( pItem->GetID () ) ;
			}
		}
		else if ( m_PickUpDlgID == 20 )
		{
			if (m_DlgMain.m_DlgNpcBuy.m_bShow)
				m_DlgMain.m_DlgNpcBuy.ReSetShop();
			g_bPickUp = false;
			break;
		}
		else if ( m_PickUpDlgID == 64 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem( m_IconRealID ) ;
			if ( pItem )
			{
				if ( pItem->m_dwData390 )
				{
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
					::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
					return ;
				}
				if (pItem->TestMonopolyItem(_MONOPOLY_SELLCONFIRM)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetAddition() >=4)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->GetWarGhostLevel() >=9)
					|| (pItem->GetPackageType() == PACKAGE_BAG && pItem->m_dwGemAtkType !=0 ))
				{
					m_DlgConfirm.SetConfirmDlg(15,NULL,pItem->GetID());
				}
				else
					g_objHero.SellItem ( pItem->GetID () ) ;
			}
		}
		break ;
	case 137:
		if ( m_PickUpDlgID == 21 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem == NULL )
				break ;
			if ( g_objShop.GetShopType () & 1 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				return ;
			}
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( pItem->TestMonopolyItem ( _MONOPOLY_SELLCONFIRM )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetAddition () >= 4 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetWarGhostLevel () >= 9 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->m_dwGemAtkType != 0 ) )
			{
				m_DlgConfirm.SetConfirmDlg ( 15, NULL, pItem->GetID () ) ;
			}
			else if ( pItem->TestMonopolyItem ( _MONOPOLY_NOT_SELL ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141105 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
			}
			else if ( pItem->TestMonopolyItem ( _NOT_MONOPOLY_DISAPPEAR ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10671 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
			}
			else
				g_objHero.SellItem ( pItem->GetID () ) ;
		}
		else if ( m_PickUpDlgID == 20 )
		{
			g_bPickUp = false ;
			if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ;
		}
		else if ( m_PickUpDlgID == 64 )
		{
			g_bPickUp = false ;
			CMyShellDlg::PlaySoundEvent ( 10117 ) ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem == NULL )
				break ;
			if ( pItem->m_dwData390 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
				return ;
			}
			if ( pItem->TestMonopolyItem ( _MONOPOLY_SELLCONFIRM )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetAddition () >= 4 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->GetWarGhostLevel () >= 9 )
				|| ( pItem->GetPackageType () == PACKAGE_BAG && pItem->m_dwGemAtkType != 0 ) )
			{
				m_DlgConfirm.SetConfirmDlg ( 15, NULL, pItem->GetID () ) ;
			}
			else
				g_objHero.SellItem ( pItem->GetID () ) ;
		}
		break ;
	case 25:
		if ( m_PickUpDlgID == 21 )
		{
			if ( g_objHero.GetPackageItemAmount () >= g_objHero.GetPackageMaxItemAmount () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10107 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
			if ( pItem && pItem->GetID () == m_IconRealID )
			{
				if (pItem->TestMonopolyItem(_MONOPOLY_NOT_DISAPPEAR) )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10674 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp ();
					g_bPickUp = FALSE;
				}
				else
				{
					g_objHero.CheckInItem ( pItem->GetID () ) ;
					g_bPickUp = false ;
				}
			}
		}
		else if (m_PickUpDlgID == 25)
		{
			CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHPACKAGEITEM, NULL ) ;
			g_bPickUp = false;
		}
		break;
	}
}

void CMyShellDlg::OnIconUse(LPARAM lParam)
{
	BYTE nGridOwner = HIWORD(lParam) ;
	BOOL bDlgData18993CShow = m_DlgMain.m_DlgHatchBatch.m_bShow ;
	if ((nGridOwner == 67 && m_DlgMain.m_DlgMonsterHatch.m_bShow)
		|| (nGridOwner == 142 && bDlgData18993CShow))
	{
		int nGridIndex = LOWORD(lParam);
		CItem* pOutItem = g_objHero.GetPackageItemByIndex ( nGridIndex ) ;
		if ( pOutItem != NULL )
		{
			if (pOutItem->GetPackageType() == PACKAGE_PET && g_objHero.GetItemAmount (PACKAGE_PET) >= g_objHero.GetPackageLimit (PACKAGE_PET) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10698 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			else if (pOutItem->GetPackageType() == PACKAGE_EGG)
			{
				m_DlgConfirm.SetConfirmDlg(34,NULL,nGridIndex);
				return;
			}
			OBJID OutItemID = pOutItem->GetID () ;
			g_objHero.CheckOutItem ( OutItemID ) ;
		}
	}
	else if (nGridOwner == 68 && m_DlgMain.m_DlgMonster.m_bShow)
	{
		int nGridIndex = LOWORD(lParam);

		CItem* pOutItem = g_objHero.GetPackageItemByIndex ( nGridIndex ) ;

		if ( pOutItem != NULL )
		{
			if (pOutItem->GetPackageType() == PACKAGE_PET &&  g_objHero.GetItemAmount (PACKAGE_PET) >= g_objHero.GetPackageLimit (PACKAGE_PET) )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 141111 ) ;
				g_bPickUp = false ;
				return ;
			}
			if (pOutItem->GetPackageType() == PACKAGE_EGG &&  g_objHero.GetItemAmount (PACKAGE_EGG) >= g_objHero.GetPackageLimit (PACKAGE_EGG) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10698 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				g_bPickUp = false ;
				return ;
			}
			OBJID OutItemID = pOutItem->GetID () ;
			g_objHero.CheckOutItem ( OutItemID ) ;
		}
	}
	else if (nGridOwner == 72 && m_DlgMain.m_DlgMpcGoods.m_bShow)
	{
		int nGridIndex = LOWORD(lParam);

		CItem* pOutItem = g_objHero.GetPackageItemByIndex ( nGridIndex ) ;
		if ( pOutItem != NULL )
		{
			if (pOutItem->GetPackageType() == PACKAGE_BAG && g_objHero.GetItemAmount () >= g_objHero.GetPackageLimit (PACKAGE_BAG) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgAucPackage.m_GridAucitem.ReSumePickUp () ;
				return ;
			}
			OBJID OutItemID = pOutItem->GetID () ;
			g_objHero.CheckOutItem ( OutItemID ) ;
		}
	}
	else if (nGridOwner == 25 )
	{
		int nGridIndex = LOWORD(lParam);
		CItem* pOutItem = g_objHero.GetPackageItemByIndex ( nGridIndex ) ;
		if ( pOutItem != NULL )
		{
			if (pOutItem->GetPackageType() == PACKAGE_BAG && g_objHero.GetItemAmount () >= g_objHero.GetPackageLimit (PACKAGE_BAG) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp () ;
				return ;
			}
			OBJID OutItemID = pOutItem->GetID () ;
			g_objHero.CheckOutItem ( OutItemID ) ;
		}
	}
	else if (nGridOwner == 21)
	{
		int nGridIndex = LOWORD(lParam);
		CMyShellDlg::UseHeroItem ( g_objHero.GetItemByIndex ( nGridIndex ) ) ;
	}
}

void CMyShellDlg::UseHeroItem ( CItem* pItem )
{
	if ( pItem == NULL )
		return ;
	if ( pItem->TestStatus ( 0x40 ) && !pItem->IsEquipment () )
	{
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127302 ), 0 ) ;
		return ;
	}
	if ( g_objHero.QueryAntiAddiction ()->IsEnable () && g_objHero.QueryAntiAddiction ()->GetState () == 2 )
	{
		if ( ( pItem->IsExpball () && ( int )pItem->GetData318 () >= 1000000 ) || pItem->IsExpcrystal () )
		{
			::PostCmd ( ::CMD_NORMAL + 859, 160889 ) ;
			return ;
		}
	}
	if ( pItem->IsExpball () && ( int )pItem->GetData318 () >= 1000000 )
	{
		::PostCmd ( ::CMD_NORMAL + 202, 65537 ) ;
		::PostCmd ( ::CMD_NORMAL + 324, pItem->GetID () ) ;
		if ( pItem->IsSpecialExpball () )
			::PostCmd ( ::CMD_NORMAL + 323, 1 ) ;
		else
			::PostCmd ( ::CMD_NORMAL + 323, 0 ) ;
		return ;
	}
	if ( !g_objHero.TryItem ( pItem ) )
		return ;
	switch ( pItem->GetSort () )
	{
	case ITEMSORT_EXPEND:
		if ( pItem->GetSoulPackageType () )
		{
			if ( pItem->TestTarget ( TARGET_EUDEMON ) && !pItem->IsAddEudRebornTimes () )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141102 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			CMyShellDlg::SetUseItemEffect ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, pItem->GetTypeID () ) ;
			CMyShellDlg::OnIconUseGem ( pItem->GetID () ) ;
			return ;
		}
		break ;
	case 13:
		if ( pItem->Is2ExpDrug () )
		{
			if ( g_objHero.IsDead () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			this->PostMessage ( WM_MY_MESSAGE, 215, 1 ) ;
			m_IconRealID = pItem->GetID () ;
			return ;
		}
		else if ( pItem->Is3ExpDrug () )
		{
			if ( g_objHero.IsDead () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141106 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
			this->PostMessage ( WM_MY_MESSAGE, 215, 2 ) ;
			m_IconRealID = pItem->GetID () ;
			return ;
		}
		break ;
	case 15:
		if ( !g_objGameMap.IsMapTypeFlag400000 () )
			return ;
		if ( !CastleManagerQuery ()->IsState0 () && !CastleManagerQuery ()->IsState1 () )
			return ;
		CastleManagerQuery ()->AddBuildTask ( pItem->GetTypeID (), pItem->GetID () ) ;
		return ;
	}
	CMyShellDlg::SetUseItemEffect ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, pItem->GetTypeID () ) ;
	if ( g_objHero.IsDead () )
	{
		if ( pItem->IsSpellEquipIdenty () || pItem->IsSpellEudScore () || pItem->IsMemoryStone () || pItem->IsMoonBoxCommon ()
			|| pItem->IsMoonBoxEx () || pItem->GetPlantbookType () || pItem->IsSpellQueryTrade () || pItem->TestMonopolyItem ( 0x80 ) )
		{
			char szMsg[256] ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141112 ), pItem->GetName () ) ;
			g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		if ( pItem->IsMedicaAttribute () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127016 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
	}
	if ( pItem->IsMemoryStone () )
	{
		CMyShellDlg::UseTeleportItem ( pItem ) ;
		return ;
	}
	g_objHero.m_dwData52B4 = 0 ;
	if ( MyGameDataImpQuery ()->IsItemTypeOfClass ( "Common", pItem->GetTypeID () ) || pItem->IsMoonBoxCommon () || pItem->IsMoonBoxEx ()
		|| pItem->IsMedicaAttribute () || pItem->IsExpcrystal () || pItem->IsMedicaEudStar () || pItem->IsMedicaEletric ()
		|| pItem->IsMedicaEudRelive () || pItem->IsPlantEudSminar () || pItem->IsEudLock () || pItem->IsEudBinder ()
		|| pItem->IsReleaseEudBinder () || pItem->IsAddEudRebornTimes () || pItem->IsEquipBinder () || pItem->IsEquipReleaseBind () )
	{
		if ( pItem->IsEquipBinder () )
		{
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( TRUE ) ;
			CMyShellDlg::OnMyMessage ( 648, 0 ) ;
			CMyShellDlg::SetCmd ( CMD_DATA33 ) ;
		}
		else if ( pItem->IsEquipReleaseBind () )
		{
			CMyShellDlg::OnMyMessage ( 648, 0 ) ;
			CMyShellDlg::SetCmd ( CMD_DATA34 ) ;
		}
		else
			CMyShellDlg::SetCmd ( CMD_USEITEMTO ) ;
		CMyShellDlg::SetUseItemEffect ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, pItem->GetTypeID () ) ;
		m_IconRealID = pItem->GetID () ;
		g_objHero.SetMap1884 ( pItem->GetTypeID (), pItem->GetID () ) ;
		if ( pItem->IsExpcrystal () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140871 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		if ( pItem->IsMoonBoxCommon () || pItem->IsMoonBoxEx () )
		{
			g_objHero.m_dwData52B4 = pItem->GetID () ;
			return ;
		}
		if ( pItem->IsMedicaAttribute () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127017 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		else if ( pItem->IsMedicaEudStar () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142200 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		else if ( pItem->IsMedicaEletric () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142227 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		else if ( pItem->IsPlantEudSminar () )
		{
			if ( pItem->GetData318 () != 0 )
			{
				CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
				char szName[255] = "" ;
				DWORD dwType = pItem->GetData318 () * 10 + 1066000 ;
				TrainSkillInfo* pTrain = g_objBitIdSet.GetTrainSkillByData ( dwType ) ;
				if ( pTrain && ( int )pTrain->dwLevel >= 100 )
				{
					g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129293 ) ) ;
					::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
					return ;
				}
				ItemTypeInfo infoType ;
				if ( CItem::s_ItemData.GetItemTypeInfo ( dwType, infoType ) )
					strcpy ( szName, infoType.szName.GetString () ) ;
				char szMsg[255] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142305 ), pItem->GetName (), szName ) ;
				m_DlgConfirm.SetConfirmDlg ( 91, szMsg, pItem->GetID () ) ;
				return ;
			}
			BOOL bDlgData1E11D8Show = m_DlgMain.m_DlgEudBook.m_bShow ;
			if ( !bDlgData1E11D8Show )
				m_DlgMain.OnMainBook () ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142303 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		else if ( pItem->IsEudBinder () )
		{
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			if ( m_DlgCost.m_bShow )
				m_DlgCost.EnableWindow ( FALSE ) ;
			m_DlgMain.OpenDlg485 ( 0 ) ;
			return ;
		}
		else if ( pItem->IsReleaseEudBinder () )
		{
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			if ( m_DlgCost.m_bShow )
				m_DlgCost.EnableWindow ( FALSE ) ;
			m_DlgMain.OpenDlg485 ( 1 ) ;
			return ;
		}
		return ;
	}
	if ( pItem->IsUseToPlayer () )
	{
		CMyShellDlg::SetUseItemEffect ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, pItem->GetTypeID () ) ;
		CMyShellDlg::SetCmd ( CMD_DATA35 ) ;
		m_IconRealID = pItem->GetID () ;
		return ;
	}
	if ( pItem->IsFlower () )
	{
		CMyShellDlg::SetUseItemEffect ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, pItem->GetTypeID () ) ;
		CMyShellDlg::SetCmd ( CMD_FLOWER ) ;
		m_IconRealID = pItem->GetID () ;
		return ;
	}
	int nPlantbook = pItem->GetPlantbookType () ;
	if ( nPlantbook )
	{
		ItemTypeInfo infoUnused ;
		char szMsg[255] = "" ;
		char szName[255] = "" ;
		DWORD dwType = pItem->GetTypeID () % 100 * 10 + 1071000 ;
		TrainSkillInfo* pTrain = g_objBitIdSet.GetTrainSkillByData ( dwType ) ;
		if ( pTrain && ( int )pTrain->dwLevel >= 100 )
		{
			g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129293 ) ) ;
			::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
			return ;
		}
		ItemTypeInfo infoType ;
		if ( CItem::s_ItemData.GetItemTypeInfo ( dwType, infoType ) )
			strcpy ( szName, infoType.szName.GetString () ) ;
		TrainSkillInfo* pSkill = g_objBitIdSet.GetTrainSkill ( pItem->GetTypeID () % 100 + 500 ) ;
		if ( pSkill )
		{
			if ( nPlantbook == 2 )
			{
				if ( ( int )pSkill->dwLevel >= 70 )
				{
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142300 ), szName, pItem->GetName () ) ;
					g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					return ;
				}
			}
			else if ( nPlantbook == 1 && pSkill->dwLevel == 100 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160130 ), szName ) ;
				g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				return ;
			}
		}
		if ( nPlantbook == 1 )
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142301 ), szName ) ;
		else
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142302 ), szName ) ;
		m_DlgConfirm.SetConfirmDlg ( 90, szMsg, pItem->GetID () ) ;
		return ;
	}
	if ( pItem->IsChatEffect () )
	{
		if ( pItem->IsChatEffectExpired () )
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142405 ), pItem->GetName () ) ;
			g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		g_objHero.SetData6264 ( pItem->GetID () ) ;
		return ;
	}
	if ( pItem->IsFirework () )
	{
		m_DlgConfirm.SetConfirmDlg ( 318, NULL, pItem->GetID () ) ;
		return ;
	}
	if ( g_objHero.m_nMirrorLook && pItem->TestMonopolyItem ( 0x40 ) )
	{
		char szMsg[255] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141912 ), pItem->GetName () ) ;
		g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	g_objHero.UseItem ( pItem->GetID () ) ;
}

void CMyShellDlg::ConfirmBuyItemType ( OBJID idType, int nKind )
{
	if ( g_objHero.GetItemAmount () >= g_objHero.GetPackageLimit ( PACKAGE_BAG ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141500 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	ItemTypeInfo infoType ;
	if ( !CItem::s_ItemData.GetItemTypeInfo ( idType, infoType ) )
		return ;
	if ( nKind == 0 )
	{
		if ( infoType.uPrice == 0 )
			return ;
		if ( infoType.uPrice > g_objHero.GetMoney () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10024 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		char szMsg[256] = { 0 } ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160871 ), infoType.uPrice, infoType.szName.GetString () ) ;
		m_DlgConfirm.SetConfirmDlg ( 534, szMsg, idType ) ;
	}
	else if ( nKind == 1 )
	{
		if ( infoType.dwData188 == 0 )
			return ;
		if ( !g_objHero.TestEmoney ( infoType.dwData188, 1 ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120111 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		char szMsg[256] = { 0 } ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160826 ), infoType.dwData188, infoType.szName.GetString () ) ;
		m_DlgConfirm.SetConfirmDlg ( 533, szMsg, idType ) ;
	}
}

void CMyShellDlg::OnIconBuy(LPARAM lParam)
{
	if ( g_objShop.GetShopType () & 4 )
	{
		BOOL bDlgData18993CShow = m_DlgMain.m_DlgHatchBatch.m_bShow ;
		int nAmount ;
		int nLimit ;
		if ( bDlgData18993CShow )
		{
			nAmount = m_DlgMain.m_DlgHatchBatch.GetEggAmount () ;
			nLimit = m_DlgMain.m_DlgHatchBatch.GetRoomLimit () ;
		}
		else
		{
			nAmount = g_objHero.GetItemAmount () ;
			nLimit = g_objHero.GetPackageLimit ( PACKAGE_BAG ) ;
		}
		int nSpace = nLimit - nAmount ;
		if ( nAmount >= nLimit )
		{
			if ( bDlgData18993CShow )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129254 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141500 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		m_DlgMain.m_DlgStoneShop.m_pBuyItem = NULL ;
		DWORD dwShopAmount = g_objShop.GetItemAmount () ;
		for ( DWORD i = 0; i < dwShopAmount; i++ )
		{
			CItem* pItem = g_objShop.GetItem ( i ) ;
			if ( pItem && ( pItem->GetTypeID () == ( OBJID )lParam || pItem->m_infoType.nHitarte == lParam ) )
			{
				bool bFlag = false ;
				if ( !pItem->IsMoneyBag () && m_DlgMain.m_DlgStoneShop.m_bShow && !pItem->IsSynWarRebornItem () )
					bFlag = true ;
				int nTest = g_objHero.TestEmoney ( pItem->m_infoType.dwData188, bFlag ) ;
				if ( nTest == 0 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141104 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
					return ;
				}
				bFlag = ( nTest == 2 ) ;
				m_DlgShopAmount.SetGift ( bFlag ) ;
				DWORD dwPrice = pItem->m_infoType.dwData188 ;
				if ( dwPrice == 0 )
					return ;
				int nBuyAmount = g_objHero.GetEmoneyEx ( bFlag ) / dwPrice ;
				m_DlgMain.m_DlgStoneShop.m_pBuyItem = pItem ;
				if ( nBuyAmount > nSpace )
				{
					m_DlgMain.m_DlgStoneShop.m_nBuyAmount = nSpace ;
					if ( pItem->IsListedType () )
					{
						char szMsg[256] = { 0 } ;
						strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
						m_DlgConfirm.SetConfirmDlg ( 521, szMsg, 0 ) ;
					}
					else
						this->PostMessage ( WM_MY_MESSAGE, 27, 3 ) ;
				}
				else
				{
					m_DlgMain.m_DlgStoneShop.m_nBuyAmount = nBuyAmount ;
					if ( pItem->IsListedType () )
					{
						char szMsg[256] = { 0 } ;
						strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
						m_DlgConfirm.SetConfirmDlg ( 522, szMsg, 0 ) ;
					}
					else
						this->PostMessage ( WM_MY_MESSAGE, 27, 4 ) ;
				}
			}
		}
	}
	else
		g_objHero.BuyItem( lParam ) ;
}

void CMyShellDlg::OnIconQUse (LPARAM lParam)
{
	CMyGrid* pGoodBox = NULL ;
	if ( m_DlgMain.m_btLeftPage == 0 )
		pGoodBox = &m_DlgMain.m_LeftBox0 ;
	if ( pGoodBox == NULL )
	{
		OutputDebugString ( "物品当前页错误\t" ) ;
		return ;
	}
	int nGridIndex = (BYTE)lParam ;
	int nIconTypeID = lParam >> 8 & 0xffffff ;
	switch ( pGoodBox->GetIconType ( nGridIndex ) )
	{
	case ICON_TYPE_QUSE:
		{
			CItem *pItem = NULL ;
			for ( int i = 0; i < g_objHero.GetItemAmount(); i++ )
			{
				pItem = g_objHero.GetItemByIndex( i ) ;
				if ( pItem != NULL && pItem->GetTypeID() == ( OBJID )nIconTypeID )
				{
					if ( pItem->IsMemoryStone () )
					{
						OBJID idRealID = ( OBJID )pGoodBox->GetIconRealID ( nGridIndex ) ;
						if ( idRealID != pItem->GetID () )
							continue ;
						CMyShellDlg::UseTeleportItem ( pItem ) ;
					}
					else
						CMyShellDlg::UseHeroItem ( pItem ) ;
					CPoint posItem = pGoodBox->GetGridPnt(1,nGridIndex+1);
					CMyShellDlg::SetUseItemEffect(posItem.x, posItem.y, pItem->GetTypeID());
					CMyShellDlg::SetQUseItemNum() ;
					break ;
				}
			}
		}
		break ;
	case ICON_TYPE_SKILL:
		break ;
	default:
		break ;
	}
}

#include "PotencyShare.h"
#include "MD5Ex.h"

LRESULT CMyShellDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_NCPAINT )
		return 0 ;
	if ( message == WM_PAINT )
	{
		PAINTSTRUCT ps ;
		::BeginPaint ( m_hWnd, &ps ) ;
		::EndPaint ( m_hWnd, &ps ) ;
		return 0 ;
	}
	if ( message == WM_ERASEBKGND )
		return 1 ;
	if ( message == 0x465 ) { if ( !m_DlgMain.m_DlgSynPrompt.m_bShow ) m_DlgMain.m_DlgSynPrompt.EnableWindow ( true ) ; m_DlgMain.m_DlgSynPrompt.SetPrompt ( wParam, lParam ) ; }
	if ( message == 0x466 )
		m_DlgMain.m_DlgCardShow.AddCard ( wParam, lParam ) ;
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			if ( m_bLogin )
				m_DlgMain.OnShellEnter () ;
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
		else if ( wParam == 57670 )
			return true ;
	}
	else if ( message == WM_ACTIVATE )
	{
		int a = 0 ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case ::CMD_NORMAL + 417:
			m_DlgMain.m_DlgHatchBatch.OnExchangeAnswer ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 418:
			if ( m_DlgMain.m_DlgHatchBatch.m_bShow ) m_DlgMain.m_DlgHatchBatch.OnHatchAnswer () ;
			break ;
		case ::CMD_NORMAL + 416:
			m_DlgMain.OpenDlg481 ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 316:
			CMyShellDlg::PlaySoundEvent ( 10018 ) ;
			m_DlgMain.m_DlgMonsterHeads.ShowLoyaltyEffect () ;
			break ;
		case ::CMD_NORMAL + 301:
			CMyShellDlg::PlaySoundEvent ( 10015 ) ;
			break ;
		case ::CMD_NORMAL + 302:
			CMyShellDlg::PlaySoundEvent ( 10016 ) ;
			break ;
		case ::CMD_NORMAL + 303:
			CMyShellDlg::PlaySoundEvent ( 10017 ) ;
			break ;
		case ::CMD_NORMAL + 307:
			CMyShellDlg::PlaySoundEvent ( 10020 ) ;
			break ;
		case ::CMD_NORMAL + 321:
			CMyShellDlg::PlaySoundEvent ( 10037 ) ;
			break ;
		case ::CMD_NORMAL + 322:
			CMyShellDlg::PlaySoundEvent ( 10038 ) ;
			break ;
		case ::CMD_NORMAL + 308:
			CMyShellDlg::PlaySoundEvent ( 10021 ) ;
			break ;
		case ::CMD_NORMAL + 309:
			CMyShellDlg::PlaySoundEvent ( 10022 ) ;
			break ;
		case ::CMD_NORMAL + 310:
			CMyShellDlg::PlaySoundEvent ( 10023 ) ;
			break ;
		case ::CMD_NORMAL + 222:
			m_DlgMain.OpenEidolonRank ( m_DlgMain.m_DlgMonster.GetCurMonster (), lParam ) ;
			break ;
		case ::CMD_NORMAL + 212:
			m_DlgConfirm.SetConfirmDlg ( 56, NULL, lParam ) ;
			break ;
		case ::CMD_NORMAL + 178:
			{
				char szMsg[256] ;
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 100182 ), pItem->GetName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 41, szMsg, lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 177:
			m_DlgMain.m_MonsterBtn.AddEffect ( "EggBroodOk", false ) ;
			break ;
		case ::CMD_NORMAL + 173:
			m_DlgMain.m_DlgMonsterNewLife.SetNewLifeData () ;
			break ;
		case ::CMD_NORMAL + 172:
			m_DlgMain.m_DlgMonsterNewLife.NewLifeSuccess () ;
			break ;
		case ::CMD_NORMAL + 171:
			m_DlgMain.m_DlgMonsterNewTalent.NewTalentSuccess () ;
			break ;
		case ::CMD_NORMAL + 168:
			m_DlgMain.OpenMonsterNewLife ( g_objHero.GetData1C60 () ) ;
			break ;
		case ::CMD_NORMAL + 169:
			m_DlgMain.OpenMonsterNewTalent ( g_objHero.GetData1C60 () ) ;
			break ;
		case CMD_PET_ALIVE:
			m_DlgMain.m_DlgMonsterHeads.AddEffect ( "baby_d8", lParam ) ;
			break ;
		case CMD_PET_DIE:
			{
				CPet* pPet = g_objHero.GetPet ( lParam, 0 ) ;
				if ( pPet && pPet->GetItemID () == m_DlgMain.m_DlgMonsterTalent.GetMonster () )
					m_DlgMain.m_DlgMonsterTalent.EnableWindow ( false ) ;
				m_DlgMain.m_DlgMonsterHeads.AddEffect ( "interface003", lParam ) ;
			}
			break ;
		case CMD_ACTION_EVOMONSTERG:
			m_DlgMain.OpenMonsterEvolve ( 2, g_objHero.GetData1C60 () ) ;
			break ;
		case CMD_EVOMONSTER_SUC:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_DlgMain.m_DlgMonsterEvolve.m_IdMonster ) ;
				if ( pPet )
					pPet->m_objEffect.Add ( "PetEvo", 0, 0, pPet->GetLook (), 0 ) ;
				if ( m_DlgMain.m_DlgMonsterEvolve.m_bShow )
					m_DlgMain.m_DlgMonsterEvolve.EvolveEudemonOk () ;
			}
			break ;
		case CMD_ACTION_OVERAUCTION:
			if ( m_DlgMain.m_DlgBidAuction.m_bShow )
				m_DlgMain.m_DlgBidAuction.EnableWindow ( false ) ;
			break ;
		case CMD_CHANGE_MAP:
			if ( !g_objHero.m_bData502C )
				m_DlgMain.m_DlgMonsterHeads.ReCallMonsters () ;
			if ( g_objGameMap.IsRegionFlag80 ()
				&& m_DlgMain.m_DlgXp.m_bShow
				&& !m_DlgMain.m_DlgXp.m_btBoothType
				&& !m_DlgMain.m_DlgXp.m_bDie )
				m_DlgMain.m_DlgXp.ShowWindow ( SW_HIDE ) ;
			break ;
		case ::CMD_NORMAL + 195:
			m_DlgMain.m_DlgMonsterHeads.AddEffect ( "other124", lParam ) ;
			break ;
		case CMD_FLASH_PETSTATUS:
			{
				if ( !m_DlgMain.m_DlgMonster.m_nListType )
				{
					m_DlgMain.m_DlgMonsterHeads.UpdataCallMonster () ;
					if ( m_DlgMain.m_DlgMonster.m_bShow )
						m_DlgMain.m_DlgMonster.SetCurMonster ( m_DlgMain.m_DlgMonster.m_iCurMonster ) ;
					if ( m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.m_bShow )
						m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.SetMonsterSKill () ;
					if ( lParam > 0 )
					{
						m_DlgMain.m_DlgMonsterHeads.ArrangeMonsterHeads () ;
						if ( m_DlgMain.m_DlgMonsterHeads.GetSafeHwnd () )
						{
							m_DlgMain.m_DlgMonsterHeads.FlashMonsterHeads () ;
							m_DlgMain.m_DlgMonsterHeads.FlashMonsterStatus () ;
						}
					}
					if ( lParam == 2 && !g_objHero.GetPetByItem ( m_DlgMain.m_DlgMonsterTalent.GetMonster () ) )
						m_DlgMain.m_DlgMonsterTalent.EnableWindow ( false ) ;
				}
				::PostCmd ( ::CMD_NORMAL + 492, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 180:
			if ( m_DlgMain.m_DlgMonster.m_nListType == 1 )
				m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.SetMonsterSKill () ;
			break ;
		case ::CMD_NORMAL + 170:
			m_DlgMain.m_DlgQuery.m_DlgSkill.m_DlgSkillCombie.SetCombieGrid ( lParam ) ;
			break ;
		case CMD_FLASH_MYPETINFO:
			if ( lParam )
			{
				m_DlgMain.m_DlgMonsterHeads.AddEffect ( "interface004", lParam ) ;
				break ;
			}
			m_DlgMain.m_DlgMonsterHeads.UpdataCallMonster () ;
			if ( m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.m_DlgMonster.SetCurMonster ( m_DlgMain.m_DlgMonster.m_iCurMonster ) ;
			break ;
		case ::CMD_NORMAL + 412:
			if ( m_DlgMain.m_DlgEudPurchasePost.m_bShow && lParam == 0 ) m_DlgMain.m_DlgEudPurchasePost.FillUtmost () ;
			break ;
		case CMD_ACTION_NEWAUCTION:
			if ( m_DlgMain.m_DlgBidAuction.m_bShow && m_DlgMain.m_DlgBidAuction.m_AuctionNpcId )
				m_DlgMain.m_DlgBidAuction.SetAuctionNpcId ( m_DlgMain.m_DlgBidAuction.m_AuctionNpcId ) ;
			break ;
		case CMD_ACTION_FLASHAUCTION:
			m_DlgMain.m_DlgBidAuction.SetAuctionData () ;
			break ;
		case CMD_ACTION_OPENAUCTIONBID:
			m_DlgMain.OpenBidAuctionDlg ( g_objHero.GetData1C60 () ) ;
			break ;
		case CMD_ACTION_OPENAUCPACKAGE:
			m_DlgMain.OpenAucPackage ( g_objHero.GetData1C60 (), 0 ) ;
			break ;
		case CMD_ACTION_OPENADDAUCTION:
			m_DlgMain.OpenAddAucItemDlg ( g_objHero.GetData1C60 () ) ;
			break ;
		case CMD_ACTION_CLOSEBOOTH:
			if ( lParam == 0 )
			{
				if ( m_DlgMain.m_DlgNpcBooth.m_bShow )
				{
					m_DlgMain.m_DlgNpcBooth.EnableWindow(false) ;
					m_DlgMain.m_uCurLDlgID = -1;
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10707 ) ) ;
					g_objHero.m_objBooth.Close () ;
				}
			}
			else if ( lParam == 1 )
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x59, 0 ) ;
			break;
		case CMD_ACTION_OPENDICECFM:
			m_DlgConfirm.SetConfirmDlg ( 18, NULL, g_objHero.GetData1C60 () ) ;
			break;
		case ::CMD_NORMAL + 435:
			{
				if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
				{
					CRect rc ;
					m_DlgMain.m_DlgNobilityDonate.GetDlgRect ( rc ) ;
					CPoint ptDlg510 ( rc.right, rc.top ) ;
					::ScreenToClient ( this->GetSafeHwnd (), &ptDlg510 ) ;
					m_DlgMain.CloseCurDlg ( 2 ) ;
					m_DlgMain.m_uCurRDlgID = 605 ;
					CRect rc2 ;
					m_DlgMain.m_DlgNobilityTop.GetDlgRect ( rc2 ) ;
					m_DlgMain.m_DlgNobilityTop.MoveWindow ( ptDlg510.x, ptDlg510.y + 200, rc2.right - rc2.left, rc2.bottom - rc2.top, true ) ;
					m_DlgMain.m_DlgNobilityTop.EnableWindow ( true ) ;
					m_DlgMain.m_DlgNobilityTop.Refresh () ;
				}
				else
				{
					m_DlgMain.m_DlgNobilityList.ShowRank ( lParam ) ;
				}
			}
			break ;
		case CMD_ACTION_OPENBOOTHFLAG:
			if ( lParam == 0 )
			{
				g_objHero.m_dwData52F8 = 0 ;
				g_objHero.m_dwData52FC = 0 ;
				g_objHero.m_dwData5300 = 0 ;
				g_objHero.m_dwData5304 = 0 ;
				g_objHero.m_dwData5308 = 0 ;
				g_objHero.m_dwData530C = 0 ;
				g_objHero.m_wData5310 = 0 ;
				g_objHero.m_dwData5314 = 0 ;
				g_objHero.m_dwData5318 = 0 ;
				g_objHero.m_wData5FAC = 0 ;
				g_objHero.m_idData531C = 0 ;
				g_objHero.m_dwData5FB4 = 0 ;
				g_objHero.m_dwData5FB8 = 0 ;
				g_objHero.m_str52E8 = "" ;
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
				if ( pPlayer && pPlayer->GetRoleType () == 33 )
					g_objHero.QueryRole25EB () ;
				else
					m_DlgConfirm.SetConfirmDlg( 13 , NULL, g_objHero.GetData1C60 () ) ;
			}
			else
			{
				char szMsg[255] = "" ;
				char szNum[255] = "" ;
				_ui64toa ( g_objHero.m_dwData52F8, szNum, 10 ) ;
				InsertComma ( szNum ) ;
				WORD wState = g_objHero.m_wData5310 ;
				if ( wState == 2 || wState == 3 )
				{
					if ( g_objHero.m_dwData5314 )
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141810 ), szNum ) ;
					else
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141751 ), g_objHero.m_str52E8.c_str (), szNum ) ;
				}
				else
				{
					if ( g_objHero.m_dwData5314 )
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141809 ), szNum ) ;
					else
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141750 ), g_objHero.m_str52E8.c_str (), szNum ) ;
				}
				m_DlgConfirm.SetConfirmDlg ( 13, szMsg, g_objHero.GetData1C60 () ) ;
			}
			break;
		case CMD_ACTION_OPENBOOTH:
			{
					m_DlgMain.OpenBooth ( true ) ;
				m_DlgMain.m_DlgHawk.EnableWindow ( true ) ;
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
				if ( pPlayer && pPlayer->GetRoleType () == 33 )
					m_DlgMain.m_DlgMpcBooth.OpenSignBooth () ;
			}
			break;
		case CMD_ACTION_OPENNPCFACE:
		case ::CMD_NORMAL + 176:
			m_DlgMain.OpenNpcHair ( g_objHero.GetData1C60 () ) ;
			break;
		case CMD_FLASH_SECSCHOOLLIST:
			m_DlgMain.m_DlgEnemyFriend.m_DlgSchoolList.SetSchoolList();
			break;
		case CMD_ACTION_OPENMONSTERDEPOT:
			m_DlgMain.OpenMonsterDepot(g_objHero.GetData1C60 (), 0);
			break;
		case CMD_ACTION_OPENMONSTERALIVE:
			m_DlgMain.OpenMonsterImpDlg(0);
			break;
		case CMD_ACTION_OPENMONSTERIMPROVE:
			m_DlgMain.OpenMonsterImpDlg(1);
			break;
		case CMD_ACTION_OPENMONSTERHATCH:
			m_DlgMain.OpenHatchDlg(g_objHero.GetData1C60 (), PACKAGE_EUDEMON_BROODER);
			break;
		case ::CMD_NORMAL + 415:
			m_DlgMain.OpenHatchDlg ( g_objHero.GetData1C60 (), 0x50 ) ;
			break ;
		case CMD_FLASH_ANNOUNCELIST:
			m_DlgMain.OpenAnnounceList();
			m_DlgMain.m_DlgAnnounceList.SetTboardList();
			break;
		case CMD_FLASH_ANNOUNCEINFO:
			m_DlgMain.OpenAnnounceInfo();
			m_DlgMain.m_DlgAnnounceInfo.SetTboardInfo();
			break;
		case CMD_ACTION_OPENUPANNOUNCE:
			m_DlgMain.OpenAnnounceUp();
			break;
		case CMD_ACTION_OPENANNOUNCELIST:
			g_objHero.QueryTeacherBoardList(0);
			break;
		case CMD_ACTION_OPENMYANNOUNCE:
			g_objHero.QueryMyTeacherBoard();
			m_DlgMain.m_DlgAnnounceInfo.SetInfoMode(1);
			break;
		case CMD_ACTION_OPENSHOP:
			if ( lParam == 1 )
			{
				if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 && g_objHero.GetLev () < 40 )
				{
					char szMsg[255] = "" ;
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 110083 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 999999, szMsg, 0 ) ;
				}
				else
				{
					g_objHero.SetData1C60 ( 1207, 0 ) ;
					m_DlgMain.OpenNpcShop ( _ROLE_SHOPKEEPER_NPC, 1207 ) ;
				}
			}
			else if ( lParam == 0 )
				m_DlgMain.OpenNpcShop(_ROLE_SHOPKEEPER_NPC,g_objHero.GetData1C60 ());
			break;
		case ::CMD_NORMAL + 432:
			m_DlgMain.OpenDlg504 () ;
			break ;
		case ::CMD_NORMAL + 433:
			if ( m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.m_DlgMonster.SetMonsterList () ;
			break ;
		case ::CMD_NORMAL + 434:
			m_DlgConfirm.SetConfirmDlg ( 421, NULL, lParam ) ;
			break ;
		case CMD_ACTION_OPENIMPROVE:
			m_DlgMain.OpenImprove(0);
			break;
		case CMD_ACTION_OPENIMPROVESOUL:
			m_DlgMain.OpenImprove(1);
			break;
		case CMD_ACTION_OPENIMPROVELEVEL:
			m_DlgMain.OpenImprove(2);
			break;
		case CMD_ACTION_OPENIMPROVEGEM:
			m_DlgMain.OpenImprove(3);
			break;
		case ::CMD_NORMAL + 223:
			m_DlgMain.OpenImprove ( 4 ) ;
			break ;
		case ::CMD_NORMAL + 219:
			if ( !lParam )
				m_DlgMain.m_DlgTrade.ResetMoney () ;
			m_DlgConfirm.SetConfirmDlg ( 61, NULL, lParam ) ;
			break ;
		case CMD_ACTION_OPENDEPOT:
			m_DlgMain.OpenDepot(_ROLE_STORAGE_NPC,g_objHero.GetData1C60 ());
			break;
		case CMD_ACTION_OPENEMBED:
			m_DlgMain.OpenEmbed();
			break;
		case ::CMD_NORMAL + 215:
			m_DlgMain.OpenGemInlay () ;
			break ;
		case CMD_ACTION_UNACCEPTEDTASKLIST:
			m_DlgMain.OpenTaskList(0);
			m_DlgMain.m_DlgPlayerTaskView.SetPlayerTaskViewMode(0);
			break;
		case CMD_ACTION_ACCEPTEDTASKLIST:
			m_DlgMain.OpenTaskList(1);
			m_DlgMain.m_DlgPlayerTaskView.SetPlayerTaskViewMode(1);
			break;
		case CMD_ACTION_MYTASKLIST:
			m_DlgMain.OpenTaskList(2);
			m_DlgMain.m_DlgPlayerTaskView.SetPlayerTaskViewMode(2);
			break;
		case CMD_ACTION_PLAYERTASKUP:
			m_DlgMain.OpenTaskUpDlg();
			break;
		case CMD_FLASH_PLAYERTASKDETIAL:
			m_DlgMain.m_DlgPlayerTaskView.SetPlayerTask();
			break;
		case CMD_FLASH_PLAYERTASKLIST:
			if (m_DlgMain.m_DlgPlayerTaskList.m_bShow)
				m_DlgMain.m_DlgPlayerTaskList.GetTaskList();
			break;
		case CMD_FLASH_SCHOOLINFO:
			if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
				if(m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 2)
					m_DlgMain.m_DlgEnemyFriend.RefreshTsList();
			break;
		case CMD_ACTION_TEACHAPPLY:
			CMyShellDlg::SetDecideInfo ( 3, g_objHero.GetLastTeacherApply (), 0, 0 ) ;
			break;
		case CMD_ACTION_STUDENTAPPLY:
			CMyShellDlg::SetDecideInfo ( 3, g_objHero.GetLastTeacherApply (), 0, 1 ) ;
			break;
		case ::CMD_NORMAL + 89:
		case ::CMD_NORMAL + 150:
			break ;
		case ::CMD_NORMAL + 304:
		case ::CMD_NORMAL + 305:
		case ::CMD_NORMAL + 306:
		case ::CMD_NORMAL + 439:
		case ::CMD_NORMAL + 443:
			break ;
		case ::CMD_NORMAL + 175:
		case ::CMD_NORMAL + 186:
		case ::CMD_NORMAL + 187:
		case ::CMD_NORMAL + 188:
		case ::CMD_NORMAL + 189:
			break ;
		case ::CMD_NORMAL + 4:
		case ::CMD_NORMAL + 9:
		case ::CMD_NORMAL + 23:
		case ::CMD_NORMAL + 35:
		case ::CMD_NORMAL + 57:
		case ::CMD_NORMAL + 64:
		case ::CMD_NORMAL + 65:
		case ::CMD_NORMAL + 66:
		case ::CMD_NORMAL + 73:
		case ::CMD_NORMAL + 75:
		case ::CMD_NORMAL + 76:
			break ;
		case CMD_FLASHITEM:
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.SetGridContain() ;
			if ( lParam == 1 )
			{
				if ( m_DlgMain.m_DlgMonster.m_bShow )
					m_DlgMain.m_DlgMonster.SetCurMonster ( m_DlgMain.m_DlgMonster.m_iCurMonster ) ;
				if ( m_DlgMain.m_DlgPetAnima.m_bShow ) m_DlgMain.m_DlgPetAnima.Refresh () ;
				m_DlgMain.m_DlgMonsterHeads.UpdateMonsterHeads () ;
				m_DlgMain.m_DlgMonsterHeads.ArrangeMonsterHeads () ;
				m_DlgMain.m_DlgMonsterHeads.FlashMonsterHeads ();
				m_DlgMain.m_DlgMonsterHeads.FlashMonsterStatus () ;
			}
			if ( m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_bShow )
				m_DlgMain.m_DlgMonster.m_DlgEidolonSac.ResetEggs () ;
			{
				if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
				{
					FeatureHubQuery ()->UpdateEntry2C4 () ;
					m_DlgMain.m_DlgItemLockTip.RefreshUnlock () ;
				}
			}
			CMyShellDlg::SetQUseItemNum () ;
			break ;
		case CMD_FLASHEQUIPMENT:
			m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip();
			m_DlgMain.m_DlgQuery.m_DlgEquip.SetRoleInfo() ;
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
			break;
		case CMD_TRADEPLAYERAPPLY:
			{
				if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161467 ) ) ;
					break ;
				}
				if ( !m_DlgMain.m_DlgTrade.m_bShow )
					CMyShellDlg::SetDecideInfo ( 1, NULL, 0, 0 ) ;
			}
			break ;
		case CMD_OPENTRADE:
			{
				int nChatSlot15 = ChaterInfoMgrQuery ()->IsHide () ;
				m_DlgMain.m_dwData100 = ( nChatSlot15 == 0 ) ;
				if ( m_DlgMain.m_dwData100 )
				{
					ChaterInfoMgrQuery ()->ToggleShow () ;
				}
				if ( g_objGameMap.IsMapTypeFlag400000 () )
				{
					if ( CMyShellDlg::IsCastleButtonsEnabled () ) CMyShellDlg::ToggleCastleButtons () ;
				}
				CMyDialog::HideAll () ;
				m_DlgMain.CloseCurDlg(0);
				m_DlgMain.CloseCurDlg(1);
				m_DlgMain.CloseCurDlg(2);
				if ( m_DlgConfirm.m_bShow )
					m_DlgConfirm.EnableWindow ( false ) ;
				m_DlgMain.m_uCurLDlgID = 22 ;
				m_DlgMain.m_DlgMonster.SetTrade ( 1 ) ;
				ChaterInfoMgrQuery ()->NotifyClose () ;
				DLG_TASK* pTask = CMyDialog::CreateTask ( 0, 100 ) ;
				CMyDialog::AddTaskDlg ( pTask, &m_DlgMain.m_DlgTrade ) ; CMyDialog::AddTaskDlg ( pTask, &m_DlgMain.m_DlgMonster ) ;
				CMyDialog::AddTaskDlg ( pTask, &m_DlgMain.m_DlgMpcGoods ) ; CMyDialog::QueueTask ( pTask ) ;
			}
			break ;
		case CMD_TRADEHEROITEM:
			m_DlgMain.m_DlgTrade.SetMpcGridContain () ;
			break ;
		case CMD_TRADEPLAYERITEM:
			m_DlgMain.m_DlgTrade.SetNpcGridContain () ;
			break ;
		case CMD_TRADPLAYERMONEY:
			if ( lParam == 0 )
				m_DlgMain.m_DlgTrade.SetNpcMoney () ;
			else
				m_DlgMain.m_DlgTrade.SetNpcEmoney () ;
			break ;
		case CMD_TRADEPLAYERAGREE:
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10108 ) ) ;
			m_DlgMain.m_DlgTrade.SetNpcAgree () ;
			break ;
		case CMD_TRADEFALSE:
			if ( m_DlgMain.m_dwData100 )
			{
				if ( ChaterInfoMgrQuery ()->IsHide () ) ChaterInfoMgrQuery ()->ToggleShow () ;
			}
			if ( g_objGameMap.IsMapTypeFlag400000 () )
			{
				if ( !CMyShellDlg::IsCastleButtonsEnabled () ) CMyShellDlg::ToggleCastleButtons () ;
			}
			CMyShellDlg::PlaySoundEvent ( 10009 ) ;
			if (g_objHero.IsTradeActive () )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10109 ) ) ;
			m_DlgMain.m_DlgTrade.EnableWindow( false ) ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xBF, 0xC6 ) ;
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			CMyDialog::BeginRestore () ;
			break ;
		case CMD_TRADEOK:
			if ( m_DlgMain.m_dwData100 )
			{
				if ( ChaterInfoMgrQuery ()->IsHide () ) ChaterInfoMgrQuery ()->ToggleShow () ;
			}
			if ( g_objGameMap.IsMapTypeFlag400000 () )
			{
				if ( CMyShellDlg::IsCastleButtonsEnabled () ) CMyShellDlg::ToggleCastleButtons () ;
			}
			CMyShellDlg::PlaySoundEvent ( 10010 ) ;
			m_DlgMain.m_DlgTrade.EnableWindow( false ) ;
			m_DlgMain.m_DlgTrade.SetTradeOk ( 1 ) ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xBF, 0xC6 ) ;
			CMyDialog::BeginRestore () ;
			{ DLG_TASK* pTask = CMyDialog::CreateTask ( 0, 1000 ) ; CMyDialog::AddTaskDlg ( pTask, &m_DlgMain.m_DlgMpcGoods ) ; CMyDialog::QueueTask ( pTask ) ; }
			break ;
		case CMD_FLASHBANKMONEY:
			if ( m_DlgMain.m_DlgDepot.m_bShow )
				m_DlgMain.m_DlgDepot.SetMoney ( ) ;
			break ;
		case CMD_FLASHPACKAGEITEM:
			if (g_objHero.GetPackageType() == PACKAGE_STORAGE)
				m_DlgMain.m_DlgDepot.SetItem() ;
			else if (g_objHero.GetPackageType() == PACKAGE_EUDEMON_STORAGE
				|| g_objHero.GetPackageType() == 110 )
				m_DlgMain.m_DlgMonsterStorage.ResetCurMonster () ;
			else if (g_objHero.GetPackageType() == PACKAGE_EUDEMON_BROODER
				|| g_objHero.GetPackageType() == 80 )
			{
				BOOL bDlg481Show = m_DlgMain.m_DlgHatchBatch.m_bShow ;
				if ( !bDlg481Show )
					m_DlgMain.m_DlgMonsterHatch.SetGrid();
			}
			else if (g_objHero.GetPackageType() == 120 )
			{
				if ( m_DlgMain.m_DlgHatchBatch.m_bShow ) m_DlgMain.m_DlgHatchBatch.Refresh () ;
			}
			else if (g_objHero.GetPackageType() == PACKAGE_AUCTION_STORAGE)
			{
				m_DlgMain.m_DlgAucPackage.SetAucPackage();
			}
			else if (g_objHero.GetPackageType() == 90 )
			{
				m_DlgMain.m_DlgTrusteeship.Refresh () ;
			}
			else if (g_objHero.GetPackageType() == 130 )
			{
				if ( m_DlgMain.m_DlgLostStore.m_bShow ) m_DlgMain.m_DlgLostStore.Refresh () ;
			}
			else if (g_objHero.GetPackageType() == 131 )
			{
				if ( m_DlgMain.m_DlgHuanSheng.m_bShow )
					m_DlgMain.m_DlgHuanSheng.Refresh () ;
			}
			if ( m_DlgMain.m_DlgMonster.m_DlgEidolonSac.m_bShow )
				m_DlgMain.m_DlgMonster.m_DlgEidolonSac.ResetBrood () ;
			break ;
		case CMD_FLASHFRIENDLIST:
			if ( lParam == 10 )
			{
				if ( m_DlgMain.m_DlgMsg.m_bShow && m_DlgMain.m_DlgMsg.m_btCurChannel == 1 )
					m_DlgMain.m_DlgMsg.UpdateList () ;
			}
			else if ( lParam == 20 )
			{
				if ( m_DlgMain.m_DlgMsg.m_bShow && m_DlgMain.m_DlgMsg.m_btCurChannel == 2 )
					m_DlgMain.m_DlgMsg.UpdateList () ;
			}
			else if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
			{
				if ( m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 0 || m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 3 )
					m_DlgMain.m_DlgEnemyFriend.SetFriendList() ;
			}
			break ;
		case CMD_QUERYFRIEND_OK:
			if (m_DlgMain.m_DlgMsgReceive.m_bShow)
				m_DlgMain.m_DlgMsgReceive.EnableWindow(false);
			if (m_DlgMain.m_DlgMsgSend.m_bShow)
				m_DlgMain.m_DlgMsgSend.EnableWindow(false);
			if ( m_DlgMain.m_DlgFriendShare.m_bShow ) m_DlgMain.m_DlgFriendShare.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
				m_DlgMain.m_DlgEnemyFriend.SetEnemyState() ;
			else
			{
				if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
					m_DlgMain.m_DlgItemLockTip.ShowPartnerState () ;
			}
			break ;
		case CMD_QUERYFRIEND_TIMEOUT:
			this->MessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10110 ) ), GameDataSetQuery()->GetStr ( 10117 ), MB_ICONERROR);
			break ;
		case CMD_FLASHTEAM:
			switch ( lParam )
			{
			case 1:
				CMyShellDlg::PlaySoundEvent ( 10011 ) ;
				m_DlgMain.m_DlgGroupInfo.ResetChecks () ;
				break ;
			case 6:
				m_DlgMain.m_DlgGroupInfo.m_ChkForbid.SetCheckValue ( 0 ) ;
				return true ;
			case 7:
				m_DlgMain.m_DlgGroupInfo.m_ChkForbid.SetCheckValue ( 1 ) ;
				break ;
			case 8:
				m_DlgMain.m_DlgGroupInfo.m_ChkAutoInvite.SetCheckValue ( 1 ) ;
				return true ;
			case 9:
				m_DlgMain.m_DlgGroupInfo.m_ChkAutoInvite.SetCheckValue ( 0 ) ;
				return true ;
			default:
				break ;
			}
			if (m_DlgMain.m_DlgQuery.m_btCurChildDlgID == 3)
				m_DlgMain.m_DlgQuery.m_DlgSkill.SetTeamMagicSkill();
		case CMD_FLASH_TEAM_FACE:
			m_DlgMain.m_DlgGroup.SetGroupContain () ;
			break ;
		case CMD_TEAMINVITE:
			CMyShellDlg::SetDecideInfo ( 2, g_objHero.GetTeamApplyerName (), lParam, 1 ) ;
			break ;
		case ::CMD_NORMAL + 400:
			CMyShellDlg::SetDecideInfo ( 7, g_objHero.GetRecord1474 ()->szName, lParam, 1 ) ;
			break ;
		case ::CMD_NORMAL + 401:
			CMyShellDlg::SetDecideInfo ( 7, g_objHero.GetRecord1448 ()->szName, 0, 0 ) ;
			break ;
		case ::CMD_NORMAL + 402:
			if ( m_DlgMain.m_DlgTeleportList.m_bShow ) m_DlgMain.m_DlgTeleportList.Refresh () ;
			if ( m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_bShow && m_DlgMain.m_DlgKnightage.GetPageMode () == 2 )
				m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.SetMemList () ;
			break ;
		case ::CMD_NORMAL + 420:
			if ( m_DlgMain.m_DlgEudBook.m_bShow ) m_DlgMain.m_DlgEudBook.EnableWindow ( false ) ;
			break ;
		case ::CMD_NORMAL + 421:
			m_DlgMain.OpenDlg486 ( lParam ) ;
			if ( m_DlgMain.m_DlgSynPrompt.m_bShow ) m_DlgMain.m_DlgSynPrompt.ResetCheckIn () ;
			break ;
		case ::CMD_NORMAL + 251:
			m_DlgMain.OpenEidolonRequest () ;
			break ;
		case ::CMD_NORMAL + 252:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					pItem = g_objHero.GetPackageItem ( lParam ) ;
				if ( pItem && pItem->m_dwData390 )
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 1 ), 0 ) ;
				else
				{
					m_DlgMain.OpenDlg475 ( lParam ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 423:
			m_DlgConfirm.SetConfirmDlg ( 414, NULL, lParam ) ;
			break ;
		case CMD_TEAMAPPLY:
			CMyShellDlg::SetDecideInfo ( 2, g_objHero.GetTeamApplyerName (), 0, 0 ) ;
			break ;
		case CMD_CHANGEPKMODE:
			{
				m_DlgMain.m_DlgHead.ResetLayout () ;
				m_DlgMain.m_DlgHead.m_ChkPk.SetCheckValue( ( BYTE )g_objHero.GetPkMode()) ;
				m_DlgMain.m_DlgHead.m_dwPkLockTime = ::TimeGet () + 3000 ;

				char strAppName[32] ;
				sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

				char* pstrTemp = strchr ( strAppName, '[' ) ;
				if ( pstrTemp != NULL )
				{
					*pstrTemp = '(' ;
					pstrTemp = NULL ;
				}
				pstrTemp = strchr ( strAppName, ']' ) ;
				if ( pstrTemp != NULL )
				{
					*pstrTemp = ')' ;
					pstrTemp = NULL ;
				}
				char strMode[16] ;
				itoa ( g_objHero.GetPkMode (), strMode, 10 ) ;
				WritePrivateProfileString ( strAppName, "PkModeRecord", strMode, m_strOwnerIni ) ;
			}
			break ;
		case CMD_SETPKMODE:
			{
			sprintf ( m_strOwnerIni, "Log/%s/%s/Setup.ini", g_szServerName, g_objHero.GetName () ) ;

			char strAppName[32] ;
			sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

			char* pstrTemp = strchr ( strAppName, '[' ) ;
			if ( pstrTemp != NULL )
			{
				*pstrTemp = '(' ;
				pstrTemp = NULL ;
			}
			pstrTemp = strchr ( strAppName, ']' ) ;
			if ( pstrTemp != NULL )
			{
				*pstrTemp = ')' ;
				pstrTemp = NULL ;
			}

			int nLog = GetPrivateProfileInt ( strAppName, "LogRecord", -1, m_strOwnerIni ) ;
			if ( nLog == 0 )
				g_objGameMsg.m_objChatLog.LogOff () ;
			else if ( nLog == 1 )
			{
				g_objGameMsg.m_objChatLog.LogOn () ;
				m_DlgLog.m_LogRecord.SetCheck ( 1 ) ;
			}
			int i ;
			for ( i =0; i< 12; i++ )
			{
				char strKeyName[32] ;
				sprintf ( strKeyName, "_HotKey%d", i) ;
				m_nHotkeyValue[i] = GetPrivateProfileInt ( strAppName, strKeyName, -1, m_strOwnerIni ) ;
				if ( m_nHotkeyValue[i] == -1 )
					break ;
			}
			if ( i != 12 )
			{
				::LoadDefaultHotkeys () ;
			}
			m_DlgMain.SetHotKeyTips ( 99 ) ;

			FeatureHubQuery ()->SendNameD6 () ;
			m_DropPnt.x = GetPrivateProfileInt ( strAppName, "FacWordRecord", -1, m_strOwnerIni ) ;

			m_DlgMain.SetRecord ( m_strOwnerIni ) ;
			if ( GetPrivateProfileInt ( strAppName, "AutoAttach", 2, m_strOwnerIni ) > 0 )
				m_DlgMain.m_DlgSetup.m_DlgMonster.SetAutoAttach ( true ) ;
			::PostCmd ( ::CMD_NORMAL + 625, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 627:
			if ( g_objHero.IsPwdTipCompatible () && !g_objHero.GetData630C () && !g_objHero.TestPwdProtectTip ( 0 ) )
			{
				m_DlgExitConfirm.SetType ( lParam ) ;
			}
			else
				m_DlgConfirm.SetConfirmDlg ( 22, NULL, lParam ) ;
			break ;
		case ::CMD_NORMAL + 625:
			CMyShellDlg::SetQUseItemNum () ;
			m_DlgMain.m_DlgMonsterHeads.UpdateMonsterHeads () ;
			m_DlgMain.m_DlgMonsterHeads.SortMonsterHeads () ;
			m_DlgMain.m_DlgMonsterHeads.FlashMonsterHeads () ;
			g_objChatNotifyBar.ClearNotices () ;
			ChaterInfoMgrQuery ()->Create ( g_objHero.GetName (), ( g_objHero.GetFace () + 1 ) * 10000 + g_objHero.GetLook () ) ;
			m_BtnCapitulate.EnableWindow ( false ) ;
			::PostCmd ( ::CMD_NORMAL + 607, 2 ) ;
			m_DlgMain.m_DlgMpcGoods.TidyBag () ;
			m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			FeatureHubQuery ()->SendDataArrayD9 () ;
			m_DlgMain.m_DlgTalk.UpdateVipBtn () ;
			g_objHero.ShowLunarHint () ;
			break ;
		case CMD_LEVELUP:
			CMyShellDlg::PlaySoundEvent ( 10036 ) ;
			m_DlgMain.m_DlgQuery.m_DlgRole.SetRoleInfo () ;
			g_objHero.SetHelpTip(0,0,0,true);
			m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip () ;
			break ;
		case CMD_FLASHPK:
			m_DlgMain.m_DlgQuery.m_DlgRole.SetRoleInfo () ;
			break ;
		case CMD_TASKDIALOGOPEN:
			if (!m_DlgTask.m_bShow)
			{
				m_DlgMain.CloseCurDlg(0);
				m_DlgMain.CloseCurDlg(1);
				if ( lParam == 0 || lParam == 1 )
				{
					m_DlgTask.OpenTaskDialog ( lParam ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 209:
			if ( !LOWORD ( lParam ) )
			{
				m_DlgMain.m_DlgQuery.HideCurDlg ( m_DlgMain.m_DlgQuery.m_btCurChildDlgID ) ;
				m_DlgMain.m_DlgQuery.PopupCurChk () ;
				m_DlgMain.m_DlgQuery.m_btCurChildDlgID = 4 ;
				m_DlgMain.m_DlgQuery.ShowCurDlg ( 4 ) ;
				m_DlgMain.m_DlgQuery.m_ChkTSkill.SetCheckValue ( 1 ) ;
				m_DlgMain.m_DlgQuery.m_DlgCount.m_ChkCountType01.SetCheckValue ( 1 ) ;
				m_DlgMain.m_DlgQuery.m_DlgCount.SetPage ( ( BYTE )( ( DWORD )lParam >> 16 ) ) ;
				m_DlgMain.m_DlgQuery.m_DlgCount.Refresh () ;
			}
			else
			{
				m_DlgMain.m_DlgQuery.m_DlgCount.m_ChkCountType02.SetCheckValue ( 1 ) ;
				m_DlgMain.m_DlgQuery.m_DlgCount.Refresh () ;
				m_DlgMain.m_DlgQuery.m_DlgCount.SetPage ( ( BYTE )( ( DWORD )lParam >> 16 ) ) ;
			}
			break ;
		case CMD_FLASH_MAGIC:
			if (!m_DlgMain.m_DlgQuery.m_DlgSkill.m_bCreated)
				break;
			if (m_DlgMain.m_DlgQuery.m_btCurChildDlgID == 2)
			{
				if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 )
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetLifeSkill () ;
				else
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetMagicSkill() ;
			}
			else
				m_DlgMain.m_DlgQuery.m_DlgSkill.SetTeamMagicSkill();
			break ;
		case CMD_FLASH_MAGIC_EXP:
			if ( !m_DlgMain.m_DlgQuery.m_DlgSkill.m_bShow )
				break ;
			if (m_DlgMain.m_DlgQuery.m_btCurChildDlgID == 2)
			{
				if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 )
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetLifeSkill () ;
				else
					m_DlgMain.m_DlgQuery.m_DlgSkill.SetMagicSkill() ;
			}
			else
				m_DlgMain.m_DlgQuery.m_DlgSkill.SetTeamMagicSkill();
			break ;
		case ::CMD_NORMAL + 430:
			{
				BOOL bDlg501Show = m_DlgMain.m_DlgFamilyWar.m_bShow ;
				if ( bDlg501Show )
				{
					m_DlgMain.m_DlgFamilyWar.Refresh () ;
				}
				else if ( m_DlgMain.m_DlgKnightage.GetCurDlg () == -1 )
				{
					if ( m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.m_bShow )
						m_DlgMain.m_DlgKnightage.m_DlgKnightageBase.SetOccupyData () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 403:
			{
				if ( m_DlgMain.m_DlgKnightage.GetCurDlg () == -1 && m_DlgMain.m_DlgKnightage.m_bShow )
				{
					m_DlgMain.m_DlgKnightage.OpenSynPage () ;
					break ;
				}
				if ( m_DlgMain.m_DlgKnightage.GetPageMode () != 2 )
					break ;
				if ( g_objHero.GetDataDD8 ()->idLink == 0 )
				{
					m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
					if ( m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_DlgFacState.m_bShow )
						m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_DlgFacState.EnableWindow ( false ) ;
					if ( m_DlgMain.m_DlgFamilyNotice.m_bShow ) m_DlgMain.m_DlgFamilyNotice.EnableWindow ( false ) ;
				}
				else
					m_DlgMain.m_DlgKnightage.FlashKnightage () ;
			}
			break ;
		case CMD_FLASH_SYNDICATE:
			{
				if ( m_DlgMain.m_DlgKnightage.GetCurDlg () == -1 && m_DlgMain.m_DlgKnightage.m_bShow )
				{
					m_DlgMain.m_DlgKnightage.OpenSynPage () ;
					break ;
				}
				if ( m_DlgMain.m_DlgKnightage.GetPageMode () != 1 )
					break ;
				if (g_objHero.GetSydicateID() == ID_NONE)
				{
					if ( m_DlgMain.m_DlgKnightage.m_bShow )
						m_DlgMain.m_DlgKnightage.EnableWindow(false);
					if ( m_DlgMain.m_DlgCastleScene.m_bShow )
					{
						m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
					}
				}
				else
				{
					if ( m_DlgMain.m_DlgKnightage.m_bShow )
						m_DlgMain.m_DlgKnightage.FlashKnightage();
					if ( m_DlgMain.m_DlgCastleScene.m_bShow )
					{
						m_DlgMain.m_DlgCastleScene.Refresh ( m_DlgMain.m_DlgCastleScene.m_nMode, 0 ) ;
					}
				}
			}
			break ;
		case ::CMD_NORMAL + 424:
			if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) m_DlgMain.m_DlgCorpsTotem.Refresh () ;
			break ;
		case ::CMD_NORMAL + 425:
			{
				if ( !m_DlgMain.m_DlgCorpsTotemDetail.m_bShow )
				{
					m_DlgMain.m_uCurMDlgID = 183 ;
					m_DlgMain.m_DlgCorpsTotemDetail.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgCorpsTotemDetail.m_nPage = lParam ; m_DlgMain.m_DlgCorpsTotemDetail.Refresh () ;
			}
			break ;
		case CMD_SYNDICATE_INVITE:
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(g_objHero.GetLastSyndicateApplyID (), false);
				if ( pPlayer)
					CMyShellDlg::SetDecideInfo ( 4, pPlayer->GetName (), 0, 1 ) ;
			}
			break ;
		case CMD_SYNDICATE_APPLY:
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(g_objHero.GetLastSyndicateApplyID (), false);
				if ( pPlayer)
					CMyShellDlg::SetDecideInfo ( 4, pPlayer->GetName (), g_objHero.GetLastSyndicateApplyID (), 0 ) ;
			}
			break ;
		case CMD_END_MAGIC_BUSY:
			{
				if ( !m_bAutoMagicAtk )
					break ;
				if ( g_objHero.IsMagicAttackBusy () )
					break ;
				CMagic* pMagic = g_objHero.GetMagic ( m_AutoMagicID ) ;
				if ( pMagic && g_objGameMap.IsRegionFlag2000 () )
				{
					if ( pMagic->TestTarget ( 4 ) && !pMagic->TestTarget ( 1 ) && !pMagic->TestTarget ( 2 ) )
					{
						CMyPos posTarget = { m_nFacWordValue, m_nImptIndex } ;
						g_objHero.MagicAttack ( m_AutoMagicID, posTarget, m_nDropIndex ) ;
						break ;
					}
					CPlayer* pTarget = g_objPlayerSet.GetPlayer ( m_AutoTargetID, false ) ;
					if ( pTarget && pTarget->GetRoleType () == 22 )
					{
						g_objHero.MagicAttack ( m_AutoMagicID, m_AutoTargetID, m_nDropIndex, 0 ) ;
						break ;
					}
				}
				m_bAutoMagicAtk = false ;
			}
			break ;
		case CMD_XPFULL:
			if (g_objHero.GetXP() >= g_objHero.GetMaxXP()
				&& !g_objHero.IsDead()
				&& !g_objGameMap.IsRegionFlag80 ()
				&& !g_objGameMap.IsRegionFlag2000 () )
			{
				m_DlgConfirm.EnableWindow ( false ) ;
				if ( m_DlgMain.m_DlgCoatTrade.m_bShow ) m_DlgMain.m_DlgCoatTrade.SetEditable ( true ) ; m_DlgExitConfirm.EnableWindow ( false ) ;
				m_DlgMain.OnXpFull();
				if ( m_DlgConfirm.GetConfirmType () == 56 )
					m_DlgConfirm.EnableWindow ( false ) ;
				m_DlgMain.m_DlgXp.m_dwXpTime = ::TimeGet () ;
				m_DlgMain.m_XpPrg.AddEffect ( "interface053", false ) ;
				if ( g_objHero.TestStatus ( USERSTATUS_PK_PROTECT ) )
					g_objImgNumCounter.End () ;
			}
			break ;
		case ::CMD_NORMAL + 179:
			switch ( lParam )
			{
			case 10:
				m_DlgMain.m_DlgGroupInfo.m_ChkAutoInvite.SetCheckValue ( 0 ) ;
				break ;
			case 11:
				m_DlgMain.m_DlgGroupInfo.m_ChkAutoInvite.SetCheckValue ( 1 ) ;
				break ;
			case 30:
				if ( m_DlgMain.m_DlgGroupInfo.m_bShow )
					m_DlgMain.m_DlgGroupInfo.UpdateInfo () ;
				break ;
			case 40:
				m_DlgMain.m_DlgGroupInfo.m_ChkForbid.SetCheckValue ( 1 ) ;
				break ;
			case 41:
				m_DlgMain.m_DlgGroupInfo.m_ChkForbid.SetCheckValue ( 0 ) ;
				break ;
			case 50:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkMoney.SetCheckValue ( 0 ) ;
				break ;
			case 51:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkMoney.SetCheckValue ( 1 ) ;
				break ;
			case 60:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkOther.SetCheckValue ( 0 ) ;
				break ;
			case 61:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkOther.SetCheckValue ( 1 ) ;
				break ;
			case 70:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkStop.SetCheckValue ( 0 ) ;
				break ;
			case 71:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkStop.SetCheckValue ( 1 ) ;
				break ;
			case 80:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkItem.SetCheckValue ( 0 ) ;
				break ;
			case 81:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkItem.SetCheckValue ( 1 ) ;
				break ;
			case 90:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkJoin.SetCheckValue ( 0 ) ;
				break ;
			case 91:
				m_DlgMain.m_DlgGroupInfo.m_MenuGroup.m_GroupChkJoin.SetCheckValue ( 1 ) ;
				break ;
			case 101:
				if ( m_DlgMain.m_DlgGroupInfo.m_bShow )
				{
					m_DlgMain.m_DlgGroupInfo.UpdateSearchInfo () ;
				}
				break ;
			default:
				break ;
			}
			break ;
		case ::CMD_NORMAL + 208:
			m_DlgMain.m_DlgHead.ClearEffect ( "XPZD01" ) ;
			m_DlgMain.m_DlgHead.ClearEffect ( "XPZD02" ) ;
			m_DlgMain.m_DlgHead.AddEffect ( "XPZD01", true, false ) ;
			m_DlgMain.m_DlgHead.AddEffect ( "XPZD02", true, false ) ;
			m_DlgMain.m_DlgMonsterHeads.AddEffect ( "XPZD04", 0 ) ;
			m_DlgMain.m_XpPrg.AddEffect ( "XPZD03", true ) ;
			break ;
		case CMD_XPEMPTY:
			m_DlgMain.m_nXpShow = 0 ;
			m_DlgMain.m_DlgHead.ClearEffect ( "XPZD01" ) ;
			m_DlgMain.m_DlgHead.ClearEffect ( "XPZD02" ) ;
			m_DlgMain.m_DlgMonsterHeads.ClearEffect () ;
			m_DlgMain.m_XpPrg.DelEffect ( "" ) ;
			m_DlgMain.m_dwData80 = 0 ;
			if (g_objHero.GetXP() == 0
				&& !g_objHero.TestStatus(USERSTATUS_GHOST)
				&& !m_DlgMain.m_DlgXp.m_btBoothType
				&& !m_DlgMain.m_DlgXp.m_bDie)
			{
				if ( !m_DlgMain.m_DlgXp.m_bTeamSkill )
				{
					if ( m_DlgMain.m_DlgXp.m_btChoose
						&& m_DlgMain.m_DlgXp.m_XpIdType[m_DlgMain.m_DlgXp.m_btChoose - 1]
						&& m_DlgMain.m_DlgXp.m_bTeamEffect )
					{
						m_EffectExItemPos.x = CMyBitmap::GetScreenWidth () - 360 ;
						m_EffectExItemPos.y = CMyBitmap::GetScreenHeight () - 100 ;
						m_EffectExItem.Clear () ;
						m_EffectExItem.Add ( "interface061", 0, 0, 0, 0 ) ;
					}
					m_DlgMain.m_DlgXp.ShowWindow(SW_HIDE);
					goto XpEmptyTail ;
				}
			}
			else if ( !m_DlgMain.m_DlgXp.m_bTeamSkill )
				goto XpEmptyTail ;
			if ( g_objHero.TestStatus ( 0x0200000000000000 ) )
				break ;
XpEmptyTail:
			if ( g_objHero.TestStatus ( ShellStatusLow ( 0x20 ) ) )
			{
				m_DlgMain.m_DlgXp.SetFlyDescent ( 1 ) ;
			}
			break ;
		case CMD_XPCHANGE:
			if ( g_objHero.GetXP () == 0 )
				m_DlgMain.m_dwData80 = ::TimeGet () ;
			break ;
		case CMD_GHOST_BEGIN:
			m_DlgMain.HeroDie () ;
			break ;
		case CMD_GHOST_END:
		case CMD_REBORN:
			m_DlgMain.HeroReborn () ;
			break ;
		case ::CMD_NORMAL + 609:
			m_DlgMain.m_DlgXp.ShowReliveEgis () ;
			break ;
		case ::CMD_NORMAL + 608:
			m_DlgMain.m_DlgXp.HideReliveEgis () ;
			break ;
		case CMD_FLASHCHATLOGFILELIST:
			m_DlgLog.SetLog ( 0 ) ;
			break ;
		case CMD_FLASHCURRENTCHATLOGLINELIST:
			if ( m_DlgLog.IsWindowVisible () )
				m_DlgLog.SetLog ( 1 ) ;
			else if ( m_DlgLog.m_bFirst )
			{
				m_DlgLog.SetLog ( 1 ) ;
				m_DlgLog.m_bFirst = false ;
			}
			break ;
		case CMD_NEW_LEAVE_WORD:
			if ( !m_DlgMain.m_bLevRead )
				m_DlgMain.m_bLevRead = true ;
			if ( lParam != 0 )
			{
				char* pszSender = g_objGameMsg.GetLeaveWord2LastSender () ;
				if ( pszSender )
				{
					g_objChatNotifyBar.AddNotice ( pszSender, lParam, 0, 1 ) ;
				}
			}
			else
			{
				char* pszSender = g_objGameMsg.GetLeaveWordLastSender () ;
				if ( pszSender )
				{
					g_objChatNotifyBar.AddNotice ( pszSender, 0, 0, 2 ) ;
				}
			}
			break ;
		case CMD_FLASH_BOOTH_ITEM:
			if ( m_DlgMain.m_DlgNpcBooth.m_bShow )
				m_DlgMain.m_DlgNpcBooth.SetNpcBooth () ;
			if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.ShowPage () ;
			break ;
		case CMD_FLASH_BOOTHMANAGER_ITEM:
			if ( m_DlgMain.m_DlgMpcBooth.m_bShow )
				m_DlgMain.m_DlgMpcBooth.SetMpcBooth () ;
			if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.ShowPage () ;
			break ;
		case CMD_OPEN_PLACE_NPC_INFO_DIALOG:
			CMyShellDlg::SetCmd ( CMD_LAY ) ;
			break ;
		case CMD_OPEN_PLACE_NPC_MODIFY_DIALOG:
			m_DlgMain.m_DlgLay.EnableWindow ( true ) ;
			break ;
		case CMD_COURT:
			CMyShellDlg::SetCmd ( CMD_MPCCOURT ) ;
			this->SendMessage ( WM_SETCURSOR, 0, 0 ) ;
			break ;
		case CMD_BECOURT:
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) ;
				if ( pPlayer != NULL )
					CMyShellDlg::SetDecideInfo ( 5, pPlayer->GetName (), lParam, 0 ) ;
			}
			break ;
		case CMD_OPEN_FLASH_SYN_MEMBER:
			{
				BOOL bDlg646Show = m_DlgMain.m_DlgTeleportList.m_bShow ;
				if ( bDlg646Show )
				{
					m_DlgMain.m_DlgTeleportList.Refresh () ;
					break ;
				}
				if ( !m_DlgMain.m_DlgCorpsMemberList.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 184 ;
					m_DlgMain.m_DlgCorpsMemberList.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgCorpsMemberList.ShowMemberList ( lParam ) ;
			}
			break ;
		case CMD_OPEN_FLASH_SYN_MEMBER_INFO:
			if ( m_DlgMain.m_DlgCorpsMemberList.m_bShow )
			{
				int nMode = m_DlgMain.m_DlgCorpsMemberList.m_nMode ;
				if ( nMode == 1 || nMode == 2 )
				{
					CDlgFacState& dlgState = m_DlgMain.m_DlgCorpsMemberList.m_DlgFacState ;
					dlgState.EnableWindow ( true ) ;
					CRect rcList, rcState ;
					m_DlgMain.m_DlgCorpsMemberList.GetDlgRect ( rcList ) ;
					dlgState.GetDlgRect ( rcState ) ;
					this->ScreenToClient ( rcList ) ;
					dlgState.MoveWindow ( rcList.left - rcState.Width (), rcList.top, rcState.Width (), rcState.Height (), 1 ) ;
					m_DlgMain.m_DlgCorpsMemberList.ShowMemberState () ;
				}
				break ;
			}
			if ( m_DlgMain.m_DlgOfferTaxis.m_bShow )
			{
				int nMode = m_DlgMain.m_DlgOfferTaxis.m_nMode ;
				if ( nMode == 0 || nMode == 1 )
				{
					CDlgFacState& dlgState = m_DlgMain.m_DlgOfferTaxis.m_DlgFacState ;
					dlgState.EnableWindow ( true ) ;
					CRect rcList, rcState ;
					m_DlgMain.m_DlgOfferTaxis.GetDlgRect ( rcList ) ;
					dlgState.GetDlgRect ( rcState ) ;
					this->ScreenToClient ( rcList ) ;
					dlgState.MoveWindow ( rcList.left - rcState.Width (), rcList.top, rcState.Width (), rcState.Height (), 1 ) ;
					m_DlgMain.m_DlgOfferTaxis.ShowMemberState () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 404:
			if ( m_DlgMain.m_DlgKnightage.GetPageMode () == 2 )
			{
				m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_DlgFacState.EnableWindow ( true ) ;
				m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.OpenFacState () ;
			}
			break ;
		case CMD_OPEN_FLASH_SYNINFO:
			if ( lParam == 0 )
			{
				BOOL bShow613 = m_DlgMain.m_DlgCastleScene.m_bShow ;
				if ( bShow613 && m_DlgMain.m_DlgCorpsMemberList.m_bShow )
				{
					m_DlgMain.m_DlgKnightage.m_DlgKnightageMemList.m_nMemberIndex = 0 ;
					g_objHero.SetSynListIndex ( -1 ) ;
					g_objHero.ClearSynMember () ;
					g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), 1, TRUE ) ;
				}
			}
			else if ( lParam == 1 )
			{
				if ( m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ) m_DlgMain.m_DlgCorpsDiplomacy.ShowSynInfo () ;
			}
			else if ( lParam == 2 )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.CloseCurDlg ( 2 ) ;
				if ( atoi ( GameDataSetQuery()->GetStr ( 160679 ) ) == 1 )
				{
					const char* pszEffect = GameDataSetQuery()->GetStr ( 160680 ) ;
					if ( pszEffect )
					{
						if ( !g_objHero.m_objEffect.TestEffect ( pszEffect ) )
							g_objHero.m_objEffect.Add ( pszEffect, 0, 0, 0, 0 ) ;
						m_DlgMain.m_DlgCastleScene.m_bWait = true ;
					}
				}
				m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ;
				m_DlgMain.m_DlgCastleScene.Refresh ( 0, 1 ) ;
			}
			break ;
		case CMD_CALL_PET_OUT:
			{
				const int MAX_PET = (const int)g_objHero.GetPetPackageAmount ();
				for(int i = 0;i < MAX_PET;i++)
				{
					CItem* pPet = g_objHero.GetPetPackageItem ( i ) ;
					if(pPet)
					{
						if (g_objHero.GetPetByItemID(pPet->GetID()) != NULL)
							continue;
						if ( pPet->GetAmount () < 50 )
							continue ;
						if ( pPet->GetAmountLimit () >= g_objHero.GetLev () + 10 )
							continue ;
						if ( g_objHero.GetCallPetAmount () >= ( int )g_objHero.m_dwMaxPetCall )
							continue ;
						if ( g_objHero.GetLev () < pPet->GetLevelRequired () )
							continue ;
						if ( pPet->GetProfessionRequired () && g_objHero.GetProfession () != pPet->GetProfessionRequired () )
							continue ;
						::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xAD, pPet->GetID () ) ;
					}
				}
			}
			break;
		case ::CMD_NORMAL + 614:
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0xAE, lParam ) ;
			break ;
		case ::CMD_NORMAL + 201:
			if ( lParam > 0 )
				m_DlgMain.OpenMonsterScore ( lParam == 2 ) ;
			else
				m_DlgMain.OpenMonsterScoreQuality ( 0 ) ;
			break ;
		case ::CMD_NORMAL + 426:
		case ::CMD_NORMAL + 444:
			if ( lParam == 1 || wParam == ::CMD_NORMAL + 444 )
			{
				if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () )
				{
					m_pDlgMindCompete->SlideUp ( 0 ) ;
					if ( m_DlgMain.m_DlgBoothAdBar.GetHeight () > 0 )
					{ m_DlgMain.m_DlgBoothAdBar.EnableWindow ( true ) ; m_DlgMain.m_DlgBoothAdBar.ShowPage () ; m_DlgMain.m_DlgBoothAdBar.SetMyBoothEnable ( false ) ; }
				}
				if ( wParam == ::CMD_NORMAL + 444 )
					m_BtnData398BE0.EnableWindow ( false ) ;
				break ;
			}
			if ( g_uStatus != _STATUS_NORMAL )
				break ;
			if ( m_btData60 )
				break ;
			m_BtnData398BE0.EnableWindow ( false ) ;
			{
				if ( m_pDlgMindCompete && lParam == 3 && m_pDlgMindCompete->GetHeight () >= 100 )
				{
					m_pDlgMindCompete->UpdateQuiz () ;
					if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ;
				}
				else
				{
					RECT rc ;
					::GetWindowRect ( m_hWnd, &rc ) ;
					BOOL bMade = FALSE ;
					if ( !m_pDlgMindCompete )
					{
#pragma push_macro("new")
#undef new
						m_pDlgMindCompete = ::new ( std::nothrow ) CDlgMindCompete ( NULL ) ;
#pragma pop_macro("new")
						m_pDlgMindCompete->Register ( 494, this, 0, 0 ) ;
						bMade = TRUE ;
					}
					if ( !m_pDlgMindCompete )
						break ;
					CRect rcDlg ;
					m_pDlgMindCompete->GetDlgRect ( rcDlg ) ;
					if ( m_pDlgMindCompete && bMade )
						m_pDlgMindCompete->SetMaxHeight ( 100 ) ;
					m_pDlgMindCompete->MoveWindow ( rc.left, rc.top, CMyBitmap::GetScreenWidth (), 0, FALSE ) ;
					m_pDlgMindCompete->UpdateQuiz () ;
					if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ;
				}
				int n603Data = m_DlgMain.m_DlgBoothAdBar.GetHeight () ;
				m_pDlgMindCompete->SetMini ( n603Data > 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 419:
			m_DlgMain.OpenMonsterScoreQuality ( lParam ) ;
			m_DlgMain.m_DlgMonsterScoreQuality.ArrangeTop () ;
			m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.ArrangeTop () ;
			m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.ArrangeTop () ;
			break ;
		case ::CMD_NORMAL + 427:
			m_DlgMain.CloseCurDlg ( 2 ) ;
			if ( m_DlgMain.m_DlgPathFind.m_bShow ) m_DlgMain.ToggleDlg477 () ;
			break ;
		case ::CMD_NORMAL + 428:
			if ( m_pDlgMindCompete )
				m_pDlgMindCompete->ShowResult ( 2 ) ;
			break ;
		case ::CMD_NORMAL + 429:
			if ( m_pDlgMindCompete )
				m_pDlgMindCompete->SetAnswerResult ( lParam, 0 ) ;
			break ;
		case CMD_FLASH_OTHERPLAYER_EQUIPMENT:
			if (!m_DlgMain.m_DlgNpcEquip.m_bShow)
			{
				m_DlgMain.CloseCurDlg(0);
				m_DlgMain.m_uCurLDlgID = 46 ;
				m_DlgMain.m_DlgNpcEquip.EnableWindow(true);
				if ( m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.m_bShow ) m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.EnableWindow ( false ) ;
			}
			m_DlgMain.m_DlgNpcEquip.SetNpcEquip();
			break ;
		case CMD_DICE_JOIN:
			m_DlgMain.OpenDice ( true ) ;
			break ;
		case CMD_DICE_QUIT:
			m_DlgMain.OpenDice ( false ) ;
			break ;
		case CMD_DICE_FLASH_PLAYERLIST:
			m_DlgMain.m_DlgDiceList.SetDiceList () ;
			break ;
		case CMD_DICE_FLASH_ANTES:
			m_DlgMain.m_DlgDice.SetAntes () ;
			break ;
		case CMD_FLASHENEMYLIST:
			if (m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 1)
				m_DlgMain.m_DlgEnemyFriend.SetEnemyList () ;
			break ;
		case CMD_QUERYENEMY_OK:
			if (m_DlgMain.m_DlgMsgReceive.m_bShow)
				m_DlgMain.m_DlgMsgReceive.EnableWindow(false);
			if (m_DlgMain.m_DlgMsgSend.m_bShow)
				m_DlgMain.m_DlgMsgSend.EnableWindow(false);
			m_DlgMain.m_DlgEnemyFriend.SetEnemyState () ;
			break ;
		case CMD_QUERYENEMY_TIMEOUT:
			this->MessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10399 ) ), GameDataSetQuery()->GetStr ( 10117 ), MB_ICONERROR);
			break ;
		case CMD_RESET:
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.CloseCurDlg ( 3 ) ;
			if ( m_DlgConfirm.m_bShow )
			{
				m_DlgConfirm.EnableWindow( false ) ;
			}
			if ( m_DlgExitConfirm.m_bShow ) m_DlgExitConfirm.EnableWindow ( false ) ;
			if ( m_DlgDecide.m_bShow )
				m_DlgDecide.EnableWindow ( false ) ;
			if ( m_DlgCost.m_bShow )
				m_DlgCost.EnableWindow ( false ) ;
			if ( m_DlgTotemPotency.m_bShow ) m_DlgTotemPotency.EnableWindow ( false ) ;
			if ( m_DlgCourtship.m_bShow )
				m_DlgCourtship.EnableWindow ( false ) ;
			if ( m_DlgBoothAdvertise.m_bShow )
				m_DlgBoothAdvertise.EnableWindow ( false ) ;
			if ( m_DlgShopAmount.m_bShow ) m_DlgShopAmount.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgLay.m_bShow )
				m_DlgMain.m_DlgLay.EnableWindow ( false ) ;
			break ;
		case CMD_RESOURCE_LOSE:
			m_DlgMain.m_DlgSetup.OnResourceLose () ;
			m_DlgConfirm.SetConfirmDlg ( 21 ) ;
			break ;
		case CMD_ACTION_MESSAGEBOX:
			if ( lParam == 0 )
				m_DlgConfirm.SetConfirmDlg( 26, g_objHero.GetActionMessage() ) ;
			else if ( lParam == 1 )
				m_DlgConfirm.SetConfirmDlg( 540, g_objHero.GetActionMessage() ) ;
			break ;
		case CMD_ACTION_IDENTBOX:
			m_DlgMain.OpenIdentifyDlg ( lParam ) ;
			break ;
		case CMD_FRIEND_APPLY:
			if ( lParam == 1 )
				CMyShellDlg::SetDecideInfo ( 8, g_objHero.GetFriendLastApplyInfo ( 1 ), g_objHero.GetIdFriendLastApply ( 1 ), 0 ) ;
			else
				CMyShellDlg::SetDecideInfo ( 0, g_objHero.GetFriendLastApplyInfo ( 0 ), g_objHero.GetIdFriendLastApply ( 0 ), 0 ) ;
			break ;
		case CMD_FRIEND_ACCEPT:
			m_DlgConfirm.SetConfirmDlg( 28, g_objHero.GetFriendLastAcceptInfo ( 0 ) ) ;
			break ;
		case ::CMD_NORMAL + 174:
			if ( m_DlgMain.m_DlgTaskLog.m_nMode == 3 )
			{
				if ( !m_DlgMain.m_DlgTaskInfo.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 84 ;
					m_DlgMain.m_DlgTaskInfo.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgTaskInfo.SetTaskInfo () ;
			}
			else
			{
				if ( !m_DlgMain.m_DlgTaskLog.m_bShow )
				{
					m_DlgMain.m_DlgTaskLog.m_dwFlashTime = 0 ;
					m_DlgMain.m_DlgTaskLog.m_btNewTask = 1 ;
				}
				if ( lParam )
					m_DlgMain.m_DlgTaskLog.SetCurIndex ( lParam ) ;
				m_DlgMain.m_DlgTaskLog.UpdateTaskList () ;
			}
			break ;
		case ::CMD_NORMAL + 184:
			CMyShellDlg::PlaySoundEvent ( 10008 ) ;
			m_DlgMain.m_btPetFlash = 1 ;
			break ;
		case ::CMD_NORMAL + 185:
			m_DlgConfirm.SetConfirmDlg ( 42, GameDataSetQuery()->GetStr ( 100183 ), 0 ) ;
			break ;
		case ::CMD_NORMAL + 191:
			m_DlgConfirm.SetConfirmDlg ( 43, GameDataSetQuery()->GetStr ( 100184 ), 0 ) ;
			break ;
		case ::CMD_NORMAL + 192:
			if ( lParam == 1 )
				break ;
			if ( lParam == 2 )
				m_DlgMain.m_DlgGroup.SetShowType ( 1 ) ;
			else if ( lParam == 3 )
				m_DlgMain.m_DlgXp.SetLeaderFar ( false ) ;
			else if ( lParam == 4 )
				m_DlgMain.m_DlgXp.SetLeaderFar ( true ) ;
			else
				m_DlgMain.m_DlgGroup.SetShowType ( 0 ) ;
			break ;
		case ::CMD_NORMAL + 190:
			m_DlgMain.SetData14777C ( 0 ) ;
			m_DlgDelay.EnableWindow ( false ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130005 ) ) ;
			if ( g_objHero.TestStatus ( USERSTATUS_CANNOTMOVE ) )
				g_objHero.ClrStatus ( USERSTATUS_CANNOTMOVE ) ;
			CMyShellDlg::OnMyMessage ( 130, 0 ) ;
			break ;
		case ::CMD_NORMAL + 193:
			m_DlgMain.OpenSpecialRepair ( 1, g_objHero.GetData1C60 () ) ;
			break ;
		case ::CMD_NORMAL + 194:
			m_DlgRoleCreate.ReInit () ;
			if ( m_DlgRoleCreate.m_pDlgRoleRegist )
				m_DlgRoleCreate.m_pDlgRoleRegist->ShowWindow ( SW_HIDE ) ;
			m_DlgRoleCreate.SetFocus () ;
			break ;
		case ::CMD_NORMAL + 196:
			m_DlgConfirm.SetConfirmDlg ( 44, NULL, 0 ) ;
			break ;
		case ::CMD_NORMAL + 197:
			m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( lParam ), 0 ) ;
			break ;
		case ::CMD_NORMAL + 198:
			m_DlgMain.OpenMarketRepair ( 1, g_objHero.GetData1C60 () ) ;
			break ;
		case ::CMD_NORMAL + 199:
			m_DlgMain.OpenMonsterMorph ( lParam, 0 ) ;
			break ;
		case ::CMD_NORMAL + 200:
			{
				BOOL bData214194 = m_DlgMain.m_DlgTrusteeMorph.m_bWaitResult ;
				if ( bData214194 )
				{
					m_DlgMain.OpenMorphResult482 ( lParam ) ;
				}
				else
					m_DlgMain.OpenMorphResult ( m_DlgMain.m_DlgMonsterMorph.m_idMain, lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 202:
			if ( ( ( DWORD )lParam >> 16 ) == 1 )
				m_DlgMain.OpenExpBall ( lParam & 0xFFFF, 1 ) ;
			else
				m_DlgMain.OpenExpBall ( lParam, 0 ) ;
			break ;
		case ::CMD_NORMAL + 203:
			if ( lParam == 1 )
			{
				if ( !m_DlgMain.m_DlgExpBall.m_nMode )
				{
					if ( g_objHero.m_wData523C > 0 )
					{
						if ( g_objHero.GetExp () > 0 )
							g_objHero.m_i64ExpCap = 0 ;
						else
							g_objHero.m_i64ExpCap = g_objHero.GetExp () ;
					}
					else if ( m_DlgMain.m_DlgExpBall.m_i64Exp < g_objHero.GetExp () )
						g_objHero.m_i64ExpCap = m_DlgMain.m_DlgExpBall.m_i64Exp ;
					else
						g_objHero.m_i64ExpCap = g_objHero.GetExp () ;
					if ( !g_objHero.m_objEffect.TestEffect ( "EExpball" ) )
						g_objHero.m_objEffect.Add ( "EExpball", 0, 0, 0, 0 ) ;
					__int64 i64Exp = ( ( __int64 )g_objHero.m_dwData5194 << 32 ) | g_objHero.m_dwData5190 ;
					g_objHero.SetExp ( i64Exp ) ;
					if ( g_objHero.m_i64ExpCap != 0 )
						g_objHero.m_nExpPercent = ( int )( ( i64Exp - g_objHero.GetExpCapped () ) / 100 ) ;
					g_objHero.m_ucTeamExpFlags &= ~4 ;
					g_objHero.m_dwData5190 = 0 ;
					g_objHero.m_dwData5194 = 0 ;
					break ;
				}
				if ( m_DlgMain.m_DlgExpBall.m_nMode == 1 )
				{
					CPlayer* pRole = g_objHero.GetPetRole ( g_objHero.m_dwData6230 ) ;
					if ( pRole && !pRole->m_objEffect.TestEffect ( "EExpball" ) )
						pRole->m_objEffect.Add ( "EExpball", 0, 0, pRole->GetLook (), 0 ) ;
				}
				g_objHero.m_ucTeamExpFlags &= ~4 ;
			}
			else if ( lParam == 0 )
				m_DlgMain.m_DlgExpBall.SetExpResult () ;
			else if ( lParam == 2 )
				m_DlgMain.m_DlgExpBall.SetTimes () ;
			break ;
		case ::CMD_NORMAL + 205:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				CMyShellDlg::SetCmd ( CMD_USEITEMTO ) ;
				m_IconRealID = pItem->GetID () ;
				m_dwData17BC18 = 1 ;
			}
			break ;
		case ::CMD_NORMAL + 204:
			if ( lParam == 1 )
			{
				m_IconRealID = g_objHero.m_dwData524C ;
				m_dwData17BC1C = 1 ;
				CMyShellDlg::SetCmd ( CMD_USEITEMTO ) ;
			}
			else if ( lParam == 2 )
			{
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID ( g_objHero.m_dwData5248 ) ;
				if ( pInfo )
				{
					m_dwData17BC1C = 2 ;
					m_DlgConfirm.SetConfirmDlg ( 48, pInfo->szName, 0 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 207:
			if ( lParam == 1 )
				m_DlgMain.m_DlgMonsterHeads.AddEffect ( "talentsucceed1", g_objHero.GetIdData1D90 () ) ;
			else
				m_DlgMain.m_DlgMonsterHeads.AddEffect ( "talentfail1", g_objHero.GetIdData1D90 () ) ;
			break ;
		case ::CMD_NORMAL + 206:
			if ( lParam == 1 )
				m_DlgMain.OpenMonsterExpCrystal () ;
			else if ( lParam == 2 )
			{
				if ( ( int )g_objHero.m_dwData5250 >= 2 )
				{
					CPet* pPet = ( CPet* )g_objHero.GetPetRole ( g_objHero.m_dwData5258 ) ;
					if ( pPet )
					{
						CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
						if ( !pItem )
						{
							g_objHero.m_dwData5258 = 0 ;
							break ;
						}
						char szMsg[256] ;
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140867 ), pItem->GetMonsterName () ) ;
						g_objGameMsg.AddMsg ( szMsg ) ;
					}
					g_objHero.m_dwData5258 = 0 ;
				}
				else
				{
					CPet* pPet = ( CPet* )g_objHero.GetPetRole ( g_objHero.m_dwData5258 ) ;
					if ( !pPet )
						break ;
					CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
					if ( !pItem )
						break ;
					if ( ( DWORD )( pItem->GetAmountLimit () + g_objHero.m_wData523C ) > g_objHero.GetLev () + 9 )
					{
						char szMsg[256] ;
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140872 ), pItem->GetMonsterName () ) ;
						m_DlgConfirm.SetConfirmDlg ( 52, szMsg, 3 ) ;
					}
					else
						g_objHero.SendItemAction36 ( 2, g_objHero.m_dwData5254, pPet->GetID () ) ;
				}
			}
			else if ( lParam == 3 )
			{
				CPlayer* pRole = g_objHero.GetPetRole ( g_objHero.m_dwData5258 ) ;
				if ( pRole )
				{
					int nIndex = RandBetween ( 0, 3 ) ;
					pRole->Say ( GameDataSetQuery()->GetStr ( 140860 + nIndex ) , 6000, 1.0f ) ;
				}
				g_objHero.m_dwData5258 = 0 ;
			}
			break ;
		case ::CMD_NORMAL + 210:
			m_DlgMain.m_DlgMonsterMorph.SetView () ;
			break ;
		case ::CMD_NORMAL + 211:
			if ( lParam == 1 )
				m_nData17BD04 = 0 ;
			else if ( lParam == 2 )
				m_nData17BD04++ ;
			else if ( lParam == 3 )
			{
				CMsgAction msg ;
				CMyPos posHero ;
				g_objHero.GetPos ( posHero ) ;
				if ( msg.Create ( g_objHero.GetID (), posHero.x, posHero.y, g_objHero.GetDir (), actionStampParity, m_nData17BD04 ) )
					msg.Send () ;
				m_nData17BD04-- ;
				if ( m_nData17BD04 < 0 )
					m_nData17BD04 = 0 ;
			}
			break ;
		case ::CMD_NORMAL + 214:
			if ( lParam == 0 )
				m_DlgCultivate.SetTime ( g_objHero.m_dwTableParam[0] ) ;
			else if ( lParam == 1 )
				m_DlgMain.m_DlgOfflineExercise.SetExpResult ( m_DlgMain.m_DlgOfflineExercise.GetExeTime () ) ;
			else if ( lParam == 3 )
			{
				g_objHero.m_ucData6394 = 0 ;
				if ( g_objGameMap.IsHeroEffectMap () )
					m_DlgMain.OpenOfflineExercise ( g_objHero.m_dwTableParam[0], g_objHero.m_dwTableParam[1], g_objHero.GetData11D8 () == 1 ) ;
			}
			else if ( lParam == 4 )
			{
				m_DlgConfirm.SetConfirmDlg ( 57, GameDataSetQuery()->GetStr ( 141127 ), 0 ) ;
				m_bExit = false ;
			}
			else if ( lParam == 5 )
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x81, g_objHero.m_dwData5280 ) ;
			else if ( lParam == 6 )
			{
				::PostCmd ( ::CMD_NORMAL + 627, g_objHero.m_dwData5280 ) ;
				m_bExit = false ;
			}
			break ;
		case ::CMD_NORMAL + 218:
			if ( lParam == 0 || lParam == 1 || lParam == 2 )
				m_DlgMain.OpenMonsterMorph ( 7, lParam ) ;
			break ;
		case ::CMD_NORMAL + 224:
			if ( lParam == 0 )
			{
				GameMapFileInfo* pInfo = GetGameMapFile ( g_objHero.m_dwData52BC ) ;
				if ( !pInfo )
					break ;
				CEnemy* pEnemy = g_objHero.GetEnemy ( g_objHero.m_dwData52B8 ) ;
				if ( !pEnemy )
					break ;
				char szMsg[255] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141426 ), pEnemy->GetName (), pInfo->strName.c_str (), g_objHero.m_dwData52C0, g_objHero.m_dwData52C4 ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
			break ;
		case ::CMD_NORMAL + 227:
			if ( lParam < 9998 )
			{
				m_DlgMain.m_DlgPigeonQueue.SetHaveList ( true ) ;
				m_DlgMain.m_DlgPigeonQueue.SetPage ( ( WORD )lParam ) ;
				break ;
			}
			if ( lParam == 9999 && !g_objHero.QueryNobility ()->GetDataD8 () )
			{
				CMyPos posQuery = g_objGameMsg.GetQueryPos ( 0 ) ;
				m_EffectExItemPos.x = posQuery.x ;
				m_EffectExItemPos.y = posQuery.y ;
				m_EffectExItem.Clear () ;
				m_EffectExItem.Add ( "Pigeon", 0, 0, 0, 0 ) ;
				CMyShellDlg::PlaySoundEvent ( 10342 ) ;
			}
			if ( m_DlgMain.m_DlgPigeonQueue.m_bShow )
			{
				switch ( m_DlgMain.m_DlgPigeonQueue.GetState () )
				{
				case 1:
					g_objHero.SendAction25E2 ( m_DlgMain.m_DlgPigeonQueue.GetPage () ) ;
					break ;
				case 2:
					g_objHero.SendAction25E3 ( m_DlgMain.m_DlgPigeonQueue.GetPage () ) ;
					break ;
				case 3:
					g_objHero.ShowHornPage ( m_DlgMain.m_DlgPigeonQueue.GetPage (), FALSE ) ;
					break ;
				case 4:
					g_objHero.ShowHornPage ( m_DlgMain.m_DlgPigeonQueue.GetPage (), TRUE ) ;
					break ;
				case 7:
					g_objHero.SendAction25E2 ( m_DlgMain.m_DlgPigeonQueue.GetPage () ) ;
					g_objHero.ShowHornPage ( m_DlgMain.m_DlgPigeonQueue.GetPage (), FALSE ) ;
					break ;
				default:
					break ;
				}
			}
			break ;
		case ::CMD_NORMAL + 410:
			m_DlgMain.OpenDlg468 () ;
			break ;
		case ::CMD_NORMAL + 408:
			m_DlgMain.OpenDlg467 () ;
			break ;
		case ::CMD_NORMAL + 411:
			m_DlgMain.OpenDlg469 ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 413:
			m_DlgMain.m_DlgEudPurchaseList.SetPage ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 414:
			m_BtnData399568.EnableWindow ( lParam != 0 ) ;
			break ;
		case ::CMD_NORMAL + 409:
			m_DlgMain.m_DlgEudSell.SetMode ( ( BYTE ) lParam ) ;
			break ;
		case ::CMD_NORMAL + 422:
			m_DlgMain.m_DlgTotemRegister.SetMode ( ( BYTE ) lParam ) ;
			break ;
		case ::CMD_NORMAL + 247:
			m_DlgMain.m_DlgPigeonQueue2.SetHaveList ( true ) ;
			m_DlgMain.m_DlgPigeonQueue2.SetPage ( ( WORD )lParam ) ;
			break ;
		case ::CMD_NORMAL + 248:
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x107, 0 ) ;
			m_DlgMain.m_DlgPigeonQueue3.SetHaveList ( true ) ;
			m_DlgMain.m_DlgPigeonQueue3.SetPage ( ( WORD )lParam ) ;
			break ;
		case ::CMD_NORMAL + 226:
		case ::CMD_NORMAL + 406:
			if ( lParam == 0 )
			{
				m_DlgMain.OpenSellToken () ;
				m_DlgMain.m_DlgSellToken.SetMode ( wParam == ::CMD_NORMAL + 406 ) ;
			}
			else if ( lParam == 1 )
				m_DlgMain.m_DlgSellToken.SetCheckResult () ;
			break ;
		case ::CMD_NORMAL + 230:
			CMyShellDlg::OnMyMessage ( 14, lParam ) ;
			break ;
		case ::CMD_NORMAL + 231:
			{
				unsigned __int64 i64Income = 0 ;
				unsigned __int64 i64Deposit = 0 ;
				g_objHero.GetData5320 ( ( DWORD* )&i64Income, ( DWORD* )&i64Deposit ) ;
				m_DlgMain.m_DlgInvest.SetInfo ( i64Income, i64Deposit ) ;
			}
			break ;
		case ::CMD_NORMAL + 232:
			if ( m_DlgMain.m_DlgNpcBooth.IsWindowEnabled () )
				m_DlgMain.m_DlgNpcBooth.OpenSignBooth () ;
			else if ( m_DlgMain.m_DlgMpcBooth.IsWindowEnabled () )
				m_DlgMain.m_DlgMpcBooth.OpenSignBooth () ;
			else
				::PostCmd ( CMD_ACTION_OPENBOOTHFLAG, 1 ) ;
			break ;
		case ::CMD_NORMAL + 233:
		case ::CMD_NORMAL + 250:
			{
				g_objHero.m_objEffect.Add ( "flower2", 0, 0, 0, 0 ) ;
				if ( wParam == ::CMD_NORMAL + 233 )
					g_objHero.m_objEffect.Add ( "flower3", 0, 0, 0, 0 ) ;
				char szName[255] = "" ;
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam, false ) ;
				if ( pPlayer )
					strcpy ( szName, pPlayer->GetName () ) ;
				if ( wParam == ::CMD_NORMAL + 233 )
					m_DlgCourtship.SetInfo ( szName, 0, NULL ) ;
				else if ( wParam == ::CMD_NORMAL + 250 )
					m_DlgCourtship.SetInfo ( szName, 1, g_objHero.m_szData533C ) ;
			}
			break ;
		case ::CMD_NORMAL + 235:
			m_DlgMain.OpenGetAward () ;
			break ;
		case ::CMD_NORMAL + 236:
			{
				char szText[256] = { 0 } ;
				g_objHero.GetRankText ( lParam, szText ) ;
				m_DlgConfirm.SetConfirmDlg ( 999999, szText, lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 234:
			if ( lParam )
				m_BtnDropGoods.EnableWindow ( true ) ;
			else
				m_BtnDropGoods.EnableWindow ( false ) ;
			break ;
		case ::CMD_NORMAL + 237:
			m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10004, lParam, 0 ) ;
			break ;
		case ::CMD_NORMAL + 238:
			if ( g_objHero.GetProfession () != 20 )
				break ;
			if ( lParam == 10 )
			{
				int nX, nY ;
				if ( m_DlgMain.m_DlgMonsterHeads.GetCallGuidePos ( &nX, &nY ) )
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10001, MAKELONG ( nX, nY ), 0 ) ;
				else
				{
					POINT pt = { 242, 95 } ;
					::ClientToScreen ( m_hWnd, &pt ) ;
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10001, MAKELONG ( pt.x, pt.y ), 5 ) ;
				}
			}
			else if ( lParam == 15 )
			{
				int nX, nY ;
				if ( m_DlgMain.m_DlgMonsterHeads.GetNextGuidePos ( &nX, &nY ) )
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10002, MAKELONG ( nX, nY ), 0 ) ;
				else
				{
					POINT pt = { 242, 95 } ;
					::ClientToScreen ( m_hWnd, &pt ) ;
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10002, MAKELONG ( pt.x, pt.y ), 5 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 239:
			m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10003, lParam, 0 ) ;
			break ;
		case ::CMD_NORMAL + 240:
			if ( g_objHero.GetLev () <= 20
				&& g_objHero.GetPackage2ItemAmount () < 3 )
			{
				if ( !m_DlgMain.m_DlgMonster.m_bShow )
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10005, 0, 0 ) ;
				else
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10006, 0, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 246:
			if ( lParam )
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10006, 0, 0 ) ;
			else
				m_DlgMain.m_TyroHelpMgr.HideTyroHelp ( 10006 ) ;
			break ;
		case ::CMD_NORMAL + 241:
			{
				int nX, nY ;
				if ( m_DlgMain.m_DlgMonsterHeads.GetHeadPos ( &nX, &nY, lParam ) )
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10007, MAKELONG ( nX, nY ), 0 ) ;
				else
				{
					POINT pt = { 242, 95 } ;
					::ClientToScreen ( m_hWnd, &pt ) ;
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10007, MAKELONG ( pt.x, pt.y ), 5 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 242:
			{
				int nX, nY ;
				if ( m_DlgMain.m_DlgMonsterHeads.GetHeadPos ( &nX, &nY, lParam ) )
					m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10008, MAKELONG ( nX, nY ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 243:
			m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10009, 0, 0 ) ;
			break ;
		case ::CMD_NORMAL + 244:
			switch ( lParam )
			{
			case 5:
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10010, 0, 5 ) ;
				break ;
			case 10:
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10011, 0, 5 ) ;
				break ;
			case 14:
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10012, 0, 5 ) ;
				break ;
			case 18:
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10013, 0, 5 ) ;
				break ;
			default:
				break ;
			}
			break ;
		case ::CMD_NORMAL + 245:
			if ( g_objHero.GetProfession () == 10 )
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10016, 0, 0 ) ;
			else if ( g_objHero.GetProfession () == 20 )
				m_DlgMain.m_TyroHelpMgr.AddTyroHelp ( 10015, 0, 0 ) ;
			break ;
		case ::CMD_NORMAL + 249:
			{
				const char* pszName = g_objHero.GetString53DC ( lParam - 1 ) ;
				m_DlgMain.m_DlgBillboardList.SetAdInfo ( pszName, g_objHero.GetString540C ( lParam - 1 ), lParam ) ;
				m_DlgMain.m_DlgPigeonQueue3.Refresh () ; m_DlgMain.m_DlgPigeonQueue2.Refresh () ;
			}
			break ;
		case ::CMD_NORMAL + 405:
			if ( m_DlgMain.m_DlgFamilyNotice.m_bShow ) m_DlgMain.m_DlgFamilyNotice.SetMode ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 253:
			CMyShellDlg::SetDecideInfo ( 6, NULL, 0, 0 ) ;
			break ;
		case ::CMD_NORMAL + 436:
			if ( m_DlgMain.m_DlgMonster.m_bShow && !m_DlgMain.m_DlgMonster.m_btMode )
			{
				m_DlgMain.m_DlgMonster.ShowClockFresh ( lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 437:
			if ( m_DlgMain.m_DlgHatchBatch.m_bShow ) m_DlgMain.m_DlgHatchBatch.OnHatchResult ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 438:
			m_DlgMain.m_DlgHatchBatch.SetDrag ( lParam, 1 ) ; m_DlgMain.m_DlgHatchBatch.SetMain ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 440:
			m_DlgMain.m_DlgMpcBooth.UpdateRemoteBtn () ;
			break ;
		case ::CMD_NORMAL + 441:
			if ( !m_DlgBoothAdvertise.m_bShow ) m_DlgBoothAdvertise.EnableWindow ( true ) ;
			m_DlgBoothAdvertise.SetMode ( 1, lParam ) ;
			break ;
		case ::CMD_NORMAL + 442:
			if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) m_DlgMain.m_DlgBoothAdBar.ShowBoothName () ;
			break ;
		case ::CMD_NORMAL + 254:
			m_BtnCapitulate.EnableWindow ( true ) ;
			break ;
		case ::CMD_NORMAL + 255:
		case ::CMD_NORMAL + 256:
			m_BtnCapitulate.EnableWindow ( false ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142253 ) ) ;
			break ;
		case ::CMD_NORMAL + 600:
			{ int nType = ChaterInfoMgrQuery ()->GetCurType () ; const char* pszName = ChaterInfoMgrQuery ()->GetCurName () ; if ( pszName ) { DWORD dwLook = ChaterInfoMgrQuery ()->GetLook ( pszName, nType ) ;
			g_objChatNotifyBar.AddNotice ( pszName, dwLook, nType, 0 ) ; } }
			break ;
		case ::CMD_NORMAL + 320:
			if ( m_DlgMain.m_DlgQuery.m_btCurChildDlgID == 2 && m_DlgMain.m_DlgQuery.m_DlgSkill.GetCurTab () == 3 )
				m_DlgMain.m_DlgQuery.m_DlgSkill.SetLifeSkill () ;
			break ;
		case ::CMD_NORMAL + 312:
			CMyShellDlg::PlayItemSound ( 5, lParam, true ) ;
		case ::CMD_NORMAL + 311:
			CMyShellDlg::PlayItemSound ( 5, lParam, false ) ;
			{
				if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
				{
					FeatureHubQuery ()->UpdateEntry2C4 () ;
					m_DlgMain.m_DlgItemLockTip.RefreshUnlock () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 313:
			CMyShellDlg::PlayItemSound ( 4, lParam, false ) ;
			break ;
		case ::CMD_NORMAL + 314:
			CMyShellDlg::PlayItemSound ( 4, lParam, true ) ;
			break ;
		case ::CMD_NORMAL + 315:
			CMyShellDlg::PlaySoundEvent ( 10000 ) ;
			break ;
		case ::CMD_NORMAL + 323:
			m_DlgMain.m_DlgExpBall.SetSpecialBall ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 324:
			m_DlgMain.m_DlgExpBall.DropBall ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 602:
			if ( m_DlgMain.m_DlgEudBook.m_bShow && lParam ) m_DlgMain.m_DlgEudBook.UpdateItem ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 601:
			m_DlgConfirm.SetConfirmDlg ( 100 ) ;
			break ;
		case ::CMD_NORMAL + 407:
			{
				PetCoolDownPost* pPost = ( PetCoolDownPost* )lParam ;
				if ( pPost )
				{
					m_DlgMain.ShowTalentCoolDown ( pPost->idPet, pPost->dwKey ) ;
					m_DlgMain.m_DlgMonsterTalent.OnTalentCoolDown ( pPost->idPet, pPost->dwKey ) ;
				}
				delete pPost ;
			}
			break ;
		case ::CMD_NORMAL + 603:
			{
				BYTE btXp = m_DlgMain.m_DlgXp.m_btBoothType ;
				if ( btXp || m_DlgMain.m_DlgTrade.m_bShow )
					break ;
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 142412 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 118, szMsg ) ;
			}
			break ;
		case ::CMD_NORMAL + 604:
			{
				IPkGame* pPkGame = g_objHero.QueryPkGame () ;
				int nField = 0 ;
				DWORD dwKill = 0 ;
				__int64 i64Exp = 0 ;
				pPkGame->GetResult ( &nField, &dwKill, &i64Exp ) ;
				pPkGame->Reset () ;
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 142414 ), nField, dwKill, i64Exp ) ;
				m_DlgConfirm.SetConfirmDlg ( 117, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 605:
			if ( !g_objGameMap.IsMapTypeFlag8000000 () )
			{
				CStatusTip* pTip = HeroStatusTipsQuery ()->GetTip ( 0x4000 ) ;
				if ( pTip )
					pTip->AddEffect ( "harm" ) ;
			}
			break ;
		case ::CMD_NORMAL + 606:
			g_objHero.QueryItem6288Count () ;
			m_ImgData3993CC.EnableWindow ( (BOOL)lParam ) ;
			break ;
		case ::CMD_NORMAL + 607:
			if ( lParam == 1 )
				g_objHero.QueryAutoRun ()->Go () ;
			else if ( lParam == 2 )
			{
				m_DlgMain.m_DlgHead.ClearEffect ( "autorun_wait" ) ;
				m_DlgMain.m_DlgHead.ClearEffect ( "autorun" ) ;
			}
			else if ( lParam == 3 || lParam == 4 )
			{
				if ( lParam == 3 )
					m_DlgMain.m_DlgHead.AddEffect ( "autorun_end", false, false ) ;
				CastleManagerQuery ()->PostPairs ( 6 ) ;
			}
			break ;
		case ::CMD_NORMAL + 610:
			{
				char szMsg[255] = "" ;
				SynMemberInfo* pMember = g_objHero.FindSynMember ( g_objHero.GetData1834 () ) ;
				if ( !pMember )
					break ;
				UCHAR ucType = g_objHero.GetDataEBC () ;
				if ( g_objHero.IsSynRank602 ( ( USHORT )lParam ) )
				{
					const char* pszRank = CPlayer::GetRankName ( 603, ucType ) ;
					if ( pszRank )
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160546 ), pMember->szName, pszRank ) ;
				}
				else
				{
					const char* pszRank = CPlayer::GetRankName ( ( USHORT )lParam, ucType ) ;
					if ( pszRank )
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143156 ), pMember->szName, pszRank ) ;
				}
				if ( g_objHero.IsSynRank602 ( ( USHORT )lParam ) )
					m_DlgConfirm.SetConfirmDlg ( 526, szMsg, 0 ) ;
				else
					m_DlgConfirm.SetConfirmDlg ( 300, szMsg, ( USHORT )lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 611:
			{
				char* pszData = g_objHero.GetDataED4 () ;
				if ( !pszData )
					break ;
				char szMsg[255] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143167 ), pszData, pszData ) ;
				m_DlgConfirm.SetConfirmDlg ( 301, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 612:
			{
				char szMsg[255] = "" ;
				const char* pszData = g_objHero.GetData1844 () ;
				USHORT usRank = g_objHero.GetData1840 () ;
				UCHAR ucType = g_objHero.GetDataEBC () ;
				const char* pszRank = CPlayer::GetRankName ( usRank, ucType ) ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143162 ), pszData, pszRank ? pszRank : "unknow" ) ;
				m_DlgConfirm.SetConfirmDlg ( 303, szMsg, usRank ) ;
			}
			break ;
		case ::CMD_NORMAL + 613:
			{
				if ( m_DlgMain.m_DlgCorpsMemberList.m_bShow ) m_DlgMain.m_DlgCorpsMemberList.ShowMemberList ( 0 ) ;
				if ( m_DlgMain.m_DlgSynColonel.m_bShow ) m_DlgMain.m_DlgSynColonel.Refresh () ;
				if ( m_DlgMain.m_DlgSynAppoint.m_bShow )
					g_objHero.QuerySynRankAmount () ;
				BOOL bShow522 = m_DlgMain.m_DlgSynName.m_bShow ;
				if ( bShow522 )
				{
					DWORD dwPage = FeatureHubQuery ()->GetData1EC () ;
					if ( dwPage != 603 )
					{
						FeatureHubQuery ()->QueryEntry1BC ( ( USHORT )dwPage ) ;
						m_DlgMain.m_DlgSynName.SetRank ( ( USHORT )dwPage ) ;
					}
				}
			}
			break ;
		case ::CMD_NORMAL + 615:
			{
				int nType604 = m_DlgMain.m_DlgContribute.GetType () ;
				if ( !m_DlgMain.m_DlgOfferTaxis.IsWindowEnabled () )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.CloseCurDlg ( 2 ) ;
					m_DlgMain.m_uCurMDlgID = 149 ;
					m_DlgMain.m_uCurRDlgID = 149 ;
					m_DlgMain.m_DlgOfferTaxis.EnableWindow ( true ) ;
					m_DlgMain.m_DlgOfferTaxis.ShowTopList ( nType604, 0 ) ;
				}
				else
				{
					m_DlgMain.m_DlgOfferTaxis.ShowTopList ( m_DlgMain.m_DlgContribute.GetType (), 0 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 616:
			m_DlgMain.m_DlgEudCheckIn.ShowRows () ;
			break ;
		case ::CMD_NORMAL + 618:
			m_DlgMain.OpenDlg501 ( 1, lParam ) ;
			break ;
		case ::CMD_NORMAL + 617:
			m_DlgMain.OpenDlg501 ( 0, lParam ) ;
			break ;
		case ::CMD_NORMAL + 623:
			{
				if ( !m_DlgFamilyWarPrompt.m_bShow )
				{
					g_objHero.Ping ( true ) ;
					if ( m_DlgConfirm.IsWindowEnabled () )
						m_DlgConfirm.EnableWindow ( false ) ;
					m_DlgFamilyWarPrompt.Popup () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 624:
			if ( m_DlgFamilyWarPrompt.m_bShow ) m_DlgFamilyWarPrompt.EnableWindow ( false ) ;
			break ;
		case ::CMD_NORMAL + 619:
			switch ( lParam )
			{
			case 0:
				m_DlgPwdCardActivate.EnableWindow ( true ) ; m_DlgPwdCardActivate.Reset ( 0 ) ;
				break ;
			case 1:
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143255 ) ) ;
				if ( m_DlgPwdCardActivate.m_bShow )
					m_DlgPwdCardActivate.Reset ( 0 ) ;
				break ;
			case 2:
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143256 ) ) ;
				if ( m_DlgCodeEnter.m_bShow ) { m_DlgCodeEnter.ResetCode () ; g_objHero.SendName53 ( m_DlgCodeEnter.GetType () ) ; }
				break ;
			case 3:
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143254 ) ) ;
				m_DlgCodeEnter.EnableWindow ( false ) ;
				break ;
			case 4:
				m_DlgPwdCardActivate.EnableWindow ( false ) ;
				break ;
			}
			break ;
		case ::CMD_NORMAL + 620:
			if ( lParam == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143256 ) ) ;
				if ( !m_DlgCodeEnter.m_bShow )
					break ;
				m_DlgCodeEnter.ResetCode () ;
				g_objHero.SendName53 ( 1 ) ;
			}
			else if ( lParam > 0 && lParam <= 2 )
			{
				::PostCmd ( 0x4AD, 143257 ) ;
				m_DlgCodeEnter.EnableWindow ( false ) ;
			}
			else if ( lParam == 3 )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161604 ) ) ;
			break ;
		case ::CMD_NORMAL + 621:
			m_DlgCodeEnter.Open ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 622:
			if ( lParam == 0 )
			{
				m_DlgCodeEnter.EnableWindow ( false ) ;
				m_DlgConfirm.SetConfirmDlg ( 309, GameDataSetQuery()->GetStr ( 143250 ), 0 ) ;
			}
			else if ( lParam == 1 )
			{
				g_uStatus = _STATUS_LOGIN ;
				m_DlgCodeEnter.EnableWindow ( false ) ;
			}
			else if ( lParam == 2 )
			{
				m_DlgCodeEnter.EnableWindow ( false ) ;
				if ( g_uStatus == _STATUS_LOGIN )
					g_uStatus = _STATUS_REGISTER ;
				m_DlgConfirm.SetConfirmDlg ( 309, GameDataSetQuery()->GetStr ( 143251 ), 1 ) ;
			}
			break ;
		case ::CMD_NORMAL + 626:
			if ( m_DlgMain.m_DlgBidAuction.m_bShow )
				m_DlgMain.m_DlgBidAuction.SetDepositMoney () ;
			break ;
		case ::CMD_NORMAL + 628:
			{
				char szMsg[255] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143300 ), ( ( CItem* )lParam )->GetName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 312, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 629:
			if ( g_objHero.GetHeroTradeItemAmount () > 0 || g_objHero.GetPlayerTradeItemAmount () > 0 )
				m_DlgConfirm.SetConfirmDlg ( 312, GameDataSetQuery()->GetStr ( 143304 ), 0 ) ;
			else
				m_DlgConfirm.SetConfirmDlg ( 312, GameDataSetQuery()->GetStr ( 143306 ), 0 ) ;
			m_DlgMain.m_DlgTrade.ResetMpcAgree () ;
			break ;
		case ::CMD_NORMAL + 630:
			m_DlgMain.m_DlgBoothReckon.Refresh () ;
			break ;
		case ::CMD_NORMAL + 631:
			{
				const char* pszData = g_objHero.m_strData63D8.c_str () ;
				if ( strlen ( pszData ) == 0 )
					break ;
				ChaterInfoMgrQuery ()->CloseChatDlg ( pszData, 0 ) ;
				m_DlgConfirm.SetConfirmDlg ( 316, GameDataSetQuery()->GetStr ( 143400 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 632:
			m_DlgMain.OpenRolePotency ( 1, 0 ) ;
			break ;
		case ::CMD_NORMAL + 633:
			m_DlgMain.OpenDlg465 ( 1, 0 ) ;
			break ;
		case ::CMD_NORMAL + 634:
			FeatureHubQuery ()->UpdateEudemonItem ( lParam, FeatureHubQuery ()->GetData204 () ) ;
			if ( lParam == 0 )
			{
				m_DlgMain.OpenDlg601 ( 1 ) ;
				m_DlgMain.m_DlgPetHuanSheng.EnableDrop () ;
			}
			else if ( lParam == 1 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 143455 ) ;
				m_DlgMain.m_DlgPetHuanSheng.EnableWindow ( false ) ;
				m_DlgMain.m_DlgPetHuanSheng.EnableDrop () ;
			}
			else
			{
				if ( lParam == 2 )
					::PostCmd ( ::CMD_NORMAL + 197, 143466 ) ;
				m_DlgMain.m_DlgPetHuanSheng.EnableDrop () ;
			}
			break ;
		case ::CMD_NORMAL + 635:
			m_DlgMain.OpenDlg601 ( 0 ) ;
			m_DlgMain.m_DlgPetHuanSheng.SetPet ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 637:
			m_DlgConfirm.SetConfirmDlg ( 317, GameDataSetQuery()->GetStr ( lParam ), 0 ) ;
			break ;
		case ::CMD_NORMAL + 636:
			m_DlgMain.m_DlgBoothReckon.RefreshCount () ;
			break ;
		case ::CMD_NORMAL + 465:
			if ( lParam == 1 )
				m_DlgConfirm.SetConfirmDlg ( 447, GameDataSetQuery()->GetStr ( 127364 ), 0 ) ;
			else if ( lParam == 2 || lParam == 3 )
			{
				if ( lParam == 2 )
					m_DlgConfirm.SetConfirmDlg ( 449, GameDataSetQuery()->GetStr ( 127361 ), 0 ) ;
				else
					m_DlgConfirm.SetConfirmDlg ( 449, GameDataSetQuery()->GetStr ( 127362 ), 0 ) ;
				::PostCmd ( ::CMD_NORMAL + 426, 1 ) ;
			}
			break ;
		case ::CMD_NORMAL + 466:
			m_pDlgMindCompete->ShowGift ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 643:
			FeatureHubQuery ()->CheckRegion () ;
			break ;
		case ::CMD_NORMAL + 800:
			m_DlgMain.m_DlgPigeonQueue2.Refresh () ; m_DlgMain.m_DlgPigeonQueue3.Refresh () ;
			break ;
		case ::CMD_NORMAL + 801:
			g_objHero.QueryPotencyShare ()->Reset () ;
			break ;
		case ::CMD_NORMAL + 802:
			m_DlgMain.OpenDlg483 ( g_objHero.GetData1C60 (), 90 ) ;
			break ;
		case ::CMD_NORMAL + 803:
			m_DlgMain.m_uCurLDlgID = 144 ;
			m_DlgMain.m_DlgTrusteeMorph.EnableWindow ( true ) ; m_DlgMain.m_DlgTrusteeMorph.Refresh () ;
			break ;
		case ::CMD_NORMAL + 804:
			{
				BOOL bEnabled484 = m_DlgMain.m_DlgEudemonRank.IsWindowEnabled () ;
				if ( !bEnabled484 )
				{
					m_DlgMain.CloseCurDlg ( 0 ) ;
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 145 ;
					m_DlgMain.m_uCurLDlgID = 145 ;
					m_DlgMain.m_DlgEudemonRank.EnableWindow ( true ) ;
					m_DlgMain.m_DlgEudemonRank.SetPageAmount ( g_objHero.m_dwData6308 ) ;
				}
				m_DlgMain.m_DlgEudemonRank.Refresh () ;
			}
			break ;
		case ::CMD_NORMAL + 805:
			if ( m_DlgMain.m_DlgPetAnima.m_bShow ) m_DlgMain.m_DlgPetAnima.Refresh () ;
			break ;
		case ::CMD_NORMAL + 806:
		case ::CMD_NORMAL + 807:
		case ::CMD_NORMAL + 808:
		case ::CMD_NORMAL + 809:
			if ( m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ) m_DlgMain.m_DlgCorpsDiplomacy.SetMode ( 0 ) ;
			break ;
		case ::CMD_NORMAL + 826:
			{
				char szMsg[256] = "" ;
				UCHAR ucType = g_objHero.GetDataEBC () ;
				USHORT usRank = g_objHero.GetData1840 () ;
				const char* pszRank = CPlayer::GetRankName ( usRank, ucType ) ;
				const char* pszData = g_objHero.GetData1844 () ;
				if ( !pszData || !pszRank )
					break ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143162 ), pszData, pszRank ) ;
				m_DlgConfirm.SetConfirmDlg ( 527, szMsg, g_objHero.GetData1840 () ) ;
			}
			break ;
		case ::CMD_NORMAL + 810:
			if ( m_DlgMain.m_DlgCastleScene.m_bShow && m_DlgMain.m_DlgContribute.m_bShow ) m_DlgMain.m_DlgContribute.SetMode ( m_DlgMain.m_DlgContribute.GetMode () ) ;
			break ;
		case ::CMD_NORMAL + 812:
			{
				int nMode612 = m_DlgMain.m_DlgCorpsMemberList.GetMode () ;
				if ( nMode612 == 1 )
				{
					m_DlgMain.m_DlgCorpsMemberList.ShowMemberState () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 811:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				char szMsg[256] = "" ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 160312 ), pItem->GetMonsterName () ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 813:
			g_objHero.SetData1C60 ( g_objHero.GetData1C60 (), 1 ) ;
			m_DlgMain.OpenMonsterDepot ( g_objHero.GetData1C60 (), 1 ) ;
			m_DlgMain.m_DlgMonsterStorage.SetOpenMode ( 1 ) ;
			break ;
		case ::CMD_NORMAL + 814:
			{
				const char* psz464 = m_DlgMain.m_DlgEudBook.GetPlantText () ;
				if ( !psz464 )
					break ;
				char szMsg[256] = "" ;
				if ( lParam > 100 )
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					int nLev = g_objHero.GetLev () ;
					sprintf ( szMsg, pDataSet->GetStr ( 146084 ), nLev, psz464 ) ;
				}
				else
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160372 ), lParam, psz464 ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				m_DlgMain.m_DlgEudBook.Build () ;
			}
			break ;
		case ::CMD_NORMAL + 815:
			if ( m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.m_DlgMonster.SetSkillGrid () ;
			break ;
		case ::CMD_NORMAL + 817:
			{
				SynMemberInfo* pMember = g_objHero.FindSynMember ( lParam ) ;
				if ( !pMember )
					break ;
				const char* pszRank = CPlayer::GetRankName ( pMember->usRank, g_objHero.GetDataEBC () ) ;
				if ( !pszRank )
					break ;
				int nValue = g_objHero.GetSpecialRankValue ( pMember->usRank ) ;
				DWORD dwData = g_objHero.m_dwData6304 ;
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160425 ), pMember->szName, pszRank, dwData / 1000000, dwData % 1000000 / 10000, dwData % 10000 / 100, nValue ) ;
				m_DlgConfirm.SetConfirmDlg ( 515, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 816:
			{
				if ( m_DlgMain.m_DlgCorpsMemberList.GetMode () == 3 )
				{
					if ( g_objHero.GetSyndicateRank () != 1000 )
						break ;
					SynMemberInfo* pMember = g_objHero.FindSynMember ( m_DlgMain.m_DlgCorpsMemberList.GetMemberId () ) ;
					if ( !pMember )
						break ;
					char szMsg[256] = "" ;
					DWORD dwData = g_objHero.m_dwData6304 ;
					int nValue = g_objHero.GetSpecialRankValue ( pMember->usRank ) ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszRank = CPlayer::GetRankName ( pMember->usRank, g_objHero.GetDataEBC () ) ;
					sprintf ( szMsg, pDataSet->GetStr ( 160410 ), pszRank, pMember->szName, dwData / 1000000, dwData % 1000000 / 10000, dwData % 10000 / 100, nValue ) ;
					m_DlgConfirm.SetConfirmDlg ( 512, szMsg, 0 ) ;
				}
				else if ( m_DlgMain.m_DlgCorpsMemberList.GetMode () == 4 )
				{
					DWORD dwData = g_objHero.m_dwData6304 ;
					OBJID idMember = m_DlgMain.m_DlgCorpsMemberList.GetMemberId () ;
					if ( g_objHero.GetSyndicateRank () != 1000 )
						break ;
					USHORT usRank = 0 ;
					const char* pszName = NULL ;
					SynMemberInfo* pMember = g_objHero.FindSynMember ( idMember ) ;
					if ( pMember )
					{
						usRank = pMember->usRank ;
						pszName = pMember->szName ;
					}
					else
					{
						FEATUREHUB_ENTRY1BC* pEntry = FeatureHubQuery ()->FindEntry1BC ( idMember ) ;
						if ( !pEntry )
							break ;
						usRank = pEntry->usData14 ;
						pszName = pEntry->szData20 ;
					}
					char szMsg[128] = "" ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszRank = CPlayer::GetRankName ( usRank, g_objHero.GetDataEBC () ) ;
					sprintf ( szMsg, pDataSet->GetStr ( 160412 ), pszRank, pszName, dwData / 1000000, dwData % 1000000 / 10000, dwData % 10000 / 100 ) ;
					m_DlgConfirm.SetConfirmDlg ( 513, szMsg, 0 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 818:
			if ( lParam == 1 )
			{
				if ( m_DlgMain.m_DlgFamilyMaps2.IsWindowEnabled () ) m_DlgMain.m_DlgFamilyMaps2.EnableWindow ( false ) ;
				m_DlgMain.m_uCurMDlgID = 151 ;
				m_DlgMain.m_DlgFamilyMaps.EnableWindow ( true ) ; m_DlgMain.m_DlgFamilyMaps.Refresh () ;
			}
			else if ( lParam == 2 )
			{
				if ( m_DlgMain.m_DlgFamilyMaps.IsWindowEnabled () ) m_DlgMain.m_DlgFamilyMaps.EnableWindow ( false ) ;
				m_DlgMain.m_uCurMDlgID = 152 ;
				m_DlgMain.m_DlgFamilyMaps2.EnableWindow ( true ) ; m_DlgMain.m_DlgFamilyMaps2.Refresh () ;
			}
			break ;
		case ::CMD_NORMAL + 819:
			if ( m_DlgMain.m_DlgMonster.IsWindowEnabled () )
			{
				m_DlgMain.m_DlgMonster.CheckEvolveAll () ;
			}
			break ;
		case ::CMD_NORMAL + 820:
			{
				int nType604 = m_DlgMain.m_DlgContribute.GetType () ;
				if ( !m_DlgMain.m_DlgOfferTaxis.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.CloseCurDlg ( 2 ) ;
					m_DlgMain.m_uCurMDlgID = 149 ;
					m_DlgMain.m_uCurRDlgID = 149 ;
					m_DlgMain.m_DlgOfferTaxis.EnableWindow ( true ) ;
					m_DlgMain.m_DlgOfferTaxis.ShowTopList ( nType604, 1 ) ;
				}
				else
				{
					m_DlgMain.m_DlgOfferTaxis.ShowTopList ( nType604, 1 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 821:
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160489 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 822:
			{
				if ( !m_DlgMain.m_DlgCodeProAward.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 0 ) ;
					m_DlgMain.m_uCurLDlgID = 163 ;
					m_DlgMain.m_DlgCodeProAward.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgCodeProAward.Refresh () ;
			}
			break ;
		case ::CMD_NORMAL + 823:
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160513 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 824:
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160534 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 524, szMsg, 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 825:
			if ( !m_DlgMain.m_DlgInduct.m_bShow )
				m_DlgMain.m_DlgInduct.EnableWindow ( true ) ;
			m_DlgMain.m_DlgInduct.SetState ( 0 ) ;
			break ;
		case ::CMD_NORMAL + 650:
			m_DlgMain.m_DlgEudBook.Build () ;
			break ;
		case ::CMD_NORMAL + 827:
			if ( m_DlgMain.m_DlgSynName.m_bShow ) m_DlgMain.m_DlgSynName.SetRank ( m_DlgMain.m_DlgSynName.GetRank () ) ;
			if ( m_DlgMain.m_DlgSynOfficer.m_bShow ) m_DlgMain.m_DlgSynOfficer.Refresh () ;
			break ;
		case ::CMD_NORMAL + 839:
		case CMD_FLASH_SYNDICATE_WORD:
			if ( m_DlgMain.m_DlgCastleScene.m_bShow )
				m_DlgMain.m_DlgCastleScene.RefreshAffiche () ;
			if ( m_DlgMain.m_DlgCorpsAffiche.m_bShow )
				m_DlgMain.m_DlgCorpsAffiche.Refresh () ;
			break ;
		case ::CMD_NORMAL + 836:
			{
				if ( !m_DlgMain.m_DlgRoseRank.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 186 ;
					m_DlgMain.m_DlgRoseRank.EnableWindow ( true ) ;
				}
				if ( lParam == 1000 )
				{
					m_DlgMain.m_DlgRoseRank.SetMode ( 0 ) ;
				}
				else if ( lParam == 2000 )
				{
					m_DlgMain.m_DlgRoseRank.SetMode ( 1 ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 1000:
			{
				DWORD dwTime = ::TimeGet () ;
				m_DlgMain.m_DlgEudBook.SetSayTime ( dwTime ) ;
			}
			break ;
		case ::CMD_NORMAL + 1001:
			m_DlgLogin.TickRandKey () ;
			m_DlgLogin.SetRandKey ( m_DlgLogin.GetRandKey () ) ;
			m_DlgMain.SetData14777C ( 0 ) ;
			m_DlgLogin.m_nRandKey = 0 ;
			m_DlgLogin.SendLogin () ;
			m_DlgLogin.TickRandKey () ;
			break ;
		case ::CMD_NORMAL + 828:
			{
				if ( !m_DlgMain.m_DlgOfficerDatum.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_DlgOfficerDatum.EnableWindow ( true ) ; m_DlgMain.m_DlgOfficerDatum.Refresh () ;
				}
				else
				{
					m_DlgMain.m_DlgOfficerDatum.EnableWindow ( false ) ;
				}
			}
			break ;
		case ::CMD_NORMAL + 831:
			{
				BOOL bEnabled515 = m_DlgMain.m_DlgSynPrompt.IsWindowEnabled () ;
				if ( !bEnabled515 )
					g_objHero.QuerySynPrompt ()->PostPrompt () ;
				else
				{
					m_DlgMain.m_DlgSynPrompt.RefreshNext () ;
				}
			}
			break ;
		case ::CMD_NORMAL + 833:
			if ( m_DlgMain.m_DlgSynPrompt.IsWindowEnabled () ) m_DlgMain.m_DlgSynPrompt.EnableWindow ( false ) ;
			break ;
		case ::CMD_NORMAL + 832:
			if ( m_DlgMain.m_DlgSynColonel.m_bShow ) m_DlgMain.m_DlgSynColonel.Refresh () ;
			break ;
		case ::CMD_NORMAL + 834:
			if ( m_DlgMain.m_DlgCorpsTotem.m_bShow ) m_DlgMain.m_DlgCorpsTotem.EnableWindow ( false ) ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurLDlgID = 178 ;
			if ( atoi ( GameDataSetQuery()->GetStr ( 160679 ) ) == 1 )
			{
				const char* pszEffect = GameDataSetQuery()->GetStr ( 160680 ) ;
				if ( pszEffect )
				{
					if ( !g_objHero.m_objEffect.TestEffect ( pszEffect ) )
						g_objHero.m_objEffect.Add ( pszEffect, 0, 0, 0, 0 ) ;
					m_DlgMain.m_DlgCastleScene.SetWait ( true ) ;
				}
			}
			m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCastleScene.Refresh ( 0, lParam ) ;
			break ;
		case ::CMD_NORMAL + 835:
			if ( m_DlgMain.m_DlgCastleScene.m_bShow )
				m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_DlgCorpsTotem.EnableWindow ( true ) ; m_DlgMain.m_DlgCorpsTotem.Open ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 837:
			m_DlgMain.m_DlgCastleScene.ToggleDebug () ;
			break ;
		case ::CMD_NORMAL + 838:
			{
				BOOL bShow608 = m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ;
				if ( !bShow608 )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 180 ;
					m_DlgMain.m_DlgCorpsDiplomacy.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgCorpsDiplomacy.SetMode ( lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 840:
			{
				BOOL bShow609 = m_DlgMain.m_DlgCorpsRankChart.m_bShow ;
				if ( !bShow609 )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 185 ;
					m_DlgMain.m_DlgCorpsRankChart.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgCorpsRankChart.SetMode ( lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 1002:
			CMyShellDlg::CloseCurDlg ( 0, 1 ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110104 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 223, GameDataSetQuery()->GetStr ( 110102 ), 0 ) ;
			break ;
		case ::CMD_NORMAL + 1003:
			{
				char szMsg[256] = "" ;
				SynMemberInfo* pMember = g_objHero.FindSynMember ( lParam ) ;
				if ( !pMember )
					break ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110111 ), pMember->szName ) ;
				m_DlgConfirm.SetConfirmDlg ( 224, szMsg, lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 1004:
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.CloseNpcDlg () ;
			if ( m_DlgTask.m_bShow )
				m_DlgTask.EnableWindow ( false ) ;
			g_objHero.ActiveNpc ( lParam, 0 ) ;
			break ;
		case ::CMD_NORMAL + 1200:
			if ( lParam )
			{
				if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
				{
					m_DlgMain.m_DlgMipmap.EnableAlcBtn ( true ) ;
				}
			}
			else
			{
				m_DlgMain.m_DlgMipmap.EnableAlcBtn ( false ) ;
				CMyShellDlg::HideDlg607 () ;
			}
			break ;
		case ::CMD_NORMAL + 1201:
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
			break ;
		case ::CMD_NORMAL + 1202:
			m_DlgMain.m_DlgCastleTaskBar.Refresh () ;
			break ;
		case ::CMD_NORMAL + 1203:
			CMyShellDlg::ShowDlg607 () ;
			break ;
		case ::CMD_NORMAL + 2002:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 3 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 2003:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 8 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 2004:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 9 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 2005:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 10 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 2006:
			{
				CItem* pItem = g_objHero.GetItem ( lParam, true ) ;
				if ( !pItem )
					break ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, pItem->GetMaskText ( 11 ), 0 ) ;
			}
			break ;
		case ::CMD_NORMAL + 2007:
			{
				CItem* pItem = g_objHero.GetItemByIndex ( lParam, PACKAGE_PET ) ;
				if ( !pItem )
					break ;
				if ( g_objHero.HasIdData1A30 ( pItem ) )
				{
					char szMsg[256] = "" ;
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 127314 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 446, szMsg, 0 ) ;
				}
				else
					m_DlgConfirm.SetConfirmDlg ( 69, pItem->GetMaskText ( 4 ), lParam ) ;
			}
			break ;
		case ::CMD_NORMAL + 2010:
			m_DlgMain.FlashGoodBtn ( lParam ) ;
			break ;
		case ::CMD_NORMAL + 2205:
			if ( !m_DlgMain.m_DlgSeizeEquip.m_bShow )
				m_DlgMain.m_DlgSeizeEquip.EnableWindow ( true ) ;
			m_DlgMain.m_DlgSeizeEquip.SetItem () ;
			break ;
		case ::CMD_NORMAL + 2206:
			if ( !m_DlgMain.m_DlgSeizeAward.m_bShow )
				m_DlgMain.m_DlgSeizeAward.EnableWindow ( true ) ;
			m_DlgMain.m_DlgSeizeAward.SetItem () ;
			break ;
		case ::CMD_NORMAL + 2207:
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			{
				m_DlgMain.m_DlgSeizeEntry.Open ( lParam ) ;
				m_DlgMain.m_DlgSeizeEntry.SetItem () ;
			}
			break ;
		default:
			CMyShellDlg::WindowProcEx ( wParam, lParam ) ;
			break ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CMyShellDlg::OnExit( UINT uType )
{
	if ( uType == 1 )
	{
		m_DlgMain.WriteRecord () ;
		CMyShellDlg::RealExit() ;
		return ;
	}

	if ( !m_bLogin )
	{
		if ( m_DlgLogin.m_bShow )
		{
			m_DlgLogin.ShowWindow(SW_HIDE);
		}
		else if ( m_DlgRoleCreate.m_bShow )
		{
			m_DlgRoleCreate.EnableWindow( false ) ;
		}
		if (m_DlgLog.IsWindowVisible())
			m_DlgLog.ShowWindow(SW_HIDE);
		m_DlgConfirm.SetConfirmDlg( EXIT_CONFIRM, NULL, 0 ) ;
	}
	else
	{
		if (m_DlgLog.IsWindowVisible())
			m_DlgLog.ShowWindow(SW_HIDE);
		if (m_DlgTask.IsWindowEnabled())
			m_DlgTask.EnableWindow(false);
		m_DlgMain.m_DlgMonster.ResetMonsterDlg ();

		if ( m_DlgGmAppeal.m_bShow )
		{
			m_DlgGmAppeal.EnableWindow ( false ) ;
			m_bExit = false ;
			return ;
		}
		if ( m_DlgConfirm.m_bShow )
		{
			m_DlgConfirm.EnableWindow( false ) ;
			m_bExit = false ;
		}
		else
		{
			::PostCmd ( ::CMD_NORMAL + 627, 0 ) ;
			m_bExit = true ;
		}
	}
}

void CMyShellDlg::RealExit()
{
	CMyShellDlg::ReturnToLogin () ;
	CastleManagerQuery ()->Reinit () ;
	g_objGameMap.Destroy () ;
	if ( m_nScreenMode == 1 )
		ChangeDisplaySettings( &m_OldDeviceMode,
							   0 ) ;
	if ( g_pGameFont )
		g_pGameFont->DeleteObject () ;

	if ( m_hCursorPoint )
		DestroyCursor( m_hCursorPoint ) ;
	if ( m_hCursorPointDown )
		DestroyCursor( m_hCursorPointDown ) ;
	if ( m_pDlgHelp )
		::delete m_pDlgHelp ;
	m_pDlgHelp = NULL ;
	if ( m_pDlgMindCompete )
		::delete m_pDlgMindCompete ;
	m_pDlgMindCompete = NULL ;

#ifndef _SOUND_DISABLE
	DXDestroy() ;
#endif
	gpDlgMain = NULL ;
	gpDlgShell = NULL ;

	if ( m_bLogin )
	{
		char strAppName[32] ;
		sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

		char* pstrTemp = strchr ( strAppName, '[' ) ;
		if ( pstrTemp != NULL )
		{
			*pstrTemp = '(' ;
			pstrTemp = NULL ;
		}
		pstrTemp = strchr ( strAppName, ']' ) ;
		if ( pstrTemp != NULL )
		{
			*pstrTemp = ')' ;
			pstrTemp = NULL ;
		}

		char strRecord[8] ;

		itoa ( m_DlgLog.m_LogRecord.GetCheck (), strRecord, 10 ) ;
		WritePrivateProfileString ( strAppName, "LogRecord", strRecord, m_strOwnerIni ) ;

		for ( int i = 0; i < 12; i++ )
		{
			if ( CMyShellDlg::m_nHotkeyValue[i] == -1 )
				continue ;
			char strKeyName[32], strValue[16]  ;
			sprintf ( strKeyName, "_HotKey%d", i) ;
			itoa ( CMyShellDlg::m_nHotkeyValue[i], strValue, 10 ) ;
			WritePrivateProfileString ( strAppName, strKeyName, strValue, m_strOwnerIni ) ;
		}
	}
	CMyDialog::DestroyProxies () ;
	CMyShellDlg::EndDialog ( 0 ) ;
	g_hGameWnd = NULL ;
	::UnhookWindowsHookEx ( glhHook ) ;
	::PostQuitMessage( WM_QUIT ) ;
	return ;
}

void CMyShellDlg::DropMapItem(int nPosx, int nPosy, int nPackageType)
{
	if (m_DlgMain.m_DlgXp.m_btBoothType)
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10727 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		CMyShellDlg::OnIconDrop ( 58 ) ;
		return;
	}
	CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
	if ( pItem )
	{
		if ( !FeatureHubQuery()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
		{
			m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 127638 ), 0 ) ;
			CMyShellDlg::OnIconDrop ( 58 ) ;
			return;
		}
		if ( pItem->IsTaskItem ()
		|| pItem->IsMonopolyItem ()
		|| pItem->TestMonopolyItem(_MONOPOLY_DROPCONFIRM)
		|| (pItem->GetPackageType()==PACKAGE_BAG && pItem->GetWarGhostLevel() >= 9)
		|| (pItem->GetPackageType()==PACKAGE_BAG && pItem->GetAddition() >= 4)
		|| (pItem->GetPackageType()==PACKAGE_BAG && pItem->GetGemAtkType() != 0)
		|| pItem->IsExpball () || pItem->IsExpcrystal () )
		{
			if ( pItem->IsEquipment () && ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) ) )
			{
				g_bPickUp = false ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				if ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) )
					m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 161431 ), 0 ) ;
				else
					m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 161452 ), 0 ) ;
				return;
			}
			m_dwData17BBE0 = m_IconIndex ;
			m_dwData17BBE4 = nPosx ;
			m_dwData17BBE8 = nPosy ;
			if ( pItem->m_dwData390 )
				m_DlgConfirm.SetConfirmDlg ( 601, ( char* )pItem->GetMaskText ( 4 ), pItem->GetID () ) ;
			else
				m_DlgConfirm.SetConfirmDlg ( 16 ,NULL,pItem->GetID()) ;
		}
		else
		{
			if ( pItem->TestMonopolyItem ( 1 ) && !pItem->m_dwData390 )
			{
				m_dwData17BBE0 = m_IconIndex ;
				m_dwData17BBE4 = nPosx ;
				m_dwData17BBE8 = nPosy ;
				m_DlgConfirm.SetConfirmDlg ( 532, NULL, pItem->GetID () ) ;
			}
			else if ( pItem->IsEquipment () && ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) ) )
			{
				g_bPickUp = false ;
				m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
				m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 161431 ), 0 ) ;
				return;
			}
			else if ( pItem->m_dwData390 )
			{
				m_dwData17BBE0 = m_IconIndex ;
				m_dwData17BBE4 = nPosx ;
				m_dwData17BBE8 = nPosy ;
				m_DlgConfirm.SetConfirmDlg ( 601, ( char* )pItem->GetMaskText ( 4 ), pItem->GetID () ) ;
			}
			else
			{
				CItem* pDrop = g_objHero.GetItem( m_IconRealID ) ;
				if ( pDrop && !g_objHero.DropItem ( pDrop->GetID (), nPosx, nPosy	) )
				{
					CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
				}
			}
		}
	}
	CMyShellDlg::OnIconDrop ( 58 ) ;
}

void CMyShellDlg::PickMapItem(MapItemInfo* pMapItem, int nPosx, int nPosy)
{
	if ( pMapItem == NULL )
		return ;
	if ( pMapItem->usFlag & 1 )
	{
		m_dwData396210 = nPosx ;
		m_dwData396214 = nPosy ;
		m_dwData396218 = pMapItem->idMapItem ;
		m_DlgConfirm.SetConfirmDlg ( 314, GameDataSetQuery()->GetStr ( 143351 ), 0 ) ;
		return ;
	}
	if ( RoleDataQuery()->IsTqLocal() )
		g_objHero.Talk ( "CHECK", "Shell Call PickItem", NULL, 0xffffff, _TXTATR_NORMAL, 0 ) ;
	g_objHero.PickUpItem ( pMapItem->idMapItem, nPosx, nPosy ) ;
}

void CMyShellDlg::ShowHelpDlg(LPARAM lParam)
{
	CRect rect, Hrect ;
	CMyShellDlg::GetWindowRect ( rect ) ;
	if ( m_pDlgHelp == NULL )
	{
#pragma push_macro("new")
#undef new
		m_pDlgHelp = ::new ( std::nothrow ) CDlgHelp ( NULL ) ;
#pragma pop_macro("new")
		m_pDlgHelp->Register ( CDlgHelp::IDD, this, 0, 0 ) ;
	}
	m_pDlgHelp->GetDlgRect ( Hrect ) ;
	m_pDlgHelp->MoveWindow ( rect.right - Hrect.Width (),
						   rect.top + 150,
						   Hrect.Width (),
						   Hrect.Height (), TRUE ) ;
	m_pDlgHelp->OpenHelpDlg ( ( int )lParam ) ;
}

void CMyShellDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMyShellDlg::SetQUseItemNum()
{
	CMyGrid* pGoodBox = NULL ;
	switch ( m_DlgMain.m_btLeftPage )
	{
	case 0:
		pGoodBox = &m_DlgMain.m_LeftBox0 ;
		break ;
	default:
		break ;
	}
	if ( pGoodBox == NULL )
	{
		OutputDebugString ( "物品当前页错误\t" ) ;
		return ;
	}
	for ( int i = 1; i <= 5; i++ )
	{
		if ( pGoodBox->GetGridAble ( CPoint ( i, 1 ) ) )
		{
			if ( pGoodBox->GetIconType ( i - 1 ) != ICON_TYPE_QUSE )
				continue ;
			DWORD dwTypeID = pGoodBox->GetIconTypeID ( i - 1 ) ;
			int nItemNum = 0 ;
			OBJID idRealID = pGoodBox->GetIconRealID ( i - 1 ) ;
			CItem* pRealItem = g_objHero.GetItem ( idRealID ) ;
			if ( pRealItem != NULL && CMyShellDlg::IsTeleportItem ( pRealItem ) )
			{
				if ( pRealItem->IsExpendOr13 () )
					nItemNum = pRealItem->GetAmount () ;
				else
					nItemNum = 1 ;
			}
			else
			{
				for ( int j = 0; j < g_objHero.GetItemAmount (); j++ )
				{
					CItem * pItem = g_objHero.GetItemByIndex( j ) ;
					if ( pItem != NULL && pItem->GetTypeID () == dwTypeID )
					{
						idRealID = pItem->GetID () ;
						if ( pItem->IsExpendOr13 () )
						{
							nItemNum += pItem->GetAmount() ;
						}
						else
						{
							nItemNum++ ;
						}
					}
				}
			}
			if ( nItemNum == 0 )
				pGoodBox->RemoveIcon ( 1, i ) ;
			else
			{
				pGoodBox->SetIconNum ( i - 1, nItemNum ) ;
				pGoodBox->SetIconRealID ( i - 1, idRealID ) ;
			}
		}
	}
}

void CMyShellDlg::SetScreenMode(BYTE btType, BOOL bBegin)
{
	switch ( btType )
	{
	case 1:
		{
		if ( m_nScreenMode == 0 || m_nScreenMode == 1 )
		{
			if ( m_nScreenMode == 1 )
			{
				if ( m_OldDeviceMode.dmPelsWidth < 1024 || m_OldDeviceMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			else
			{
				DEVMODE CurrentMode ;
				EnumDisplaySettings( NULL,
									 ENUM_CURRENT_SETTINGS,
									 &CurrentMode ) ;
				if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			if ( CMyShellDlg::MessageBox ( GameDataSetQuery()->GetStr ( 10112 ), GameDataSetQuery()->GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "3", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		DEVMODE CurrentMode ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &CurrentMode ) ;
		if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
		{
			AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
			return ;
		}
		m_nScreenMode = btType ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &m_OldDeviceMode ) ;
		if ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				m_OldDeviceMode.dmPelsWidth != 1024 ||
					m_OldDeviceMode.dmPelsHeight != 768 )
		{
			DEVMODE ChangeMode ;
			ChangeMode = m_OldDeviceMode ;
			ChangeMode.dmBitsPerPel = 16 ;
			ChangeMode.dmPelsWidth  = 1024 ;
			ChangeMode.dmPelsHeight = 768 ;
			ChangeDisplaySettings( &ChangeMode,
								   0 ) ;
		}
		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "1", g_strSetupIni ) ;
		}
		break ;
	default:
		if ( m_nScreenMode == 0 || m_nScreenMode == 1 )
		{
			if ( m_nScreenMode == 1 )
			{
				if ( m_OldDeviceMode.dmPelsWidth < 1024 || m_OldDeviceMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			else
			{
				DEVMODE CurrentMode ;
				EnumDisplaySettings( NULL,
									 ENUM_CURRENT_SETTINGS,
									 &CurrentMode ) ;
				if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			if ( CMyShellDlg::MessageBox ( GameDataSetQuery()->GetStr ( 10112 ), GameDataSetQuery()->GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "2", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		DEVMODE CurrentMode ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &CurrentMode ) ;
		if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
		{
			AfxMessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10113 ) ) ) ;
			return ;
		}
		m_nScreenMode = btType ;

		if ( ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				  m_OldDeviceMode.dmPelsWidth != 1024 ||
					m_OldDeviceMode.dmPelsHeight != 768 ) &&
						!bBegin )
			ChangeDisplaySettings( &m_OldDeviceMode,
								   0) ;

		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "2", g_strSetupIni ) ;
		break ;
	}
}

void CMyShellDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( m_uCmd == CMD_DATA30 )
		g_objHero.QueryInstruct ()->SetFlag ( 4, 1 ) ;
	if ( m_uCmd == CMD_DATA31 )
		g_objHero.QueryInstruct ()->SetFlag ( 8, 1 ) ;
	if ( m_DlgDelay.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell != NULL && gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( gpDlgShell != NULL && bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if (m_DlgMain.m_DlgEmotion.m_bShow)
	{
		m_DlgMain.m_DlgEmotion.EnableWindow (false);
		m_DlgMain.m_DlgAct.EnableWindow (false);
	}

	CMyShellDlg::SetFocus();
	if ( g_bPickUp )
	{
		g_bPickUp = false;
		if (m_PickUpDlgID == 20)
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ReSumePickUp();
		else if (m_PickUpDlgID == 137)
		{
			if ( m_DlgMain.m_DlgStoneShop.m_bShow ) m_DlgMain.m_DlgStoneShop.RefreshGoods ( m_DlgMain.m_DlgStoneShop.m_nPageKind ) ;
		}
		else if (m_PickUpDlgID == 138 || m_PickUpDlgID == 139 || m_PickUpDlgID == 140)
		{
			if ( m_PickUpDlgID == 138 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend1.ReSumePickUp () ;
			else if ( m_PickUpDlgID == 139 ) m_DlgMain.m_DlgStoneShop.m_GriRecommend2.ReSumePickUp () ;
			else m_DlgMain.m_DlgStoneShop.m_GriRecommend3.ReSumePickUp () ;
		}
		else if (m_PickUpDlgID == 25)
			m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp();
		else if (m_PickUpDlgID == 72)
			m_DlgMain.m_DlgAucPackage.m_GridAucitem.ReSumePickUp();
		else if (m_PickUpDlgID == 51)
		{
			g_bPickUp = false;
			m_DlgMain.m_DlgQuery.m_DlgEquip.FlashEquip () ;
		}
		else
			CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
		return;
	}
	extern void	MouseSet (int x, int y, int event);
	MouseSet(point.x, point.y, 1);

	if (_STATUS_WAITING == g_uStatus)
		return;

	if ( m_uCmd == CMD_LAY )
	{
		g_objHero.DelMousePlayer () ;
		CastleManagerQuery ()->ProcessTask () ;
	}

	if ( m_bIconFix )
	{
		m_bIconFix = false ;
		return ;
	}
	if ( m_dwData395E24 )
	{
		m_dwData395E24 = 0 ;
		return ;
	}

	if ( m_uCmd != CMD_NORMAL )
	{
		if ( m_uCmd == CMD_ADDALLY || m_uCmd == CMD_DATA27 )
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_DlgCastleScene.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCastleScene.Refresh ( 0, 0 ) ;
			m_DlgMain.m_DlgCastleScene.OnBtnDiplomacy () ;
		}
		if ( m_uCmd == CMD_FACINVITE || m_uCmd == CMD_FACJOIN )
			m_DlgMain.OnMainFaction () ;
		CMyShellDlg::PlaySoundEvent ( 10024 ) ;
		CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
		return ;
	}

	if ( g_objHero.IsDead () )
		return ;

	if ( m_bLbuttonHold )
	{
		m_bLbuttonHold = false ;
	}
	if (m_bRbuttonHold)
	{
		m_bRbuttonHold = false ;
	}
	if ( m_bRbuttonDown == false)
	{
		m_bRbuttonDown = true;
	}
	m_bAutoMagicAtk = false ;

	if (m_bRbuttonDown)
	{
		if ( g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
		{
			for ( int i = 0; i < g_objHero.GetXpSkillAmount (); i++ )
			{
				CMagic* pXp = g_objHero.GetXpSkillByIndex ( i ) ;
				if ( pXp && pXp->GetIDType () == m_XpID )
					CMyShellDlg::AttackMagicXp () ;
			}
		}
		else if ( nFlags & MK_CONTROL )
			CMyShellDlg::AttackMagic ( g_nQUseXpCell, true ) ;
		else
			CMyShellDlg::AttackMagic ( g_nQUseXpCell, false ) ;

		if (m_DlgTask.m_bShow)
		{
			m_DlgTask.EnableWindow(false);
		}
	}
	CDialog::OnRButtonDown(nFlags, point);
}

void CMyShellDlg::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);
}

void CMyShellDlg::MoveDlg()
{
	CPoint MousePnt ;
	CRect rect ;
	MousePnt = m_DlgTitleBar.GetOffset () ;
	::GetWindowRect ( m_DlgTitleBar.m_hWnd, rect ) ;
	CMyShellDlg::GetParent()->MoveWindow ( rect.left,
										   rect.bottom,
										   m_InitDlgRect.Width (),
										   m_InitDlgRect.Height () ) ;
	if ( m_DlgRoleCreate.m_pDlgRoleRegist )
		m_DlgRoleCreate.m_pDlgRoleRegist->MoveWindow ( rect.left,
													   rect.bottom,
													   m_InitDlgRect.Width (),
													   m_InitDlgRect.Height () ) ;
	if ( m_pDlgMindCompete )
	{
		CRect rcDlg ;
		m_pDlgMindCompete->GetDlgRect ( rcDlg ) ;
		m_pDlgMindCompete->MoveWindow ( rect.left, rect.bottom, rcDlg.right - rcDlg.left, rcDlg.bottom - rcDlg.top, TRUE ) ;
	}
}

BOOL CMyShellDlg::ProcessHotkey(int nKey)
{
	int nMod = 0 ;
	BYTE btState[256] ;
	GetKeyboardState ( btState ) ;
	if ( btState[VK_MENU] >> 7 )
		nMod += HOTKEYF_ALT ;

	if ( btState[VK_SHIFT] >> 7 )
		nMod += HOTKEYF_SHIFT ;

	if ( btState[VK_CONTROL] >> 7 )
		nMod += HOTKEYF_CONTROL ;

	int nIndex = 0 ;
	for ( int i = 0; i < 12; i++ )
	{
		if ( m_nHotkeyValue[i]== nMod * 1000 + nKey )
		{
			nIndex = i + 1;
			break ;
		}
	}

	if ( nIndex != 0 )
	{
		switch ( nIndex )
		{
		case 1:
			m_DlgMain.OnMainQuery () ;
			break ;
		case 2:
			m_DlgMain.OnMainEquip() ;
			break ;
		case 3:
			m_DlgMain.OnMainGood () ;
			break ;
		case 4:
			m_DlgMain.OnMainSetup () ;
			break ;
		case 5:
			m_DlgMain.m_DlgMipmap.OpenBigmap();
			break ;
		case 6:
			m_DlgMain.OnMainFriend () ;
			break;
		case 7:
			m_DlgMain.OnMainMagic();
			break;
		case 8:
			m_DlgMain.m_DlgHead.ChangePkMode ( true ) ;
			break ;
		case 9:
			m_DlgMain.OnMainFaction();
			break;
		case 10:
			m_DlgMain.OnMainChat();
			break;
		case 11:
			m_DlgMain.OnMainMonster();
			break;
		case 12:
			m_DlgMain.OnMainBook () ;
			break ;
		default:
			return false ;
		}
		return true ;
	}
	else
		return false ;
}

BOOL CMyShellDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if ( m_bLogin )
	{
		CPoint pos ;
		::GetCursorPos ( &pos ) ;
		CRect rect ;
		m_DlgMain.m_DlgNorMsg.GetDlgRect ( rect ) ;
		if ( ::PtInRect ( rect, pos ) )
		{
			if ( zDelta > 0 )
			{
				int nOffset = g_objGameMsg.m_nShowOffset ;
				UINT uShown = g_objGameMsg.GetShowLines () - g_objGameMsg.GetShowExtraLines () ;
				if ( ( UINT )( g_objGameMsg.GetCurChannelMsgAmount () - nOffset ) < uShown )
					return CDialog::OnMouseWheel(nFlags, zDelta, pt);
				nOffset = g_objGameMsg.m_nShowOffset + 1 ;
				if ( nOffset >= 0 )
					g_objGameMsg.m_nShowOffset = nOffset ;
			}
			else
			{
				if ( g_objGameMsg.m_nShowOffset <= 0 )
					return CDialog::OnMouseWheel(nFlags, zDelta, pt);
				int nOffset = g_objGameMsg.m_nShowOffset - 1 ;
				if ( nOffset >= 0 )
					g_objGameMsg.m_nShowOffset = nOffset ;
			}
			m_DlgMain.m_DlgNorMsg.UpdateThumb () ;
			return CDialog::OnMouseWheel(nFlags, zDelta, pt);
		}
		if ( ( m_pDlgMindCompete && m_pDlgMindCompete->GetHeight () > 0 ) || m_DlgMain.m_DlgBoothAdBar.GetHeight () > 0 || g_objGameMap.IsMapTypeFlag400000 () )
			return CDialog::OnMouseWheel(nFlags, zDelta, pt);
		if ( zDelta > 0 )
		{
			if ( m_dwScale > 128 )
			{
				m_dwScale -= 32 ;
				g_objGameMap.SetScale(m_dwScale, false);
			}
		}
		else
		{
			if ( m_dwScale < 128 )
				m_dwScale = 128 ;
			if ( m_dwScale < 256 )
			{
				m_dwScale += 32 ;
				g_objGameMap.SetScale(m_dwScale, false);
			}
		}
	}
	return CDialog::OnMouseWheel(nFlags, zDelta, pt);
}

void CMyShellDlg::OnRButtonUp(UINT nFlags, CPoint point)
{
	if ( g_objGameMsg.GetWhisperAmount () && ::PtInRect ( &m_DlgMain.m_rcMsg, point ) )
	{
		g_objHero.m_bHoldWhisper = false ;
		g_objGameMsg.ShowWhisper ( 0 ) ;
		g_objHero.m_bHoldWhisper = true ;
	}
	int nAmount = g_objHero.GetTeamMemberAmount();
	if (nAmount >1)
	{
		for(int i=0;i<nAmount-1;i++)
		{
			if ( ::PtInRect ( &m_DlgMain.m_DlgGroup.m_ImgRect[i], point ) )
				m_DlgMain.m_DlgGroup.ShowMemberMenu ( ( BYTE )( i + 1 ) ) ;
		}
	}
	m_bRbuttonDown = false;
	m_bLbuttonDown = false ;

	m_dwLastBtnDTime = 0 ;

	CDialog::OnRButtonUp(nFlags, point);
}

void CMyShellDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if ( HeroStatusTipsQuery()->ProcessClick () )
		return ;
	if ( RealmStatusTipsQuery()->ProcessClick () )
		return ;
	if ( g_objChatNotifyBar.ProcessClick () ) return ;
	int nAmount = g_objHero.GetTeamMemberAmount();
	if (nAmount >1)
	{
		for(int i=0;i<nAmount-1;i++)
		{
			if ( ::PtInRect ( &m_DlgMain.m_DlgGroup.m_ImgRect[i], point ) )
			{
				OBJID idPlayer = m_DlgMain.m_DlgGroup.GetGroupImgID(i);
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(idPlayer);
				if (pInfo != NULL)
				{
					m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( pInfo->szName ) ;
					m_DlgMain.m_DlgTalk.SetTalkMode ( 5004 ) ;
					m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
					CDialog::OnLButtonDblClk(nFlags, point);
					return;
				}
			}
		}
	}
	m_bLbuttonDown = true;
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CMyShellDlg::ResetMusic(BOOL bActive)
{
	if (!bActive)
	{
		m_MusicVolume = DXGetMusicVolume ();
		m_SoundVolume = DXGetSoundVolume ();
		DXSetMusicVolume ( 0 ) ;
		DXSetSoundVolume ( 0 ) ;
	}
	else
	{
		DXSetMusicVolume ( m_MusicVolume ) ;
		DXSetSoundVolume ( m_SoundVolume ) ;
	}
}

void CMyShellDlg::OnRButtonDblClk(UINT nFlags, CPoint point)
{
	int nAmount = g_objHero.GetTeamMemberAmount();
	if (nAmount >1)
	{
		for(int i=0;i<nAmount-1;i++)
		{
			if ( ::PtInRect ( &m_DlgMain.m_DlgGroup.m_ImgRect[i], point ) )
			{
				OBJID idPlayer = m_DlgMain.m_DlgGroup.GetGroupImgID(i);
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(idPlayer);
				if (pInfo != NULL)
				{
					CDialog::OnRButtonDblClk(nFlags, point);
					return;
				}
			}
		}
	}
	m_bRbuttonDown = true;
	CDialog::OnRButtonDblClk(nFlags, point);
}

void CMyShellDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	if(nState == WA_INACTIVE && !bMinimized )
	{
		ResetMusic(false);
	}
	else if ( (nState == WA_ACTIVE || nState == WA_CLICKACTIVE)
		&& !bMinimized)
	{
		ResetMusic(true);
	}
}

void CMyShellDlg::OnBtnDropGoods()
{
	m_DlgConfirm.SetConfirmDlg ( 80, NULL, 0 ) ;
}

void CMyShellDlg::OnBtnMainCombat()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142241 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	CMyPos posHero ;
	g_objHero.GetPos ( posHero ) ;
	if ( g_objGameMap.TestRegionType ( posHero, 0x80000 ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142240 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( g_objHero.TestStatus ( USERSTATUS_CRIME ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142242 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142255 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142265 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
	m_BtnMainCombat.SetCheck ( true ) ;
	CMyShellDlg::SetCmd ( CMD_COMBAT ) ;
}

void CMyShellDlg::OnBtnCapitulate()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, 267, 0 ) ;
}

void CMyShellDlg::AttackMagic(int nHotKey,BOOL bFlag)
{
	if ( g_objHero.IsDead () )
		return ;
	if ( g_objHero.IsJump2 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 146044 ) ) ;
		return ;
	}

	QUseInfo* pInfo = NULL ;
	bool bFound = false ;
	for ( UINT i = 0; i < m_DlgMain.m_deqQUse.size (); i++ )
	{
		pInfo = m_DlgMain.m_deqQUse[i] ;
		if ( pInfo && pInfo->dwType && pInfo->nPos == m_DlgMain.m_btRightPage * g_nQUseAmount + nHotKey )
		{
			bFound = true ;
			break ;
		}
	}
	if ( pInfo == NULL || !bFound )
		return ;

	CPet* pPet = NULL ;
	int nCombie = 0 ;
	if ( pInfo->dwType == 1 )
	{
		CombieSkillInfo* pCombie = g_objHero.GetCombieSkill ( pInfo->nCell ) ;
		if ( pCombie == NULL )
			return ;
		m_MagicID = pCombie->idMagic[0] ;
		nCombie = pCombie->dwIndex ;
	}
	else
	{
		if ( pInfo->dwType == 3 )
		{
			pPet = g_objHero.GetPetByItemID ( pInfo->dwData ) ;
			if ( pPet == NULL )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110000 ) ) ;
				return ;
			}
		}
		if (m_MagicID != ( OBJID )pInfo->nCell)
		{
			m_MagicID = pInfo->nCell;
		}
		if ( pInfo->dwType == 5 )
		{
			g_objHero.SendPetTalent ( pInfo->dwData, pInfo->nCell, 0 ) ;
			return ;
		}
	}
	BOOL bOperation = false;
	if ( m_MagicID )
	{
		int nKind = pInfo->dwType ;
		CMagic* pMagic = NULL ;
		if ( nKind == 3 )
		{
			pMagic = g_objHero.GetPetByItem ( pInfo->dwData )->GetMagic ( m_MagicID ) ;
		}
		else if ( nKind == 6 )
			pMagic = ( CMagic* ) g_objHero.GetLifeSkill ( m_MagicID ) ;
		else
			pMagic = g_objHero.GetMagic ( m_MagicID ) ;
		if (pMagic)
		{				
			if ( !g_objGameMap.IsActionAllowed ( pMagic->GetActionSort () ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127701 ) ) ;
				return ;
			}
			CPlayer* pTarget = NULL;
			if ( pMagic->TestTarget ( MAGIC_TARGET_TERRAIN ) )
			{
				CMyPos 	point;
				::MouseCheck(point.x,point.y);

				CMyPos MagicPos ;
				g_objGameMap.Screen2Cell ( point.x, point.y, MagicPos.x, MagicPos.y ) ;
				if(!g_objHero.IsMiner())
				{
					if ( pInfo->dwType == 3 )
					{
						if ( pPet->IsDead () || pPet->IsGhost () )
							return ;
						if ( !pPet->IsMagicAttackBusy () )
							pPet->MagicAttack ( m_MagicID, MagicPos ) ;
						return ;
					}
					if ( !pMagic->GetSlot4 () )
					{
						if ( !g_objHero.IsMagicAttackBusy() )
						{
							if ( g_objGameMap.IsRegionFlag2000 ()
								&& !pMagic->TestTarget ( MAGIC_TARGET_SELF )
								&& !pMagic->TestTarget ( MAGIC_TARGET_NONE ) )
							{
								m_bAutoMagicAtk = true ;
								m_AutoMagicID = m_MagicID ;
								m_AutoTargetID = 0 ;
								m_nFacWordValue = MagicPos.x ;
								m_nImptIndex = MagicPos.y ;
							}
							g_objHero.MagicAttack ( m_MagicID, MagicPos, nCombie ) ;
						}
					}
					else if ( pMagic->GetSlot4 () == 1 )
						g_objHero.GetLifeSkillData14 () ;
					return ;
				}
			}
			else if ( pMagic->TestTarget ( MAGIC_TARGET_SELF ) )
				pTarget	= g_objPlayerSet.GetFocusPlayer(PLAYER_INCLUDESELF);
			else if ( pMagic->TestTarget ( MAGIC_TARGET_NONE ) )
			{
				if ( nKind == 3 )
					pTarget = pPet ;
				else
					pTarget = &g_objHero;
			}
			else
			{
				DWORD dwFlag = PLAYER_NORMAL;

				CONST DWORD XP_REBORN	= 2009;
				CONST DWORD XP_GETSOUL  = 3012;
				if (XP_REBORN == pMagic->GetIDType() || XP_GETSOUL == pMagic->GetIDType()
					|| pMagic->GetActionSort () == 0x1C || pMagic->GetActionSort () == 0x46)
					dwFlag |= PLAYER_DEADONLY;
				if (pMagic->TestTarget ( MAGIC_TARGET_BODY ))
					dwFlag |= PLAYER_INCLUDEDEADMONSTER;

				if (pMagic->GetCrime ())
					dwFlag |= PLAYER_MONSTERPRI;
				else
					dwFlag |= PLAYER_PLAYERPRI;

				if (pTarget == NULL )
					pTarget	= g_objPlayerSet.GetFocusPlayer(dwFlag);
			}

			if ( pTarget == NULL )
			{
				OBJID idMember = m_DlgMain.m_DlgGroup.GetMouseInMember();
				if (idMember && pTarget == NULL)
				{
					pTarget = g_objPlayerSet.GetPlayer(idMember);
#ifdef _DEBUG
					static int nMagicAmount = 0;
					nMagicAmount++;
					char strMsg[64];
					sprintf(strMsg,"队友使用魔法%d!",nMagicAmount);
					g_objGameMsg.AddMsg(strMsg);
#endif
				}
			}
			if ( pTarget == NULL )
			{
				CMagic* pHeroMagic = g_objHero.GetMagic ( m_MagicID ) ;
				if ( pHeroMagic == NULL )
					return ;
				if ( pHeroMagic->m_infoMagicType.dwActionSort == 0x43 && !g_objHero.TestStatus ( 0x4000000000000000 ) )
					pTarget = &g_objHero ;
				else if ( pHeroMagic->m_infoMagicType.dwActionSort == 0x4D && !g_objHero.TestStatus ( ShellStatusLow ( 0x20 ) ) )
					pTarget = &g_objHero ;
				else
					return ;
			}
			if ( pTarget )
			{
				if ( ( pMagic->GetActionSort () == 0x1C || pMagic->GetActionSort () == 0x46 )
					&& pTarget->GetID () >= 0x61A81 && pTarget->GetID () <= 0x927BF )
					return ;
				if ( g_objGameMap.IsRegionFlag2000 ()
					&& pTarget->IsPlayer ()
					&& pTarget->GetID () != g_objHero.GetID () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110017 ) ) ;
					return ;
				}
				if(pTarget->GetRoleType() !=  _ROLE_SHOPKEEPER_NPC &&
					pTarget->GetRoleType() !=  _ROLE_TASK_NPC &&
					pTarget->GetRoleType() !=  126 &&
					pTarget->GetRoleType() !=  _ROLE_STORAGE_NPC &&
					pTarget->GetRoleType() !=  _ROLE_TRUNCK_NPC )
				{
					if ( pTarget->GetRoleType () == _ROLE_WEAPONGOAL_NPC )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 64000 ) ) ;
						return ;
					}
					if ( pTarget->GetRoleType () == _ROLE_MAGICGOAL_NPC )
					{
						DWORD dwHeroLev = g_objHero.GetLev () ;
						if ( pTarget->GetLev () > dwHeroLev )
						{
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 64001 ) ) ;
							return ;
						}
					}
					if ( pTarget->GetRoleType () == _ROLE_MAGICGOAL_NPC &&
						pTarget->IsNpc () &&
						g_objGameMap.IsRegionFlag2000 () &&
						g_objHero.GetID() != pTarget->GetID () &&
						!pMagic->TestTarget ( MAGIC_TARGET_SELF ) &&
						!pMagic->TestTarget ( MAGIC_TARGET_NONE ) )
					{
						m_bAutoMagicAtk = true ;
						m_AutoMagicID = m_MagicID ;
						m_AutoTargetID = pTarget->GetID () ;
					}
					bOperation = true;
					if ( nKind == 3 )
					{
						if ( pPet == NULL )
							return ;
						if (bFlag && g_objHero.GetPkMode () != PKMODE_MONSTERONLY && !pPet->IsMagicAttackBusy() )
						{
							pPet->MagicAttack( m_MagicID, pTarget->GetID (), true ) ;
						}
						else if(!pPet->IsMagicAttackBusy())
						{
							pPet->MagicAttack( m_MagicID, pTarget->GetID (), false ) ;
						}
					}
					else if ( nKind == 6 )
						g_objHero.EmptyLifeSkillCall ( m_MagicID, pTarget->GetID () ) ;
					else
					{
						if (bFlag && g_objHero.GetPkMode () != PKMODE_MONSTERONLY
							&& ( !g_objHero.IsMagicAttackBusy() || pMagic->GetActionSort () == 0x41 ) )
						{
							g_objHero.MagicAttack( m_MagicID, pTarget->GetID (), true, nCombie ) ;
						}
						else if( !g_objHero.IsMagicAttackBusy() || pMagic->GetActionSort () == 0x41 )
						{
							g_objHero.MagicAttack( m_MagicID, pTarget->GetID (), false, nCombie ) ;
						}
					}
				}
			}
		}
	}
}

void CMyShellDlg::OnMonsterChoose(int nIndex)
{
	CPet* pPet = g_objHero.GetPetByItem ( nIndex ) ;
	if ( pPet && m_uCmd == CMD_USEITEMTO )
	{
		CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
		if ( pItem )
		{
			g_objHero.UseItem ( pItem->GetID (), pPet->GetID () ) ;
			CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
		}
	}
}

void CMyShellDlg::AttackMagicXp()
{
	if ( g_objHero.IsDead () )
		return ;
	if ( g_objHero.IsJump2 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 146044 ) ) ;
		return ;
	}

	int nAmount ;
	if ( m_DlgMain.m_DlgXp.m_btXpType == 1 )
		nAmount = g_objHero.GetTeamSkillAmount () ;
	else
		nAmount = g_objHero.GetXpSkillAmount () ;
	for(int i=0;i<nAmount;i++)
	{
		CMagic* pXp ;
		if ( m_DlgMain.m_DlgXp.m_btXpType == 1 )
			pXp = g_objHero.GetTeamSkillByIndex ( i ) ;
		else
			pXp = g_objHero.GetXpSkillByIndex(i);
		if (pXp && pXp->GetIDType() == m_XpID)
		{
			CPlayer* pTarget = NULL;
			if ( pXp->TestTarget ( MAGIC_TARGET_TERRAIN ) )
			{
				CMyPos 	point;
				::MouseCheck(point.x,point.y);

				CMyPos MagicPos ;
				g_objGameMap.Screen2Cell ( point.x, point.y, MagicPos.x, MagicPos.y ) ;
				if(!g_objHero.IsMiner())
				{
					if ( !g_objHero.IsMagicAttackBusy() )
					{
						g_objHero.MagicAttack ( m_XpID, MagicPos) ;
					}
					return ;
				}
			}
			else if ( pXp->TestTarget ( MAGIC_TARGET_SELF ) )
				pTarget	= g_objPlayerSet.GetFocusPlayer(PLAYER_INCLUDESELF);
			else if ( pXp->TestTarget ( MAGIC_TARGET_NONE ) )
				pTarget = &g_objHero;
			else
			{
				DWORD dwFlag = PLAYER_NORMAL;

				CONST DWORD XP_REBORN	= 2009;
				CONST DWORD XP_GETSOUL  = 3012;

				if (XP_REBORN == pXp->GetIDType() || XP_GETSOUL == pXp->GetIDType())
					dwFlag |= PLAYER_DEADONLY;
				if (pXp->m_infoMagicType.dwTarget == MAGIC_TARGET_BODY)
					dwFlag |= PLAYER_INCLUDEDEADMONSTER;

				if (pXp->m_infoMagicType.dwCrime == 1)
					dwFlag |= PLAYER_MONSTERPRI;
				else
					dwFlag |= PLAYER_PLAYERPRI;

				if (pTarget == NULL )
					pTarget	= g_objPlayerSet.GetFocusPlayer(dwFlag);
			}

			OBJID idMember = m_DlgMain.m_DlgGroup.GetMouseInMember();
			if (idMember &&  pTarget == NULL)
				pTarget = g_objPlayerSet.GetPlayer(idMember);
			if ( pTarget )
			{
				if(pTarget->GetRoleType() !=  _ROLE_SHOPKEEPER_NPC &&
					pTarget->GetRoleType() !=  _ROLE_TASK_NPC &&
					pTarget->GetRoleType() !=  126 &&
					pTarget->GetRoleType() !=  _ROLE_STORAGE_NPC &&
					pTarget->GetRoleType() !=  _ROLE_TRUNCK_NPC )
				{
					if(!g_objHero.IsMagicAttackBusy())
					{
						g_objHero.MagicAttack( m_XpID, pTarget->GetID () ) ;
					}
				}
			}
			return;
		}
	}
}

BOOL CMyShellDlg::CloseCurDlg ( int nFlag, int nPost )
{
	BOOL bClosed = true ;

	if ( m_DlgMain.m_DlgOfflineExercise.m_bShow )
	{
		m_DlgMain.m_DlgOfflineExercise.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgBigmap.m_bShow )
	{
		m_DlgMain.m_DlgBigmap.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgNobilityList.m_bShow )
	{
		m_DlgMain.m_DlgNobilityList.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgBoothAdvertise.m_bShow ) { m_DlgBoothAdvertise.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
	{
		m_DlgMain.m_DlgNobilityDonate.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgShopChoose.m_bShow ) { m_DlgMain.m_DlgShopChoose.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgFamilyWar.m_bShow ) { m_DlgMain.m_DlgFamilyWar.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgTotemPotency.m_bShow ) { m_DlgTotemPotency.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgTotemCue.m_bShow ) { m_DlgTotemCue.EnableWindow ( false ) ; bClosed = false ; }
	if ( nFlag == 0 )
	{
		if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () )
		{
			m_pDlgMindCompete->SetMini ( false ) ;
			m_pDlgMindCompete->SlideUp ( 1 ) ;
		}
		if ( m_DlgMain.m_DlgBoothAdBar.m_bShow )
		{
			m_DlgMain.m_DlgBoothAdBar.SetMyBoothEnable ( false ) ;
			m_DlgMain.m_DlgBoothAdBar.SlideClose ( 1 ) ;
		}
	}
	if ( m_DlgMain.m_DlgMpcBooth.m_bShow )
	{
		m_DlgMain.m_DlgMpcBooth.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMpcBooth.m_bShow )
	{
		m_DlgMain.m_DlgMpcBooth.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgTotemPotency.m_bShow ) { m_DlgTotemPotency.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTotemRegister.m_bShow ) { m_DlgMain.m_DlgTotemRegister.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudSell.m_bShow ) { m_DlgMain.m_DlgEudSell.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudPurchaseType.m_bShow ) { m_DlgMain.m_DlgEudPurchaseType.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgHatchBatch.m_bShow ) { m_DlgMain.m_DlgHatchBatch.EnableWindow ( false ) ; m_DlgMain.m_DlgMonster.SetContrast ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudPurchaseEdit.m_bShow ) { m_DlgMain.m_DlgEudPurchaseEdit.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudPurchase.m_bShow ) { m_DlgMain.m_DlgEudPurchase.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudPurchasePost.m_bShow ) { m_DlgMain.m_DlgEudPurchasePost.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgMonsterDropStar2.m_bShow )
	{
		m_DlgMain.m_DlgMonsterDropStar2.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_pDlgHelp && m_pDlgHelp->IsWindowVisible () )
	{
		m_pDlgHelp->ShowWindow ( SW_HIDE ) ;
		return false ;
	}
	if ( m_DlgMain.m_DlgMonsterTalent.IsWindowEnabled () )
	{
		m_DlgMain.m_DlgMonsterTalent.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgLog.IsWindowVisible () )
	{
		m_DlgLog.ShowWindow ( SW_HIDE ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPigeonQueue.m_bShow )
	{
		m_DlgMain.m_DlgPigeonQueue.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgNpcBooth.m_bShow )
	{
		m_DlgMain.m_DlgNpcBooth.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTrade.m_bShow )
	{
		m_DlgMain.m_DlgTrade.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAnnounceInfo.m_bShow )
	{
		m_DlgMain.m_DlgAnnounceInfo.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgIdentify.m_bShow )
	{
		m_DlgMain.m_DlgIdentify.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgSpecialRepair.m_bShow )
	{
		m_DlgMain.m_DlgSpecialRepair.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMarketRepair.m_bShow )
	{
		m_DlgMain.m_DlgMarketRepair.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgBidAuction.m_bShow )
	{
		m_DlgMain.m_DlgBidAuction.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAddAucItem.m_bShow )
	{
		m_DlgMain.m_DlgAddAucItem.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAucPackage.m_bShow )
	{
		m_DlgMain.m_DlgAucPackage.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterStorage.m_bShow )
	{
		m_DlgMain.m_DlgMonsterStorage.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterImprove.m_bShow )
	{
		m_DlgMain.m_DlgMonsterImprove.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterNewLife.m_bShow )
	{
		m_DlgMain.m_DlgMonsterNewLife.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterNewTalent.m_bShow )
	{
		m_DlgMain.m_DlgMonsterNewTalent.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterMorph.m_bShow )
	{
		m_DlgMain.m_DlgMonsterMorph.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterMorphResult.m_bShow )
	{
		m_DlgMain.m_DlgMonsterMorphResult.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterHatch.m_bShow )
	{
		m_DlgMain.m_DlgMonsterHatch.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTaskUpItem.m_bShow )
	{
		m_DlgMain.m_DlgTaskUpItem.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgFamilyNotice.m_bShow ) { m_DlgMain.m_DlgFamilyNotice.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgInsHelp.m_bShow )
	{
		m_DlgMain.m_DlgInsHelp.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEmbed.m_bShow )
	{
		m_DlgMain.m_DlgEmbed.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgImprove.m_bShow )
	{
		m_DlgMain.m_DlgImprove.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgSetup.m_bShow )
	{
		m_DlgMain.m_DlgSetup.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMsgSend.m_bShow )
	{
		m_DlgMain.m_DlgMsgSend.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMsgReceive.m_bShow )
	{
		m_DlgMain.m_DlgMsgReceive.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgNpcEquip.m_bShow )
	{
		m_DlgMain.m_DlgNpcEquip.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAnnounceUp.m_bShow )
	{
		m_DlgMain.m_DlgAnnounceUp.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAnnounceList.m_bShow )
	{
		bClosed = false ;
		m_DlgMain.m_DlgAnnounceList.EnableWindow ( false ) ;
	}
	if ( m_DlgMain.m_DlgPlayerTaskView.m_bShow )
	{
		m_DlgMain.m_DlgPlayerTaskView.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPlayerTaskUp.m_bShow )
	{
		m_DlgMain.m_DlgPlayerTaskUp.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPlayerTaskList.m_bShow )
	{
		m_DlgMain.m_DlgPlayerTaskList.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgDepot.m_bShow )
	{
		m_DlgMain.m_DlgDepot.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgNpcBuy.m_bShow )
	{
		m_DlgMain.m_DlgNpcBuy.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
	{
		m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonster.m_bShow )
	{
		m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEidolonRank.m_bShow )
	{
		m_DlgMain.m_DlgEidolonRank.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
	{
		m_DlgMain.m_DlgEnemyFriend.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgFriendShare.m_bShow ) { m_DlgMain.m_DlgFriendShare.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgQuery.m_bShow )
	{
		m_DlgMain.m_DlgQuery.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgKnightage.m_bShow )
	{
		m_DlgMain.m_DlgKnightage.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgGroup.IsWindowEnabled () )
	{
		m_DlgMain.m_DlgGroup.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTaskInfo.IsWindowEnabled () )
	{
		m_DlgMain.m_DlgTaskInfo.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTaskLog.IsWindowEnabled () )
	{
		m_DlgMain.m_DlgTaskLog.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgTask.m_bShow )
	{
		m_DlgTask.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgGroupInfo.IsWindowEnabled () )
	{
		m_DlgMain.m_DlgGroupInfo.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgGroup.m_bShow )
	{
		m_DlgMain.m_DlgGroup.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgDecide.m_bShow )
	{
		m_DlgDecide.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgTotemPotency.m_bShow ) { m_DlgTotemPotency.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgCost.m_bShow )
	{
		m_DlgCost.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgOccupyNotice.m_bShow )
	{
		m_DlgOccupyNotice.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgCastleMapEnter.m_bShow )
	{
		m_DlgCastleMapEnter.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgCastleMapBuy.m_bShow )
	{
		m_DlgCastleMapBuy.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgQueryRolePotency.m_bShow )
	{
		m_DlgMain.m_DlgQueryRolePotency.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPotencyOther.m_bShow ) { m_DlgMain.m_DlgPotencyOther.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgPotencyRank.m_bShow ) { m_DlgMain.m_DlgPotencyRank.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgCultivate.m_bShow )
	{
		m_DlgCultivate.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgCultivate.m_bShow )
	{
		m_DlgCultivate.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterBook.m_bShow )
	{
		m_DlgMain.m_DlgMonsterBook.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEudBook.m_bShow ) { m_DlgMain.m_DlgEudBook.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgCourtship.m_bShow )
	{
		m_DlgCourtship.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgHawk.m_bShow )
	{
		m_DlgMain.m_DlgHawk.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgShopAmount.m_bShow ) { m_DlgShopAmount.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgBillboardAdd.m_bShow )
	{
		m_DlgMain.m_DlgBillboardAdd.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPigeonQueue2.m_bShow )
	{
		m_DlgMain.m_DlgPigeonQueue2.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPigeonQueue3.m_bShow )
	{
		m_DlgMain.m_DlgPigeonQueue3.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMsg.m_bShow )
	{
		m_DlgMain.m_DlgMsg.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterScore.m_bShow )
	{
		m_DlgMain.m_DlgMonsterScore.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterScoreQuality.m_bShow )
	{
		m_DlgMain.m_DlgMonsterScoreQuality.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgSellToken.m_bShow )
	{
		m_DlgMain.m_DlgSellToken.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEmotion.m_bShow )
	{
		m_DlgMain.m_DlgEmotion.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAct.m_bShow )
	{
		m_DlgMain.m_DlgAct.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgExpBall.m_bShow )
	{
		m_DlgMain.m_DlgExpBall.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgPathFind.m_bShow ) { m_DlgMain.m_DlgPathFind.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgBoothTarget.m_bShow ) { m_DlgMain.m_DlgBoothTarget.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgStoneShop.m_bShow ) { m_DlgMain.m_DlgStoneShop.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudWanted.m_bShow ) { m_DlgMain.m_DlgEudWanted.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudPurchaseList.m_bShow ) { m_DlgMain.m_DlgEudPurchaseList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTrusteeship.m_bShow ) { m_DlgMain.m_DlgTrusteeship.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTrusteeMorph.m_bShow ) { m_DlgMain.m_DlgTrusteeMorph.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudemonRank.m_bShow ) { m_DlgMain.m_DlgEudemonRank.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgPetAnima.m_bShow ) { m_DlgMain.m_DlgPetAnima.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgSynAppoint.m_bShow )
	{
		m_DlgMain.m_DlgSynAppoint.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgSynColonel.m_bShow ) { m_DlgMain.m_DlgSynColonel.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgFamilyMaps.m_bShow ) { m_DlgMain.m_DlgFamilyMaps.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgFamilyMaps2.m_bShow ) { m_DlgMain.m_DlgFamilyMaps2.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgFamilyWarPrize.m_bShow ) { m_DlgMain.m_DlgFamilyWarPrize.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgOfferTaxis.m_bShow ) { m_DlgMain.m_DlgOfferTaxis.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgContributeRank.m_bShow ) { m_DlgMain.m_DlgContributeRank.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCodeProAward.m_bShow ) { m_DlgMain.m_DlgCodeProAward.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgNewsChannel.m_bShow ) { m_DlgMain.m_DlgNewsChannel.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgNewsList.m_bShow ) { m_DlgMain.m_DlgNewsList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgBoothReckon.m_bShow ) { m_DlgMain.m_DlgBoothReckon.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgInduct.m_bShow ) { m_DlgMain.m_DlgInduct.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgOfficerDatum.m_bShow ) { m_DlgMain.m_DlgOfficerDatum.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgSynName.m_bShow ) { m_DlgMain.m_DlgSynName.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgSynOfficer.m_bShow ) { m_DlgMain.m_DlgSynOfficer.EnableWindow ( false ) ; bClosed = false ; }
	{
		BOOL bShow515 = m_DlgMain.m_DlgSynPrompt.m_bShow ;
		if ( bShow515 )
		{
			m_DlgMain.m_DlgSynPrompt.EnableWindow ( false ) ; bClosed = false ;
			g_objHero.QuerySynPrompt ()->ClearPrompt () ;
		}
	}
	if ( m_DlgMain.m_DlgCorpsDonate.m_bShow ) { m_DlgMain.m_DlgCorpsDonate.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgContribute.m_bShow ) { m_DlgMain.m_DlgContribute.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgPetHuanSheng.m_bShow ) { m_DlgMain.m_DlgPetHuanSheng.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTotemTips.m_bShow ) { m_DlgMain.m_DlgTotemTips.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsDiplomacy.m_bShow ) { m_DlgMain.m_DlgCorpsDiplomacy.EnableWindow ( false ) ; bClosed = false ; }
	{
		BOOL bShow610 = m_DlgMain.m_DlgCorpsTotem.m_bShow ;
		int nMode610 = m_DlgMain.m_DlgCorpsTotem.m_nMode ;
		if ( bShow610 )
		{
			if ( nMode610 == 0 )
			{
				m_DlgMain.m_DlgCorpsTotem.EnableWindow ( false ) ;
				bClosed = false ;
			}
			else if ( nMode610 == 1 && nPost )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 469, 0 ) ;
				bClosed = false ;
			}
		}
	}
	if ( m_DlgMain.m_DlgEudCheckIn.m_bShow ) { m_DlgMain.m_DlgEudCheckIn.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsTotemDetail.m_bShow ) { m_DlgMain.m_DlgCorpsTotemDetail.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsMemberList.m_bShow ) { m_DlgMain.m_DlgCorpsMemberList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsRankChart.m_bShow ) { m_DlgMain.m_DlgCorpsRankChart.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgRoseRank.m_bShow ) { m_DlgMain.m_DlgRoseRank.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsAffiche.m_bShow ) { m_DlgMain.m_DlgCorpsAffiche.EnableWindow ( false ) ; bClosed = false ; }
	{
		if ( m_DlgMain.m_DlgCastleScene.m_bShow )
		{
			if ( m_DlgMain.m_DlgCastleScene.m_nType == 0 )
			{
				m_DlgMain.m_DlgCastleScene.EnableWindow ( false ) ;
				bClosed = false ;
			}
			else if ( m_DlgMain.m_DlgCastleScene.m_nType == 1 && nPost )
			{
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 469, 0 ) ;
				bClosed = false ;
			}
		}
	}
	if ( m_DlgMain.m_DlgReviveChoice.m_bShow )
	{
		m_DlgMain.m_DlgReviveChoice.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCastleBuild.m_bShow )
	{
		m_DlgMain.m_DlgCastleBuild.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCastleManage.m_bShow )
	{
		m_DlgMain.m_DlgCastleManage.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCastleEnter.m_bShow ) { m_DlgMain.m_DlgCastleEnter.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCastleBuildingList.m_bShow )
	{
		m_DlgMain.m_DlgCastleBuildingList.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCastleUpgrade.m_bShow )
	{
		m_DlgMain.m_DlgCastleUpgrade.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgToDoList.m_bShow )
	{
		m_DlgMain.m_DlgToDoList.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgToDoSummary.m_bShow )
	{
		m_DlgMain.m_DlgToDoSummary.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCorpsWar.m_bShow )
	{
		m_DlgMain.m_DlgCorpsWar.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgNobilityTop.m_bShow )
	{
		m_DlgMain.m_DlgNobilityTop.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCorpsNotice.m_bShow )
	{
		m_DlgMain.m_DlgCorpsNotice.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterDrop.m_bShow )
	{
		m_DlgMain.m_DlgMonsterDrop.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgMonsterDropStar.m_bShow )
	{
		m_DlgMain.m_DlgMonsterDropStar.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTaskNotice.m_bShow )
	{
		m_DlgMain.m_DlgTaskNotice.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgGetMagicStone.m_bShow )
	{
		m_DlgMain.m_DlgGetMagicStone.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTeleport.m_bShow ) { m_DlgMain.m_DlgTeleport.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTeleportList.m_bShow ) { m_DlgMain.m_DlgTeleportList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTeamPrompt.m_bShow ) { m_DlgMain.m_DlgTeamPrompt.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTeamList.m_bShow ) { m_DlgMain.m_DlgTeamList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTeamSearch.m_bShow )
	{
		m_DlgMain.m_DlgTeamSearch.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgTutor.m_bShow ) { m_DlgMain.m_DlgTutor.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgTutor2.m_bShow ) { m_DlgMain.m_DlgTutor2.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudemonRebirth.m_bShow ) { m_DlgMain.m_DlgEudemonRebirth.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCoachConfirm.m_bShow ) { m_DlgMain.m_DlgCoachConfirm.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCoachTip.m_bShow ) { m_DlgMain.m_DlgCoachTip.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEPClaim.m_bShow ) { m_DlgMain.m_DlgEPClaim.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCounsellorTutor.m_bShow ) { m_DlgMain.m_DlgCounsellorTutor.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCandidate.m_bShow )
	{
		m_DlgMain.m_DlgCandidate.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgCounsellor.m_bShow ) { m_DlgMain.m_DlgCounsellor.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCodeSubmit.m_bShow ) m_DlgMain.m_DlgCodeSubmit.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgLostStore.m_bShow ) m_DlgMain.m_DlgLostStore.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgRetrieveNotice.m_bShow ) m_DlgMain.m_DlgRetrieveNotice.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgPotencyTips.m_bShow ) m_DlgMain.m_DlgPotencyTips.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgPortalRequire.m_bShow ) { m_DlgMain.m_DlgPortalRequire.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgHuanSheng.m_bShow )
	{
		m_DlgMain.m_DlgHuanSheng.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgStarBreed.m_bShow ) { m_DlgMain.m_DlgStarBreed.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgStarOffer.m_bShow ) { m_DlgMain.m_DlgStarOffer.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgHuanSheng.m_bShow )
	{
		m_DlgMain.m_DlgHuanSheng.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAdEdit.m_bShow )
	{
		m_DlgMain.m_DlgAdEdit.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgAdItem.m_bShow )
	{
		m_DlgMain.m_DlgAdItem.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgJanissary.m_bShow )
	{
		m_DlgMain.m_DlgJanissary.EnableWindow ( false ) ;
		bClosed = false ;
	}
	if ( m_DlgMain.m_DlgEggExchange.m_bShow ) { m_DlgMain.m_DlgEggExchange.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgFamilyPrize.m_bShow ) { m_DlgMain.m_DlgFamilyPrize.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCardList.m_bShow ) { m_DlgMain.m_DlgCardList.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgEudemonOrb.m_bShow ) { m_DlgMain.m_DlgEudemonOrb.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgExePeople.m_bShow ) { m_DlgMain.m_DlgExePeople.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsAdBid.m_bShow ) { m_DlgMain.m_DlgCorpsAdBid.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsAdAmend.m_bShow ) { m_DlgMain.m_DlgCorpsAdAmend.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsAdIncome.m_bShow ) { m_DlgMain.m_DlgCorpsAdIncome.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgCorpsAd.m_bShow ) { m_DlgMain.m_DlgCorpsAd.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgVipShop.m_bShow ) { m_DlgMain.m_DlgVipShop.EnableWindow ( false ) ; bClosed = false ; }
	if ( m_DlgMain.m_DlgVipLottery.m_bShow )
	{
		m_DlgMain.m_DlgVipLottery.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgSeizeEntry.m_bShow )
			m_DlgMain.m_DlgSeizeEntry.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgSeizeEquip.m_bShow )
			m_DlgMain.m_DlgSeizeEquip.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgSeizeAward.m_bShow )
			m_DlgMain.m_DlgSeizeAward.EnableWindow ( false ) ;
		bClosed = false ;
	}
	return bClosed ;
}

void CMyShellDlg::SetQUseInfo ( int nPos, int nCell )
{
	QUseInfo* pInfo = NULL ;
	CMyGrid* pGrid = NULL ;
	if ( nCell != 0 )
	{
		if ( m_DlgMain.m_btRightPage == 0 )
			pGrid = &m_DlgMain.m_RightBox0 ;
		if ( pGrid != NULL && ( nCell == -1 || nCell == -2 ) )
		{
			int nIndex = pGrid->GetPickUpIndex () ;
			if ( nCell == -2 )
				nIndex = nPos ;
			for ( UINT i = 0; i < m_DlgMain.m_deqQUse.size (); i++ )
			{
				pInfo = m_DlgMain.m_deqQUse[i] ;
				if ( pInfo && pInfo->nPos == nIndex )
				{
					pGrid->RemoveIcon ( 1, nIndex - m_DlgMain.m_btRightPage * g_nQUseAmount, false ) ;
					pGrid->DelIconEffect ( 1, nIndex - m_DlgMain.m_btRightPage * g_nQUseAmount, "", false ) ;
					g_bPickUp = false ;
					pInfo->nCell = 0 ;
					pInfo->dwData = 0 ;
					pInfo->dwType = 0 ;
				}
			}
			return ;
		}
		MagicTypeInfo infoMagic ;
		nPos = m_DlgMain.m_btRightPage * g_nQUseAmount + nCell ;
		CPoint LineAndRow = pGrid->GetLineAndRow ( CPoint ( -1000, 0 ) ) ;
		for ( int i = 1; i <= LineAndRow.x; i++ )
		{
			for ( int j = 1; j <= LineAndRow.y; j++ )
			{
				if ( nPos == ( i - 1 ) * LineAndRow.y + j
					|| ( pGrid->GetGridAbleByIndex ( ( i - 1 ) * LineAndRow.y + j - 1 )
						&& pGrid->GetIconTypeID ( ( i - 1 ) * LineAndRow.y + j - 1 ) == m_IconTypeID ) )
					pGrid->RemoveIcon ( i, j, false ) ;
			}
		}
		if ( m_IconTypeID != 0 )
		{
			if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 )
				pGrid->InsertIcon ( 1, nCell, m_IconTypeID, nPos, ICON_TYPE_LIFESKILL, false ) ;
			else
				pGrid->InsertIcon ( 1, nCell, m_IconTypeID, nPos, ICON_TYPE_SKILL, false ) ;
		}
	}
	DWORD dwOldType = 0 ;
	DWORD dwOldData = 0 ;
	CombieSkillInfo* pCombie = g_objHero.GetCombieSkillByIndex ( m_IconTypeID - 1 ) ;
	for ( UINT i = 0; i < m_DlgMain.m_deqQUse.size (); i++ )
	{
		pInfo = m_DlgMain.m_deqQUse[i] ;
		if ( pInfo != NULL )
		{
			if ( pInfo->nPos <= m_DlgMain.m_btRightPage * g_nQUseAmount )
				continue ;
			if ( pInfo->nPos > ( m_DlgMain.m_btRightPage + 1 ) * g_nQUseAmount )
				break ;
		}
		if ( pCombie != NULL && pInfo != NULL && pInfo->dwType == 1 )
		{
			if ( pInfo->nCell == pCombie->idSkill )
			{
				if ( m_PickUpDlgID == 82 )
				{
					dwOldType = pInfo->dwType ;
					dwOldData = pInfo->dwData ;
				}
				pInfo->nCell = 0 ;
				pInfo->dwType = 0 ;
				pInfo->dwData = 0 ;
				break ;
			}
		}
		else if ( pInfo != NULL && pInfo->nCell == m_IconTypeID )
		{
			if ( m_PickUpDlgID == 82 )
			{
				dwOldType = pInfo->dwType ;
				dwOldData = pInfo->dwData ;
			}
			pInfo->nCell = 0 ;
			pInfo->dwType = 0 ;
			pInfo->dwData = 0 ;
			break ;
		}
	}
	UINT uIns ;
	for ( uIns = 0; uIns < m_DlgMain.m_deqQUse.size (); uIns++ )
	{
		pInfo = m_DlgMain.m_deqQUse[uIns] ;
		if ( pInfo && pInfo->nPos >= nPos )
			break ;
	}
	if ( pInfo != NULL && pInfo->nPos == nPos )
	{
		if ( m_DlgMain.m_DlgXp.m_bShow && nCell == g_nQUseXpCell )
		{
			m_DlgMain.m_infoXpQUse = *pInfo ;
			if ( pGrid != NULL )
				pGrid->AddIconEffect ( 1, g_nQUseXpCell, "interface052" ) ;
		}
	}
	else
	{
		pInfo = new QUseInfo ;
		pInfo->nPos = 0 ;
		pInfo->dwType = 0 ;
		pInfo->dwData = 0 ;
		pInfo->nCell = 0 ;
		pInfo->nPageCell = 0 ;
		m_DlgMain.m_deqQUse.insert ( m_DlgMain.m_deqQUse.begin () + uIns, pInfo ) ;
		if ( m_DlgMain.m_DlgXp.m_bShow && nCell == g_nQUseXpCell && pGrid != NULL )
			pGrid->AddIconEffect ( 1, g_nQUseXpCell, "interface052" ) ;
	}
	pInfo->nPos = nPos ;
	pInfo->nPageCell = nPos - m_DlgMain.m_btRightPage * g_nQUseAmount - 1 ;
	if ( m_PickUpDlgID == 77 )
	{
		pInfo->dwType = 1 ;
		CombieSkillInfo* pInfoCombie = g_objHero.GetCombieSkillByIndex ( m_IconTypeID - 1 ) ;
		if ( pInfoCombie == NULL )
		{
			::OutputDebugString ( "CombieSkill NULL" ) ;
			return ;
		}
		pInfo->nCell = pInfoCombie->idSkill ;
	}
	else if ( m_PickUpDlgID == 29 )
	{
		pInfo->dwType = ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_nCurTab == 3 ) ? 6 : 2 ;
		pInfo->nCell = m_IconTypeID ;
	}
	else if ( m_PickUpDlgID == 66 )
	{
		if ( m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.m_IdMonster != 0 )
		{
			pInfo->dwType = 3 ;
			pInfo->dwData = m_DlgMain.m_DlgMonster.m_DlgMonsterSkill.m_IdMonster ;
			pInfo->nCell = m_IconTypeID ;
		}
	}
	else if ( m_PickUpDlgID == 82 )
	{
		pInfo->dwType = dwOldType ;
		pInfo->dwData = dwOldData ;
		pInfo->nCell = m_IconTypeID ;
	}
	else if ( m_PickUpDlgID == 63 )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMonster.m_iCurMonster, PACKAGE_PET ) ;
		if ( pItem != NULL )
		{
			pInfo->dwType = 5 ;
			pInfo->dwData = pItem->GetID () ;
			pInfo->nCell = m_IconTypeID ;
		}
	}
	else
	{
		pInfo->dwType = m_DlgMain.m_infoXpQUse.dwType ;
		pInfo->dwData = m_DlgMain.m_infoXpQUse.dwData ;
		pInfo->nCell = m_IconTypeID ;
		if ( m_XpID == 0 && pGrid != NULL )
			pGrid->DelIconEffect ( 1, g_nQUseXpCell, "interface052", false ) ;
	}
}

void CMyShellDlg::SetDecideInfo ( int nType, const char* pszText, DWORD dwData, int nFlag )
{
	m_DlgDecide.SetInfo ( nType, pszText, dwData, nFlag ) ;
}

void CMyShellDlg::ShowMonsterMsg ( CItem* pItem, int x, int y )
{
	if ( pItem == NULL )
		return ;
	CMySize FontSize ;
	CMyBitmap::GetFontSize ( FontSize ) ;
	int nLineHeight = FontSize.iHeight * 2 ;
	if ( ( pItem->GetTypeID () % 10000000 ) / 10000 != 107 )
		return ;
	bool bShort = false ;
	int nLines ;
	if ( ( int )pItem->GetTypeID () % 10 == 0 && pItem->GetData274 () == 0
		&& !( 142 == m_dwMsgDlgOwner && g_objHero.GetMsg2050Data ( pItem->GetID () ) != NULL ) )
	{
		bShort = true ;
		nLines = 10 ;
	}
	else
	{
		if ( 142 == m_dwMsgDlgOwner && g_objHero.GetMsg2050Data ( pItem->GetID () ) != NULL )
			nLines = 15 ;
		else
			nLines = 14 ;
		if ( pItem->m_dwData390 )
			nLines++ ;
	}
	if ( pItem->TestStatus ( 0x40 ) )
		nLines += 3 ;
	int nHeight = nLines * nLineHeight + 20 ;
	m_dwData39607C = 279 ;
	m_dwData396080 = nHeight ;
	if ( x == -10000 && y == -10000 )
		return ;
	if ( x - 279 < 0 )
		x = x + 32 ;
	else
		x = x - 279 ;
	if ( nHeight + y > CMyBitmap::GetScreenHeight () )
	{
		y = y - nHeight + 32 ;
		if ( y < 0 )
			y = 0 ;
	}

	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rect ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, x, y, &rect, 279, nHeight, 0, 0 ) ;
		}
		CMyPos posPet ;
		posPet.x = x + 2 ;
		posPet.y = y + 2 ;
		m_objSimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, 0, 0 ) ;
	}
	IAni* pAniStyle = GameDataSetQuery()->GetDataAni ( g_strControlAni, "PetStyle01", EXIGENCE_IMMEDIATE ) ;
	if ( pAniStyle != NULL )
		pAniStyle->Show ( pItem->GetGem1 () - 1, x + 10, y + 10, 0, 0 ) ;
	if ( ( int )pItem->GetData0B4 () > 0 )
	{
		char szLevel[256] = "" ;
		pItem->GetPetLevelText ( 16, szLevel ) ;
		IAni* pAniLevel = GameDataSetQuery()->GetDataAni ( g_strControlAni, szLevel, EXIGENCE_IMMEDIATE ) ;
		if ( pAniLevel != NULL )
			pAniLevel->Show ( 2, x + 30, y + 10, 0, 0 ) ;
	}

	if ( pItem->m_dwData390 )
	{
		IAni* pAniSpecial = GameDataSetQuery()->GetDataAni ( g_strControlAni, "Petespecialbuy", EXIGENCE_IMMEDIATE ) ;
		if ( pAniSpecial != NULL )
			pAniSpecial->Show ( 1, x + 10, y + 40, 0, 0 ) ;
	}

	int nX = x + 15 ;
	int nY = y + 15 ;
	char szMsg[256] ;
	if ( pItem->TestStatus ( 0x40 ) )
	{
		for ( int i = 0; i < 3; i++ )
		{
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 143308 + i ) ) ;
			CMyBitmap::ShowString ( nX + 130, nY, 0xffff0000, szMsg, NULL, 12, false ) ;
			nY += nLineHeight ;
		}
	}
	if ( pItem->GetData2AC () == 0 )
		sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 141001 ), GameDataSetQuery()->GetStr ( 140028 ) ) ;
	else
		sprintf ( szMsg, "%s%d", GameDataSetQuery()->GetStr ( 141001 ), pItem->GetData2AC () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141002 ), pItem->GetAmountLimit () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141003 ), pItem->GetWarGhostExp (), pItem->GetOriginalAmountLimit () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	CItem::EudemonInfo* pEudemon = NULL ;
	__int64 i64NextExp = 0 ;
	__int64 i64Exp = 0 ;
	if ( bShort )
	{
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141008 ), pItem->GetAmount () ) ;
		CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		nY += nLineHeight ;
		pEudemon = pItem->QueryEudemonInfo () ;
		i64NextExp = g_objHero.GetNextLevelExp ( pEudemon ? pEudemon->m_dwData31C : 1, pItem->GetAmountLimit () ) ;
		if ( i64NextExp == 0 )
			sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 141016 ), GameDataSetQuery()->GetStr ( 100168 ) ) ;
		else
		{
			pEudemon = pItem->QueryEudemonInfo () ;
			i64Exp = pEudemon ? ( ( ( __int64 )pEudemon->m_dwData34 << 32 ) | pEudemon->m_dwData30 ) : 0 ;
			double dPercent = Int64MulDiv ( i64Exp, i64NextExp, 100000 ) * 0.001 ;
			sprintf ( szMsg, "%s%0.2f%%", GameDataSetQuery()->GetStr ( 141016 ), dPercent ) ;
		}
		CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		nY += nLineHeight ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141014 ), pItem->GetName () ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141012 ), pItem->GetData2BC () / 100 % 100, pItem->GetData2BC () % 100 ) ;
		CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		nY += nLineHeight ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141017 ), pItem->GetData2C4 () ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141013 ), pItem->GetData2C0 () % 100 ) ;
		CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		nY += nLineHeight ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141018 ), pItem->GetData2B8 () / 100 % 100, pItem->GetData2B8 () % 100 ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		if ( pItem->m_dwData390 )
		{
			int nMaskLen = 20 ;
			CMyShellDlg::ShowMaskInfo ( pItem->GetMaskText ( 6 ), nX + 130, nY, nMaskLen, TRUE, 0xff0000 ) ;
		}
		nY += nLineHeight ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141019 ), pItem->GetData2C0 () / 100 % 100 ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		nY += nLineHeight ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141021 ), pItem->GetData0B4 () ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
		return ;
	}
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141004 ), pItem->GetMinAttack (), pItem->GetMaxAttack () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141005 ), pItem->GetDefense () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141006 ), pItem->GetMagicAttackModify (), pItem->GetMaxMagicAttack () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141007 ), pItem->GetTypeMagicDefence () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141014 ), pItem->GetName () ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141008 ), pItem->GetAmount () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141015 ), pItem->GetData274 () ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141009 ), pItem->GetTypeLuck () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	pEudemon = pItem->QueryEudemonInfo () ;
	i64NextExp = g_objHero.GetNextLevelExp ( pEudemon ? pEudemon->m_dwData31C : 1, pItem->GetAmountLimit () ) ;
	if ( i64NextExp == 0 )
		sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 141016 ), GameDataSetQuery()->GetStr ( 100168 ) ) ;
	else
	{
		pEudemon = pItem->QueryEudemonInfo () ;
		i64Exp = pEudemon ? ( ( ( __int64 )pEudemon->m_dwData34 << 32 ) | pEudemon->m_dwData30 ) : 0 ;
		double dPercent = Int64MulDiv ( i64Exp, i64NextExp, 100000 ) * 0.001 ;
		sprintf ( szMsg, "%s%0.2f%%", GameDataSetQuery()->GetStr ( 141016 ), dPercent ) ;
	}
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, "%s%s", GameDataSetQuery()->GetStr ( 141010 ), pItem->GetRankName () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141017 ), pItem->GetData2C4 () ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141018 ), pItem->GetData2B8 () / 100 % 100, pItem->GetData2B8 () % 100 ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141012 ), pItem->GetData2BC () / 100 % 100, pItem->GetData2BC () % 100 ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141019 ), pItem->GetData2C0 () / 100 % 100 ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141013 ), pItem->GetData2C0 () % 100 ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141021 ), pItem->GetData0B4 () ) ;
	CMyBitmap::ShowString ( nX + 130, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	nY += nLineHeight ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141020 ), pItem->GetData2C0 () / 100 % 100 ) ;
	CMyBitmap::ShowString ( nX, nY, 0xffffffff, szMsg, NULL, 12, false ) ;
	int nTantle[5] ;
	nTantle[0] = pItem->GetMagic1 () ;
	nTantle[1] = pItem->GetMagic2 () ;
	nTantle[2] = pItem->GetMagic3 () ;
	nTantle[3] = pItem->GetData2B4 () ;
	nTantle[4] = pItem->GetData2B5 () ;
	std::vector<int> setTantle ;
	for ( int i = 0; i < 5; i++ )
	{
		if ( nTantle[i] > 0 && nTantle[i] < 255 )
			setTantle.push_back ( nTantle[i] ) ;
	}
	for ( int i = 0; i < 5; i++ )
	{
		if ( nTantle[i] == 255 )
			setTantle.push_back ( nTantle[i] ) ;
	}
	int nIconX = nX + 55 ;
	for ( UINT i = 0; i < setTantle.size (); i++ )
	{
		if ( setTantle[i] != 0 )
		{
			IAni* pIcon = RoleDataQuery()->GetPetTantleIcon ( setTantle[i], EXIGENCE_NORMAL ) ;
			if ( pIcon != NULL )
			{
				pIcon->ShowEx ( 0, nIconX, nY, NULL, 15, 15, 0, 0 ) ;
				nIconX += 20 ;
			}
		}
	}
	if ( pItem->m_dwData390 )
	{
		int nMaskLen = 20 ;
		CMyShellDlg::ShowMaskInfo ( pItem->GetMaskText ( 6 ), nX + 130, nY, nMaskLen, TRUE, 0xff0000 ) ;
	}
	nY += nLineHeight ;
	if ( 142 == m_dwMsgDlgOwner && g_objHero.GetMsg2050Data ( pItem->GetID () ) != NULL )
	{
		int nSum = 0 ;
		if ( g_objHero.GetMsg2050Data ( pItem->GetID () ) != NULL )
		{
			nSum = CMyShellDlg::GetPetScoreSum ( false, pItem ) ;
		}
		else
		{
			nSum = CMyShellDlg::GetPetScoreSum ( true, NULL ) ;
		}
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161357 ), nSum ) ;
		CMyBitmap::ShowString ( nX, nY, 0xffff00, szMsg, NULL, 12, false ) ;
	}
}

void CMyShellDlg::ShowSeizedMoney ( FEATUREHUB_SEIZED* pInfo, int nPosX, int nPosY )
{
	if ( pInfo == NULL )
		return ;
	char szMsg[32][256] ;
	memset ( szMsg, 0, sizeof ( szMsg ) ) ;
	int nMaxLen = 0 ;
	int nLine = 0 ;
	if ( pInfo->nData28 == 1 )
	{
		sprintf ( szMsg[0], GameDataSetQuery()->GetStr ( 190032 ) ) ;
		sprintf ( szMsg[1], GameDataSetQuery()->GetStr ( 190034 ), pInfo->szName ) ;
		sprintf ( szMsg[2], GameDataSetQuery()->GetStr ( 190035 ) ) ;
		nLine = 3 ;
	}
	else if ( pInfo->nData28 == 2 )
	{
		sprintf ( szMsg[0], GameDataSetQuery()->GetStr ( 190036 ), pInfo->dwData8 ) ;
		sprintf ( szMsg[1], GameDataSetQuery()->GetStr ( 190037 ), pInfo->szName ) ;
		nLine = 2 ;
	}
	for ( int i = 0; i < nLine; i++ )
	{
		if ( strlen ( szMsg[i] ) > ( size_t )nMaxLen )
			nMaxLen = strlen ( szMsg[i] ) + 1 ;
	}
	CMySize FontSize ;
	CMyBitmap::GetFontSize ( FontSize ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rect ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nPosX - 3, nPosY - 3, &rect, nMaxLen * FontSize.iWidth + 5, nLine * ( FontSize.iHeight + 2 ) + 10, 0, 0 ) ;
		}
	}
	if ( pInfo->nData28 == 1 )
	{
		int i ;
		for ( i = 0; i < 2; i++ )
			CMyShellDlg::ShowMaskInfo ( szMsg[i], nPosX, nPosY + i * ( FontSize.iHeight + 2 ), nMaxLen, TRUE, 0xff0000 ) ;
		for ( ; i < nLine; i++ )
			CMyShellDlg::ShowMaskInfo ( szMsg[i], nPosX, nPosY + i * ( FontSize.iHeight + 2 ), nMaxLen, TRUE, 0xffff00 ) ;
	}
	else if ( pInfo->nData28 == 2 )
	{
		CMyShellDlg::ShowMaskInfo ( szMsg[0], nPosX, nPosY + FontSize.iHeight + 2, nMaxLen, TRUE, 0xffffff ) ;
		CMyShellDlg::ShowMaskInfo ( szMsg[1], nPosX, nPosY + FontSize.iHeight * 2 + 4, nMaxLen, TRUE, 0xffff00 ) ;
	}
}

void CMyShellDlg::UseItemTo ( CPlayer* pTarget )
{
	if ( pTarget == NULL )
		return ;
	if ( !pTarget->IsPlayer () && !pTarget->IsMonster () && !pTarget->IsPet () )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_IconRealID, true ) ;
	if ( pItem == NULL )
		return ;
	m_dwData17BCA8 = pTarget->GetID () ;
	m_dwData17BCAC = pItem->GetID () ;
	if ( pItem->IsExpcrystal () || pItem->IsMedicaAttribute () || pItem->IsEudLock ()
		|| ( pItem->IsAddEudRebornTimes () && pTarget->IsPet () ) )
	{
		this->PostMessage ( WM_MY_MESSAGE, 80, ( ( CPet* ) pTarget )->GetItemID () ) ;
		return ;
	}
	if ( pItem->IsMoonBoxCommon () )
		return ;
	if ( pItem->IsMedicaEudStar () )
	{
		if ( !pTarget->IsMonster () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142200 ) ) ;
			return ;
		}
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType ( pTarget->GetMonsterTypeId () ) ;
		if ( pInfo )
		{
			if ( ( int ) pInfo->dwReserved[0] > 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142201 ) ) ;
				return ;
			}
			if ( g_objHero.GetLev () + 10 < pTarget->GetLev () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142202 ) ) ;
				return ;
			}
		}
	}
	else if ( pItem->IsMedicaEletric () )
	{
		if ( pTarget->IsPet () )
		{
			if ( !pTarget->IsMyPet () )
				::PostCmd ( ::CMD_NORMAL + 197, 142221 ) ;
		}
		else
			::PostCmd ( ::CMD_NORMAL + 197, 142220 ) ;
		return ;
	}
	if ( pTarget->IsMyPet () )
	{
		CPet* pPet = ( CPet* ) g_objHero.GetPetRole ( pTarget->GetID () ) ;
		if ( pPet )
			CMyShellDlg::UseItemToEudemon ( pItem, pPet ) ;
		return ;
	}
	g_objHero.UseItem ( pItem->GetID (), pTarget->GetID () ) ;
	CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
}

void CMyShellDlg::UseItemToEudemon ( CItem* pItem, CPet* pPet )
{
	if ( pPet == NULL )
		return ;
	CItem* pPetItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
	if ( pPetItem == NULL )
		return ;
	if ( pItem->IsMedicaEletric () )
	{
		if ( !g_objHero.GetPetRole ( pPet->GetID () ) )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 142222 ) ;
			return ;
		}
		if ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () <= 0 )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 142223 ) ;
			return ;
		}
		if ( pPetItem->GetAmountLimit () > 1 )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 142224 ) ;
			return ;
		}
		if ( pPetItem->GetGem1 () == 5 )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 142225 ) ;
			return ;
		}
		char szMsg[255] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 142226 ) ) ;
		m_DlgConfirm.SetConfirmDlg ( 83, szMsg, 0 ) ;
	}
	else if ( pItem->IsMedicaEudRelive () )
	{
		if ( !pPetItem->IsMonsterDie () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142261 ) ) ;
			return ;
		}
		g_objHero.UseItem ( pItem->GetID (), pPet->GetID () ) ;
	}
	else
		g_objHero.UseItem ( pItem->GetID (), pPet->GetID () ) ;
	CMyShellDlg::SetCmd ( CMD_NORMAL ) ;
}

void CMyShellDlg::ProcessLoginAnswer ()
{
	const char* pszMsg	=g_objEntrance.GetLastMsg();
	if ( !pszMsg )
		return ;
	if ( 0 == _stricmp ( REPLAY_OK_STR, pszMsg ) )
	{
		CMyShellDlg::StartGame () ;
		if ( g_uStatus == 0x3F6 )
			g_uStatus = _STATUS_LOGIN ;
		return ;
	}
	if ( 0 == _stricmp ( NEW_ROLE_STR, pszMsg ) )
	{
		g_uStatus = _STATUS_NONE ;
		m_DlgLogin.m_bLogin = false ;
		m_DlgLogin.ShowWindow ( SW_HIDE ) ;
		m_DlgRoleCreate.EnableWindow ( true ) ;
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, ON_LOGIN_NEW, 0 ) ;
		return ;
	}
	if ( 0 == _stricmp ( "ROLE_RESUME_ERR", pszMsg ) )
	{
		m_DlgRoleResumeErr.EnableWindow ( true ) ;
		g_uStatus = 0x3F7 ;
		return ;
	}
	if ( FeatureHubQuery ()->GetData19C () )
	{
		g_objEntrance.ClearMsg () ;
		g_objEntrance.AddMsg ( GameDataSetQuery()->GetStr ( 161315 ) ) ;
	}
	::MessageBox ( NULL, pszMsg, "Error", MB_OK|MB_ICONERROR ) ;
	m_DlgLogin.m_bLogin = false ;
	m_DlgLogin.m_dwLoginTime = TimeGet () ;
	g_uStatus = _STATUS_NONE ;
	if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () ) { m_pDlgMindCompete->SetHeight ( 1 ) ; m_pDlgMindCompete->ShowWindow ( SW_HIDE ) ; } if ( m_DlgMain.m_DlgBoothAdBar.m_bShow ) { m_DlgMain.m_DlgBoothAdBar.SetHeight ( 1 ) ; m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ; }
	if ( m_DlgMain.m_DlgItemLockTip.IsWindowEnabled () || m_DlgMain.m_DlgItemLockTip.m_bShow )
		m_DlgMain.m_DlgItemLockTip.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgItemLockList.IsWindowEnabled () || m_DlgMain.m_DlgItemLockList.m_bShow )
		m_DlgMain.m_DlgItemLockList.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgTraderApply.IsWindowEnabled () || m_DlgMain.m_DlgTraderApply.m_bShow )
		m_DlgMain.m_DlgTraderApply.EnableWindow ( false ) ;
	if ( m_DlgMain.m_DlgCardShow.IsWindowEnabled () || m_DlgMain.m_DlgCardShow.m_bShow )
		m_DlgMain.m_DlgCardShow.EnableWindow ( false ) ;
	m_DlgLogin.ShowWindow ( SW_SHOW ) ;
	m_DlgLogin.SetFocus () ;
}

void CMyShellDlg::ShowTextTip ( const char* pszText )
{
	if ( !pszText )
		return ;
	std::vector<std::string> setLine ;
	CutText ( pszText, 10, &setLine ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nX = m_MsgDlgPnt.x - sizeFont.iWidth * 20 / 2 ;
	int nLines = ( int ) setLine.size () ;
	int nY = m_MsgDlgPnt.y - ( sizeFont.iHeight + 2 ) * nLines - sizeFont.iHeight ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rect ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nX, nY, &rect, sizeFont.iWidth * 20 + 4, ( sizeFont.iHeight + 2 ) * nLines + 4, 0, 0 ) ;
		}
	}
	for ( UINT i = 0; i < setLine.size (); i ++ )
		CMyBitmap::ShowString ( nX + 2, nY + 2 + ( sizeFont.iHeight + 2 ) * i, 0xffffff, setLine[i].c_str (), NULL, 0, 0 ) ;
}

void CMyShellDlg::OnBtnVipSign ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	m_DlgMain.OpenDlg476 () ;
}

void CMyShellDlg::OnImgFaceColor ()
{
	m_dwData39A0A8 = ( m_dwData39A0A8 + 1 ) % 3 ;
}

void CMyShellDlg::ShowItem6288Faces ()
{
	int nAmount = g_objHero.GetItem6288Amount () ;
	if ( nAmount <= 0 )
		return ;
	CRect rect ;
	::GetWindowRect ( m_ImgData3993CC.m_hWnd, &rect ) ;
	CMyShellDlg::ScreenToClient ( &rect ) ;
	CPoint pntMouse ;
	::GetCursorPos ( &pntMouse ) ;
	::ScreenToClient ( m_hWnd, &pntMouse ) ;
	int nGap = atoi ( GameDataSetQuery()->GetStr ( 143311 ) ) ;
	rect.right = rect.left + 50 ;
	for ( int i = 0; i < nAmount; i ++ )
	{
		CItem* pItem = g_objHero.GetItem6288 ( i ) ;
		if ( !pItem )
			continue ;
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType ( pItem->m_dwWarGhostExp ) ;
		if ( !pInfo )
			continue ;
		char szText[255] = "" ;
		const MonsterFaceInfo* pFace = RoleDataQueryEx()->GetMonsterFaceInfo ( pInfo->dwReserved[2] ) ;
		if ( pFace )
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni ( "ani/common.ani", pFace->strAni.c_str (), EXIGENCE_IMMEDIATE ) ;
			if ( pAni )
				pAni->Show ( 0, rect.left, rect.top ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 142551 ), pFace->strFace.c_str () ) ;
		}
		if ( ::PtInRect ( &rect, pntMouse ) )
		{
			int nTipY = rect.top - 5 ;
			CMySize sizeFont ;
			CMyBitmap::GetFontSize ( sizeFont ) ;
			IAni* pAniBack = GameDataSetQuery()->GetDataAni ( g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pAniBack != NULL )
			{
				CMyBitmap* pBmp = pAniBack->GetFrame ( 0 ) ;
				if ( pBmp != NULL )
				{
					int nBmpHeight = pBmp->GetHeight () ;
					int nBmpWidth = pBmp->GetWidth () ;
					CRect rectBmp ( 0, 0, nBmpWidth, nBmpHeight ) ;
					pAniBack->ShowEx ( 0, rect.left - 2, nTipY - 10, &rectBmp, ( int ) strlen ( szText ) * sizeFont.iWidth + 4, sizeFont.iHeight + 4, 0, 0 ) ;
				}
			}
			CMyBitmap::ShowString ( rect.left, nTipY - 8, 0xffffffff, szText, NULL, 0, 0 ) ;
		}
		int nCount = g_objHero.QueryMonsterFace ()->GetCount ( pInfo->dwReserved[2], false ) ;
		if ( nCount == -1 )
			nCount = pItem->m_dwData318 ;
		DWORD dwKill = ( DWORD ) nCount - pItem->m_dwData318 ;
		if ( dwKill >= pItem->m_dwAvailabeTime )
			dwKill = pItem->m_dwAvailabeTime ;
		sprintf ( szText, "%d/%d", dwKill, pItem->m_dwAvailabeTime ) ;
		DWORD dwColor[3] = { 0xff4bc862, 0xffffb400, 0xff004eff } ;
		char szFont[64] ;
		strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
		CMyBitmap::ShowString ( rect.left + nGap, rect.top + 8, dwColor[m_dwData39A0A8], szText, szFont, 18, 0 ) ;
		::OffsetRect ( &rect, ( int ) ( ( ( DWORD ) strlen ( szText ) * 18 ) >> 1 ) + nGap + 2, 0 ) ;
	}
}

void CMyShellDlg::ShowQueryTips ()
{
	const struct { int nIndex ; OBJID idStr ; } setTip[2] = { { 0, 142553 }, { 1, 143360 } } ;
	for ( int i = 0; i < 2; i ++ )
	{
		CMyPos posQuery = g_objGameMsg.GetQueryPos ( setTip[i].nIndex ) ;
		CRect rect ( 0, posQuery.y, 20, posQuery.y + 20 ) ;
		CPoint pntMouse ;
		::GetCursorPos ( &pntMouse ) ;
		::ScreenToClient ( m_hWnd, &pntMouse ) ;
		if ( ::PtInRect ( &rect, pntMouse ) )
			ShowTipText ( GameDataSetQuery()->GetStr ( setTip[i].idStr ), rect.left, posQuery.y + 5, 8, 0xffffffff, 0 ) ;
	}
}

int CMyShellDlg::GetDayBonus ( int nDay )
{
	int nBonus = 0 ;
	if ( nDay <= 0 )
		return 0 ;
	int nCycleDay = nDay % 28 ;
	if ( nCycleDay % 28 == 0 )
		nBonus = 300 ;
	else if ( nCycleDay % 21 == 0 )
		nBonus = 200 ;
	else if ( nCycleDay % 14 == 0 )
		nBonus = 100 ;
	else if ( nCycleDay % 7 == 0 )
		nBonus = 50 ;
	return nBonus ;
}

void CMyShellDlg::OnMyMessageEx ( WPARAM wParam, LPARAM lParam )
{
	switch ( wParam )
	{
	case 443:
		m_DlgMain.m_DlgFriendShare.EnableWindow ( false ) ;
		break ;
	case 444:
		{
			BOOL bDlg644Show = m_DlgMain.m_DlgFriendShare.m_bShow ;
			if ( bDlg644Show )
			{
				m_DlgMain.m_DlgFriendShare.EnableWindow ( false ) ;
				break ;
			}
			m_DlgMain.OpenDlg644 () ;
			FeatureHubQuery ()->SendDataArrayD9 () ;
		}
		break ;
	case 527:
		m_DlgMain.ToggleDlg606 () ;
		break ;
	case 555:
		{
			BOOL bDlg489Show = m_DlgMain.m_DlgOfferTaxis.m_bShow ;
			if ( bDlg489Show )
			{
				m_DlgMain.m_DlgOfferTaxis.m_nPage = 0 ;
			}
		}
		break ;
	case 562:
		{
			if ( m_DlgMain.m_DlgCorpsAffiche.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = 187 ;
			m_DlgMain.m_DlgCorpsAffiche.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsAffiche.m_nMode = lParam ;
			m_DlgMain.m_DlgCorpsAffiche.Refresh () ;
		}
		break ;
	case 563:
		{
			if ( m_DlgMain.m_DlgCastleScene.m_bShow )
			{
				m_DlgMain.m_DlgCastleScene.m_bAfficheDetail = false ;
			}
		}
		break ;
	case 564:
		{
			if ( m_DlgMain.m_DlgCorpsAffiche.m_bShow )
			{
				m_DlgMain.m_DlgCorpsAffiche.EnableWindow ( false ) ;
			}
		}
		break ;
	case 565:
		if ( lParam )
		{
			char szUrl[256] = "" ;
			RoleDataQueryEx ()->GetCompatibleText ( "20001", szUrl, 255 ) ;
			if ( szUrl[0] )
				::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		else
			m_DlgConfirm.SetConfirmDlg ( 225, NULL, 0 ) ;
		break ;
	case 566:
		if ( lParam == 1 )
		{
			if ( g_objHero.GetMoney () < 100000 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145580 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				break ;
			}
			g_objHero.QueryNobility ()->SendMsg1032Act0C () ;
		}
		else if ( lParam == 2 )
		{
			m_DlgCastleMapEnter.SetCastleInfo () ;
		}
		break ;
	case 567:
		if ( lParam == 0 )
		{
			NobilityCastleMapInfo* pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
			DWORD dwPrice = ( DWORD ) ( ( ( ( __int64 ) pInfo->dwData2C << 32 ) | pInfo->dwData28 ) / 73000 ) ;
			if ( g_objHero.GetEmoney () < dwPrice )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141798 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
				break ;
			}
			char szMsg[255] = "" ;
			char szTotal[30] = "" ;
			char szEmoney[30] = "" ;
			pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
			_ui64toa ( ( ( unsigned __int64 ) pInfo->dwData2C << 32 ) | pInfo->dwData28, szTotal, 10 ) ;
			pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
			double dEmoney = ( double ) ( ( ( __int64 ) pInfo->dwData2C << 32 ) | pInfo->dwData28 ) * 1.3698630136986302e-05 ;
			int nEmoney = ( int ) dEmoney ;
			if ( dEmoney - nEmoney > 1e-11 )
				dEmoney += 1.0 ;
			_itoa ( ( int ) dEmoney, szEmoney, 10 ) ;
			InsertComma ( szTotal ) ;
			InsertComma ( szEmoney ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 121009 ), szEmoney, szTotal ) ;
			m_DlgConfirm.SetConfirmDlg ( 442, szMsg, 0 ) ;
			break ;
		}
		if ( g_objHero.QueryNobility ()->IsCastleMapOwner () )
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
			if ( !pPlayer )
				break ;
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 121010 ), pPlayer->GetName () ) ;
			g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		}
		else
			g_objHero.QueryNobility ()->SendMsg1032Act05 ( 1 ) ;
		break ;
	case 568:
		if ( g_objHero.QueryNobility ()->IsCastleMapOwner () )
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
			if ( !pPlayer )
				break ;
			char szMsg[255] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 121010 ), pPlayer->GetName () ) ;
			g_objGameMsg.AddMsg ( szMsg, _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		}
		else
			g_objHero.QueryNobility ()->SendMsg1032Act05 ( 0 ) ;
		break ;
	case 569:
		{
			char szMsg[255] = "" ;
			char szEmoney[30] = "" ;
			char szTotal[30] = "" ;
			NobilityCastleMapInfo* pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
			if ( !pInfo )
				break ;
			_ui64toa ( ( ( unsigned __int64 ) pInfo->dwData2C << 32 ) | pInfo->dwData28, szTotal, 10 ) ;
			double dEmoney = ( double ) ( ( ( __int64 ) pInfo->dwData2C << 32 ) | pInfo->dwData28 ) * 1.3698630136986302e-05 ;
			int nEmoney = ( int ) dEmoney ;
			if ( dEmoney - nEmoney > 1e-11 )
				dEmoney += 1.0 ;
			_itoa ( ( int ) dEmoney, szEmoney, 10 ) ;
			InsertComma ( szTotal ) ;
			InsertComma ( szEmoney ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 121008 ), szTotal, szEmoney ) ;
			m_DlgConfirm.SetConfirmDlg ( 441, szMsg, 0 ) ;
		}
		break ;
	case 570:
		if ( lParam == 0 )
		{
			char szAmount[255] = "" ;
			char szMsg[255] = "" ;
			_ui64toa ( g_objHero.QueryNobility ()->GetCastleMapInfo ()->dwData30, szAmount, 10 ) ;
			InsertComma ( szAmount ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 121011 ), szAmount ) ;
			m_DlgConfirm.SetConfirmDlg ( 443, szMsg, 0 ) ;
		}
		else
			g_objHero.QueryNobility ()->SendMsg1032Act06 () ;
		break ;
	case 571:
		if ( g_objHero.QueryNobility ()->IsCastleMapOwner () )
		{
			m_DlgMain.OpenInvest ( 5 ) ;
		}
		else
		{
			m_DlgMain.OpenInvest ( 6 ) ;
		}
		break ;
	case 572:
	case 578:
		CorpsWarQuery ()->Join () ;
		break ;
	case 574:
		{
			char szMsg[256] = "" ;
			if ( lParam == 0 )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160750 ) ) ;
			else if ( lParam == 1 )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160751 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 530, szMsg, lParam ) ;
		}
		break ;
	case 575:
		{
			std::vector<OBJID> setType ;
			MyGameDataImpQuery ()->ListItemTypeOfClass ( "SynWarRebornItemByEmoney", setType ) ;
			if ( setType.size () == 0 )
				break ;
			ItemTypeInfo infoType ;
			if ( !CItem::s_ItemData.GetItemTypeInfo ( setType[0], infoType ) )
				break ;
			if ( g_objHero.GetEmoney () < infoType.dwData188 )
			{
				::PostCmd ( ::CMD_NORMAL + 197, 145903 ) ;
				break ;
			}
			if ( lParam == 0 )
				CorpsWarQuery ()->AnswerB ( 0, 0 ) ;
			else if ( lParam == 1 )
			{
				CorpsWarQuery ()->StartRevive ( m_DlgMain.m_DlgReviveChoice.m_idDeadPet, true, false ) ;
			}
		}
		break ;
	case 576:
		if ( !( BYTE ) CorpsWarQuery ()->IsCmdEmpty () )
			CorpsWarQuery ()->ProcessCmd () ;
		else
		{
			m_DlgMain.m_DlgReviveChoice.EnableWindow ( false ) ;
		}
		break ;
	case 577:
		m_DlgConfirm.SetConfirmDlg ( 531, NULL, 0 ) ;
		break ;
	case 579:
		CMyShellDlg::ConfirmBuyItemType ( lParam, 1 ) ;
		break ;
	case 580:
		CMyShellDlg::ConfirmBuyItemType ( lParam, 0 ) ;
		break ;
	case 581:
		g_objHero.BuyItem ( lParam, 1, 1352, 0 ) ;
		break ;
	case 582:
		g_objHero.BuyItem ( lParam, 1, 1351, 2 ) ;
		break ;
	case 584:
		{
			if ( m_DlgMain.m_DlgCastleBuildingList.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = 194 ;
			m_DlgMain.m_DlgCastleBuildingList.EnableWindow ( true ) ;
			CRect rect, rectBase ;
			m_DlgMain.m_DlgCastleBuildingList.GetDlgRect ( rect ) ;
			m_DlgMain.m_DlgCastleUpgrade.GetDlgRect ( rectBase ) ;
			CMyShellDlg::ScreenToClient ( &rectBase ) ;
			m_DlgMain.m_DlgCastleBuildingList.MoveWindow ( rectBase.right, rectBase.top, rect.Width (), rect.Height (), true ) ;
			m_DlgMain.m_DlgCastleBuildingList.ShowPage () ;
		}
		break ;
	case 585:
		{
			BOOL bDlg627ChildShow = m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.m_bShow ;
			if ( !bDlg627ChildShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 192 ;
				m_DlgMain.m_DlgCastleManage.EnableWindow ( true ) ;
				m_DlgMain.m_DlgCastleManage.SelectTab ( CASTLEMANAGE_TAB_BUILDING ) ;
			}
			m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.SelectObj ( lParam ) ;
		}
		break ;
	case 586:
		if ( CastleManagerQuery ()->GetObj ( lParam ) )
			CastleManagerQuery ()->SetEffectFlag ( 4, lParam ) ;
		break ;
	case 588:
		{
			if ( !m_DlgMain.m_DlgCastleUpgrade.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 195 ;
				m_DlgMain.m_DlgCastleUpgrade.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgCastleUpgrade.Refresh () ;
		}
		break ;
	case 589:
		CastleManagerQuery ()->DelRemoveTask ( lParam ) ;
		break ;
	case 590:
		if ( CastleManagerQuery ()->GetData24C () == 0 )
			CMyShellDlg::OnMyMessage ( 0, 0 ) ;
		else if ( CastleManagerQuery ()->GetData24C () == 1 )
			CMyShellDlg::OnMyMessage ( 1, 0 ) ;
		else if ( CastleManagerQuery ()->GetData24C () == 2 )
		{
			CMyShellDlg::OnMyMessage ( 129, 3 ) ;
			m_DlgMain.m_DlgOfflineExercise.EnableWindow ( false ) ;
		}
		break ;
	case 591:
		if ( lParam == 0 )
		{
			if ( g_objShop.GetShopType () & 0x10 )
				g_objShop.SetShopType ( 0 ) ;
		}
		else
			g_objShop.SetShopType ( lParam ) ;
		break ;
	case 592:
		{
			char szUrl[256] = "" ;
			RoleDataQueryEx ()->GetCompatibleText ( "20002", szUrl, 255 ) ;
			if ( szUrl[0] )
				::ShellExecuteA ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		break ;
	case 593:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160906 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 541, szMsg, 0 ) ;
		}
		break ;
	case 594:
		{
			DWORD dwData1E3AC4 = m_DlgMain.m_DlgEudBook.m_idOpenType, dwData1E3AC8 = m_DlgMain.m_DlgEudBook.m_nOpenLevel ;
			g_objHero.SendAction2673 ( dwData1E3AC4, ( USHORT ) dwData1E3AC8 ) ;
			m_DlgMain.m_DlgEudBook.OpenSeal () ;
		}
		break ;
	case 595:
		{
			if ( m_DlgMain.m_DlgToDoList.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurLDlgID = 198 ;
			m_DlgMain.m_uCurMDlgID = 198 ;
			m_DlgMain.m_uCurRDlgID = 198 ;
			m_DlgMain.m_DlgToDoList.EnableWindow ( true ) ;
			m_DlgMain.m_DlgToDoList.Refresh () ;
		}
		break ;
	case 596:
		FeatureHubQuery ()->SendName174 ( m_DlgConfirm.GetConfirmText (), lParam ) ;
		break ;
	case 597:
		{
			ItemTypeInfo infoType ;
			CItem::s_ItemData.GetItemTypeInfo ( lParam, infoType ) ;
			m_DlgConfirm.SetConfirmDlg ( 444, infoType.szName.GetString (), 0 ) ;
		}
		break ;
	case 598:
		m_DlgMain.OpenDlg646 ( lParam ) ;
		break ;
	case 599:
		{
			if ( lParam == 1 && !m_DlgMain.m_DlgTeleport.IsPicking () )
				break ;
			m_DlgMain.m_DlgTeleport.SetMode ( lParam ) ;
		}
		break ;
	case 600:
		m_DlgMain.m_DlgTeleportList.EnableWindow ( false ) ;
		break ;
	case 601:
		m_DlgMain.m_DlgTeleport.EnableWindow ( false ) ;
		break ;
	case 602:
		if ( m_DlgMain.m_DlgCorpsWar.m_bShow )
		{
			m_DlgMain.m_DlgCorpsWar.EnableWindow ( false ) ;
			break ;
		}
		CorpsWarQuery ()->Query () ;
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.CloseCurDlg ( 2 ) ;
		m_DlgMain.m_uCurLDlgID = 200 ;
		m_DlgMain.m_uCurMDlgID = 200 ;
		m_DlgMain.m_uCurRDlgID = 200 ;
		m_DlgMain.m_DlgCorpsWar.EnableWindow ( true ) ;
		m_DlgMain.m_DlgCorpsWar.Refresh () ;
		break ;
	case 603:
		if ( m_DlgMain.m_DlgCorpsWar.m_bShow )
			m_DlgMain.m_DlgCorpsWar.EnableWindow ( false ) ;
		break ;
	case 604:
		{
			char szMsg[256] = "" ;
			DWORD dwData18[2] = { 0, 0 } ;
			DWORD dwData10 = 0 ;
			if ( lParam == 0 )
			{
				m_DlgMain.m_DlgNobilityDonate.GetDonation ( ( __int64* )dwData18, &dwData10 ) ;
			}
			else
			{
				m_DlgMain.m_DlgNobilityList.GetDonation ( ( __int64* )dwData18, &dwData10 ) ;
			}
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161017 ), dwData18[0], dwData18[1], dwData10 ) ;
			m_DlgConfirm.SetConfirmDlg ( 542, szMsg, dwData10 ) ;
		}
		break ;
	case 606:
		{
			if ( m_DlgMain.m_DlgNobilityTop.m_bShow )
			{
				m_DlgMain.m_DlgNobilityTop.EnableWindow ( false ) ;
			}
		}
		break ;
	case 616:
		m_DlgLogin.ShowWindow ( SW_SHOW ) ;
		m_DlgLogin.SetFocus () ;
		g_uStatus = _STATUS_NONE ;
		break ;
	case 617:
		{
			if ( !m_DlgMain.m_DlgEudemonRebirth.m_bShow )
			{
				CRect rect ; m_DlgMain.m_DlgTutor.GetDlgRect ( rect ) ; CPoint pnt ( rect.right, rect.top ) ;
				::ScreenToClient ( GetSafeHwnd (), &pnt ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 201 ;
				CRect rectDlg ; m_DlgMain.m_DlgEudemonRebirth.GetDlgRect ( rectDlg ) ;
				m_DlgMain.m_DlgEudemonRebirth.EnableWindow ( true ) ;
				m_DlgMain.m_DlgEudemonRebirth.MoveWindow ( pnt.x + 20, pnt.y, rectDlg.Width (), rectDlg.Height (), 1 ) ;
				m_DlgMain.m_DlgEudemonRebirth.Refresh () ;
			}
			else
			{
				m_DlgMain.m_DlgEudemonRebirth.Refresh () ;
			}
		}
		break ;
	case 618:
		{
			FEATUREHUB_MEMBER* pMember = NULL ;
			if ( m_DlgMain.m_DlgTutor.IsListA4 () )
				pMember = FeatureHubQuery ()->FindMemberA4 ( lParam ) ;
			else if ( m_DlgMain.m_DlgTutor.IsListB4 () )
				pMember = FeatureHubQuery ()->FindMemberB4 ( lParam ) ;
			else
				break ;
			if ( !pMember )
				break ;
			CPoint pnt ( 510, 150 ) ;
			::ClientToScreen ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, &pnt ) ;
			ChaterInfoMgrQuery ()->OpenSession ( pMember->strName.c_str (), pMember->dwData4, 0, pnt.x, pnt.y ) ;
		}
		break ;
	case 621:
		if ( lParam == -1 )
		{
			m_DlgMain.m_DlgTutor.EnableWindow ( false ) ;
			break ;
		}
		{
			if ( !m_DlgMain.m_DlgTutor.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 203 ;
				m_DlgMain.m_DlgTutor.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgTutor.Refresh () ;
		}
		break ;
	case 622:
		m_DlgMain.m_DlgTutor.m_nNextMode = lParam ;
		break ;
	case 623:
		g_objHero.TeacherApply ( lParam ) ;
		break ;
	case 624:
		{
			if ( !m_DlgMain.m_DlgTutor2.IsListC4 () )
				break ;
			FEATUREHUB_MEMBER* pMember = FeatureHubQuery ()->FindMemberC4 ( lParam ) ;
			if ( !pMember )
				break ;
			CPoint pnt ( 510, 150 ) ;
			::ClientToScreen ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, &pnt ) ;
			ChaterInfoMgrQuery ()->OpenSession ( pMember->strName.c_str (), pMember->dwData4, 0, pnt.x, pnt.y ) ;
		}
		break ;
	case 625:
		{
			TUTORTYPE_INFO* pType = MyGameDataImpQuery ()->GetTutorType ( g_objHero.GetTutorLevel () + 2 ) ;
			if ( !pType )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161209 ), g_objHero.GetTutorLevel () + 2, ( int ) pType->usExpNeed / 6 ) ;
			m_DlgConfirm.SetConfirmDlg ( 547, szMsg, 0 ) ;
		}
		break ;
	case 626:
		FeatureHubQuery ()->Send1032_6A () ;
		break ;
	case 628:
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.m_bShow )
			break ;
		m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.EnableWindow ( true ) ;
		m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.SetMonster ( m_DlgMain.m_DlgMonsterScoreQuality.m_idItem, m_DlgMain.m_DlgMonsterScoreQuality.m_nSource, m_DlgMain.m_DlgMonsterScoreQuality.m_nIndex ) ;
		break ;
	case 629:
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.m_bShow )
			break ;
		m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.EnableWindow ( true ) ;
		m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.SetMonster ( m_DlgMain.m_DlgMonsterScoreQuality.m_idItem, m_DlgMain.m_DlgMonsterScoreQuality.m_nSource, m_DlgMain.m_DlgMonsterScoreQuality.m_nIndex ) ;
		break ;
	case 630:
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_bShow )
			break ;
		m_DlgMain.m_DlgMonsterScoreQuality.EnableWindow ( true ) ;
		m_DlgMain.m_DlgMonsterScoreQuality.SetMonster ( m_DlgMain.m_DlgMonsterScoreQuality.m_idItem, m_DlgMain.m_DlgMonsterScoreQuality.m_nSource, m_DlgMain.m_DlgMonsterScoreQuality.m_nIndex ) ;
		break ;
	case 631:
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_bShow )
			m_DlgMain.m_DlgMonsterScoreQuality.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.m_bShow )
			m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreBase.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.m_bShow )
			m_DlgMain.m_DlgMonsterScoreQuality.m_DlgScoreGrow.EnableWindow ( false ) ;
		break ;
	case 632:
		{
			if ( m_DlgMain.m_DlgToDoSummary.m_bShow || m_DlgMain.m_DlgToDoList.m_bShow )
			{
				m_BtnData396F50.EnableWindow ( false ) ;
				break ;
			}
			int nCompatible = 0 ;
			RoleDataQueryEx ()->GetCompatible ( "10003", &nCompatible ) ;
			if ( nCompatible != 1 )
				break ;
			if ( !g_objHero.QueryInstruct ()->HasInfoC8 () )
				break ;
			m_BtnData396F50.EnableWindow ( true ) ;
		}
		break ;
	case 633:
		{
			const char* pszUrl = GameDataSetQuery()->GetStr ( lParam ) ;
			if ( !pszUrl )
				break ;
			if ( _stricmp ( pszUrl, "null" ) == 0 )
				break ;
			CShellExecuteThread objThread ;
			objThread.Execute ( NULL, NULL, pszUrl, NULL, NULL, SW_SHOW ) ;
		}
		break ;
	case 634:
		m_DlgConfirm.SetConfirmDlg ( 548, GameDataSetQuery()->GetStr ( 161254 ), 0 ) ;
		break ;
	case 635:
		{
			std::string strName = m_DlgMain.m_DlgToDoList.GetAutoRun () ;
			MapDestinationInfo info ;
			DWORD idMap = 0 ;
			if ( RoleDataQueryEx ()->GetMapDestination ( g_objGameMap.GetID (), strName, &info, &idMap ) )
			{
				if ( m_DlgMain.m_DlgToDoList.m_bShow )
					m_DlgMain.m_DlgToDoList.EnableWindow ( false ) ;
				m_DlgMain.m_DlgPathFind.m_nDestX = info.dwData[1] ; m_DlgMain.m_DlgPathFind.m_nDestY = info.dwData[2] ;
				m_DlgMain.m_DlgPathFind.m_strDest = info.szName ;
				::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 332, 0 ) ;
			}
			else
			{
				GameMapFileInfo* pInfo = GetGameMapFile ( idMap ) ;
				if ( pInfo )
				{
					char szMsg[256] = "" ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161255 ), pInfo->strName.c_str (), pInfo->strName.c_str () ) ;
					m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
				}
			}
		}
		break ;
	case 645:
		if ( FeatureHubQuery ()->PopEntry16C () )
			break ;
		m_DlgMain.m_DlgRetrieveNotice.EnableWindow ( false ) ;
		break ;
	case 646:
		{
			char szAccount[128] = "" ;
			m_DlgLogin.m_strAccount.GetString ( szAccount, 128 ) ;
			if ( strlen ( szAccount ) == 0 )
				break ;
			char szKey[128] = "" ;
			strcpy ( szKey, GameDataSetQuery()->GetStr ( 161316 ) ) ;
			int nData15C ;
			DWORD dwData160, dwData164, dwData168 ;
			FeatureHubQuery ()->GetData15C ( &nData15C, &dwData160, &dwData164, &dwData168 ) ;
			char szData[256] = "" ;
			sprintf ( szData, "%u", dwData168 ) ;
			char szSign[256] = "" ;
			sprintf ( szSign, "%s%s%s222154-457741-6685-554", szKey, szAccount, szData ) ;
			const char* pszDigest = ::MD5StringHex ( szSign ) ;
			if ( !pszDigest )
				break ;
			if ( strlen ( pszDigest ) == 0 )
				break ;
			char szUrl[1024] = "" ;
			sprintf ( szUrl, GameDataSetQuery()->GetStr ( 161317 ), szAccount, szKey, pszDigest, szData ) ;
			CShellExecuteThread objThread ;
			objThread.Execute ( NULL, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
		}
		break ;
	case 648:
		if ( m_DlgMain.m_DlgNpcBuy.m_bShow )
			m_DlgMain.m_DlgNpcBuy.EnableWindow ( false ) ;
		if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
		if ( !m_DlgMain.m_DlgQuery.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = 4 ;
			m_DlgMain.m_DlgQuery.EnableWindow ( true ) ;
			m_DlgMain.m_DlgQuery.PopupCurChk () ;
			m_DlgMain.m_DlgQuery.m_ChkEquip.SetCheckValue ( 1 ) ;
			m_DlgMain.m_DlgQuery.m_btCurChildDlgID = 0 ;
		}
		else if ( m_DlgMain.m_DlgQuery.m_btCurChildDlgID != 0 )
		{
			m_DlgMain.m_DlgQuery.PopupCurChk () ;
			m_DlgMain.m_DlgQuery.HideCurDlg ( m_DlgMain.m_DlgQuery.m_btCurChildDlgID ) ;
			m_DlgMain.m_DlgQuery.m_btCurChildDlgID = 0 ;
			m_DlgMain.m_DlgQuery.m_ChkEquip.SetCheckValue ( 1 ) ;
			m_DlgMain.m_DlgQuery.ShowCurDlg ( 0 ) ;
		}
		break ;
	case 649:
		if ( !m_DlgMain.m_DlgMonster.m_bShow )
		{
			m_DlgMain.OnMainMonster () ;
			if ( !m_DlgMain.m_DlgMonster.m_bShow )
				break ;
		}
		m_DlgMain.m_DlgMonster.OnChkList () ;
		break ;
	case 650:
		if ( !m_DlgMain.m_DlgKnightage.m_bShow )
		{
			m_DlgMain.OnMainFaction () ;
			if ( !m_DlgMain.m_DlgKnightage.m_bShow )
				break ;
		}
		if ( m_DlgMain.m_DlgKnightage.GetCurDlg () == -1 )
			m_DlgMain.m_DlgKnightage.OnChkFamily () ;
		else
			m_DlgMain.m_DlgKnightage.OnChkBase () ;
		break ;
	case 652:
		{
			if ( !m_DlgMain.m_DlgPotencyTips.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 651 ;
				m_DlgMain.m_DlgPotencyTips.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgPotencyTips.Set ( lParam & 0xFFFF, ( DWORD ) lParam >> 16 ) ;
		}
		break ;
	case 654:
		if ( m_pDlgMindCompete && m_pDlgMindCompete->IsWindowVisible () )
			m_pDlgMindCompete->ShowSponsor () ;
		break ;
	case 660:
		{
			if ( !m_DlgMain.m_DlgJanissary.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurRDlgID = 215 ;
				m_DlgMain.m_DlgJanissary.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgJanissary.SetText ( lParam ) ;
		}
		break ;
	case 661:
		{
			HATCH_EXCHANGE_INFO* pData = m_DlgMain.m_DlgHatchBatch.GetExchangeInfo () ;
			if ( !pData )
				break ;
			char szMsg[256] = "" ;
			if ( lParam == 1 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161375 ), pData->nCost ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
			else if ( lParam == 2 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129411 ), pData->nAmount, pData->nCost ) ;
				m_DlgConfirm.SetConfirmDlg ( 549, szMsg, 0 ) ;
			}
			else if ( lParam == 3 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129412 ), pData->nAmount ) ;
				m_DlgConfirm.SetConfirmDlg ( 550, szMsg, 0 ) ;
			}
		}
		break ;
	case 671:
		if ( lParam == 1 )
		{
			m_DlgMain.m_DlgCorpsMemberList.SetTargetName ( m_DlgMain.m_DlgSynName.GetName () ) ;
		}
		else if ( lParam == 2 )
		{
			m_DlgMain.m_DlgCorpsMemberList.m_idMember = m_DlgMain.m_DlgSynName.m_idTarget ; m_DlgMain.m_DlgCorpsMemberList.m_nMode = m_DlgMain.m_DlgSynName.m_nMode ;
		}
		break ;
	case 674:
		{
			BOOL bDlg612Show = m_DlgMain.m_DlgCorpsMemberList.m_bShow ;
			if ( bDlg612Show )
			{
				m_DlgMain.m_DlgCorpsMemberList.EnableWindow ( false ) ;
				break ;
			}
			g_objHero.SetSynListIndex ( -1 ) ;
			g_objHero.ClearSynMember () ;
			g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), 1, 1 ) ;
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 547, 0 ) ;
		}
		break ;
	case 675:
		{
			BOOL bDlg522Show = m_DlgMain.m_DlgSynName.m_bShow ;
			if ( bDlg522Show )
			{
				m_DlgMain.m_DlgSynName.EnableWindow ( false ) ;
			}
		}
		break ;
	case 676:
		{
			BOOL bDlg489Show = m_DlgMain.m_DlgOfferTaxis.m_bShow ;
			if ( bDlg489Show )
			{
				m_DlgMain.m_DlgOfferTaxis.EnableWindow ( false ) ;
				break ;
			}
			if ( lParam == 0 )
				g_objHero.SendName106 ( 1, 0 ) ;
			else if ( lParam == 1 )
			{
				g_objHero.ClearRecord2780 () ;
				g_objHero.QuerySynAttr ( g_objHero.m_idData6360 ) ;
				g_objHero.SendName111 ( 1, g_objHero.m_idData6360, 0 ) ;
			}
			::PostMessage ( m_hWnd, WM_MY_MESSAGE, 471, 1 ) ;
		}
		break ;
	case 677:
	case 685:
		if ( m_uCmd == CMD_DATA33 )
		{
			CItem* pItem = NULL ;
			if ( wParam == 677 )
			{
				pItem = g_objHero.GetEquipment ( m_DlgMain.m_DlgQuery.m_DlgEquip.GetSelPosition () ) ;
			}
			else if ( wParam == 685 )
				pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetMouseMoveIndex (), 0 ) ;
			if ( !pItem || !pItem->IsEquipment () )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161423 ), 0 ) ;
				break ;
			}
			if ( pItem->TestStatus ( 0x40 ) )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161419 ), 0 ) ;
			else if ( pItem->TestData340 ( 4 ) )
				m_DlgConfirm.SetConfirmDlg ( 553, GameDataSetQuery()->GetStr ( 161421 ), pItem->GetID () ) ;
			else if ( pItem->TestData340 ( 2 ) )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161420 ), 0 ) ;
			else
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 161422 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 551, szMsg, pItem->GetID () ) ;
			}
		}
		else if ( m_uCmd == CMD_DATA34 )
		{
			CItem* pItem = NULL ;
			if ( wParam == 677 )
			{
				pItem = g_objHero.GetEquipment ( m_DlgMain.m_DlgQuery.m_DlgEquip.GetSelPosition () ) ;
			}
			else if ( wParam == 685 )
				pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetMouseMoveIndex (), 0 ) ;
			if ( !pItem || !pItem->IsEquipment () )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161443 ), 0 ) ;
				break ;
			}
			if ( pItem->TestData340 ( 1 ) )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161445 ), 0 ) ;
			else if ( pItem->TestData340 ( 4 ) )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161444 ), 0 ) ;
			else if ( pItem->TestStatus ( 0x40 ) )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161453 ), 0 ) ;
			else if ( pItem->TestData340 ( 2 ) )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161446 ), pItem->GetName () ) ;
				m_DlgConfirm.SetConfirmDlg ( 555, szMsg, pItem->GetID () ) ;
			}
		}
		break ;
	case 678:
		{
			DWORD idItem = g_objHero.GetMap1884ByClass ( "EquipBinder" ) ;
			CItem* pBinder = g_objHero.GetItem ( idItem, true ) ;
			CItem* pItem = g_objHero.GetItem ( lParam, false ) ;
			if ( !pBinder || !pItem )
				break ;
			FeatureHubQuery ()->SendItem120 ( lParam, idItem ) ;
			m_uCmd = CMD_NORMAL ;
		}
		break ;
	case 680:
		{
			std::string strText = m_DlgMain.m_DlgItemLockTip.GetPartnerName () ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161437 ), strText.c_str () ) ;
			m_DlgConfirm.SetConfirmDlg ( 552, szMsg, lParam ) ;
		}
		break ;
	case 681:
		if ( g_objHero.GetFriend ( lParam, 1 ) )
			g_objHero.BreakOffFriend ( lParam, 1 ) ;
		break ;
	case 682:
		m_DlgConfirm.SetConfirmDlg ( 554, GameDataSetQuery()->GetStr ( 161421 ), 0 ) ;
		break ;
	case 683:
		{
			DWORD dwData10 = 0 ;
			DWORD dwData0C = 0 ;
			m_DlgMain.m_DlgItemLockTip.GetUnlockData ( &dwData10, &dwData0C ) ;
			if ( dwData0C == 0 )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161440 ), 0 ) ;
				break ;
			}
			FeatureHubQuery ()->SendItem120 ( dwData10, dwData0C ) ;
		}
		break ;
	case 684:
		{
			DWORD idItem = g_objHero.GetMap1884ByClass ( "EquipReleaseBind" ) ;
			CItem* pReleaser = g_objHero.GetItem ( idItem, true ) ;
			CItem* pItem = g_objHero.GetItem ( lParam, false ) ;
			if ( !pReleaser || !pItem )
				break ;
			FeatureHubQuery ()->SendItem121 ( lParam, idItem ) ;
			m_uCmd = CMD_NORMAL ;
		}
		break ;
	case 686:
		m_DlgConfirm.SetConfirmDlg ( 556, GameDataSetQuery()->GetStr ( 161494 ), 0 ) ;
		break ;
	case 687:
		m_DlgConfirm.SetConfirmDlg ( 557, GameDataSetQuery()->GetStr ( 161495 ), 0 ) ;
		break ;
	case 688:
		FeatureHubQuery ()->SendNameEF () ;
		break ;
	case 689:
		FeatureHubQuery ()->SendNameEF2 () ;
		break ;
	case 690:
		{
			if ( m_DlgMain.m_DlgFamilyPrize.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 226 ;
			m_DlgMain.m_DlgFamilyPrize.EnableWindow ( true ) ;
			m_DlgMain.m_DlgFamilyPrize.SetMode ( lParam ) ;
		}
		break ;
	case 691:
		if ( lParam == 0 )
		{
			char szMsg[256] = "" ;
			strncpy ( szMsg, GameDataSetQuery()->GetStr ( 161544 ), 255 ) ;
			m_DlgConfirm.SetConfirmDlg ( 558, szMsg, 0 ) ;
		}
		else if ( lParam == 1 )
		{
			char szMsg[256] = "" ;
			strncpy ( szMsg, GameDataSetQuery()->GetStr ( 161545 ), 255 ) ;
			m_DlgConfirm.SetConfirmDlg ( 558, szMsg, 1 ) ;
		}
		break ;
	case 692:
		{
			BOOL bEnough = FALSE ;
			if ( lParam == 0 )
				bEnough = ( g_objHero.GetEmoney () >= 135 ) ;
			else if ( lParam == 1 )
				bEnough = ( g_objHero.GetEmoney () >= 675 ) ;
			else
				break ;
			if ( !bEnough )
			{
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161546 ), 0 ) ;
				break ;
			}
			DWORD dwData = m_DlgMain.m_DlgFamilyWar.GetOccupyMap () ;
			FeatureHubQuery ()->SendMsg2051Act22 ( dwData ) ;
		}
		break ;
	case 693:
		if ( FeatureHubQuery ()->GetEntry328Amount () == 1 )
			m_BtnData39621C.ChangeImage ( ( char* ) GameDataSetQuery()->GetStr ( 161556 ) ) ;
		else if ( FeatureHubQuery ()->GetEntry328Amount () == 2 )
			m_BtnData39621C.ChangeImage ( ( char* ) GameDataSetQuery()->GetStr ( 161557 ) ) ;
		else if ( FeatureHubQuery ()->GetEntry328Amount () > 2 )
			m_BtnData39621C.ChangeImage ( ( char* ) GameDataSetQuery()->GetStr ( 161558 ) ) ;
		if ( FeatureHubQuery ()->GetEntry328Amount () <= 0 )
			break ;
		if ( !m_BtnData39621C.IsWindowEnabled () )
			m_BtnData39621C.EnableWindow ( true ) ;
		{
			BOOL bDlg682Show = m_DlgMain.m_DlgCardList.m_bShow ;
			if ( bDlg682Show )
			{
				m_DlgMain.m_DlgCardList.ShowPage () ;
			}
		}
		break ;
	case 694:
		{
			BOOL bDlg682Show = m_DlgMain.m_DlgCardList.m_bShow ;
			if ( !bDlg682Show )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 227 ;
				m_DlgMain.m_DlgCardList.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgCardList.ShowPage () ;
		}
		break ;
	case 695:
		::PostCmd ( ::CMD_NORMAL + 477, 0 ) ;
		break ;
	case 713:
		if ( !m_DlgMain.m_DlgCorpsAd.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 232 ;
			m_DlgMain.m_DlgCorpsAd.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsAd.SetInfo () ;
		}
		break ;
	case 714:
		if ( !m_DlgMain.m_DlgCorpsAdBid.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 229 ;
			m_DlgMain.m_DlgCorpsAdBid.EnableWindow ( true ) ;
		}
		m_DlgMain.m_DlgCorpsAdBid.SetInfo () ;
		break ;
	case 715:
		if ( !m_DlgMain.m_DlgCorpsAdAmend.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 230 ;
			m_DlgMain.m_DlgCorpsAdAmend.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsAdAmend.SetInfo () ;
		}
		break ;
	case 716:
		if ( !m_DlgMain.m_DlgCorpsAdIncome.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 231 ;
			m_DlgMain.m_DlgCorpsAdIncome.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsAdIncome.SetInfo () ;
		}
		break ;
	case 719:
		{
			char szMsg[256] = "" ;
			__int64 i64Money = 0 ;
			DWORD dwEmoney = 0 ;
			if ( lParam == 0 )
				m_DlgMain.m_DlgNobilityDonate.GetDonation ( &i64Money, &dwEmoney ) ;
			else
				m_DlgMain.m_DlgNobilityList.GetDonation ( &i64Money, &dwEmoney ) ;
			char szMoney[64] = "" ;
			_i64toa ( i64Money, szMoney, 10 ) ;
			InsertComma ( szMoney ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 190012 ), szMoney, dwEmoney ) ;
			m_DlgConfirm.SetConfirmDlg ( 801, szMsg, ( DWORD ) i64Money ) ;
		}
		break ;
	case 720:
		{
			int nEmoney = ( int )ceil ( ( double )( __int64 )( DWORD )lParam * 1.369863e-05f ) ;
			char szMoney[64] = "" ;
			_ultoa ( lParam, szMoney, 10 ) ;
			InsertComma ( szMoney ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 190013 ), nEmoney, szMoney ) ;
			m_DlgConfirm.SetConfirmDlg ( 802, szMsg, nEmoney ) ;
		}
		break ;
	case 721:
		if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
			m_DlgMain.m_DlgNobilityDonate.EnableWindow ( false ) ;
		else if ( m_DlgMain.m_DlgNobilityList.m_bShow )
			m_DlgMain.m_DlgNobilityList.EnableWindow ( false ) ;
		break ;
	case 723:
		m_DlgConfirm.SetConfirmDlg ( 701, GameDataSetQuery()->GetStr ( 200001 ), 0 ) ;
		break ;
	case 724:
		m_DlgConfirm.SetConfirmDlg ( 702, GameDataSetQuery()->GetStr ( 200002 ), 0 ) ;
		break ;
	case 731:
		if ( !m_DlgMain.m_DlgVipLottery.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.m_uCurLDlgID = 236 ;
			m_DlgMain.m_DlgVipLottery.EnableWindow ( true ) ;
			m_DlgMain.m_DlgVipLottery.SetInfo () ;
		}
		break ;
	case 732:
		m_DlgMain.OpenDlg476 () ;
		break ;
	default:
		break ;
	}
}

void CMyShellDlg::WindowProcEx ( WPARAM wParam, LPARAM lParam )
{
	switch ( wParam )
	{
	case 717:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127210 ), 0 ) ;
		break ;
	case 718:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 190018 ), 0 ) ;
		break ;
	case ::CMD_NORMAL + 495:
		if ( lParam == -1 )
		{
			if ( m_DlgMain.m_DlgVipShop.m_bShow )
				m_DlgMain.m_DlgVipShop.InitGoods () ;
		}
		else
		{
			m_DlgMain.CloseCurDlg ( 0 ) ;
			if ( m_DlgMain.m_DlgVip.m_bShow )
				m_DlgMain.m_DlgVip.EnableWindow ( false ) ;
			m_DlgMain.m_uCurLDlgID = 228 ;
			if ( m_DlgMain.m_DlgOfflineExercise.m_bShow )
				m_DlgMain.m_DlgOfflineExercise.EnableWindow ( false ) ;
			if ( !m_DlgMain.m_DlgVipShop.m_bShow )
				m_DlgMain.m_DlgVipShop.EnableWindow ( true ) ;
		}
		break ;
	case ::CMD_NORMAL + 496:
		if ( m_DlgMain.m_DlgVipShop.m_bShow )
		{
			if ( lParam )
			{
				m_DlgMain.m_DlgVipShop.SetBagPos ( m_DlgMain.m_DlgMpcGoods.m_bShow ) ;
				m_DlgMain.m_DlgVipShop.OnBuyOk () ;
			}
			else
				m_DlgMain.m_DlgVipShop.OnBuyFail () ;
		}
		break ;
	case ::CMD_NORMAL + 445:
		m_DlgConfirm.SetConfirmDlg ( 439 ) ;
		break ;
	case ::CMD_NORMAL + 446:
		m_DlgCastleMapEnter.SetCastleInfo () ;
		break ;
	case ::CMD_NORMAL + 447:
		m_DlgCastleMapBuy.SetCastleMapInfo () ;
		break ;
	case ::CMD_NORMAL + 448:
		{
			NobilityInfo40* pInfo = g_objHero.QueryNobility ()->GetInfo40 () ;
			if ( !pInfo )
				break ;
			if ( pInfo->dwData10 == 0 )
			{
				CastleManagerQuery ()->SetData244 ( 0 ) ;
				::PostCmd ( ::CMD_NORMAL + 846, 0 ) ;
			}
			else
				m_DlgConfirm.SetConfirmDlg ( 440, pInfo->strName.c_str (), 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 449:
		{
			NobilityInfo30* pInfo = g_objHero.QueryNobility ()->GetInfo30 () ;
			if ( !pInfo )
				break ;
			unsigned __int64 i64Data0 = ( ( unsigned __int64 ) pInfo->dwData4 << 32 ) | pInfo->dwData0 ;
			unsigned __int64 i64Data8 = ( ( unsigned __int64 ) pInfo->dwData0C << 32 ) | pInfo->dwData8 ;
			m_DlgMain.m_DlgInvest.SetInfo ( i64Data0, i64Data8 ) ;
		}
		break ;
	case ::CMD_NORMAL + 450:
		m_DlgMain.ShowDlg640 () ;
		break ;
	case ::CMD_NORMAL + 451:
		if ( m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 4 )
		{
			m_DlgMain.m_DlgEnemyFriend.SetContactList ( 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 452:
		{
			if ( strlen ( g_objHero.GetContactApplyName () ) == 0 )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127342 ), g_objHero.GetContactApplyName () ) ;
			CMyShellDlg::SetDecideInfo ( 9, szMsg, lParam, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 453:
		if ( m_DlgMain.m_DlgMsgReceive.m_bShow )
			m_DlgMain.m_DlgMsgReceive.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgMsgSend.m_bShow )
			m_DlgMain.m_DlgMsgSend.EnableWindow ( false ) ;
		g_objHero.SetContactQueryReturn () ;
		m_DlgMain.m_DlgEnemyFriend.SetEnemyState () ;
		break ;
	case ::CMD_NORMAL + 454:
		m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127346 ), 0 ) ;
		break ;
	case ::CMD_NORMAL + 455:
		if ( !g_objGameMap.IsAnyLimitFlag () )
		{
			if ( g_objHero.m_objTeam.GetMemberInfoAmount () == 0 )
			{
				m_DlgMain.m_DlgTeamPrompt.EnableWindow ( true ) ;
			}
			else if ( g_objHero.IsTeamLeader () )
				::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x264, 0 ) ;
		}
		else
		{
			if ( m_DlgMain.m_DlgTeamPrompt.IsWindowEnabled () ) m_DlgMain.m_DlgTeamPrompt.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgTeamList.IsWindowEnabled () ) m_DlgMain.m_DlgTeamList.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgTeamSearch.IsWindowEnabled () )
				m_DlgMain.m_DlgTeamSearch.EnableWindow ( false ) ;
		}
		break ;
	case ::CMD_NORMAL + 456:
		if ( lParam == 1 )
		{
			if ( m_DlgMain.m_DlgTeamList.IsWindowEnabled () ) m_DlgMain.m_DlgTeamList.Refresh () ; else m_DlgMain.m_DlgTeamList.EnableWindow ( true ) ;
		}
		else
		{
			m_DlgMain.m_DlgTeamList.EnableWindow ( false ) ;
		}
		break ;
	case ::CMD_NORMAL + 457:
		if ( lParam == 1 )
		{
			if ( m_DlgMain.m_DlgTeamSearch.IsWindowEnabled () )
				m_DlgMain.m_DlgTeamSearch.UpdateList () ;
			else
				m_DlgMain.m_DlgTeamSearch.EnableWindow ( true ) ;
		}
		else if ( lParam == 0 )
		{
			m_DlgMain.m_DlgTeamSearch.EnableWindow ( false ) ;
		}
		break ;
	case ::CMD_NORMAL + 458:
		m_DlgMain.m_DlgTaskNotice.EnableWindow ( true ) ;
		break ;
	case ::CMD_NORMAL + 461:
		m_DlgMain.CloseCurDlg ( 2 ) ;
		m_DlgMain.m_uCurRDlgID = 87 ;
		m_DlgMain.m_DlgGroupInfo.SetViewMode ( 1 ) ;
		m_DlgMain.m_DlgGroupInfo.EnableWindow ( !m_DlgMain.m_DlgGroupInfo.m_bShow ) ;
		break ;
	case ::CMD_NORMAL + 462:
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127359 ), g_objHero.QueryTeamSearch ()->GetInviterName () ) ;
			CMyShellDlg::SetDecideInfo ( 11, szMsg, lParam, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 463:
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127360 ), g_objHero.QueryTeamSearch ()->GetApplicantName () ) ;
			CMyShellDlg::SetDecideInfo ( 10, szMsg, lParam, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 464:
		m_DlgMain.m_DlgGroupInfo.SetViewTime ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 467:
		if ( lParam == 0 )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_DlgCounsellor.EnableWindow ( true ) ;
			m_DlgMain.m_uCurMDlgID = 209 ;
			m_DlgMain.m_DlgCounsellor.UpdateSlots () ;
			if ( m_DlgMain.m_DlgMonster.m_bShow )
				m_DlgMain.m_DlgMonster.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgMonsterMorph.IsWindowEnabled () )
				m_DlgMain.m_DlgMonsterMorph.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgMonsterStorage.m_bShow )
				m_DlgMain.m_DlgMonsterStorage.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgEudemonOrb.m_bShow )	m_DlgMain.m_DlgEudemonOrb.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgMonsterEvolve.m_bShow )
				m_DlgMain.m_DlgMonsterEvolve.EnableWindow ( false ) ;
		}
		else if ( lParam == 1 )
		{
			if ( m_DlgMain.m_DlgCounsellor.m_bShow ) m_DlgMain.m_DlgCounsellor.UpdateSlots () ;
		}
		else if ( lParam == -1 )
		{
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 127460 ), 0 ) ;
			if ( !m_DlgMain.m_DlgCounsellor.m_bShow )
				break ;
			m_DlgMain.m_DlgCounsellor.UpdateSlots () ;
			if ( m_DlgMain.m_DlgCandidate.m_bShow )
			{
				DWORD dwDataE4 = m_DlgMain.m_DlgCandidate.GetKind () ;
				DWORD dwDataE0 = m_DlgMain.m_DlgCandidate.GetPage () ;
				FeatureHubQuery ()->SendMsg1040Act1 ( dwDataE4, dwDataE0 ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 468:
		{
			CDlgCandidate& dlgCandidate = m_DlgMain.m_DlgCandidate ;
			int nKind = dlgCandidate.GetKind () ;
			if ( lParam == -2 )
			{
				if ( dlgCandidate.m_bShow )
					dlgCandidate.SetList ( nKind ) ;
			}
			else if ( lParam == -3 )
			{
				if ( dlgCandidate.m_bShow )
					dlgCandidate.EnableWindow ( false ) ;
			}
			else if ( lParam == -1 )
			{
				if ( dlgCandidate.m_bShow )
				{
					int nPage = dlgCandidate.GetPage () ;
					if ( nPage != 1 )
						dlgCandidate.SetPage ( nPage - 1 ) ;
					dlgCandidate.SetList ( nKind ) ;
				}
				else
				{
					m_DlgMain.CloseCurDlg ( 2 ) ;
					dlgCandidate.EnableWindow ( true ) ;
					m_DlgMain.m_uCurRDlgID = 208 ;
					dlgCandidate.SetList ( nKind ) ;
				}
			}
			else
			{
				if ( !dlgCandidate.m_bShow )
				{
					m_DlgMain.CloseCurDlg ( 2 ) ;
					dlgCandidate.EnableWindow ( true ) ;
					m_DlgMain.m_uCurRDlgID = 208 ;
				}
				dlgCandidate.SetList ( lParam ? lParam : nKind ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 469:
		if ( m_DlgMain.m_DlgCandidate.m_bShow )
			m_DlgMain.m_DlgCandidate.SetList ( m_DlgMain.m_DlgCandidate.GetKind () ) ;
		if ( m_DlgMain.m_DlgCounsellor.m_bShow ) { m_DlgMain.m_DlgCounsellor.UpdateSlots () ; m_DlgMain.m_DlgCounsellor.ShowAppointEffect ( lParam ) ; }
		break ;
	case ::CMD_NORMAL + 470:
		if ( m_DlgMain.m_DlgCandidate.m_bShow )
			m_DlgMain.m_DlgCandidate.SetList ( m_DlgMain.m_DlgCandidate.GetKind () ) ;
		if ( m_DlgMain.m_DlgCounsellor.m_bShow ) { m_DlgMain.m_DlgCounsellor.UpdateSlots () ; m_DlgMain.m_DlgCounsellor.ShowRelieveEffect ( lParam ) ; }
		break ;
	case ::CMD_NORMAL + 471:
		{
			DWORD* pData114 = MyGameDataImpQuery ()->GetData114 () ;
			if ( !pData114 )
				break ;
			PORTAL_INFO* pPortal = MyGameDataImpQuery ()->GetPortal ( pData114[0] ) ;
			if ( !pPortal )
				break ;
			BOOL bShow = FALSE ;
			m_DlgMain.m_DlgPortalRequire.ClearLines () ;
			for ( int i = 0 ; i < 3 ; i ++ )
			{
				std::string str = "" ;
				BYTE btData = 0 ;
				if ( pPortal->nRequireType[i] == 0 )
					continue ;
				char szRequire[256] = "" ;
				strcpy ( szRequire, pPortal->strRequire[i].c_str () ) ;
				BOOL bResult = m_DlgMain.m_DlgPortalRequire.GetRequireText ( pPortal->nRequireType[i], szRequire, pData114[1 + i], &str, &btData ) ;
				if ( bResult )
				{
					char szText[256] = "" ;
					bShow = TRUE ;
					strcpy ( szText, str.c_str () ) ;
					m_DlgMain.m_DlgPortalRequire.AddLine ( szText, btData ) ;
				}
			}
			if ( bShow )
			{
				m_DlgMain.m_DlgPortalRequire.EnableWindow ( true ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 472:
		if ( !m_DlgMain.m_DlgStarOffer.m_bShow )
		{ m_DlgMain.m_DlgStarOffer.EnableWindow ( true ) ; m_DlgMain.m_DlgStarOffer.SetProgress ( m_DlgMain.m_DlgStarBreed.GetProgress20 ( true ) ) ; }
		break ;
	case ::CMD_NORMAL + 473:
		m_DlgMain.CloseCurDlg ( 0 ) ;
		{ BOOL bDlg665Show = m_DlgMain.m_DlgStarBreed.m_bShow ;
		m_DlgMain.m_uCurMDlgID = 217 ;
		{
			if ( !bDlg665Show )
			{
				m_DlgMain.m_DlgStarBreed.EnableWindow ( true ) ;
			}
			else
			{
				m_DlgMain.m_DlgStarBreed.Refresh () ;
			}
			if ( lParam == -1 )
			{
				m_DlgMain.m_DlgStarBreed.TakePet () ;
			}
		} }
		break ;
	case ::CMD_NORMAL + 474:
		if ( m_DlgMain.m_DlgStarBreed.m_bShow ) { if ( lParam > 1000 ) { m_DlgMain.m_DlgStarBreed.AddProgress ( 1, lParam - 1000 ) ; m_DlgMain.m_DlgStarBreed.SetOffer ( true ) ; }
			else m_DlgMain.m_DlgStarBreed.AddProgress ( 1, lParam ) ; }
		break ;
	case ::CMD_NORMAL + 475:
		if ( m_DlgMain.m_DlgStarBreed.m_bShow ) m_DlgMain.m_DlgStarBreed.AddProgress ( 2, lParam ) ;
		break ;
	case ::CMD_NORMAL + 476:
		{
			if ( !m_DlgMain.m_DlgIPlandin.m_bShow )
				m_DlgMain.m_DlgIPlandin.EnableWindow ( true ) ;
			m_DlgMain.m_DlgIPlandin.SetText ( FeatureHubQuery ()->GetStrMsg () ) ;
		}
		break ;
	case ::CMD_NORMAL + 477:
		if ( !m_DlgMain.m_DlgAdEdit.m_bShow )
			m_DlgMain.m_DlgAdEdit.EnableWindow ( true ) ;
		break ;
	case ::CMD_NORMAL + 478:
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x1C, 0x6A ) ;
		break ;
	case ::CMD_NORMAL + 479:
		if ( g_bPickUp )
			break ;
		m_dwData395E24 = 1 ;
		m_bIconFix = 0 ;
		if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.OnMainGood () ;
		break ;
	case ::CMD_NORMAL + 480:
		if ( !m_DlgMain.m_DlgAdItem.m_bShow )
			m_DlgMain.m_DlgAdItem.EnableWindow ( true ) ;
		m_DlgMain.m_DlgAdItem.Open ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 481:
		if ( lParam <= 0 )
			break ;
		{
			if ( !m_DlgMain.m_DlgBoothAdBar.m_bShow )
			{
				BYTE btData = 0 ;
				if ( m_pDlgMindCompete && m_pDlgMindCompete->GetHeight () > 0 )
				{
					m_pDlgMindCompete->SetMini ( true ) ;
					btData = 1 ;
				}
				g_objHero.m_wData5FD0 = 0 ;
				g_objHero.m_strData5FD4 = "" ;
				g_objHero.m_objBooth2.Close () ;
				m_DlgMain.m_DlgBoothAdBar.OpenBar ( btData ) ; m_DlgMain.m_DlgBoothAdBar.ShowPage () ;
				if ( btData )
				{
					m_DlgMain.m_DlgBoothAdBar.SetMyBoothEnable ( true ) ;
					m_pDlgMindCompete->ShowWindow ( 0 ) ;
					m_pDlgMindCompete->EnableWindow ( 0 ) ;
				}
				else
				{
					m_DlgMain.m_DlgBoothAdBar.SetMyBoothEnable ( false ) ;
				}
				g_objHero.m_objEffect.Add ( "longdistance_shop+Screen", 0, 0, 0, 0 ) ;
			}
		}
		g_objHero.SendItemAction72 ( lParam, false ) ;
		break ;
	case ::CMD_NORMAL + 482:
		if ( g_objGameMap.GetID () == 1000 )
		{
			if ( lParam <= 0 )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127633 ), lParam ) ;
			m_DlgConfirm.SetConfirmDlg ( 458, szMsg, lParam ) ;
		}
		else
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127632 ), lParam ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 483:
		if ( m_DlgMain.m_DlgHead.m_bShow )
		{
			m_DlgMain.m_DlgHead.AddSoulEffect ( lParam != 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 484:
		if ( !g_objGameMap.IsNotRegionFlag100 () )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 127737 ) ;
			break ;
		}
		if ( FeatureHubQuery ()->GetData39C () )
		{
			::PostCmd ( ::CMD_NORMAL + 197, 127738 ) ;
			break ;
		}
		m_DlgDelay.SetMode ( 1 ) ;
		m_DlgDelay.SetType ( 0 ) ;
		m_DlgDelay.EnableWindow ( true ) ;
		m_DlgMain.SetData14777C ( 1 ) ;
		CMyShellDlg::CloseCurDlg ( 0, 0 ) ;
		if ( m_DlgMain.m_DlgSetup.m_bShow == 1 )
			m_DlgMain.OnMainSetup () ;
		break ;
	case ::CMD_NORMAL + 485:
		if ( !FeatureHubQuery ()->GetData39C () )
		{
			m_DlgMain.m_DlgExePeople.EnableWindow ( false ) ;
			break ;
		}
		if ( !m_DlgMain.m_DlgExePeople.m_bShow ) m_DlgMain.m_DlgExePeople.EnableWindow ( true ) ; else { m_DlgMain.m_DlgExePeople.FillRows () ; m_DlgMain.m_DlgExePeople.ArrangeRows () ; }
		break ;
	case ::CMD_NORMAL + 486:
		if ( lParam == -1 )
		{
			g_objHero.ClrStatus ( USERSTATUS_CANNOTMOVE ) ;
			FeatureHubQuery ()->SendNameFA () ;
			FeatureHubQuery ()->SetData394 ( 0 ) ;
			m_DlgMain.m_DlgQuery.m_DlgSkill.SetData6980 ( 0 ) ;
			m_DlgMain.m_DlgExeSkillBook.EnableWindow ( false ) ;
			break ;
		}
		if ( !FeatureHubQuery ()->GetData39C () )
		{
			m_DlgMain.m_DlgExeSkillBook.EnableWindow ( false ) ;
			break ;
		}
		if ( !m_DlgMain.m_DlgExeSkillBook.m_bShow ) m_DlgMain.m_DlgExeSkillBook.EnableWindow ( true ) ; else m_DlgMain.m_DlgExeSkillBook.Refresh () ;
		break ;
	case ::CMD_NORMAL + 487:
		{
			BOOL bDlg678Enabled = m_DlgEudemonName.IsWindowEnabled () ;
			if ( bDlg678Enabled && m_btData60 )
			{
				CItem* pItem1 = g_objHero.GetListItem ( 1, 0 ) ;
				CItem* pItem0 = g_objHero.GetListItem ( 0, 0 ) ;
				char szMsg[256] = "" ;
				if ( pItem1 && ( DWORD ) lParam == pItem1->GetID () )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127706 ), 1 ) ;
				if ( pItem0 && ( DWORD ) lParam == pItem0->GetID () )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127706 ), 2 ) ;
				m_DlgEudemonName.SetMsg ( szMsg, 1 ) ;
				break ;
			}
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127707 ) ) ;
		}
		break ;
	case ::CMD_NORMAL + 488:
		if ( lParam == -1 )
		{
			m_DlgEudemonName.HideNames () ;
			break ;
		}
		m_btData60 = 0 ;
		m_DlgEudemonName.EnableWindow ( false ) ;
		break ;
	case ::CMD_NORMAL + 489:
		{
			BOOL bDlg678Enabled = m_DlgEudemonName.IsWindowEnabled () ;
			if ( !bDlg678Enabled )
				break ;
			CItem* pItem1 = g_objHero.GetListItem ( 1, 0 ) ;
			CItem* pItem0 = g_objHero.GetListItem ( 0, 0 ) ;
			if ( pItem1 && ( DWORD ) lParam == pItem1->GetID () )
			{
				m_DlgEudemonName.SetResult ( 0, 1 ) ;
				break ;
			}
			if ( pItem0 && ( DWORD ) lParam == pItem0->GetID () )
			{
				m_DlgEudemonName.SetResult ( 1, 1 ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 490:
		m_DlgMain.m_DlgQuery.m_DlgSkill.SetData6980 ( 1 ) ;
		m_DlgMain.OnMainMagic () ;
		break ;
	case ::CMD_NORMAL + 491:
		if ( m_DlgMain.m_DlgEudemonOrb.m_bShow )	m_DlgMain.m_DlgEudemonOrb.StartCompose ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 492:
		if ( m_DlgMain.m_DlgExeSkillBook.m_bShow ) m_DlgMain.m_DlgExeSkillBook.Refresh () ;
		break ;
	case ::CMD_NORMAL + 493:
		if ( m_DlgMain.m_DlgExeSkillBook.m_bShow ) m_DlgMain.m_DlgExeSkillBook.PlayExercise ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 494:
		if ( m_DlgMain.m_DlgHead.m_bShow )
			m_DlgMain.m_DlgHead.AddEffect ( "FetchDrug", false, true ) ;
		break ;
	case ::CMD_NORMAL + 638:
		if ( m_DlgMain.m_DlgBoothTarget.m_bShow ) m_DlgMain.m_DlgBoothTarget.Refresh () ;
		break ;
	case ::CMD_NORMAL + 639:
		if ( m_DlgMain.m_DlgFriendShare.m_bShow ) m_DlgMain.m_DlgFriendShare.UpdateList () ;
		if ( m_DlgMain.m_DlgTutor.m_bShow ) m_DlgMain.m_DlgTutor.RefreshFriendExp () ;
		break ;
	case ::CMD_NORMAL + 640:
		m_DlgMain.m_DlgTeleportTimer.Start ( 180 ) ;
		break ;
	case ::CMD_NORMAL + 641:
		m_DlgMain.m_DlgTeleportTimer.EnableWindow ( false ) ;
		break ;
	case ::CMD_NORMAL + 642:
		m_DlgMain.LoadQuickBar () ;
		CMyShellDlg::SetQUseItemNum () ;
		break ;
	case ::CMD_NORMAL + 644:
		{
			BOOL bDlg645Show = m_DlgMain.m_DlgTeleport.m_bShow ;
			if ( !bDlg645Show )
				break ;
			FEATUREHUB_DATA4C data ;
			FeatureHubQuery ()->GetData4C ( &data ) ;
			if ( data.nData4C > 50 )
			{
				if ( ( int ) g_objHero.GetNobilityRank () <= 0
					|| ( int ) g_objHero.GetNobilityRank () > 3 )
				{
					m_DlgMain.m_DlgTeleport.SetMode ( 4 ) ;
					break ;
				}
			}
			m_DlgMain.m_DlgTeleport.ResetMode () ;
		}
		break ;
	case ::CMD_NORMAL + 645:
		m_DlgMain.m_DlgTeleportTimer.Start ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 646:
		if ( g_uStatus == _STATUS_NORMAL )
			FeatureHubQuery ()->ShowIpInfo () ;
		else if ( g_uStatus == _STATUS_NONE + 13 )
		{
			if ( m_DlgDifferentPlace.m_bShow ) m_DlgDifferentPlace.SetLoginIp () ;
		}
		break ;
	case ::CMD_NORMAL + 647:
		m_DlgLogin.m_bLogin = false ;
		m_DlgDifferentPlace.SetMode ( 2 ) ;
		g_uStatus = _STATUS_NONE + 13 ;
		break ;
	case ::CMD_NORMAL + 648:
	case ::CMD_NORMAL + 649:
		m_DlgDifferentPlace.SetMode ( wParam == ::CMD_NORMAL + 649 ? 1 : 0 ) ;
		CMyShellDlg::ReturnToLogin () ;
		g_uStatus = _STATUS_NONE + 13 ;
		break ;
	case ::CMD_NORMAL + 841:
		{
			BYTE btXp = m_DlgMain.m_DlgXp.m_btBoothType ;
			CMyPos posHero ;
			g_objHero.GetPos ( posHero ) ;
			if ( btXp )
				break ;
			if ( g_objGameMap.TestRegionType ( posHero, 0x8000 ) )
				break ;
			if ( g_objGameMap.GetType () & 0x80 )
				break ;
			if ( g_objGameMap.GetType () & 0x100 )
				break ;
			if ( g_objHero.QueryPkGame ()->IsActive () )
				break ;
			char szMsg[256] = "" ;
			OBJID idLand = CorpsWarQuery ()->GetLandId () ;
			if ( idLand == 0 )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160736 ) ) ;
			else if ( g_objHero.GetSydicateID () == 0
					&& CorpsWarQuery ()->GetLandName () )
			{
				if ( CorpsWarQuery ()->GetLandName () )
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160737 ), CorpsWarQuery ()->GetLandName () ) ;
			}
			else if ( g_objHero.GetSydicateID () == idLand )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160738 ) ) ;
			else if ( CorpsWarQuery ()->GetLandName () )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160739 ), CorpsWarQuery ()->GetLandName () ) ;
			m_DlgMain.m_DlgCorpsNotice.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsNotice.SetNotice ( 1, std::string ( szMsg ), 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 843:
		{
			if ( !m_DlgMain.m_DlgReviveChoice.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurRDlgID = 188 ;
				m_DlgMain.m_DlgReviveChoice.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgReviveChoice.Open ( REVIVECHOICE_HERO, lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 844:
		{
			if ( !m_DlgMain.m_DlgReviveChoice.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurRDlgID = 188 ;
				m_DlgMain.m_DlgReviveChoice.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgReviveChoice.Open ( REVIVECHOICE_PET, lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 845:
		{
			if ( m_DlgMain.m_DlgReviveChoice.m_bShow )
				break ;
			CorpsWarQuery ()->ProcessCmd () ;
		}
		break ;
	case ::CMD_NORMAL + 846:
		{
			if ( m_DlgMain.m_DlgCastleBuild.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 190 ;
			m_DlgMain.m_DlgCastleBuild.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCastleBuild.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 849:
		if ( CastleManagerQuery ()->IsState0 ()
			|| CastleManagerQuery ()->IsState1 () )
			m_BtnData39893C.EnableWindow ( lParam != 0 ) ;
		if ( lParam == 0 )
		{
			if ( m_DlgMain.m_DlgCastleManage.m_bShow )
				m_DlgMain.m_DlgCastleManage.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgCastleUpgrade.m_bShow )
				m_DlgMain.m_DlgCastleUpgrade.EnableWindow ( false ) ;
			if ( m_DlgMain.m_DlgCastleBuildingList.m_bShow )
				m_DlgMain.m_DlgCastleBuildingList.EnableWindow ( false ) ;
		}
		m_BtnData398698.EnableWindow ( lParam != 0 ) ;
		m_BtnData3964C0.EnableWindow ( lParam != 0 ) ;
		m_BtnData3983F4.EnableWindow ( lParam != 0 ) ;
		m_DlgMain.m_DlgMipmap.SetCastleText ( CastleManagerQuery ()->GetCastleText ( 0 ) ) ;
		break ;
	case ::CMD_NORMAL + 850:
		{
			BOOL bDlg631Show = m_DlgMain.m_DlgCastleEnter.m_bShow ;
			if ( !bDlg631Show )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 193 ;
				m_DlgMain.m_DlgCastleEnter.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgCastleEnter.SetKind ( lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 851:
		{
			CastleObj* pObj = CastleManagerQuery ()->GetObj ( lParam ) ;
			if ( !pObj )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160832 ), pObj->pszStr0 ) ;
			m_DlgConfirm.SetConfirmDlg ( 535, szMsg, lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 852:
		{
			char* pszName = CastleManagerQuery ()->GetName254 () ;
			if ( !pszName )
				break ;
			char szMsg[256] = "" ;
			if ( strcmp ( pszName, g_objHero.GetName () ) == 0 )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160924 ) ) ;
			else
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160925 ), pszName ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 853:
		{
			CastleUnit* pUnit = CastleManagerQuery ()->GetUnit ( lParam ) ;
			if ( !pUnit )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160834 ), pUnit->pszName ) ;
			m_DlgConfirm.SetConfirmDlg ( 538, szMsg, lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 854:
		if ( m_DlgMain.m_DlgCastleManage.m_bShow && m_DlgMain.m_DlgCastleManage.m_nTab == CASTLEMANAGE_TAB_CASTLE )
			m_DlgMain.m_DlgCastleManage.Refresh () ;
		m_DlgMain.m_DlgMipmap.SetCastleText ( CastleManagerQuery ()->GetCastleText ( 0 ) ) ;
		break ;
	case ::CMD_NORMAL + 855:
		if ( m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.m_bShow ) m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.SelectObj ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 856:
		if ( m_DlgMain.m_DlgCastleManage.m_DlgCastleDecoration.m_bShow )
			m_DlgMain.m_DlgCastleManage.m_DlgCastleDecoration.SelectUnit ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 857:
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.m_uCurLDlgID = 192 ;
		m_DlgMain.m_DlgCastleManage.EnableWindow ( true ) ;
		m_DlgMain.m_DlgCastleManage.SelectTab ( CASTLEMANAGE_TAB_DECORATION ) ;
		break ;
	case ::CMD_NORMAL + 858:
		{
			DWORD dwLow = ( DWORD ) lParam & 0xFFFF ;
			DWORD dwHigh = ( DWORD ) lParam >> 16 ;
			if ( dwHigh & 1 )
			{
				__int64 i64Data = FeatureHubQuery ()->GetData20 () ;
				if ( i64Data > 0 )
				{
					char szMsg[256] ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 145925 ), ( double ) i64Data * ( double ) ( float ) ( 1.0 / 6000.0 ) ) ;
					m_DlgConfirm.SetConfirmDlg ( 319, szMsg, ( ( ( dwHigh & 0xFFFF ) & ~1 ) << 16 ) | ( dwLow & 0xFFFF ) ) ;
					break ;
				}
			}
			if ( dwLow == 0 || dwLow == 1 )
			{
				if ( CastleManagerQuery ()->GetData24C () == 0 )
					CMyShellDlg::OnMyMessage ( 0, 0 ) ;
				else if ( CastleManagerQuery ()->GetData24C () == 1 )
					CMyShellDlg::OnMyMessage ( 1, 0 ) ;
				else if ( CastleManagerQuery ()->GetData24C () == 2 )
				{
					CMyShellDlg::OnMyMessage ( 129, 3 ) ;
					m_DlgMain.m_DlgOfflineExercise.EnableWindow ( false ) ;
				}
			}
			else if ( dwLow == 2 )
			{
				char szMsg[256] = "" ;
				int nSex = g_objHero.GetSex () ;
				if ( nSex == 1 )
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160876 ) ) ;
				else if ( nSex == 2 )
					strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160877 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 539, szMsg, 0 ) ;
			}
			else if ( dwLow == 3 )
			{
				char szMsg[256] = "" ;
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160878 ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 539, szMsg, 0 ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 859:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( lParam ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 540, szMsg, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 860:
		if ( m_DlgMain.m_DlgCastleManage.m_bShow && m_DlgMain.m_DlgCastleManage.m_nTab == CASTLEMANAGE_TAB_CASTLE )
			m_DlgMain.m_DlgCastleManage.Refresh () ;
		break ;
	case ::CMD_NORMAL + 861:
		{
			if ( m_DlgMain.m_DlgToDoList.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurLDlgID = 198 ;
			m_DlgMain.m_uCurMDlgID = 198 ;
			m_DlgMain.m_uCurRDlgID = 198 ;
			m_DlgMain.m_DlgToDoList.EnableWindow ( true ) ;
			m_DlgMain.m_DlgToDoList.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 862:
		{
			if ( m_DlgMain.m_DlgToDoSummary.m_bShow )
				break ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 199 ;
			m_DlgMain.m_DlgToDoSummary.EnableWindow ( true ) ;
			m_DlgMain.m_DlgToDoSummary.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 863:
		{
			BOOL bDlg636Show = m_DlgMain.m_DlgBattleHint.m_bShow ;
			if ( !bDlg636Show )
			{
				m_DlgMain.m_DlgBattleHint.EnableWindow ( true ) ;
				int nOffset = ::strtol ( GameDataSetQuery()->GetStr ( 160938 ), NULL, 10 ) ;
				int nTop = ( int ) g_objHero.QueryInstruct ()->GetData08 () ;
				CRect rect ;
				m_DlgMain.m_DlgBattleHint.GetDlgRect ( rect ) ;
				CMyShellDlg::ScreenToClient ( &rect ) ;
				m_DlgMain.m_DlgBattleHint.MoveWindow ( rect.left, nTop + nOffset, rect.right - rect.left, rect.bottom - rect.top, true ) ;
			}
			m_DlgMain.m_DlgBattleHint.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 864:
		if ( m_DlgMain.m_DlgCastleBuildingList.m_bShow )
			m_DlgMain.m_DlgCastleBuildingList.ShowPage () ;
		break ;
	case ::CMD_NORMAL + 865:
		CMyShellDlg::SetCmd ( CMD_DATA30 ) ;
		g_objHero.QueryInstruct ()->SetFlag ( 4, 0 ) ;
		break ;
	case ::CMD_NORMAL + 866:
		CMyShellDlg::SetCmd ( CMD_DATA31 ) ;
		g_objHero.QueryInstruct ()->SetFlag ( 8, 0 ) ;
		break ;
	case ::CMD_NORMAL + 868:
		if ( m_DlgMain.m_DlgCastleScene.m_bShow )
			m_DlgMain.m_DlgCastleScene.RefreshInstruct () ;
		break ;
	case ::CMD_NORMAL + 870:
		m_PrgData398328.EnableWindow ( false ) ;
		m_PrgData39825C.EnableWindow ( false ) ;
		if ( m_DlgMain.m_DlgCorpsWar.m_bShow )
			m_DlgMain.m_DlgCorpsWar.Refresh () ;
		break ;
	case ::CMD_NORMAL + 871:
		if ( m_DlgMain.m_DlgNobilityDonate.m_bShow )
			m_DlgMain.m_DlgNobilityDonate.Refresh () ;
		else if ( m_DlgMain.m_DlgNobilityList.m_bShow )
			m_DlgMain.m_DlgNobilityList.Refresh () ;
		break ;
	case ::CMD_NORMAL + 872:
		if ( m_DlgMain.m_DlgCorpsWar.m_bShow )
			m_DlgMain.m_DlgCorpsWar.RefreshInfo () ;
		break ;
	case ::CMD_NORMAL + 873:
		if ( m_DlgMain.m_DlgCorpsWar.m_bShow && lParam == m_DlgMain.m_DlgCorpsWar.m_nTab )
			m_DlgMain.m_DlgCorpsWar.FillList () ;
		break ;
	case ::CMD_NORMAL + 874:
		if ( !( g_objGameMap.GetType () & 0x80 ) )
			break ;
		if ( lParam == 0 )
		{
			if ( !m_PrgData398328.IsWindowEnabled () )
				m_PrgData398328.EnableWindow ( true ) ;
			if ( !m_ImgData397B7C.IsWindowEnabled () )
				m_ImgData397B7C.EnableWindow ( true ) ;
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataE8 ( &dwData, &dwMax ) ;
			m_PrgData398328.ResetValue ( 0, dwMax ) ;
			if ( !CorpsWarQuery ()->GetPoleName () )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160966 ), CorpsWarQuery ()->GetPoleName (), dwData, dwMax ) ;
			m_StcData397E68.SetWindowText ( szMsg ) ;
			if ( !m_StcData397E68.IsWindowEnabled () )
				m_StcData397E68.EnableWindow ( true ) ;
		}
		else if ( lParam == 1 )
		{
			if ( !m_PrgData39825C.IsWindowEnabled () )
				m_PrgData39825C.EnableWindow ( true ) ;
			if ( !m_ImgData3979E0.IsWindowEnabled () )
				m_ImgData3979E0.EnableWindow ( true ) ;
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataEC ( &dwData, &dwMax ) ;
			m_PrgData39825C.ResetValue ( 0, dwMax ) ;
			if ( !CorpsWarQuery ()->GetLandName () )
				break ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160967 ), CorpsWarQuery ()->GetLandName (), dwData, dwMax ) ;
			m_StcData397D18.SetWindowText ( szMsg ) ;
			if ( !m_StcData397D18.IsWindowEnabled () )
				m_StcData397D18.EnableWindow ( true ) ;
		}
		break ;
	case ::CMD_NORMAL + 876:
		if ( lParam == 1 )
		{
			if ( !g_objHero.GetMagic ( 1013 ) )
				break ;
			m_BtnData397FB8.ChangeImage ( ( char* ) "dragon" ) ;
			m_BtnData397FB8.SetTipShow ( ( char* ) GameDataSetQuery()->GetStr ( 161080 ), 0xFFFFFF ) ;
		}
		else if ( lParam == 0 )
		{
			m_BtnData397FB8.ChangeImage ( ( char* ) "MagicSkillType1013" ) ;
			m_BtnData397FB8.SetTipShow ( ( char* ) GameDataSetQuery()->GetStr ( 161058 ), 0xFFFFFF ) ;
		}
		else
			break ;
		if ( !m_BtnData397FB8.IsWindowEnabled () )
			m_BtnData397FB8.EnableWindow ( true ) ;
		break ;
	case ::CMD_NORMAL + 878:
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 161072 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( 543, szMsg, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 879:
		if ( lParam == 0 )
		{
			if ( m_BtnData39773C.IsWindowEnabled () )
				m_BtnData39773C.EnableWindow ( false ) ;
		}
		else if ( lParam == 1 || lParam == 2 )
		{
			if ( !m_BtnData39773C.IsWindowEnabled () )
			{
				int nX = ::strtol ( GameDataSetQuery()->GetStr ( 160741 ), NULL, 10 ) ;
				if ( nX == 0 )
					nX = 700 ;
				int nY = ::strtol ( GameDataSetQuery()->GetStr ( 160742 ), NULL, 10 ) ;
				if ( nY == 0 )
					nY = 130 ;
				CRect rect ;
				::GetWindowRect ( m_BtnData39773C.m_hWnd, rect ) ;
				m_BtnData39773C.MoveWindow ( nX + 5, nY + 5, rect.right - rect.left, rect.bottom - rect.top, TRUE ) ;
				m_BtnData39773C.EnableWindow ( true ) ;
			}
			if ( lParam == 1 )
				m_BtnData39773C.ChangeImage ( ( char* ) "CorpsW_jia_+" ) ;
			else
				m_BtnData39773C.ChangeImage ( ( char* ) "CorpsW_jian_-" ) ;
		}
		break ;
	case ::CMD_NORMAL + 880:
		if ( m_ImgData397B7C.IsWindowEnabled () )
			m_ImgData397B7C.EnableWindow ( false ) ;
		if ( m_PrgData398328.IsWindowEnabled () )
			m_PrgData398328.EnableWindow ( false ) ;
		if ( m_StcData397E68.IsWindowEnabled () )
			m_StcData397E68.EnableWindow ( false ) ;
		if ( m_ImgData3979E0.IsWindowEnabled () )
			m_ImgData3979E0.EnableWindow ( false ) ;
		if ( m_PrgData39825C.IsWindowEnabled () )
			m_PrgData39825C.EnableWindow ( false ) ;
		if ( m_StcData397D18.IsWindowEnabled () )
			m_StcData397D18.EnableWindow ( false ) ;
		if ( m_BtnData39773C.IsWindowEnabled () )
			m_BtnData39773C.EnableWindow ( false ) ;
		if ( m_BtnData397FB8.IsWindowEnabled () )
			m_BtnData397FB8.EnableWindow ( false ) ;
		break ;
	case ::CMD_NORMAL + 881:
		if ( m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.m_bShow
			&& m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.m_iShowMode == 2 )
		{
			m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.SetStuInfo ( ( char* )m_DlgMain.m_DlgEnemyFriend.m_DlgEnmState.GetName ().c_str () ) ;
		}
		break ;
	case ::CMD_NORMAL + 882:
		if ( !( g_objGameMap.GetType () & 0x80 ) )
			break ;
		if ( CorpsWarQuery ()->GetPoleName ()
			&& m_StcData397E68.IsWindowEnabled () )
		{
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataE8 ( &dwData, &dwMax ) ;
			m_PrgData398328.ResetValue ( 0, dwMax ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160966 ), CorpsWarQuery ()->GetPoleName (), dwData, dwMax ) ;
			m_StcData397E68.SetWindowText ( szMsg ) ;
		}
		if ( CorpsWarQuery ()->GetLandName ()
			&& m_StcData397D18.IsWindowEnabled () )
		{
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataEC ( &dwData, &dwMax ) ;
			m_PrgData39825C.ResetValue ( 0, dwMax ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160967 ), CorpsWarQuery ()->GetLandName (), dwData, dwMax ) ;
			m_StcData397D18.SetWindowText ( szMsg ) ;
		}
		break ;
	case ::CMD_NORMAL + 883:
		{
			if ( m_DlgMain.m_DlgTutor.m_bShow && !m_DlgMain.m_DlgTutor2.m_bShow )
			{
				CRect rect ; m_DlgMain.m_DlgTutor.GetDlgRect ( rect ) ; CPoint pnt ( rect.right, rect.top ) ;
				::ScreenToClient ( GetSafeHwnd (), &pnt ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 202 ;
				CRect rectDlg ; m_DlgMain.m_DlgTutor2.GetDlgRect ( rectDlg ) ;
				m_DlgMain.m_DlgTutor2.EnableWindow ( true ) ;
				m_DlgMain.m_DlgTutor2.MoveWindow ( pnt.x + 20, pnt.y, rectDlg.Width (), rectDlg.Height (), 1 ) ;
				m_DlgMain.m_DlgTutor2.SetMemberName ( m_DlgMain.m_DlgTutor.GetMemberName () ) ;
				m_DlgMain.m_DlgTutor2.m_idMember = m_DlgMain.m_DlgTutor.m_idMember ; m_DlgMain.m_DlgTutor2.m_nMode = m_DlgMain.m_DlgTutor.m_nNextMode ;
				m_DlgMain.m_DlgTutor2.Refresh () ;
			}
			else
			{
				m_DlgMain.m_DlgTutor2.SetMemberName ( m_DlgMain.m_DlgTutor.GetMemberName () ) ;
				m_DlgMain.m_DlgTutor2.m_nMode = m_DlgMain.m_DlgTutor.m_nNextMode ;
				m_DlgMain.m_DlgTutor2.Refresh () ;
			}
		}
		break ;
	case ::CMD_NORMAL + 885:
		if ( m_DlgMain.m_DlgEudemonRebirth.m_bShow ) { m_DlgMain.m_DlgEudemonRebirth.Refresh () ; m_DlgMain.m_DlgEudemonRebirth.ShowClaimEffect () ; }
		break ;
	case ::CMD_NORMAL + 886:
		{
			if ( !m_DlgMain.m_DlgCoachConfirm.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 204 ;
				m_DlgMain.m_DlgCoachConfirm.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgCoachConfirm.Refresh () ;
			g_objHero.QueryInstruct ()->SetFlag ( 16, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 887:
		{
			if ( !m_DlgMain.m_DlgCoachTip.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 205 ;
				m_DlgMain.m_DlgCoachTip.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgCoachTip.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 888:
		if ( m_DlgMain.m_DlgTutor.m_bShow && m_DlgMain.m_DlgTutor.IsListB4 () ) m_DlgMain.m_DlgTutor.Refresh () ;
		break ;
	case ::CMD_NORMAL + 889:
		if ( m_DlgMain.m_DlgEnemyFriend.m_bShow
			&& m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 5 )
		{
			m_DlgMain.m_DlgEnemyFriend.SetSchoolmateList () ;
		}
		break ;
	case ::CMD_NORMAL + 890:
		if ( m_DlgMain.m_DlgTutor.m_bShow && m_DlgMain.m_DlgTutor.m_nMode == 0 ) m_DlgMain.m_DlgTutor.Refresh () ;
		break ;
	case ::CMD_NORMAL + 891:
		{
			if ( !m_DlgMain.m_DlgTutor.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 203 ;
				m_DlgMain.m_DlgTutor.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgTutor.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 892:
		if ( m_DlgMain.m_DlgTutor.m_bShow ) m_DlgMain.m_DlgTutor.Refresh () ;
		if ( m_DlgMain.m_DlgEnemyFriend.m_bShow )
		{
			m_DlgMain.m_DlgEnemyFriend.UpdateMessageCount () ;
		}
		if ( m_DlgMain.m_DlgQuery.m_DlgRole.m_bShow )
			m_DlgMain.m_DlgQuery.m_DlgRole.SetBlessInfo () ;
		break ;
	case ::CMD_NORMAL + 893:
		if ( !m_EffectEx17C5B4.TestEffect ( "additem01" ) )
			m_EffectEx17C5B4.Add ( "additem01", 0, 0, 0, 0 ) ;
		break ;
	case ::CMD_NORMAL + 894:
		if ( m_DlgMain.m_DlgTutor.m_bShow && ( m_DlgMain.m_DlgTutor.IsListA4 () || m_DlgMain.m_DlgTutor.IsListB4 () || m_DlgMain.m_DlgTutor.IsListC4 () ) )
			m_DlgMain.m_DlgTutor.Refresh () ;
		break ;
	case ::CMD_NORMAL + 895:
		if ( m_BtnData396F50.IsWindowEnabled () )
			m_BtnData396F50.EnableWindow ( false ) ;
		break ;
	case ::CMD_NORMAL + 896:
		{
			BOOL bDlg657Show = m_DlgMain.m_DlgEPClaim.m_bShow ;
			if ( !bDlg657Show )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 206 ;
				m_DlgMain.m_DlgEPClaim.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgEPClaim.SetInfo () ;
		}
		break ;
	case ::CMD_NORMAL + 897:
		if ( m_DlgMain.m_DlgEnemyFriend.m_bShow
			&& m_DlgMain.m_DlgEnemyFriend.m_iShowMode == 2 )
		{
			m_DlgMain.m_DlgEnemyFriend.UpdateTeacherInfo () ;
		}
		break ;
	case ::CMD_NORMAL + 898:
		{
			BOOL bDlg658Show = m_DlgMain.m_DlgCounsellorTutor.m_bShow ;
			if ( !bDlg658Show )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 207 ;
			}
			m_DlgMain.m_DlgCounsellorTutor.EnableWindow ( true ) ; m_DlgMain.m_DlgCounsellorTutor.SetTopic ( lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 899:
		if ( m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.m_bShow ) m_DlgMain.m_DlgCastleManage.m_DlgCastleBuildingInfo.AddEffect ( "buildlevupeff_big" ) ;
		break ;
	case ::CMD_NORMAL + 900:
		m_BtnData396A08.EnableWindow ( lParam != 0 ) ;
		break ;
	case ::CMD_NORMAL + 901:
		{
			BOOL bDlg660Show = m_DlgMain.m_DlgCodeSubmit.m_bShow ;
			if ( bDlg660Show )
				break ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 210 ;
			m_DlgMain.m_DlgCodeSubmit.EnableWindow ( true ) ;
		}
		break ;
	case ::CMD_NORMAL + 902:
		{
			BOOL bDlg661Show = m_DlgMain.m_DlgReturnClaim.m_bShow ;
			if ( lParam == 1 )
			{
				if ( !bDlg661Show )
				{
					m_DlgMain.CloseCurDlg ( 1 ) ;
					m_DlgMain.m_uCurMDlgID = 212 ;
					m_DlgMain.m_DlgReturnClaim.EnableWindow ( true ) ;
				}
				m_DlgMain.m_DlgReturnClaim.BeginClaim () ;
			}
			else if ( lParam == 0 && bDlg661Show )
			{
				m_DlgMain.m_DlgReturnClaim.EnableWindow ( false ) ;
				CMyShellDlg::WindowProcEx ( ::CMD_NORMAL + 901, 0 ) ;
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161314 ) ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 903:
		{
			if ( !m_DlgMain.m_DlgRetrieveNotice.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 213 ;
				m_DlgMain.m_DlgRetrieveNotice.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgRetrieveNotice.SetNotice () ;
		}
		break ;
	case ::CMD_NORMAL + 904:
		if ( lParam == 1 && m_DlgMain.m_DlgReturnClaim.m_bShow ) m_DlgMain.m_DlgReturnClaim.ClearClaim () ;
		break ;
	case ::CMD_NORMAL + 905:
		{
			BOOL bDlg662Show = m_DlgMain.m_DlgLostStore.m_bShow ;
			if ( !bDlg662Show )
				break ;
			if ( g_objHero.GetPackageItemAmount () > 0 )
			{
				m_DlgMain.m_DlgLostStore.Refresh () ;
			}
			else
			{
				m_DlgMain.m_DlgLostStore.EnableWindow ( false ) ;
				m_BtnData396A08.EnableWindow ( false ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 906:
		{
			if ( !m_DlgMain.m_DlgHuanSheng.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_uCurLDlgID = 214 ;
				m_DlgMain.m_DlgHuanSheng.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgHuanSheng.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 907:
		if ( lParam == 1 && m_DlgMain.m_DlgHuanSheng.m_bShow )
			m_DlgMain.m_DlgHuanSheng.Refresh () ;
		break ;
	case ::CMD_NORMAL + 909:
		m_DlgMain.SetDlg481Amount ( lParam ) ;
		break ;
	case ::CMD_NORMAL + 910:
		{
			BOOL bDlg522Show = m_DlgMain.m_DlgSynName.m_bShow ;
			if ( !bDlg522Show )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_uCurRDlgID = 165 ;
				m_DlgMain.m_DlgSynName.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgSynName.SetRank ( ( USHORT )lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 911:
		if ( m_DlgMain.m_DlgSynAppoint.m_bShow )
			m_DlgMain.m_DlgSynAppoint.UpdateMember () ;
		break ;
	case ::CMD_NORMAL + 912:
		{
			BOOL bDlg676Show = m_DlgMain.m_DlgItemLockTip.m_bShow ;
			if ( lParam == -1 )
			{
				if ( bDlg676Show )
					m_DlgMain.m_DlgItemLockTip.EnableWindow ( false ) ;
				break ;
			}
			if ( !bDlg676Show )
			{
				m_DlgMain.CloseNpcDlg () ;
				if ( m_DlgTask.m_bShow )
					m_DlgTask.EnableWindow ( false ) ;
				m_DlgMain.CloseCurDlg ( 0, 163 ) ;
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_uCurMDlgID = 219 ;
				m_DlgMain.m_DlgItemLockTip.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgItemLockTip.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 913:
		if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
		{
			if ( lParam == 1 )
				m_DlgMain.m_DlgItemLockTip.RefreshPartner () ;
			else if ( lParam == 0 )
				m_DlgMain.m_DlgItemLockTip.RefreshUnlock () ;
		}
		break ;
	case ::CMD_NORMAL + 914:
		{
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( lParam, infoType ) )
			{
				char szMsg[256] = "" ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161441 ), infoType.szName.GetString () ) ;
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 915:
		{
			if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
				FeatureHubQuery ()->Nop166 ( lParam, 0, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 917:
		{
			int nCompatible = 0 ;
			RoleDataQueryEx ()->GetCompatible ( "10006", &nCompatible ) ;
			if ( nCompatible != 1 )
				break ;
			if ( m_DlgMain.m_DlgTraderApply.m_bShow )
				break ;
			m_DlgMain.m_DlgTraderApply.EnableWindow ( true ) ;
			m_DlgMain.m_DlgTraderApply.SetState ( lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 918:
		m_DlgMain.ShowQuickBarSortCoolDown ( lParam, 0 ) ;
		if ( m_DlgMain.m_DlgQuery.m_DlgSkill.m_bShow )
			m_DlgMain.m_DlgQuery.m_DlgSkill.SetMagicSkill () ;
		break ;
	case ::CMD_NORMAL + 919:
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161486 ), CastleManagerQuery ()->GetCastleData ( 13 ) ) ;
			m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 920:
		{
			if ( m_DlgMain.m_DlgTraderApply.m_bShow )
			{
				m_DlgMain.m_DlgTraderApply.EnableWindow ( false ) ;
			}
			if ( lParam == 0 )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161487 ), 0 ) ;
			else if ( lParam == 1 )
				m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, GameDataSetQuery()->GetStr ( 161492 ), 0 ) ;
		}
		break ;
	case ::CMD_NORMAL + 921:
		m_DlgMain.ClearQuickBarCoolDown () ;
		break ;
	case ::CMD_NORMAL + 922:
		{
			if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
			{
				m_DlgMain.m_DlgItemLockTip.RefreshItem () ;
				break ;
			}
			if ( !m_DlgMain.m_DlgItemLockList.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 0 ) ;
				m_DlgMain.m_DlgItemLockList.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgItemLockList.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 923:
		if ( m_DlgMain.m_DlgFamilyWar.m_bShow ) m_DlgMain.m_DlgFamilyWar.ShowAvoidWar ( 0 ) ;
		break ;
	case ::CMD_NORMAL + 925:
		{
			DWORD dwData314 = 0, dwData318 = 0, dwData31C = 0, dwData320 = 0, dwData324 = 0 ;
			DWORD dwPart318 = 0, dwPart31C = 0 ;
			if ( lParam == 0 )
			{
				FeatureHubQuery ()->GetData314 ( &dwData314, &dwData318, &dwData31C, &dwData320, &dwData324 ) ;
				m_DlgMain.m_DlgCardShow.SetShowParam ( dwData314, dwData318, dwData31C, dwData320, dwData324 ) ;
			}
			else
			{
				FeatureHubQuery ()->GetData314Part ( &dwData314, &dwPart318, &dwPart31C ) ;
				m_DlgMain.m_DlgCardShow.SetTimeParam ( dwData314, dwPart318, dwPart31C ) ;
			}
		}
		break ;
	case ::CMD_NORMAL + 926:
		if ( m_DlgMain.m_DlgPigeonQueue.m_bShow )
		{
			m_DlgMain.m_DlgPigeonQueue.ShowVipFree () ;
		}
		break ;
	case ::CMD_NORMAL + 927:
		{
			std::string strDate = MyGameDataImpQuery ()->GetLunarDate ( g_objHero.GetDayYear (), g_objHero.GetDayMonth (), g_objHero.GetDayDay (), g_objHero.GetDayMonthDay () ) ;
			const char* pszDate = strDate.c_str () ;
			if ( pszDate )
				m_DlgMain.m_DlgMipmap.m_StaTime.SetWindowText ( pszDate ) ;
		}
		break ;
	case ::CMD_NORMAL + 928:
		if ( m_DlgMain.m_DlgCorpsAd.m_bShow )
		{
			m_DlgMain.m_DlgCorpsAd.SetInfo () ;
			m_DlgMain.m_DlgCorpsAd.ArrangeTop () ;
		}
		else if ( m_DlgMain.m_DlgCorpsAdBid.m_bShow )
		{
			m_DlgMain.m_DlgCorpsAdBid.SetInfo () ;
			m_DlgMain.m_DlgCorpsAdBid.ArrangeTop () ;
		}
		break ;
	case ::CMD_NORMAL + 929:
		if ( m_DlgMain.m_DlgCastleScene.m_bShow )
		{
			m_DlgMain.m_DlgCastleScene.RefreshAdBoard () ;
		}
		break ;
	case ::CMD_NORMAL + 930:
		if ( !m_DlgMain.m_DlgCorpsAdBid.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 229 ;
			m_DlgMain.m_DlgCorpsAdBid.EnableWindow ( true ) ;
			m_DlgMain.m_DlgCorpsAdBid.SetInfo () ;
		}
		break ;
	case ::CMD_NORMAL + 931:
		if ( m_DlgMain.m_DlgCorpsAdIncome.m_bShow )
		{
			m_DlgMain.m_DlgCorpsAdIncome.SetInfo () ;
		}
		break ;
	case ::CMD_NORMAL + 932:
		if ( !m_DlgMain.m_DlgCorpsAd.m_bShow )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = 232 ;
			m_DlgMain.m_DlgCorpsAd.EnableWindow ( true ) ;
		}
		m_DlgMain.m_DlgCorpsAd.SetInfo () ;
		break ;
	case ::CMD_NORMAL + 933:
		m_DlgRoleResume.EnableWindow ( true ) ;
		m_DlgRoleResume.SetInfo () ;
		g_uStatus = 0x3EF ;
		break ;
	case ::CMD_NORMAL + 948:
		CMyShellDlg::OnMyMessage ( 731, 0 ) ;
		break ;
	case ::CMD_NORMAL + 949:
		break ;
	case ::CMD_NORMAL + 950:
		if ( m_DlgMain.m_DlgVipLottery.m_bShow )
		{
			m_DlgMain.m_DlgVipLottery.SetPrize ( lParam ) ;
		}
		break ;
	case ::CMD_NORMAL + 951:
		if ( m_DlgMain.m_DlgVipLottery.m_bShow )
		{
			m_DlgMain.m_DlgVipLottery.RefreshChance () ;
		}
		break ;
	case ::CMD_NORMAL + 952:
		if ( m_DlgMain.m_DlgVipLottery.m_bShow )
			m_DlgMain.m_DlgVipLottery.EnableWindow ( false ) ;
		break ;
	case ::CMD_NORMAL + 2000:
		if ( m_DlgGmAppeal.AddErrorTimes () )
		{
			m_DlgLogin.m_bLogin = false ;
			m_DlgGmAppeal.OpenPage ( 0 ) ;
			CMyShellDlg::ReturnToLogin () ;
			g_uStatus = _STATUS_NONE + 13 ;
		}
		break ;
	case ::CMD_NORMAL + 2001:
		m_DlgGmAppeal.OpenPage ( 1 ) ;
		break ;
	case ::CMD_NORMAL + 2208:
		FeatureHubQuery ()->QuerySeizedInfo ( 0, 0 ) ;
		if ( m_DlgMain.m_DlgSeizeEquip.m_bShow )
		{
			m_DlgMain.m_DlgSeizeEquip.QueryPage () ;
		}
		else
			FeatureHubQuery ()->QuerySeized ( 2, 4, 1 ) ;
		if ( m_DlgMain.m_DlgSeizeEntry.m_bShow )
			m_DlgMain.m_DlgSeizeEntry.Refresh ( 0 ) ;
		break ;
	case ::CMD_NORMAL + 2209:
		FeatureHubQuery ()->QuerySeizedInfo ( 1, 0 ) ;
		if ( m_DlgMain.m_DlgSeizeAward.m_bShow )
		{
			m_DlgMain.m_DlgSeizeAward.QueryPage () ;
		}
		else
			FeatureHubQuery ()->QuerySeized ( 1, 12, 1 ) ;
		if ( m_DlgMain.m_DlgSeizeEntry.m_bShow )
			m_DlgMain.m_DlgSeizeEntry.Refresh ( 1 ) ;
		break ;
	case ::CMD_NORMAL + 2402:
		m_DlgMain.ShowQuickBarSortCoolDown ( lParam, 1 ) ;
		break ;
	case ::CMD_NORMAL + 934:
		{
			if ( !m_DlgMain.m_DlgItemLockList.m_bShow )
			{
				m_DlgMain.m_DlgItemLockList.EnableWindow ( true ) ;
			}
			m_DlgMain.m_DlgItemLockList.Refresh () ;
		}
		break ;
	case ::CMD_NORMAL + 1204:
		m_DlgMain.m_DlgXp.SetFlyDescent ( 1 ) ;
		break ;
	case ::CMD_NORMAL + 1205:
		m_DlgMain.m_DlgXp.SetFlyDescent ( 0 ) ;
		break ;
	case ::CMD_NORMAL + 2200:
		g_objHero.m_objPlayerDummy.LockDummy ( lParam, 0, 0 ) ;
		break ;
	default:
		break ;
	}
}

void CMyShellDlg::OnBtnMindCompete ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	BYTE btData = 0 ;
	int n603Data = m_DlgMain.m_DlgBoothAdBar.GetHeight () ;
	if ( n603Data > 0 )
	{
		m_DlgMain.m_DlgBoothAdBar.EnableWindow ( false ) ;
		btData = 1 ;
	}
	m_pDlgMindCompete->SetMini ( btData != 0 ) ;
	if ( m_pDlgMindCompete && m_pDlgMindCompete->GetHeight () < 100 )
	{
		m_pDlgMindCompete->ShowWindow ( 1 ) ;
		m_pDlgMindCompete->EnableWindow ( 1 ) ;
		m_pDlgMindCompete->ArrangeTop () ;
		m_pDlgMindCompete->SetHeight ( 0 ) ;
		m_pDlgMindCompete->SetSlide ( 1 ) ;
	}
	else
	{
		m_pDlgMindCompete->ShowWindow ( 1 ) ;
		m_pDlgMindCompete->EnableWindow ( 1 ) ;
		m_pDlgMindCompete->ArrangeTop () ;
		m_pDlgMindCompete->SetSlide ( 0 ) ;
	}
	m_BtnData398BE0.EnableWindow ( false ) ;
}

void CMyShellDlg::ToggleMonsterHeads ()
{
	if ( m_DlgMain.m_DlgMonsterHeads.m_bShow )
		CMyShellDlg::ShowDlg607 () ;
	else
		CMyShellDlg::HideDlg607 () ;
}

void CMyShellDlg::OnBtnAlcCb ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( !m_DlgMain.m_DlgCastleManage.m_bShow )
	{
		m_DlgMain.CloseCurDlg ( 0 ) ;
		m_DlgMain.m_uCurLDlgID = 192 ;
		m_DlgMain.m_DlgCastleManage.EnableWindow ( true ) ;
		m_DlgMain.m_DlgCastleManage.Refresh () ;
	}
}

void CMyShellDlg::ShowDlg607 ()
{
	m_DlgMain.m_DlgMonsterHeads.EnableWindow ( false ) ;
	m_DlgMain.m_DlgCastleTaskBar.EnableWindow ( true ) ;
	m_DlgMain.m_DlgMipmap.SetAlcMode ( false ) ;
}

void CMyShellDlg::HideDlg607 ()
{
	m_DlgMain.m_DlgMonsterHeads.EnableWindow ( true ) ;
	m_DlgMain.m_DlgCastleTaskBar.EnableWindow ( false ) ;
	m_DlgMain.m_DlgMipmap.SetAlcMode ( true ) ;
}

void CMyShellDlg::OnBtnAlcZoom ()
{
	BOOL bScale = CastleManagerQuery ()->GetScaleFlag () ;
	if ( bScale )
		m_BtnData3983F4.ChangeImage ( ( char* ) "alc_zoomin" ) ;
	else
		m_BtnData3983F4.ChangeImage ( ( char* ) "alc_zoomOut" ) ;
	CastleManagerQuery ()->SetScaleFlag ( bScale == 0 ) ;
}

void CMyShellDlg::OnBtnAlcLkcb ()
{
	CastleManagerQuery ()->SendCmd27 ( CastleManagerQuery ()->GetCastleData ( 0 ) ) ;
	CastleManagerQuery ()->Reinit () ;
}

void CMyShellDlg::ToggleCastleButtons ()
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		if ( m_BtnData39893C.IsWindowEnabled () )
			m_BtnData39893C.EnableWindow ( false ) ;
		else
			m_BtnData39893C.EnableWindow ( true ) ;
	}
	if ( m_BtnData398698.IsWindowEnabled () )
		m_BtnData398698.EnableWindow ( false ) ;
	else
		m_BtnData398698.EnableWindow ( true ) ;
	if ( m_BtnData3964C0.IsWindowEnabled () )
		m_BtnData3964C0.EnableWindow ( false ) ;
	else
		m_BtnData3964C0.EnableWindow ( true ) ;
	if ( m_BtnData3983F4.IsWindowEnabled () )
		m_BtnData3983F4.EnableWindow ( false ) ;
	else
		m_BtnData3983F4.EnableWindow ( true ) ;
}

void CMyShellDlg::OnBtnDragon ()
{
	if ( g_objHero.IsDead () )
		return ;
	if ( g_objHero.TestStatus ( USERSTATUS_DATA62 ) )
	{
		if ( g_objHero.GetCommand ()->iType == _COMMAND_JUMP )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161097 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
			return ;
		}
		g_objHero.QueryNobility ()->SendMsgNameB2 () ;
		return ;
	}
	CMagic* pMagic = g_objHero.GetMagic ( 1013 ) ;
	if ( pMagic == NULL )
		return ;
	if ( pMagic->m_infoMagicType.dwActionSort != 0x43 )
		return ;
	if ( g_objHero.TestStatus ( USERSTATUS_DATA62 ) )
		return ;
	if ( g_objHero.IsMagicAttackBusy () && pMagic->GetActionSort () != 0x41 )
		return ;
	g_objHero.MagicAttack ( 1013, g_objHero.GetID (), false, 0 ) ;
}

void CMyShellDlg::OnBtnCorpsWar ()
{
	if ( CorpsWarQuery ()->GetResultShow () == 2 )
	{
		CorpsWarQuery ()->SetResultShow ( 1 ) ;
		m_BtnData39773C.ChangeImage ( ( char* ) "CorpsW_jia_+" ) ;
	}
	else if ( CorpsWarQuery ()->GetResultShow () == 1 )
	{
		CorpsWarQuery ()->SetResultShow ( 2 ) ;
		m_BtnData39773C.ChangeImage ( ( char* ) "CorpsW_jian_-" ) ;
	}
}

void CMyShellDlg::ShowScreenShotEffect ()
{
	m_EffectExItemPos.x = CMyBitmap::GetScreenWidth () / 2 ;
	m_EffectExItemPos.y = CMyBitmap::GetScreenHeight () / 2 ;
	m_EffectExItem.Add ( "ScreenShot", 0, 0, 0, 0 ) ;
	RoleDataQuery ()->PlaySound ( "10349", 0, 0, 0, 0, 100 ) ;
}

void CMyShellDlg::ShowCorpsWarWidgets ()
{
	if ( g_objGameMap.GetType () & 0x80 )
	{
		if ( m_ImgData397B7C.IsWindowEnabled () )
			m_ImgData397B7C.Show ( 0, 0 ) ;
		if ( m_PrgData398328.IsWindowEnabled () )
		{
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataE8 ( &dwData, &dwMax ) ;
			m_PrgData398328.Show ( 0, 0, dwData, dwMax, 0xFF, false ) ;
		}
		if ( m_StcData397E68.IsWindowEnabled () )
			m_StcData397E68.Show ( 0, 0 ) ;
		if ( m_ImgData3979E0.IsWindowEnabled () )
			m_ImgData3979E0.Show ( 0, 0 ) ;
		if ( m_PrgData39825C.IsWindowEnabled () )
		{
			DWORD dwData = 0, dwMax = 0 ;
			CorpsWarQuery ()->GetDataEC ( &dwData, &dwMax ) ;
			m_PrgData39825C.Show ( 0, 0, dwData, dwMax, 0xFF, false ) ;
		}
		if ( m_StcData397D18.IsWindowEnabled () )
			m_StcData397D18.Show ( 0, 0 ) ;
		if ( m_BtnData39773C.IsWindowEnabled () )
			m_BtnData39773C.Show ( 0, 0 ) ;
	}
	if ( g_objGameMap.IsNotFlag200000 () && m_BtnData397FB8.IsWindowEnabled () )
		m_BtnData397FB8.Show ( 0, 0 ) ;
}

void CMyShellDlg::OnBtnHailFellow ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
}

void CMyShellDlg::OnBtnTodoList ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	if ( !m_DlgMain.m_DlgToDoSummary.m_bShow )
	{
		::PostCmd ( ::CMD_NORMAL + 862, 0 ) ;
		m_BtnData396F50.EnableWindow ( false ) ;
	}
}

bool CMyShellDlg::IsCastleButtonsEnabled ()
{
	bool bEnabled = true ;
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
		bEnabled = m_BtnData39893C.IsWindowEnabled () != 0 ;
	bool bEnabled2 = m_BtnData398698.IsWindowEnabled () != 0 ;
	bEnabled = bEnabled & bEnabled2 ;
	bool bEnabled3 = m_BtnData3983F4.IsWindowEnabled () != 0 ;
	bEnabled = bEnabled & bEnabled3 ;
	bool bEnabled4 = m_BtnData3964C0.IsWindowEnabled () != 0 ;
	return bEnabled4 & bEnabled ;
}

void CMyShellDlg::OnBtnAntiquityMagic ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	::PostMessage ( m_hWnd, WM_MY_MESSAGE, 655, 0 ) ;
}

void CMyShellDlg::OnBtnEquipLost ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	BOOL bDlg662Show = m_DlgMain.m_DlgLostStore.m_bShow ;
	if ( !bDlg662Show )
	{
		g_objHero.OpenPackage ( 0, 130, 100, TRUE ) ;
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurMDlgID = 211 ;
		m_DlgMain.m_DlgLostStore.EnableWindow ( true ) ; m_DlgMain.m_DlgLostStore.Refresh () ;
	}
}

int CMyShellDlg::GetPetScoreSum ( bool bGlobal, CItem* pItem )
{
	OBJID idItem = ID_NONE ;
	if ( !bGlobal )
	{
		if ( pItem == NULL )
			return 0 ;
		idItem = pItem->GetID () ;
	}
	DWORD* pData = g_objHero.GetMsg2050Data ( idItem ) ;
	if ( m_dwMsgDlgOwner != 142 )
		return 0 ;
	if ( pData == NULL )
		return 0 ;
	return ( int )( pData[18] + pData[16] + pData[15] + pData[14] + pData[13] + pData[12] + pData[11] + pData[10] + pData[9]
					+ pData[8] + pData[7] + pData[6] + pData[5] + pData[4] + pData[3] + pData[2] + pData[1] + pData[0] ) ;
}

void CMyShellDlg::OnBtnPathDisplay ()
{
	CastleManagerQuery ()->SetData264 ( CastleManagerQuery ()->GetData264 () == 0 ) ;
}

void CMyShellDlg::OnBtnData4AC ()
{
	CMyShellDlg::OnMyMessageEx ( 694, 0 ) ;
}

void CMyShellDlg::OnBtnAntiquityMagic2 ()
{
	if ( m_DlgMain.m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		return ;
	}
	::PostMessage ( m_hWnd, WM_MY_MESSAGE, 696, 0 ) ;
}

void CMyShellDlg::ShowCardNumber ( int nPosX, int nPosY, int nNumber )
{
	char szNumber[128] = "" ;
	sprintf ( szNumber, "%d", nNumber ) ;
	char szAni[10][128] = { "Card_Num0", "Card_Num1", "Card_Num2", "Card_Num3", "Card_Num4",
							"Card_Num5", "Card_Num6", "Card_Num7", "Card_Num8", "Card_Num9" } ;
	for ( UINT i = 0; i < strlen ( szNumber ); i ++ )
	{
		int nDigit = szNumber[i] - '0' ;
		if ( nDigit < 0 || nDigit >= 10 )
			continue ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, szAni[nDigit], EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
		{
			pAni->Show ( 0, nPosX, m_dwData39A070 + nPosY + 2, 0, 0 ) ;
			nPosX += 8 ;
		}
	}
}
