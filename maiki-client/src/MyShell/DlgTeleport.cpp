#include "stdafx.h"
#include "myshell.h"
#include "DlgTeleport.h"

#include "Hero.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeleport::CDlgTeleport(CWnd* pParent )
	: CMyDialog(CDlgTeleport::IDD, pParent)
{
	m_nMode = 0 ;
}


void CDlgTeleport::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3034, m_BtnClose);
	DDX_Control(pDX, 1697, m_StaInfo3);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1696, m_StaInfo2);
	DDX_Control(pDX, 1695, m_StaInfo);
	DDX_Control(pDX, 3036, m_ChkMentor);
	DDX_Control(pDX, 3039, m_ChkLegion);
	DDX_Control(pDX, 1189, m_ChkFriend);
	DDX_Control(pDX, 3038, m_ChkFamily);
	DDX_Control(pDX, 3035, m_ChkEnemy);
	DDX_Control(pDX, 3037, m_ChkBusiness);
	DDX_Control(pDX, 1180, m_BtnCloseX);
	DDX_Control(pDX, 1609, m_BtnReturn);
	DDX_Control(pDX, 3041, m_BtnStay);
	DDX_Control(pDX, 1113, m_BtnHelp);
}


BEGIN_MESSAGE_MAP(CDlgTeleport, CMyDialog)
	ON_BN_CLICKED(1609, OnBtnReturn)
	ON_BN_CLICKED(3037, OnChkBusiness)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(3035, OnChkEnemy)
	ON_BN_CLICKED(3038, OnChkFamily)
	ON_BN_CLICKED(1189, OnChkFriend)
	ON_BN_CLICKED(3041, OnBtnStay)
	ON_BN_CLICKED(3039, OnChkLegion)
	ON_BN_CLICKED(3036, OnChkMentor)
	ON_BN_CLICKED(3034, OnBtnClose)
END_MESSAGE_MAP()

void CDlgTeleport::OnBtnReturn()
{
	EnableWindow ( false ) ;
	if ( !g_objGameMap.IsNotMapTypeFlag40000000 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145955 ) ) ;
		return ;
	}
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145956 ) ) ;
		return ;
	}
	if ( g_objHero.m_nMirrorLook )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145957 ) ) ;
		return ;
	}
	switch ( m_nMode )
	{
	case 1:
		if ( FeatureHubQuery ()->TestData25 () )
			FeatureHubQuery ()->SendNameD3 () ;
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145959 ) ) ;
		break ;
	case 2:
	case 3:
		FeatureHubQuery ()->SendNameD4 () ;
		break ;
	}
}

BOOL CDlgTeleport::IsPicking()
{
	if ( !m_bShow )
		return false ;
	return m_nMode == 0 ;
}

void CDlgTeleport::OnBtnStay()
{
	switch ( m_nMode )
	{
	case 3:
		FeatureHubQuery ()->SendNameD5 () ;
		::PostCmd ( CMD_NORMAL + 641, 0 ) ;
		EnableWindow ( false ) ;
		break ;
	case 2:
		EnableWindow ( false ) ;
		break ;
	case 1:
		this->SetMode ( 0 ) ;
		break ;
	}
}

void CDlgTeleport::OnChkBusiness()
{
	this->SelectList ( &m_ChkBusiness, 3 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 3 ) ;
}

void CDlgTeleport::OnChkEnemy()
{
	this->SelectList ( &m_ChkEnemy, 1 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 1 ) ;
}

void CDlgTeleport::OnChkFamily()
{
	this->SelectList ( &m_ChkFamily, 4 ) ;
	g_objHero.Send2051Action11 () ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 4 ) ;
}

void CDlgTeleport::OnChkFriend()
{
	this->SelectList ( &m_ChkFriend, 0 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 0 ) ;
}

void CDlgTeleport::OnChkLegion()
{
	this->SelectList ( &m_ChkLegion, 5 ) ;
	g_objHero.SetSynListIndex ( -1 ) ;
	g_objHero.ClearSynMember () ;
	g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), 1, TRUE ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 5 ) ;
}

void CDlgTeleport::OnChkMentor()
{
	this->SelectList ( &m_ChkMentor, 2 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x256, 2 ) ;
}

void CDlgTeleport::SelectList(CMyCheck* pCheck, int nList)
{
	if ( pCheck )
	{
		if ( pCheck->GetCheckValue () == 1 )
			this->UncheckOthers ( nList ) ;
		else
			pCheck->SetCheckValue ( 1 ) ;
	}
}

BOOL CDlgTeleport::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetFontColor ( strtoul ( GameDataSetQuery()->GetStr ( 145953 ), NULL, 16 ) ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCloseX.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontColor ( 0xFFFFFF ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetStaticPosType ( 0 ) ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_StaInfo2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo2.SetFontColor ( 0xFFFFFF ) ;
	m_StaInfo2.SetFontSize ( 7, 14 ) ;
	m_StaInfo2.SetStaticPosType ( 0 ) ;
	m_StaInfo2.SetWindowText ( NULL ) ;
	m_StaInfo3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo3.SetFontColor ( 0xFFFFFF ) ;
	m_StaInfo3.SetFontSize ( 7, 14 ) ;
	m_StaInfo3.SetStaticPosType ( 0 ) ;
	m_StaInfo3.SetWindowText ( NULL ) ;
	m_ChkFriend.Init ( rect.left, rect.top, "immcargoodf", 2, "NULL" ) ;
	m_ChkFriend.SetEffectType ( 2 ) ;
	m_ChkEnemy.Init ( rect.left, rect.top, "immcarcoure", 2, "NULL" ) ;
	m_ChkEnemy.SetEffectType ( 2 ) ;
	m_ChkMentor.Init ( rect.left, rect.top, "immcarshitu", 2, "NULL" ) ;
	m_ChkMentor.SetEffectType ( 2 ) ;
	m_ChkBusiness.Init ( rect.left, rect.top, "immcarshaye", 2, "NULL" ) ;
	m_ChkBusiness.SetEffectType ( 2 ) ;
	m_ChkFamily.Init ( rect.left, rect.top, "immcarjiazu", 2, "NULL" ) ;
	m_ChkFamily.SetEffectType ( 2 ) ;
	m_ChkLegion.Init ( rect.left, rect.top, "immcarjunt", 2, "NULL" ) ;
	m_ChkLegion.SetEffectType ( 2 ) ;
	m_BtnStay.Init ( rect.left, rect.top, "immcartlyd", 2, 0, "NULL", 0 ) ;
	m_BtnStay.SetEffectType ( 2 ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "immcarfanhui1", 2, 0, "NULL", 0 ) ;
	m_BtnReturn.SetEffectType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145945 ) ) ;
	m_strBg = "immcarimmcardi1" ;
	return TRUE ;
}

