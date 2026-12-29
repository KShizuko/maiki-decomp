#include "stdafx.h"
#include "myshell.h"
#include "DlgPathFind.h"

#include "Hero.h"
#include "3DGameMap.h"
#include "Shop.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	PATHFIND_ROW_HEIGHT		= 32 ;
const int	PATHFIND_MENU_WIDTH		= 170 ;
const DWORD	PATHFIND_HOVER_TIME		= 5000 ;
const UINT	WM_PATHFIND_GO			= 0x465 ;

CDlgPathFind::CDlgPathFind(CWnd* pParent )
	: CMyDialog(CDlgPathFind::IDD, pParent)
{
	m_bPressed = FALSE ;
	m_idMap = 0 ;
	m_idSubParent = 0 ;
	m_dwHoverTime = 0 ;
	m_bNone = FALSE ;
}

CDlgPathFind::~CDlgPathFind()
{
}


void CDlgPathFind::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2400, m_ImgAnchor);
}


BEGIN_MESSAGE_MAP(CDlgPathFind, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_CAPTURECHANGED()
END_MESSAGE_MAP()

LRESULT CDlgPathFind::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_PATHFIND_GO )
	{
		if ( m_nDestX != -1 && m_nDestY != -1 )
		{
			::PostMessage ( CDlgPathFind::GetParent ()->m_hWnd, WM_MY_MESSAGE, 332, 0 ) ;
			this->EnableWindow ( false ) ;
		}
	}
	else if ( message == WM_ENABLE && wParam )
	{
		m_idMap = g_objGameMap.GetID () ;
		this->LoadMenu ( m_idMap ) ;
		m_setSubMenu.clear () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgPathFind::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 2 ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CPoint pt ( rect.left, rect.top ) ;
	::ScreenToClient ( CDlgPathFind::GetParent ()->GetSafeHwnd (), &pt ) ;
	pt.y += g_objHero.GetData5F48 () ;
	MoveWindow ( pt.x, pt.y, rect.right - rect.left, rect.bottom - rect.top, true ) ;
	CRect rcDlg;
	CMyDialog::GetDlgRect(rcDlg);

	m_StaTitle.Init ( rcDlg.left, rcDlg.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142506 ) ) ;
	m_BtnHelp.Init ( rcDlg.left, rcDlg.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rcDlg.left, rcDlg.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_ImgAnchor.Init ( rcDlg.left, rcDlg.top, NULL, 2, -1, "NULL" ) ;
	m_strBg = "path_title + path_target + path_menutitle + path_bottom" ;
	return TRUE;
}

void CDlgPathFind::ShowMenu()
{
	RECT rc ;
	::GetWindowRect ( m_ImgAnchor.m_hWnd, &rc ) ;
	this->ScreenToClient ( &rc ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "path_title", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + rc.left, m_Pnt.y + rc.top - 32, 0, 0 ) ;
	this->ShowItems ( m_setMenu ) ;
	this->ShowBottom ( m_Pnt.x + rc.left, m_Pnt.y + ( m_setMenu.size () + 1 ) * PATHFIND_ROW_HEIGHT ) ;
}

void CDlgPathFind::ShowSubMenu()
{
	if ( m_setSubMenu.size () == 0 )
		return ;
	if ( ::TimeGet () - m_dwHoverTime > PATHFIND_HOVER_TIME )
	{
		m_idSubParent = -1 ;
		m_setSubMenu.erase ( m_setSubMenu.begin (), m_setSubMenu.end () ) ;
		CRgn rgn ;
		rgn.CreateRectRgnIndirect ( &m_rcRgn ) ;
		CDlgPathFind::SetWindowRgn ( ( HRGN )rgn, TRUE ) ;
		return ;
	}
	int x = m_setSubMenu[0].rc.left ;
	int y = m_setSubMenu[0].rc.top ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "path_menutitle", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y - 17, 0, 0 ) ;
	RECT rcTitle ;
	rcTitle.left = x ;
	rcTitle.right = x + PATHFIND_MENU_WIDTH ;
	rcTitle.top = y - 17 ;
	rcTitle.bottom = y ;
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	if ( ::PtInRect ( &rcTitle, pt ) )
		m_dwHoverTime = ::TimeGet () ;
	this->ShowItems ( m_setSubMenu ) ;
	this->ShowBottom ( m_Pnt.x + x, m_setSubMenu.size () * PATHFIND_ROW_HEIGHT + m_Pnt.y + y ) ;
}

