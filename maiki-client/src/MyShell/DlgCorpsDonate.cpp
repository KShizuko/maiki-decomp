#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsDonate.h"
#include "Hero.h"
#include "Shop.h"
#include "3DGameMap.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgCorpsDonate::CDlgCorpsDonate(CWnd* pParent )
	: CMyDialog(CDlgCorpsDonate::IDD, pParent)
{
}


void CDlgCorpsDonate::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2525, m_StaDescEmoney);
	DDX_Control(pDX, 3241, m_ImgEmoney);
	DDX_Control(pDX, 3242, m_EdtEmoney);
	DDX_Control(pDX, 1094, m_EdtMoney);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2524, m_StaDesc);
	DDX_Control(pDX, 1116, m_ImgMoney);
	DDX_Control(pDX, 2234, m_BtnConfirm);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgCorpsDonate, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2234, OnBtnConfirm)
	ON_EN_CHANGE(1094, OnChangeEdtMoney)
	ON_EN_SETFOCUS(1094, OnSetfocusEdtMoney)
	ON_EN_KILLFOCUS(1094, OnKillfocusEdtMoney)
	ON_EN_CHANGE(3242, OnChangeEdtEmoney)
	ON_EN_KILLFOCUS(3242, OnKillfocusEdtEmoney)
	ON_EN_SETFOCUS(3242, OnSetfocusEdtEmoney)
END_MESSAGE_MAP()

void CDlgCorpsDonate::OnBtnConfirm()
{
	char szText[100] ;
	m_EdtEmoney.GetWindowText ( szText, 100 ) ;
	RemoveChar ( szText, ',' ) ;
	__int64 i64Emoney = _atoi64 ( szText ) ;
	if ( i64Emoney > 0 )
	{
		m_bMoney = FALSE ;
		if ( i64Emoney > ( __int64 )g_objHero.GetEmoney () )
		{
			this->OnChangeEdtEmoney () ;
			return ;
		}
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 391, ( LPARAM )( int )i64Emoney ) ;
	}
	else
	{
		m_EdtMoney.GetWindowText ( szText, 100 ) ;
		RemoveChar ( szText, ',' ) ;
		__int64 i64Money = _atoi64 ( szText ) ;
		m_bMoney = TRUE ;
		if ( i64Money > ( __int64 )g_objHero.GetMoney () )
		{
			this->OnChangeEdtMoney () ;
			return ;
		}
		if ( i64Money > 0 )
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 391, ( LPARAM )( int )i64Money ) ;
	}
	this->EnableWindow ( false ) ;
}

BOOL CDlgCorpsDonate::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaDescEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_objEffect.TestEffect ( "BoothPrice" ) )
		{
			CMyPos posWorld, posBg ;
			g_objGameMap.Screen2World ( m_ptEffect.x + m_Pnt.x, m_ptEffect.y + m_Pnt.y, posWorld.x, posWorld.y ) ;
			g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
			m_objEffect.Process () ;
			m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
		}
	}
	return true ;
}

BOOL CDlgCorpsDonate::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(160630));
	m_ImgMoney.Init(rect.left, rect.top, NULL, BG_IMAGE, -1, "NULL");
	m_ImgMoney.InsertImage("PublicBtnMoney01", 0, 0, false, 0xFF);
	m_EdtMoney.Init(rect.left, rect.top, false, "nsrim3", 0, 0xFFFFFF);
	::SendMessage(m_EdtMoney.m_hWnd, EM_LIMITTEXT, 12, 0);
	m_EdtMoney.SetNumber(true, false);
	m_EdtMoney.SetEditBkID("CorpsBG02");
	m_ImgEmoney.Init(rect.left, rect.top, NULL, BG_IMAGE, -1, "NULL");
	m_ImgEmoney.InsertImage("PublicBtnMoney04", 0, 0, false, 0xFF);
	m_EdtEmoney.Init(rect.left, rect.top, false, "nsrim3", 0, 0xFFFFFF);
	::SendMessage(m_EdtEmoney.m_hWnd, EM_LIMITTEXT, 12, 0);
	m_EdtEmoney.SetNumber(true, false);
	m_EdtEmoney.SetEditBkID("CorpsBG02");
	m_StaDesc.Init(rect.left, rect.top, 2);
	m_StaDesc.SetFontColor(0xAEAFB1);
	m_StaDesc.SetFontSize(6, 12);
	m_StaDesc.SetFontName(1);
	m_StaDesc.SetStaticPosType(0);
	m_StaDesc.SetWindowText("");
	m_StaDescEmoney.Init(rect.left, rect.top, 2);
	m_StaDescEmoney.SetFontColor(0xAEAFB1);
	m_StaDescEmoney.SetFontSize(6, 12);
	m_StaDescEmoney.SetFontName(1);
	m_StaDescEmoney.SetStaticPosType(0);
	m_StaDescEmoney.SetWindowText("");
	m_BtnConfirm.Init(rect.left, rect.top, "CorpsConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "CorpsCancel");

	m_strBg = "Corps_ad_contributeBG" ;
	return TRUE;
}