LRESULT CDlgTeleport::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x258, 0 ) ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgTeleport::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnReturn.IsWindowEnabled () )
			m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnStay.IsWindowEnabled () )
			m_BtnStay.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkFriend.IsWindowEnabled () )
			m_ChkFriend.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkEnemy.IsWindowEnabled () )
			m_ChkEnemy.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkMentor.IsWindowEnabled () )
			m_ChkMentor.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkBusiness.IsWindowEnabled () )
			m_ChkBusiness.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkFamily.IsWindowEnabled () )
			m_ChkFamily.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkLegion.IsWindowEnabled () )
			m_ChkLegion.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClose.IsWindowEnabled () )
			m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgTeleport::ResetMode()
{
	this->SetMode ( m_nMode ) ;
}

void CDlgTeleport::SetMode(int nMode)
{
	char szText[256] ;
	EnableWindow ( true ) ;
	m_nMode = nMode ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_StaInfo2.SetWindowText ( NULL ) ;
	m_StaInfo3.SetWindowText ( NULL ) ;
	m_BtnReturn.EnableWindow ( false ) ;
	m_BtnStay.EnableWindow ( false ) ;
	m_ChkFriend.EnableWindow ( false ) ;
	m_ChkEnemy.EnableWindow ( false ) ;
	m_ChkMentor.EnableWindow ( false ) ;
	m_ChkBusiness.EnableWindow ( false ) ;
	m_ChkFamily.EnableWindow ( false ) ;
	m_ChkLegion.EnableWindow ( false ) ;
	m_BtnClose.EnableWindow ( false ) ;
	switch ( nMode )
	{
	case 0:
		{
			int nTimes = ( WORD )FeatureHubQuery ()->GetLevel35 () ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 145943 ), nTimes ) ;
			m_StaInfo.SetWindowText ( szText ) ;
			m_StaInfo2.SetWindowText ( GameDataSetQuery()->GetStr ( 145944 ) ) ;
			m_ChkFriend.EnableWindow ( true ) ;
			m_ChkEnemy.EnableWindow ( true ) ;
			m_ChkMentor.EnableWindow ( true ) ;
			m_ChkBusiness.EnableWindow ( true ) ;
			m_ChkFamily.EnableWindow ( true ) ;
			m_ChkLegion.EnableWindow ( true ) ;
			this->UncheckOthers ( 6 ) ;
		}
		break ;
	case 1:
		{
			IFeatureHub* pHub = FeatureHubQuery () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			const char* pszName = pHub->GetStr58 () ;
			const char* pszFmt = pDataSet->GetStr ( 145940 ) ;
			sprintf ( szText, pszFmt, pszName ) ;
			m_StaInfo3.SetWindowText ( szText ) ;
			m_BtnReturn.ChangeImage ( "PublicConfirm" ) ;
			m_BtnStay.ChangeImage ( "PublicCancel" ) ;
			m_BtnReturn.EnableWindow ( true ) ;
			m_BtnStay.EnableWindow ( true ) ;
		}
		break ;
	case 2:
	case 3:
		m_StaInfo3.SetWindowText ( GameDataSetQuery()->GetStr ( nMode == 2 ? 145941 : 145942 ) ) ;
		m_BtnReturn.ChangeImage ( "immcarfanhui1" ) ;
		m_BtnStay.ChangeImage ( "immcartlyd" ) ;
		m_BtnReturn.EnableWindow ( true ) ;
		m_BtnStay.EnableWindow ( true ) ;
		break ;
	case 4:
	case 5:
		m_StaInfo3.SetWindowText ( GameDataSetQuery()->GetStr ( nMode == 4 ? 145958 : 145959 ) ) ;
		m_BtnClose.EnableWindow ( true ) ;
		break ;
	}
}

void CDlgTeleport::UncheckOthers(int nList)
{
	CMyCheck* pChk[6] ;
	pChk[0] = &m_ChkFriend ;
	pChk[1] = &m_ChkEnemy ;
	pChk[2] = &m_ChkMentor ;
	pChk[3] = &m_ChkBusiness ;
	pChk[4] = &m_ChkFamily ;
	pChk[5] = &m_ChkLegion ;
	for ( int i = 0 ; i < 6 ; i ++ )
	{
		if ( i != nList )
			pChk[i]->SetCheckValue ( 0 ) ;
	}
}

void CDlgTeleport::OnBtnCloseX()
{
	EnableWindow ( false ) ;
}

void CDlgTeleport::OnBtnClose()
{
	EnableWindow ( false ) ;
}