void CDlgPathFind::ShowTip()
{
	if ( !m_bTipShow )
		return ;
	if ( m_strTip.size () == 0 )
		return ;
	std::vector<std::string> setLine ;
	::SplitText ( m_strTip, setLine ) ;
	int x = m_nTipX ;
	int y = m_nTipY ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			RECT rcSrc = { 0, 0, nWidth, nHeight } ;
			pAni->ShowEx ( 0, x - 4, y - 4, &rcSrc, PATHFIND_MENU_WIDTH, ( sizeFont.iHeight + 2 ) * setLine.size () + 8, 0, 0 ) ;
		}
	}
	for ( int i = 0; i < ( int )setLine.size (); i++ )
		CMyBitmap::ShowString ( x, y + ( sizeFont.iHeight + 2 ) * i, 0xFFFFFFFF, setLine[i].c_str (), NULL, 0, 0 ) ;
}

void CDlgPathFind::ShowItems(std::vector<PATH_MENU_ITEM>& setItem)
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	BOOL bHover = false ;
	BOOL bRenew = false ;
	for ( int i = 0; i < ( int )setItem.size (); i++ )
	{
		PATH_MENU_ITEM& item = setItem[i] ;
		int nLeft = item.rc.left ;
		int nTop = item.rc.top ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "path_target", EXIGENCE_IMMEDIATE ) ;
		int nFrame = 0 ;
		if ( pAni )
		{
			if ( ::PtInRect ( &item.rc, pt ) )
			{
				if ( m_bPressed )
				{
					m_nDestX = item.info.dwData[1] ;
					m_nDestY = item.info.dwData[2] ;
					m_strDest = item.info.szName ;
					nFrame = 2 ;
					if ( !m_bNone )
						::PostMessage ( m_hWnd, WM_PATHFIND_GO, i, 0 ) ;
				}
				else
				{
					nFrame = 1 ;
					bHover = true ;
					this->OpenSubMenu ( item.info.dwData[0], item.rc.left, item.rc.top ) ;
				}
				bRenew = true ;
			}
			pAni->Show ( nFrame, m_Pnt.x + nLeft, m_Pnt.y + nTop, 0, 0 ) ;
		}
		CMyBitmap::ShowString ( m_Pnt.x + nLeft + 35, m_Pnt.y + nTop + 10, 0xFFFFFF, item.info.szName, NULL, 0, 0 ) ;
		if ( nFrame == 1 )
		{
			m_nTipX = m_Pnt.x + nLeft - PATHFIND_MENU_WIDTH ;
			m_nTipY = m_Pnt.y + nTop + 10 ;
			m_strTip = item.info.szText ;
		}
	}
	m_bTipShow = bHover ;
	if ( bRenew )
		m_dwHoverTime = ::TimeGet () ;
}

void CDlgPathFind::ShowBottom(int x, int y)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "path_bottom", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, x, y, 0, 0 ) ;
}

BOOL CDlgPathFind::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if ( m_nSlideState == SLIDE_NONE && g_objGameMap.GetID () != m_idMap )
			this->EnableWindow ( false ) ;
		this->ShowMenu () ;
		this->ShowSubMenu () ;
		this->ShowTip () ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgPathFind::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDlgPathFind::SetCapture () ;
	m_bPressed = TRUE ;
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgPathFind::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bPressed = FALSE ;
	::ReleaseCapture () ;
	CMyDialog::OnLButtonUp ( nFlags, point ) ;
}

void CDlgPathFind::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgPathFind::OnCaptureChanged(CWnd* pWnd)
{
	m_bPressed = FALSE ;
	CMyDialog::OnCaptureChanged ( pWnd ) ;
}

