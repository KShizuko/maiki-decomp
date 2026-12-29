#include "stdafx.h"
#include "myshell.h"
#include "DlgNewsList.h"
#include "MyShellDlg.h"

#include "BaseFunc.h"
#include "MyGameDataImp.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgNewsList::CDlgNewsList(CWnd* pParent )
	: CMyDialog(CDlgNewsList::IDD, pParent)
{
	m_nPage = 0 ;
}


void CDlgNewsList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1631, m_BtnCustom);
	DDX_Control(pDX, 3023, m_StaTitle);
	DDX_Control(pDX, 2999, m_StaIndex8);
	DDX_Control(pDX, 2998, m_StaIndex7);
	DDX_Control(pDX, 2997, m_StaIndex6);
	DDX_Control(pDX, 2996, m_StaIndex5);
	DDX_Control(pDX, 2995, m_StaIndex4);
	DDX_Control(pDX, 2994, m_StaIndex3);
	DDX_Control(pDX, 2993, m_StaIndex2);
	DDX_Control(pDX, 2992, m_StaIndex1);
	DDX_Control(pDX, 2986, m_StaNews8);
	DDX_Control(pDX, 2984, m_StaNews7);
	DDX_Control(pDX, 2982, m_StaNews6);
	DDX_Control(pDX, 2980, m_StaNews5);
	DDX_Control(pDX, 2978, m_StaNews4);
	DDX_Control(pDX, 2976, m_StaNews3);
	DDX_Control(pDX, 2974, m_StaNews2);
	DDX_Control(pDX, 2973, m_StaNews1);
	DDX_Control(pDX, 2987, m_StaRead8);
	DDX_Control(pDX, 2985, m_StaRead7);
	DDX_Control(pDX, 2983, m_StaRead6);
	DDX_Control(pDX, 2981, m_StaRead5);
	DDX_Control(pDX, 2979, m_StaRead4);
	DDX_Control(pDX, 2977, m_StaRead3);
	DDX_Control(pDX, 2975, m_StaRead2);
	DDX_Control(pDX, 2972, m_StaRead1);
	DDX_Control(pDX, 2990, m_BtnHelp);
	DDX_Control(pDX, 2989, m_BtnPageDown);
	DDX_Control(pDX, 2991, m_BtnClose);
	DDX_Control(pDX, 2988, m_BtnPageUp);
}


BEGIN_MESSAGE_MAP(CDlgNewsList, CMyDialog)
	ON_BN_CLICKED(2990, OnBtnHelp)
	ON_BN_CLICKED(2991, OnBtnClose)
	ON_BN_CLICKED(2988, OnBtnPageUp)
	ON_BN_CLICKED(2989, OnBtnPageDown)
	ON_BN_CLICKED(1631, OnBtnCustom)
END_MESSAGE_MAP()

BOOL CDlgNewsList::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CDlgNewsList::SetLinePointer () ;
	for ( int i = 0; i < 8; i++ )
	{
		m_Line[i].pStaIndex->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_Line[i].pStaRead->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_Line[i].pStaTitle->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_Line[i].pStaIndex->SetFontColor ( 0x2F257 ) ;
		m_Line[i].pStaTitle->SetFontColor ( 0xC69608 ) ;
		m_Line[i].pStaIndex->SetFontType ( 1 ) ;
		m_Line[i].pStaRead->SetFontType ( 1 ) ;
		m_Line[i].pStaTitle->SetFontType ( 1 ) ;
		m_Line[i].pStaIndex->SetFontName ( 2 ) ;
		m_Line[i].pStaRead->SetFontName ( 2 ) ;
		m_Line[i].pStaTitle->SetFontName ( 2 ) ;
		m_Line[i].pStaIndex->EnableWindow ( false ) ;
		m_Line[i].pStaRead->EnableWindow ( false ) ;
		m_Line[i].pStaTitle->EnableWindow ( false ) ;
		m_Line[i].pStaIndex->SetWindowText ( NULL ) ;
		m_Line[i].pStaRead->SetWindowText ( NULL ) ;
		m_Line[i].pStaTitle->SetWindowText ( NULL ) ;
	}
	m_BtnCustom.Init ( rect.left, rect.top, "Newschannael", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageU", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	for ( int j = 0; j < 8; j++ )
	{
		m_Line[j].pStaRead->SetWindowText ( GameDataSetQuery()->GetStr ( 143366 ) ) ;
		m_Line[j].pStaRead->SetFontColor ( 0xFF6BACFD ) ;
	}
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 143367 ) ) ;
	m_strBg = "PetBG02" ;
	return TRUE ;
}

