#include "stdafx.h"
#include <new>
#include "MyShell.h"
#include "DlgTyroHelp.h"

#include "MyShellDlg.h"
#include "Hero.h"
#include "Pet.h"
#include "NetMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

extern CMyShellDlg* gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const OBJID	TYROHELP_MONSTERHEAD	= 10003 ;

CDlgTyroHelpMgr::CDlgTyroHelpMgr()
{
}

CDlgTyroHelpMgr::~CDlgTyroHelpMgr()
{
	CDlgTyroHelpMgr::Clear () ;
}

void CDlgTyroHelpMgr::Clear()
{
	for ( int i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( pDlg )
			delete pDlg ;
	}
	m_deqTyroHelp.clear () ;
	if ( gpDlgShell != NULL && ::IsWindow ( gpDlgShell->m_DlgMain.m_DlgTyroHelpGuide.GetSafeHwnd () ) )
		gpDlgShell->m_DlgMain.m_DlgTyroHelpGuide.EnableWindow ( false ) ;
}

void CDlgTyroHelpMgr::AddTyroHelp(OBJID idHelp, DWORD dwData, int nCorner)
{
	if ( !gpDlgShell->m_DlgMain.m_btTyroHelp )
		return ;
	if ( !g_objHero.m_bData12BC )
		return ;
	int i ;
	for ( i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( pDlg->m_idHelp == idHelp )
		{
			pDlg->SetTyroHelp ( idHelp, dwData, nCorner, true ) ;
			return ;
		}
	}
	for ( i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( !pDlg->m_bShow && !pDlg->m_bPending )
		{
			pDlg->SetTyroHelp ( idHelp, dwData, nCorner, true ) ;
			return ;
		}
	}
#pragma push_macro("new")
#undef new
	CDlgTyroHelp* pDlg = ::new ( std::nothrow ) CDlgTyroHelp ;
#pragma pop_macro("new")
	pDlg->Create ( CDlgTyroHelp::IDD, gpDlgShell->m_DlgMain.GetParent () ) ;
	pDlg->ShowWindow ( SW_HIDE ) ;
	pDlg->EnableWindow ( false ) ;
	pDlg->SetTyroHelp ( idHelp, dwData, nCorner, true ) ;
	m_deqTyroHelp.push_back ( pDlg ) ;
}

void CDlgTyroHelpMgr::Show()
{
	for ( int i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( pDlg->m_bPending )
		{
			pDlg->ShowWindow ( SW_SHOW ) ;
			pDlg->EnableWindow ( true ) ;
			::BringWindowToTop ( pDlg->m_hWnd ) ;
			pDlg->m_bPending = false ;
		}
		if ( pDlg->m_bShow )
			pDlg->Show () ;
	}
}

CDlgTyroHelp* CDlgTyroHelpMgr::GetTyroHelp(OBJID idHelp)
{
	for ( int i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( pDlg->m_idHelp == idHelp )
			return pDlg ;
	}
	return NULL ;
}

void CDlgTyroHelpMgr::HideTyroHelp(OBJID idHelp)
{
	for ( int i = ( int )m_deqTyroHelp.size () - 1; i >= 0; i-- )
	{
		CDlgTyroHelp* pDlg = m_deqTyroHelp[i] ;
		if ( pDlg->m_idHelp == idHelp )
			pDlg->EnableWindow ( false ) ;
	}
}

CDlgTyroHelp::CDlgTyroHelp(CWnd* pParent )
	: CDialog(CDlgTyroHelp::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_dwTime = 0 ;
	m_bNoShow = false ;
	m_bPending = false ;
}