void CDlgPathFind::OpenSubMenu(DWORD idParent, int x, int y)
{
	if ( idParent == -1 || idParent == m_idSubParent )
		return ;
	m_idSubParent = idParent ;
	m_setSubMenu.erase ( m_setSubMenu.begin (), m_setSubMenu.end () ) ;
	std::vector<MapDestinationInfo> setInfo ;
	RoleDataQueryEx()->GetMapDestinationByParent ( idParent, setInfo ) ;
	if ( setInfo.size () == 0 )
		return ;
	x = x - PATHFIND_MENU_WIDTH ;
	int nBottom = setInfo.size () * PATHFIND_ROW_HEIGHT + y + 17 ;
	CRect rcDlg ;
	CMyDialog::GetDlgRect ( rcDlg ) ;
	CDlgPathFind::GetParent ()->ScreenToClient ( rcDlg ) ;
	int nOver = nBottom + rcDlg.top - CMyBitmap::GetScreenHeight () + 75 ;
	if ( nOver > 0 )
		y = y - nOver ;
	RECT rcMenu ;
	rcMenu.left = x ;
	rcMenu.top = y ;
	rcMenu.right = x + PATHFIND_MENU_WIDTH ;
	rcMenu.bottom = y + 17 ;
	RECT rcItem ;
	rcItem.left = x ;
	rcItem.top = y + 17 ;
	rcItem.right = x + PATHFIND_MENU_WIDTH ;
	rcItem.bottom = y + 49 ;
	::UnionRect ( &rcMenu, &rcMenu, &rcItem ) ;
	for ( int i = 0; i < ( int )setInfo.size (); i++ )
	{
		PATH_MENU_ITEM item ;
		item.rc = rcItem ;
		item.info = setInfo[i] ;
		m_setSubMenu.push_back ( item ) ;
		::OffsetRect ( &rcItem, 0, PATHFIND_ROW_HEIGHT ) ;
		::UnionRect ( &rcMenu, &rcMenu, &rcItem ) ;
	}
	CRgn rgnMenu ;
	CRgn rgnMain ;
	rgnMenu.CreateRectRgnIndirect ( &rcMenu ) ;
	rgnMain.CreateRectRgnIndirect ( &m_rcRgn ) ;
	rgnMenu.CombineRgn ( &rgnMenu, &rgnMain, RGN_OR ) ;
	CDlgPathFind::SetWindowRgn ( ( HRGN )rgnMenu, TRUE ) ;
}

void CDlgPathFind::LoadMenu(OBJID idMap)
{
	m_setMenu.erase ( m_setMenu.begin (), m_setMenu.end () ) ;
	std::vector<MapDestinationInfo> setInfo ;
	RoleDataQueryEx()->GetMapDestinationByMap ( idMap, setInfo ) ;
	RECT rcAnchor ;
	::GetWindowRect ( m_ImgAnchor.m_hWnd, &rcAnchor ) ;
	this->ScreenToClient ( &rcAnchor ) ;
	RECT rcMenu ;
	rcMenu.left = rcAnchor.left ;
	rcMenu.top = 0 ;
	rcMenu.right = rcAnchor.right - rcAnchor.left + rcAnchor.left ;
	rcMenu.bottom = 32 ;
	RECT rcItem ;
	rcItem.left = rcAnchor.left ;
	rcItem.top = rcAnchor.top ;
	rcItem.right = rcMenu.right ;
	rcItem.bottom = rcAnchor.top + PATHFIND_ROW_HEIGHT ;
	::UnionRect ( &rcMenu, &rcMenu, &rcItem ) ;
	m_bNone = FALSE ;
	if ( setInfo.size () != 0 )
	{
		for ( int i = 0; i < ( int )setInfo.size (); i++ )
		{
			PATH_MENU_ITEM item ;
			item.rc = rcItem ;
			item.info = setInfo[i] ;
			m_setMenu.push_back ( item ) ;
			::OffsetRect ( &rcItem, 0, PATHFIND_ROW_HEIGHT ) ;
			::UnionRect ( &rcMenu, &rcMenu, &rcItem ) ;
		}
	}
	else
	{
		m_bNone = TRUE ;
		MapDestinationInfo info ;
		info.szText[0] = 0 ;
		strcpy ( info.szName, GameDataSetQuery()->GetStr ( 142500 ) ) ;
		info.dwData[2] = 0 ;
		info.dwData[1] = 0 ;
		PATH_MENU_ITEM item ;
		item.info = info ;
		item.rc = rcItem ;
		m_setMenu.push_back ( item ) ;
	}
	CRgn rgn ;
	rgn.CreateRectRgnIndirect ( &rcMenu ) ;
	CDlgPathFind::SetWindowRgn ( ( HRGN )rgn, TRUE ) ;
	m_rcRgn = rcMenu ;
}
