#include "stdafx.h"
#include "myshell.h"
#include "DlgSynOfficer.h"

#include "Hero.h"
#include "Player.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSynOfficer::CDlgSynOfficer(CWnd* pParent )
	: CMyDialog(CDlgSynOfficer::IDD, pParent)
{
	m_nMode = 0 ;
	m_idOfficer = 0 ;
}


void CDlgSynOfficer::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2337, m_StaPos);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1390, m_StaLev);
	DDX_Control(pDX, 2508, m_LstOfficer);
	DDX_Control(pDX, 2507, m_BtnDismiss);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgSynOfficer, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2507, OnBtnDismiss)
END_MESSAGE_MAP()

void CDlgSynOfficer::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgSynOfficer::OnBtnDismiss()
{
	m_idOfficer = ( OBJID )::SendMessage ( m_LstOfficer.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
	if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F0, m_idOfficer ) ;
	else
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x18F, 2 ) ;
}

LRESULT CDlgSynOfficer::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == 0x185 )
	{
		if ( ( wParam == 0 || wParam == ( WPARAM )-1 ) && lParam != -1 )
		{
			if ( !m_BtnDismiss.IsWindowEnabled () )
				m_BtnDismiss.EnableWindow ( TRUE ) ;
			m_nSel = lParam ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgSynOfficer::Show()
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
		m_StaLev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPos.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstOfficer.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDismiss.IsWindowEnabled () )
			m_BtnDismiss.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgSynOfficer::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaLev.Init ( rect.left, rect.top, 1, "grade", "NULL", 0 ) ;
	m_StaName.Init ( rect.left, rect.top, 1, "name", "NULL", 0 ) ;
	m_StaPos.Init ( rect.left, rect.top, 1, "place", "NULL", 0 ) ;
	m_LstOfficer.Init ( rect.left, rect.top, NULL, 2, 0, 1, NULL, 0 ) ;
	m_LstOfficer.SetListLine ( 3 ) ;
	m_LstOfficer.SetParentCob ( this ) ;
	char szCol0[256] = "" ;
	char szCol1[256] = "" ;
	char szCol2[256] = "" ;
	strcpy ( szCol0, GameDataSetQuery()->GetStr ( 160559 ) ) ;
	strcpy ( szCol1, GameDataSetQuery()->GetStr ( 160560 ) ) ;
	strcpy ( szCol2, GameDataSetQuery()->GetStr ( 160561 ) ) ;
	int nCol2 = atoi ( szCol2 ) ;
	int nCol1 = atoi ( szCol1 ) ;
	int nCol0 = atoi ( szCol0 ) ;
	m_LstOfficer.SetColumn ( nCol0, nCol1, nCol2, 30 ) ;
	m_BtnDismiss.Init ( rect.left, rect.top, "refuseBtn", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "closebtn", 0, 0, "NULL", 0 ) ;
	m_strBg = "memberBG" ;
	return TRUE ;
}

void CDlgSynOfficer::Refresh()
{
	if ( !m_bCreated )
		return ;
	::SendMessage ( m_LstOfficer.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	m_BtnDismiss.EnableWindow ( false ) ;
	if ( m_nMode == 0 )
	{
		char szLine[256] = "" ;
		for ( int i = 0; i < ( int )g_objHero.m_setData63AC.size (); i++ )
		{
			memset ( szLine, 0, sizeof ( szLine ) ) ;
			HeroRecord63AC* pRecord = NULL ;
			if ( i >= 0 && !g_objHero.m_setData63AC.empty () && ( UINT )i < g_objHero.m_setData63AC.size () )
				pRecord = &g_objHero.m_setData63AC[i] ;
			if ( !pRecord )
				continue ;
			char* pszRank = CPlayer::GetRankName ( 603, g_objHero.GetDataEBC () ) ;
			if ( !pszRank )
				continue ;
			sprintf ( szLine, "%-16s%-16d%-16s", pRecord->strName.c_str (), pRecord->nData, pszRank ) ;
			::SendMessage ( m_LstOfficer.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			int nLine = ::SendMessage ( m_LstOfficer.m_hWnd, LB_GETCOUNT, 0, 0 ) - 1 ;
			::SendMessage ( m_LstOfficer.m_hWnd, LB_SETITEMDATA, nLine, pRecord->idData ) ;
			m_LstOfficer.SetListRealIndex ( nLine, 4 ) ;
		}
	}
	else if ( m_nMode == 1 )
	{
		char szLine[256] = "" ;
		char* pszAssistant = g_objHero.GetDataED4 () ;
		bool bNamed = ( pszAssistant != NULL && strlen ( pszAssistant ) != 0 ) ;
		for ( int i = 0; i < ( int )g_objHero.m_setData63AC.size (); i++ )
		{
			memset ( szLine, 0, sizeof ( szLine ) ) ;
			HeroRecord63AC* pRecord = NULL ;
			if ( i >= 0 && !g_objHero.m_setData63AC.empty () && ( UINT )i < g_objHero.m_setData63AC.size () )
				pRecord = &g_objHero.m_setData63AC[i] ;
			if ( !pRecord )
				continue ;
			char* pszRank = NULL ;
			if ( bNamed && strcmp ( pszAssistant, pRecord->strName.c_str () ) == 0 )
				pszRank = CPlayer::GetRankName ( this->GetAssistantPos (), g_objHero.GetDataEBC () ) ;
			else
				pszRank = CPlayer::GetRankName ( 603, g_objHero.GetDataEBC () ) ;
			if ( !pszRank )
				continue ;
			sprintf ( szLine, "%-16s%-16d%-16s", pRecord->strName.c_str (), pRecord->nData, pszRank ) ;
			::SendMessage ( m_LstOfficer.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			int nLine = ::SendMessage ( m_LstOfficer.m_hWnd, LB_GETCOUNT, 0, 0 ) - 1 ;
			::SendMessage ( m_LstOfficer.m_hWnd, LB_SETITEMDATA, nLine, pRecord->idData ) ;
			m_LstOfficer.SetListRealIndex ( nLine, 4 ) ;
		}
	}
}

USHORT CDlgSynOfficer::GetAssistantPos()
{
	USHORT usTable[5][2] = { { 920, 610 }, { 990, 611 }, { 980, 611 }, { 890, 510 }, { 880, 510 } } ;
	USHORT usRank = ( USHORT )g_objHero.GetSyndicateRank () ;
	for ( UINT i = 0; i < 5; i++ )
	{
		if ( usTable[i][0] == usRank )
			return usTable[i][1] ;
	}
	return 0 ;
}