void CDlgTyroHelp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2298, m_BtnSketch);
	DDX_Control(pDX, 2299, m_StaText);
	DDX_Control(pDX, 1221, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTyroHelp, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(1221, OnBtnClose)
	ON_BN_CLICKED(2298, OnBtnSketch)
END_MESSAGE_MAP()

LRESULT CDlgTyroHelp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
	}
	else if ( message == WM_PAINT )
	{
		PAINTSTRUCT ps ;
		::BeginPaint ( m_hWnd, &ps ) ;
		::EndPaint ( m_hWnd, &ps ) ;
		return 0 ;
	}
	else if ( message == WM_ERASEBKGND )
		return true ;
	else if ( message == WM_NCPAINT )
		return 0 ;
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgTyroHelp::OnBtnClose () ;
			return true ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTyroHelp::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgTyroHelp::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgTyroHelp::IDD ) ;

	CDlgTyroHelp::GetWindowRect ( m_rcWnd ) ;
	m_BtnClose.GetWindowRect ( m_rcClose ) ;
	CDlgTyroHelp::ScreenToClient ( m_rcClose ) ;
	m_BtnSketch.GetWindowRect ( m_rcSketch ) ;
	CDlgTyroHelp::ScreenToClient ( m_rcSketch ) ;
	m_StaText.GetWindowRect ( m_rcText ) ;
	CDlgTyroHelp::ScreenToClient ( m_rcText ) ;

	m_BtnClose.Init ( m_rcWnd.left, m_rcWnd.top, "PublicClose" ) ;
	m_StaText.Init ( m_rcWnd.left, m_rcWnd.top, 2 ) ;
	m_BtnSketch.Init ( m_rcWnd.left, m_rcWnd.top, "HelpSketch", 2 ) ;
	return TRUE;
}

void CDlgTyroHelp::Show()
{
	if ( !m_bShow )
		return ;
	if ( !gpDlgShell->m_DlgMain.m_btTyroHelp || TimeGetSecond () >= m_dwBeginTime + m_dwTime )
	{
		CDlgTyroHelp::OnBtnClose () ;
		return ;
	}
	IAni* ShowAni ;
	int nFrame ;
	switch ( m_nCorner )
	{
	case 1:
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HelpUManuscript", EXIGENCE_IMMEDIATE ) ;
		nFrame = 1 ;
		break ;
	case 2:
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HelpUManuscript", EXIGENCE_IMMEDIATE ) ;
		nFrame = 0 ;
		break ;
	case 3:
		nFrame = 0 ;
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HelpDManuscript", EXIGENCE_IMMEDIATE ) ;
		break ;
	case 4:
		nFrame = 1 ;
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HelpDManuscript", EXIGENCE_IMMEDIATE ) ;
		break ;
	case 5:
		nFrame = 0 ;
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HelpManuscript", EXIGENCE_IMMEDIATE ) ;
		break ;
	default:
		return ;
	}
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( nFrame, m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y + m_nOffsetY ) ;
	m_StaText.Show ( m_Pnt.x + m_nTextOffsetX, m_Pnt.y + m_nOffsetY ) ;
	if ( m_bNoShow )
		m_BtnSketch.Show ( m_Pnt.x, m_Pnt.y + m_nOffsetY ) ;
}

void CDlgTyroHelp::OnBtnClose()
{
	if ( m_bNoShow )
	{
		gpDlgShell->m_DlgMain.m_btTyroHelp = 0 ;
		char szIniFile[255] = "" ;
		sprintf ( szIniFile, "Log/%s/%s/TyroHelp.ini", g_szServerName, g_objHero.GetName () ) ;
		::WritePrivateProfileString ( "TyroHelp", "NoShow", "1", szIniFile ) ;
	}
	CDlgTyroHelp::EnableWindow ( false ) ;
}

void CDlgTyroHelp::OnBtnSketch()
{
	m_bNoShow = !m_bNoShow ;
}

