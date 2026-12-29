#include "stdafx.h"
#include "myshell.h"
#include "DlgCoachTip.h"

#include "Hero.h"
#include "Instruct.h"
#include "3DGameMap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCoachTip::CDlgCoachTip(CWnd* pParent )
	: CMyDialog(CDlgCoachTip::IDD, pParent)
{
	m_dwShowTime = 0 ;
	m_dwShowSpan = 0 ;
}


void CDlgCoachTip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3183, m_BtnEffect);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
}


BEGIN_MESSAGE_MAP(CDlgCoachTip, CMyDialog)
END_MESSAGE_MAP()

BOOL CDlgCoachTip::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if ( ::TimeGet () >= m_dwShowTime + m_dwShowSpan )
		{
			EnableWindow ( false ) ;
			return false ;
		}
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		CDlgCoachTip::ShowEffect () ;
	}
	return true ;
}

BOOL CDlgCoachTip::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontColor ( 0xC69608 ) ;
	m_StaTip1.SetFontSize ( 6, 12 ) ;
	m_StaTip1.SetFontName ( 1 ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontColor ( 0xC69608 ) ;
	m_StaTip2.SetFontSize ( 6, 12 ) ;
	m_StaTip2.SetFontName ( 1 ) ;
	m_dwShowSpan = strtol ( GameDataSetQuery()->GetStr ( 161228 ), NULL, 10 ) ;
	if ( m_dwShowSpan == 0 )
		m_dwShowSpan = 50000 ;
	m_BtnEffect.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_strBg = "CoaC_zdtsBG" ;
	return TRUE ;
}

void CDlgCoachTip::Refresh()
{
	m_StaTip1.SetWindowText ( NULL ) ;
	m_StaTip2.SetWindowText ( NULL ) ;
	char szText[256] = "" ;
	int nData54 = 0 ;
	DWORD dwData[2] = { 0, 0 } ;
	float fRate = 0 ;
	g_objHero.QueryInstruct ()->GetData4CInfo ( dwData, &nData54, &fRate ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161226 ), nData54, dwData[0], dwData[1], ( double )fRate ) ;
	m_StaTip1.SetWindowText ( szText ) ;
	DWORD dwLev ;
	if ( g_objHero.GetLev () + 20 < 100 )
		dwLev = 100 ;
	else
		dwLev = g_objHero.GetLev () + 20 ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161227 ), dwLev ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip2.SetWindowText ( szText ) ;
	m_dwShowTime = ::TimeGet () ;
}

void CDlgCoachTip::ShowEffect()
{
	if ( !m_objEffect.TestEffect ( "yyzdnimbus2" ) )
		m_objEffect.Add ( "yyzdnimbus2", 0, 0, 0, 0 ) ;
	CRect rc ;
	::GetWindowRect ( m_BtnEffect.m_hWnd, rc ) ;
	this->ScreenToClient ( rc ) ;
	int nWorldX, nWorldY ;
	g_objGameMap.Screen2World ( m_Pnt.x + rc.left, m_Pnt.y + rc.top, nWorldX, nWorldY ) ;
	int nBgX, nBgY ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( nBgX, nBgY, NULL ) ;
}
