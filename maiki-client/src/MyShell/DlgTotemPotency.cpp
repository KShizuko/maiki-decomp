#include "stdafx.h"
#include "myshell.h"
#include "DlgTotemPotency.h"

#include "Hero.h"
#include "SynTotem.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const DWORD s_dwTotemPotencyCost[7] = { 0, 100000000, 130000000, 160000000, 200000000, 250000000, 300000000 } ;

CDlgTotemPotency::CDlgTotemPotency(CWnd* pParent )
	: CMyDialog(CDlgTotemPotency::IDD, pParent)
	, m_idEudemon ( 0 )
{
	m_dwTotemKey = 0 ;
}


void CDlgTotemPotency::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2346, m_StaNoFund);
	DDX_Control(pDX, 2345, m_StaCost);
	DDX_Control(pDX, 2344, m_StaCostLabel);
	DDX_Control(pDX, 2343, m_StaTip);
	DDX_Control(pDX, 1199, m_EdtPotency);
	DDX_Control(pDX, 1144, m_BtnAuto);
	DDX_Control(pDX, 1143, m_BtnOk);
	DDX_Control(pDX, 1102, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgTotemPotency, CMyDialog)
	ON_BN_CLICKED(1143, OnBtnOk)
	ON_BN_CLICKED(1144, OnBtnAuto)
	ON_BN_CLICKED(1102, OnBtnCancel)
END_MESSAGE_MAP()

BOOL CDlgTotemPotency::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EdtPotency.Init ( rect.left, rect.top, 0, "PublicSashName", 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtPotency.m_hWnd, EM_LIMITTEXT, 5, 0 ) ;
	m_BtnAuto.Init ( rect.left, rect.top, "auto", 0, 0, "NULL", 2 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "CorpsConfirm", 0, 0, "NULL", 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "CorpsCancel", 0, 0, "NULL", 2 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip.SetFontType ( 2 ) ;
	m_StaTip.SetFontColor ( 0xC69608 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetLineHeight ( 22 ) ;
	m_StaCostLabel.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaCostLabel.SetFontType ( 1 ) ;
	m_StaCostLabel.SetStaticPosType ( 0 ) ;
	m_StaCostLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 129340 ) ) ;
	m_StaCost.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaCost.SetFontType ( 1 ) ;
	m_StaCost.SetStaticPosType ( 0 ) ;
	m_StaNoFund.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaNoFund.SetFontType ( 1 ) ;
	m_StaNoFund.SetStaticPosType ( 0 ) ;
	m_StaNoFund.SetFontColor ( 0xFF0000 ) ;
	m_StaNoFund.SetWindowText ( GameDataSetQuery()->GetStr ( 129348 ) ) ;
	m_strBg = "nsrim1" ;
	return TRUE;
}

BOOL CDlgTotemPotency::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	char szText[256] ;
	m_EdtPotency.GetWindowText ( szText, 256 ) ;
	UINT uLevel = atoi ( szText ) % 10 ;
	if ( uLevel >= 6 )
		uLevel = 6 ;
	sprintf ( szText, "%d", uLevel ) ;
	m_EdtPotency.SetWindowText ( szText ) ;
	int nLength = m_EdtPotency.GetWindowTextLength () ;
	::SendMessage ( m_EdtPotency.m_hWnd, EM_SETSEL, m_EdtPotency.GetWindowTextLength (), nLength ) ;
	::SendMessage ( m_EdtPotency.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	m_EdtPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaCostLabel.IsWindowEnabled () )
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szText, pDataSet->GetStr ( 129347 ), s_dwTotemPotencyCost[uLevel] / 10000 ) ;
		m_StaCost.SetWindowText ( szText ) ;
		if ( g_objHero.GetSyndicateFund () >= ( __int64 ) s_dwTotemPotencyCost[uLevel] )
			m_StaCost.SetFontColor ( 0xC69608 ) ;
		else
			m_StaCost.SetFontColor ( 0xFF0000 ) ;
		m_StaCost.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaCostLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	else
		m_StaNoFund.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAuto.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgTotemPotency::SetEudemon ( OBJID idEudemon )
{
	SynTotemEudemon* pEudemon = g_objHero.QuerySynTotem ()->FindEudemon ( m_dwTotemKey, idEudemon ) ;
	if ( pEudemon == NULL )
		return ;
	this->EnableWindow ( true ) ;
	m_idEudemon = idEudemon ;
	char szText[512] = "" ;
	const char* pszName = pEudemon->strName.c_str () ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 129341 ), pszName ) ;
	m_StaTip.SetWindowText ( szText ) ;
	m_EdtPotency.SetWindowText ( "0" ) ;
	int nLength = m_EdtPotency.GetWindowTextLength () ;
	::SendMessage ( m_EdtPotency.m_hWnd, EM_SETSEL, m_EdtPotency.GetWindowTextLength (), nLength ) ;
	::SendMessage ( m_EdtPotency.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	m_StaCostLabel.EnableWindow ( true ) ;
	m_StaCost.EnableWindow ( true ) ;
	m_StaNoFund.EnableWindow ( false ) ;
}

BOOL CDlgTotemPotency::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtPotency )
		return true ;
	return false ;
}

void CDlgTotemPotency::OnBtnOk()
{
	char szText[64] ;
	m_EdtPotency.GetWindowText ( szText, 64 ) ;
	UINT uLevel = atoi ( szText ) % 10 ;
	if ( uLevel == 0 )
		return ;
	if ( g_objHero.GetSyndicateFund () >= ( __int64 ) s_dwTotemPotencyCost[uLevel] )
	{
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1B0, uLevel ) ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x226, m_idEudemon ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	m_StaCostLabel.EnableWindow ( false ) ;
	m_StaCost.EnableWindow ( false ) ;
	m_StaNoFund.EnableWindow ( true ) ;
}

void CDlgTotemPotency::OnBtnAuto()
{
	SynTotemEudemon* pEudemon = g_objHero.QuerySynTotem ()->FindEudemon ( m_dwTotemKey, m_idEudemon ) ;
	if ( pEudemon == NULL )
		return ;
	int nPotency = pEudemon->dwData8 + pEudemon->dwData10 ;
	int nAuto ;
	if ( 8 - ( nPotency > 8 ? 8 : nPotency ) < 5 )
		nAuto = 8 - ( nPotency > 8 ? 8 : nPotency ) ;
	else
		nAuto = 5 ;
	char szText[64] ;
	sprintf ( szText, "%d", nAuto ) ;
	m_EdtPotency.SetWindowText ( szText ) ;
}

void CDlgTotemPotency::OnBtnCancel()
{
	this->OnCancel () ;
}

void CDlgTotemPotency::OnCancel()
{
	this->EnableWindow ( false ) ;
}

BOOL CDlgTotemPotency::PreTranslateMessage(MSG* pMsg)
{
	if ( !m_StaCostLabel.IsWindowEnabled () && pMsg->message == WM_KEYDOWN && this->IsCaptureKey () )
	{
		m_StaCostLabel.EnableWindow ( true ) ;
		m_StaCost.EnableWindow ( true ) ;
		m_StaNoFund.EnableWindow ( false ) ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}