void CDlgTyroHelp::SetTyroHelp(OBJID idHelp, DWORD dwData, int nCorner, bool bRestart)
{
	TyroHelpInfo* pInfo = RoleDataQuery()->GetTyroHelpInfo ( idHelp ) ;
	if ( pInfo == NULL )
		return ;
	m_nCorner = nCorner ;
	switch ( pInfo->nDisplayType )
	{
	case 1:
		{
			CPet* pPet = g_objHero.GetPetByItemID ( dwData ) ;
			if ( pPet )
				pPet->SetCryOut ( ( char* )pInfo->strText.c_str (), pInfo->nTime ) ;
		}
		return ;
	case 2:
		m_Pnt.x = pInfo->nX ;
		m_Pnt.y = pInfo->nY ;
		m_nCorner = pInfo->nDir ;
		break ;
	case 3:
		{
			int nPosX, nPosY ;
			if ( idHelp == TYROHELP_MONSTERHEAD )
			{
				if ( !gpDlgShell->m_DlgMain.m_DlgMonsterHeads.GetHeadPos ( &nPosX, &nPosY, dwData ) )
				{
					nPosX = 0x155 ;
					nPosY = 0xC8 ;
				}
			}
			else
			{
				nPosX = dwData & 0xFFFF ;
				nPosY = dwData >> 16 ;
			}
			CPoint pnt ( nPosX, nPosY ) ;
			CDlgTyroHelp::GetParent ()->ScreenToClient ( &pnt ) ;
			m_Pnt = pnt ;
		}
		break ;
	default:
		return ;
	}
	if ( bRestart )
		m_dwBeginTime = TimeGetSecond () ;
	m_idHelp = idHelp ;
	m_dwData = dwData ;
	m_dwTime = pInfo->nTime ;
	m_nTextOffsetX = 0 ;
	m_nOffsetY = 0 ;
	if ( m_nCorner == 0 )
	{
		if ( m_Pnt.x < CMyBitmap::GetScreenWidth () / 2 )
			m_nCorner = ( m_Pnt.y >= CMyBitmap::GetScreenHeight () / 2 ) ? 3 : 1 ;
		else
			m_nCorner = ( m_Pnt.y >= CMyBitmap::GetScreenHeight () / 2 ) ? 4 : 2 ;
	}
	int nOffsetX = 0, nOffsetY = 0 ;
	switch ( m_nCorner )
	{
	case 1:
		m_nOffsetY = 20 ;
		nOffsetX = -30 ;
		break ;
	case 2:
		m_nOffsetY = 20 ;
		nOffsetX = -178 ;
		break ;
	case 3:
		nOffsetX = -80 ;
		nOffsetY = -17 ;
		break ;
	case 4:
		nOffsetX = 132 ;
		nOffsetY = -17 ;
		break ;
	case 5:
		m_nOffsetY = 20 ;
		break ;
	}
	m_StaText.SetWindowText ( pInfo->strText.c_str () ) ;
	if ( pInfo->nDisplayType == 3 )
	{
		m_Pnt.x += nOffsetX ;
		m_Pnt.y += nOffsetY ;
	}
	switch ( m_nCorner )
	{
	case 1:
	case 2:
	case 5:
		CDlgTyroHelp::MoveWindow ( m_Pnt.x, m_Pnt.y + 18, m_rcWnd.right - m_rcWnd.left, m_rcWnd.bottom - m_rcWnd.top - 18, true ) ;
		break ;
	case 3:
	case 4:
		CDlgTyroHelp::MoveWindow ( m_Pnt.x, m_Pnt.y, m_rcWnd.right - m_rcWnd.left, m_rcWnd.bottom - m_rcWnd.top - 20, true ) ;
		break ;
	}
	m_BtnClose.MoveWindow ( m_rcClose.left, m_rcClose.top, m_rcClose.right - m_rcClose.left, m_rcClose.bottom - m_rcClose.top, true ) ;
	m_BtnSketch.MoveWindow ( m_rcSketch.left, m_rcSketch.top, m_rcSketch.right - m_rcSketch.left, m_rcSketch.bottom - m_rcSketch.top, true ) ;
	m_StaText.MoveWindow ( m_rcText.left, m_rcText.top, m_rcText.right - m_rcText.left, m_rcText.bottom - m_rcText.top, true ) ;
	if ( pInfo->nMonsterGuide != 0 )
	{
		gpDlgShell->m_DlgMain.m_DlgTyroHelpGuide.SetGuide ( m_idHelp, pInfo->nMonsterGuide ) ;
	}
	m_bPending = true ;
}
