#include "stdafx.h"
#include "myshell.h"
#include "DlgCoachConfirm.h"

#include "Hero.h"
#include "Instruct.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCoachConfirm::CDlgCoachConfirm(CWnd* pParent )
	: CMyDialog(CDlgCoachConfirm::IDD, pParent)
{
}


void CDlgCoachConfirm::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3169, m_StaTip2);
	DDX_Control(pDX, 3168, m_StaTip1);
	DDX_Control(pDX, 3171, m_BtnReluctant);
	DDX_Control(pDX, 3170, m_BtnWorship);
	DDX_Control(pDX, 3172, m_BtnHandshake);
}


BEGIN_MESSAGE_MAP(CDlgCoachConfirm, CMyDialog)
	ON_BN_CLICKED(3171, OnBtnReluctant)
	ON_BN_CLICKED(3172, OnBtnHandshake)
	ON_BN_CLICKED(3170, OnBtnWorship)
END_MESSAGE_MAP()

BOOL CDlgCoachConfirm::Show()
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
		m_BtnWorship.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReluctant.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHandshake.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCoachConfirm::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontColor ( 0xC69608 ) ;
	m_StaTip1.SetFontSize ( 6, 12 ) ;
	m_StaTip1.SetFontName ( 1 ) ;
	m_StaTip2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnWorship.Init ( rect.left, rect.top, "CoaC_mobai", 0, 0, "NULL", 0 ) ;
	m_BtnReluctant.Init ( rect.left, rect.top, "CoaC_bushe", 0, 0, "NULL", 0 ) ;
	m_BtnHandshake.Init ( rect.left, rect.top, "CoaC_woshou", 0, 0, "NULL", 0 ) ;
	m_strBg = "CoaC_zdqrBG" ;
	return TRUE ;
}

void CDlgCoachConfirm::ClearText()
{
	if ( m_bCreated )
	{
		m_StaTip1.SetWindowText ( NULL ) ;
		m_StaTip2.SetWindowText ( NULL ) ;
	}
}

void CDlgCoachConfirm::Refresh()
{
	CDlgCoachConfirm::ClearText () ;
	std::string strName ;
	float fRate = 0 ;
	int nData54 = 0 ;
	DWORD dwData30[2] ;
	DWORD dwData38 ;
	DWORD dwData4C[2] ;
	g_objHero.QueryInstruct ()->GetData30 ( dwData30, dwData38, strName ) ;
	g_objHero.QueryInstruct ()->GetData4CInfo ( dwData4C, &nData54, &fRate ) ;
	char szText[256] = "" ;
	const char* pszName = strName.c_str () ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	sprintf ( szText, pDataSet->GetStr ( 161221 ), pszName, dwData30[0], dwData30[1], dwData38, dwData4C[0], dwData4C[1], ( double )fRate ) ;
	m_StaTip1.SetWindowText ( szText ) ;
	pszName = strName.c_str () ;
	pDataSet = GameDataSetQuery () ;
	sprintf ( szText, pDataSet->GetStr ( 161222 ), pszName ) ;
	m_StaTip2.SetWindowText ( szText ) ;
}

void CDlgCoachConfirm::OnBtnReluctant()
{
	CDlgCoachConfirm::Answer ( 1 ) ;
}

void CDlgCoachConfirm::OnBtnHandshake()
{
	CDlgCoachConfirm::Answer ( 2 ) ;
}

void CDlgCoachConfirm::OnBtnWorship()
{
	CDlgCoachConfirm::Answer ( 0 ) ;
}

void CDlgCoachConfirm::Answer(int nChoice)
{
	if ( nChoice < 0 || nChoice >= 3 )
		return ;
	int nStrId[3] = { 161223, 161224, 161225 } ;
	std::string strName ;
	DWORD dwData30[2] = { 0, 0 } ;
	DWORD dwData38 = 0 ;
	g_objHero.QueryInstruct ()->GetData30 ( dwData30, dwData38, strName ) ;
	char szText[256] = "" ;
	const char* pszName = strName.c_str () ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	const char* pszHero = g_objHero.GetName () ;
	sprintf ( szText, pDataSet->GetStr ( nStrId[nChoice] ), pszHero, pszName ) ;
	g_objHero.Talk ( strName.c_str (), szText, "", 0xFFFFFF, _TXTATR_PRIVATE, _TXT_NORMAL ) ;
	EnableWindow ( false ) ;
}

LRESULT CDlgCoachConfirm::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
		g_objHero.QueryInstruct ()->SetFlag ( 16, 1 ) ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}
