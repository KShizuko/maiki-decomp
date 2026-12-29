#include "stdafx.h"
#include "myshell.h"
#include "DlgExitConfirm.h"

#include "Hero.h"
#include "Item.h"
#include "BaseFunc.h"
#include "FontScale.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgExitConfirm::CDlgExitConfirm(CWnd* pParent )
	: CMyDialog(CDlgExitConfirm::IDD, pParent)
{
	m_nType = 0 ;
}


void CDlgExitConfirm::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2346, m_StaTip4);
	DDX_Control(pDX, 1105, m_ImgEgg);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
	DDX_Control(pDX, 1104, m_BtnSpecial);
	DDX_Control(pDX, 1143, m_BtnOk);
	DDX_Control(pDX, 1102, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgExitConfirm, CMyDialog)
	ON_BN_CLICKED(1102, OnBtnCancel)
	ON_BN_CLICKED(1143, OnBtnOk)
	ON_BN_CLICKED(1104, OnBtnSpecial)
END_MESSAGE_MAP()

BOOL CDlgExitConfirm::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnOk.SetEffectType ( 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.SetEffectType ( 2 ) ;
	m_BtnSpecial.Init ( rect.left, rect.top, "Exercise", 0, 0, "NULL", 0 ) ;
	m_BtnSpecial.SetEffectType ( 2 ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontName ( 0 ) ;
	m_StaTip1.SetFontColor ( 0xFFFFFF00 ) ;
	m_StaTip1.SetFontSize ( 9, 0x12 ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontSize ( 7, 0x0E ) ;
	m_StaTip3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip3.SetFontColor ( 0xFFF72B47 ) ;
	m_StaTip3.SetFontName ( 0 ) ;
	m_StaTip3.SetFontSize ( 9, 0x12 ) ;
	m_StaTip4.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip4.SetFontName ( 0 ) ;
	m_StaTip4.SetFontColor ( 0xFFFFFF00 ) ;
	m_StaTip4.SetFontSize ( 9, 0x12 ) ;
	m_ImgEgg.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_StaTip1.SetWindowText ( NULL ) ;
	m_StaTip2.SetWindowText ( NULL ) ;
	m_StaTip3.SetWindowText ( NULL ) ;
	m_StaTip4.SetWindowText ( NULL ) ;
	m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 143515 ) ) ;
	m_StaTip2.SetFontColor ( 0xFFF72B47 ) ;
	m_StaTip2.SetFontName ( 0 ) ;
	m_strBg = "PublicQuitBG" ;
	return TRUE ;
}

BOOL CDlgExitConfirm::Show()
{
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		DWORD dwLeftTime = 0xffffffff ;
		int nIndex = 0 ;
		int nAmount = g_objHero.GetPackage2ItemAmount () ;
		if ( nAmount > 0 )
		{
			for ( int i = 0; i < nAmount; i++ )
			{
				CItem* pItem = g_objHero.GetPackage2ItemByIndex ( i ) ;
				if ( pItem )
				{
					if ( (int)( pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ) >= 0 )
					{
						DWORD dwTime = pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ;
						if ( dwTime != 0 && dwLeftTime > dwTime )
						{
							dwLeftTime = dwTime ;
							nIndex = i ;
						}
					}
				}
			}
		}
		if ( dwLeftTime != 0xffffffff )
		{
			CRect rect ;
			::GetWindowRect ( m_ImgEgg.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			CItem* pItem = g_objHero.GetPackage2ItemByIndex ( nIndex ) ;
			if ( pItem )
				pItem->ShowMiniItem ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, true, -1, 50 ) ;
			char szText[255] = "" ;
			DWORD dwMinute = dwLeftTime % 3600 / 60 ;
			DWORD dwSecond = dwLeftTime % 3600 % 60 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 140029 ), dwMinute, dwSecond ) ;
			strcat ( szText, GameDataSetQuery()->GetStr ( 140030 ) ) ;
			if ( m_nType == 0 )
				strcat ( szText, GameDataSetQuery()->GetStr ( 140031 ) ) ;
			else
				strcat ( szText, GameDataSetQuery()->GetStr ( 140032 ) ) ;
			m_StaTip1.SetWindowText ( szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 140033 ), dwMinute, dwSecond ) ;
			m_StaTip3.SetWindowText ( szText ) ;
			if ( !m_StaTip1.IsWindowEnabled () )
				m_StaTip1.EnableWindow ( true ) ;
			if ( !m_StaTip3.IsWindowEnabled () )
				m_StaTip3.EnableWindow ( true ) ;
			if ( m_StaTip4.IsWindowEnabled () )
				m_StaTip4.EnableWindow ( false ) ;
			if ( !m_ImgEgg.IsWindowEnabled () )
				m_ImgEgg.EnableWindow ( true ) ;
		}
		else
		{
			if ( m_StaTip1.IsWindowEnabled () )
				m_StaTip1.EnableWindow ( false ) ;
			if ( m_StaTip3.IsWindowEnabled () )
				m_StaTip3.EnableWindow ( false ) ;
			if ( !m_StaTip4.IsWindowEnabled () )
				m_StaTip4.EnableWindow ( true ) ;
			if ( m_ImgEgg.IsWindowEnabled () )
				m_ImgEgg.EnableWindow ( false ) ;
			OBJID idStr = 0 ;
			if ( m_nType == 0 )
				idStr = 10410 ;
			else if ( m_nType == 1 )
				idStr = 10411 ;
			m_StaTip4.SetWindowText ( GameDataSetQuery()->GetStr ( idStr ) ) ;
		}
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSpecial.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip1.IsWindowEnabled () )
			m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip2.IsWindowEnabled () )
			m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip3.IsWindowEnabled () )
			m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip4.IsWindowEnabled () )
			m_StaTip4.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgEgg.IsWindowEnabled () )
			m_ImgEgg.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgExitConfirm::OnBtnCancel()
{
	CDlgExitConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x82, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgExitConfirm::OnBtnOk()
{
	CDlgExitConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x81, m_nType ) ;
	this->EnableWindow ( false ) ;
}

void CDlgExitConfirm::OnBtnSpecial()
{
	if ( !g_objHero.GetData11D8 () )
	{
		::PostCmd ( ::CMD_NORMAL + 214, 4 ) ;
		this->EnableWindow ( false ) ;
	}
	else
	{
		g_objHero.RequestTable ( 0 ) ;
		g_objHero.m_dwData5280 = m_nType ;
		this->EnableWindow ( false ) ;
	}
}

void CDlgExitConfirm::SetType( int nType )
{
	m_nType = nType ;
	this->EnableWindow ( true ) ;
}

LRESULT CDlgExitConfirm::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			CDlgExitConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1C3, 0 ) ;
		else
		{
			const char* pszIndex = NULL ;
			if ( m_nType == 0 )
				pszIndex = "SoundExitClose" ;
			else if ( m_nType == 1 )
				pszIndex = "SoundReloginClose" ;
			if ( pszIndex )
			{
				const char* pszSound = g_objFontScale.GetString ( this, CDlgExitConfirm::IDD, pszIndex ) ;
				if ( pszSound && pszSound[0] != 0 )
					RoleDataQuery ()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
			}
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}