void CDlgCorpsDonate::OpenDonate()
{
	m_EdtMoney.SetFocus () ;
	m_StaDesc.SetWindowText ( "" ) ;
	int nId = 160290 + ( ( int )g_objHero.GetData2768 () > 300000 ) ;
	m_StaDesc.SetWindowText ( GameDataSetQuery()->GetStr ( nId ) ) ;
	m_StaDescEmoney.SetWindowText ( GameDataSetQuery()->GetStr ( 170011 ) ) ;
}

void CDlgCorpsDonate::OnChangeEdtMoney()
{
	this->ChangeEdit ( &m_EdtMoney, &m_nChangeMoney, TRUE ) ;
}

void CDlgCorpsDonate::OnSetfocusEdtMoney()
{
	this->ResetEdit ( &m_EdtEmoney, &m_bResetEmoney ) ;
}

void CDlgCorpsDonate::OnKillfocusEdtMoney()
{
	m_bResetEmoney = FALSE ;
}

void CDlgCorpsDonate::OnChangeEdtEmoney()
{
	this->ChangeEdit ( &m_EdtEmoney, &m_nChangeEmoney, FALSE ) ;
}

void CDlgCorpsDonate::OnKillfocusEdtEmoney()
{
	m_bResetMoney = FALSE ;
}

void CDlgCorpsDonate::OnSetfocusEdtEmoney()
{
	this->ResetEdit ( &m_EdtMoney, &m_bResetMoney ) ;
}

void CDlgCorpsDonate::ChangeEdit(CMyEdit* pEdt, int* pnChange, BOOL bMoney)
{
	char szText[256] ;
	int nLimit = ( int )::SendMessage ( pEdt->m_hWnd, EM_GETLIMITTEXT, 0, 0 ) ;
	pEdt->GetWindowText ( szText, nLimit ) ;
	if ( pEdt->GetWindowTextLength () <= 0 )
		return ;
	if ( szText[0] == '0' && strlen ( szText ) > 1 )
	{
		pEdt->SetWindowText ( szText + 1 ) ;
		return ;
	}
	( *pnChange )++ ;
	if ( *pnChange % 2 == 0 )
		return ;
	RemoveChar ( szText, ',' ) ;
	int nValue = atoi ( szText ) ;
	if ( bMoney )
	{
		m_bMoney = TRUE ;
		if ( g_objHero.GetMoney () < ( DWORD )nValue )
		{
			nValue = g_objHero.GetMoney () ;
			memset ( szText, 0, sizeof ( szText ) ) ;
			sprintf ( szText, "%d", nValue ) ;
		}
	}
	else
	{
		m_bMoney = FALSE ;
		if ( g_objHero.GetEmoney () < ( DWORD )nValue )
		{
			nValue = g_objHero.GetEmoney () ;
			memset ( szText, 0, sizeof ( szText ) ) ;
			sprintf ( szText, "%d", nValue ) ;
		}
	}
	pEdt->SetFontColor ( CorpsDonateColor ( nValue ) ) ;
	InsertComma ( szText ) ;
	m_nAmount = nValue ;
	pEdt->SetWindowText ( szText ) ;
	::SendMessage ( pEdt->m_hWnd, EM_SETSEL, nLimit, nLimit ) ;
	::SendMessage ( pEdt->m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
}

void CDlgCorpsDonate::ResetEdit(CMyEdit* pEdt, BOOL* pbReset)
{
	if ( *pbReset != FALSE )
		return ;
	*pbReset = TRUE ;
	pEdt->SetWindowText ( "0" ) ;
	if ( m_objEffect.TestEffect ( "BoothPrice" ) )
		m_objEffect.Clear () ;
	m_objEffect.Add ( "BoothPrice", 0, 0, 0, 0 ) ;
	CRect rect ;
	::GetWindowRect ( pEdt->m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	m_ptEffect.x = rect.left ;
	m_ptEffect.y = rect.top ;
}

LRESULT CDlgCorpsDonate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_EdtMoney.SetFocus () ;
			m_bResetEmoney = TRUE ;
			m_bResetMoney = FALSE ;
			m_bMoney = TRUE ;
			m_nChangeEmoney = 0 ;
			m_nChangeMoney = 0 ;
			m_nAmount = 0 ;
			m_EdtEmoney.SetWindowText ( "0" ) ;
			m_EdtMoney.SetWindowText ( "0" ) ;
		}
		else
		{
			m_EdtMoney.SetWindowText ( "" ) ;
			m_EdtEmoney.SetWindowText ( "" ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCorpsDonate::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgCorpsDonate::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtMoney.SetFont ( g_pGameFont ) ;
		m_EdtEmoney.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgCorpsDonate::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtMoney || CWnd::GetFocus () == &m_EdtEmoney ) )
		return true ;
	return false ;
}