void CDlgNewsList::ShowUnderline(int nPosX, int nPosY, const char* pszText)
{
	if ( pszText != NULL && strlen ( pszText ) != 0 )
	{
		CMySize sizeFont = { 0, 0 } ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		int nLineY = sizeFont.iHeight + nPosY + 3 ;
		CMyBitmap::ShowLine ( nPosX, nLineY, ( int )strlen ( pszText ) * sizeFont.iWidth + nPosX, nLineY, 0xFF6BACFD ) ;
	}
}

BOOL CDlgNewsList::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		for ( int i = 0; i < 8; i++ )
		{
			CMyStatic* pStaRead = m_Line[i].pStaRead ;
			if ( pStaRead != NULL && pStaRead->IsWindowEnabled () )
			{
				CRect rect ;
				::GetWindowRect ( pStaRead->m_hWnd, rect ) ;
				this->ScreenToClient ( rect ) ;
				CPoint pt ;
				::GetCursorPos ( &pt ) ;
				::ScreenToClient ( m_hWnd, &pt ) ;
				if ( ::PtInRect ( rect, pt ) )
				{
					CDlgNewsList::OpenNews ( i ) ;
					break ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgNewsList::SetLinePointer()
{
	m_Line[0].pStaIndex = &m_StaIndex1 ; m_Line[0].pStaRead = &m_StaRead1 ; m_Line[0].pStaTitle = &m_StaNews1 ;
	m_Line[1].pStaIndex = &m_StaIndex2 ; m_Line[1].pStaRead = &m_StaRead2 ; m_Line[1].pStaTitle = &m_StaNews2 ;
	m_Line[2].pStaIndex = &m_StaIndex3 ; m_Line[2].pStaRead = &m_StaRead3 ; m_Line[2].pStaTitle = &m_StaNews3 ;
	m_Line[3].pStaIndex = &m_StaIndex4 ; m_Line[3].pStaRead = &m_StaRead4 ; m_Line[3].pStaTitle = &m_StaNews4 ;
	m_Line[4].pStaIndex = &m_StaIndex5 ; m_Line[4].pStaRead = &m_StaRead5 ; m_Line[4].pStaTitle = &m_StaNews5 ;
	m_Line[5].pStaIndex = &m_StaIndex6 ; m_Line[5].pStaRead = &m_StaRead6 ; m_Line[5].pStaTitle = &m_StaNews6 ;
	m_Line[6].pStaIndex = &m_StaIndex7 ; m_Line[6].pStaRead = &m_StaRead7 ; m_Line[6].pStaTitle = &m_StaNews7 ;
	m_Line[7].pStaIndex = &m_StaIndex8 ; m_Line[7].pStaRead = &m_StaRead8 ; m_Line[7].pStaTitle = &m_StaNews8 ;
}

void CDlgNewsList::OnBtnPageUp()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		CDlgNewsList::Refresh () ;
	}
}

void CDlgNewsList::OnBtnPageDown()
{
	int nAmount = CDlgNewsList::GetPageAmount () ;
	if ( m_nPage + 1 < nAmount )
	{
		m_nPage++ ;
		CDlgNewsList::Refresh () ;
	}
}

void CDlgNewsList::Refresh()
{
	if ( !m_bShow )
		return ;
	int nAmount = m_setNews.size () ;
	int i ;
	for ( i = 0; i < 8; i++ )
	{
		int nIndex = i + m_nPage * 8 ;
		if ( nIndex >= nAmount )
			break ;
		m_Line[i].pStaIndex->EnableWindow ( true ) ;
		m_Line[i].pStaRead->EnableWindow ( true ) ;
		m_Line[i].pStaTitle->EnableWindow ( true ) ;
		char szIndex[100] = "" ;
		sprintf ( szIndex, "%d", nIndex + 1 ) ;
		m_Line[i].pStaIndex->SetWindowText ( szIndex ) ;
		const char* pszTitle = m_setNews[nIndex].szTitle ;
		char szTitle[100] = "" ;
		::StrCopyLimit ( szTitle, pszTitle, 25 ) ;
		if ( strlen ( szTitle ) < strlen ( pszTitle ) )
			strcat ( szTitle, "..." ) ;
		m_Line[i].pStaTitle->SetWindowText ( szTitle ) ;
	}
	if ( i < 8 )
	{
		for ( ; i < 8; i++ )
		{
			m_Line[i].pStaIndex->EnableWindow ( false ) ;
			m_Line[i].pStaRead->EnableWindow ( false ) ;
			m_Line[i].pStaTitle->EnableWindow ( false ) ;
		}
	}
	m_BtnPageUp.ShowWindow ( m_nPage <= 0 ? SW_HIDE : SW_SHOW ) ;
	int nPageAmount = CDlgNewsList::GetPageAmount () ;
	m_BtnPageDown.ShowWindow ( m_nPage + 1 >= nPageAmount ? SW_HIDE : SW_SHOW ) ;
}

void CDlgNewsList::OpenNews(int nLine)
{
	UINT uIndex = nLine + m_nPage * 8 ;
	if ( uIndex < m_setNews.size () )
		gpDlgShell->m_objNewsManager.OpenLink ( m_setNews[uIndex].szLink ) ;
}

void CDlgNewsList::AddNews(const NewsItem& item)
{
	if ( m_setNews.size () >= 16 )
		m_setNews.erase ( m_setNews.end () - 1 ) ;
	m_setNews.push_front ( item ) ;
	CDlgNewsList::Refresh () ;
}

int CDlgNewsList::GetPageAmount()
{
	int nAmount = m_setNews.size () / 8 ;
	if ( m_setNews.size () % 8 )
		nAmount++ ;
	return nAmount ;
}

BOOL CDlgNewsList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < 8; i++ )
		{
			if ( m_Line[i].pStaIndex->IsWindowEnabled () )
				m_Line[i].pStaIndex->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_Line[i].pStaRead->IsWindowEnabled () )
				m_Line[i].pStaRead->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_Line[i].pStaTitle->IsWindowEnabled () )
				m_Line[i].pStaTitle->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_BtnCustom.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int j = 0; j < 8; j++ )
		{
			if ( m_Line[j].pStaRead->IsWindowEnabled () )
			{
				char szText[256] ;
				m_Line[j].pStaRead->GetWindowText ( szText, 255 ) ;
				CRect rect ;
				::GetWindowRect ( m_Line[j].pStaRead->m_hWnd, rect ) ;
				this->ScreenToClient ( rect ) ;
				CDlgNewsList::ShowUnderline ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, szText ) ;
			}
		}
		for ( int k = 0; k < 8; k++ )
		{
			if ( m_Line[k].pStaTitle->IsMouseFocus () )
			{
				CPoint pt ;
				::GetCursorPos ( &pt ) ;
				CRect rcTitle ;
				::GetWindowRect ( m_Line[k].pStaTitle->m_hWnd, rcTitle ) ;
				::ScreenToClient ( m_hWnd, &pt ) ;
				UINT uIndex = k + m_nPage * 8 ;
				if ( uIndex < m_setNews.size () )
					::ShowTipText ( m_setNews[uIndex].szTitle, m_Pnt.x + pt.x - 10, m_Pnt.y + pt.y + 55, 22, 0xFFFFFF, 0 ) ;
			}
		}
	}
	return true ;
}

LRESULT CDlgNewsList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		CDlgNewsList::Refresh () ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgNewsList::OnBtnCustom()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1D9, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgNewsList::OnBtnHelp()
{
}

void CDlgNewsList::OnBtnClose()
{
	EnableWindow ( false ) ;
}
