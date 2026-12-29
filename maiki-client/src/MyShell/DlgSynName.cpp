#include "stdafx.h"
#include "myshell.h"
#include "DlgSynName.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSynName::CDlgSynName(CWnd* pParent )
	: CMyDialog(CDlgSynName::IDD, pParent)
	, m_dwData24F4 ( 0 ), m_idMember ( 0 ), m_nSelIndex ( 0 ), m_dwData2520 ( 0 )
{
	m_strName = "" ;
	m_idTarget = 0 ;
	m_nMode = 0 ;
	m_usRank = 0 ;
	m_pImgMark[0] = &m_ImgMark0 ;
	m_pImgMark[1] = &m_ImgMark1 ;
	m_pImgMark[2] = &m_ImgMark2 ;
	m_pImgMark[3] = &m_ImgMark3 ;
	m_pImgMark[4] = &m_ImgMark4 ;
	m_pImgMark[5] = &m_ImgMark5 ;
	m_pImgMark[6] = &m_ImgMark6 ;
	m_pImgMark[7] = &m_ImgMark7 ;
	m_pImgMark[8] = &m_ImgMark8 ;
	m_pImgMark[9] = &m_ImgMark9 ;
	m_bList603 = false ;
}


void CDlgSynName::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3277, m_StaCount);
	DDX_Control(pDX, 2337, m_StaPlace);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 3058, m_ImgMark8);
	DDX_Control(pDX, 3057, m_ImgMark7);
	DDX_Control(pDX, 3056, m_ImgMark6);
	DDX_Control(pDX, 3055, m_ImgMark5);
	DDX_Control(pDX, 3054, m_ImgMark4);
	DDX_Control(pDX, 3053, m_ImgMark3);
	DDX_Control(pDX, 3052, m_ImgMark2);
	DDX_Control(pDX, 3051, m_ImgMark1);
	DDX_Control(pDX, 3059, m_ImgMark9);
	DDX_Control(pDX, 3050, m_ImgMark0);
	DDX_Control(pDX, 2235, m_BtnReturn);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1390, m_StaGrade);
	DDX_Control(pDX, 2508, m_LstMember);
	DDX_Control(pDX, 2507, m_BtnRefuse);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgSynName, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2507, OnBtnRefuse)
	ON_BN_CLICKED(2235, OnBtnReturn)
END_MESSAGE_MAP()

void CDlgSynName::OnBtnRefuse()
{
	m_idMember = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSelIndex, 0 ) ;
	if ( m_bList603 )
	{
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F0, m_idMember ) ;
		return ;
	}
	FEATUREHUB_ENTRY1BC* pEntry = FeatureHubQuery()->FindEntry1BC ( m_idMember ) ;
	if ( pEntry == NULL )
		return ;
	if ( pEntry->usData14 == 990 )
	{
		m_strName = pEntry->szData20 ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x29F, 1 ) ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x18F, 1 ) ;
	}
	else if ( pEntry->usData14 == 980 || pEntry->usData14 == 880 || pEntry->usData14 == 840 || pEntry->usData14 == 680 )
	{
		m_idTarget = m_idMember ;
		m_nMode = 4 ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x29F, 2 ) ;
		g_objHero.SendName109 ( m_idMember, 0 ) ;
	}
}

LRESULT CDlgSynName::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == LB_SETSEL )
	{
		if ( ( wParam == 0 || wParam == ( WPARAM )-1 ) && lParam != -1 )
		{
			if ( !m_BtnRefuse.IsWindowEnabled () )
				m_BtnRefuse.EnableWindow ( true ) ;
			m_nSelIndex = lParam ;
		}
	}
	else if ( message == WM_ENABLE )
	{
		m_dwData2520 = 0 ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgSynName::Show()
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
	pShowAni->Show ( 1, m_Pnt.x + 0x100, m_Pnt.y ) ;
	pShowAni->Show ( 2, m_Pnt.x, m_Pnt.y + 0x100 ) ;
	pShowAni->Show ( 3, m_Pnt.x + 0x100, m_Pnt.y + 0x100 ) ;
	m_LstMember.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRefuse.IsWindowEnabled () )
		m_BtnRefuse.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCount.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgSynName::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontColor ( 0xFFFFFF ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaGrade.Init ( rect.left, rect.top, 1, "grade", "NULL", 0 ) ;
	m_StaName.Init ( rect.left, rect.top, 1, "name", "NULL", 0 ) ;
	m_StaPlace.Init ( rect.left, rect.top, 1, "place", "NULL", 0 ) ;
	m_LstMember.Init ( rect.left, rect.top, NULL, 2, 0, 1, NULL, 0 ) ;
	m_LstMember.SetListLine ( 3 ) ;
	m_LstMember.SetParentCob ( this ) ;
	char szCol1[256] = "" ;
	char szCol2[256] = "" ;
	char szCol3[256] = "" ;
	strcpy ( szCol1, GameDataSetQuery()->GetStr ( 161395 ) ) ;
	strcpy ( szCol2, GameDataSetQuery()->GetStr ( 160554 ) ) ;
	strcpy ( szCol3, GameDataSetQuery()->GetStr ( 161394 ) ) ;
	m_LstMember.SetColumn ( atoi ( szCol1 ), atoi ( szCol2 ), atoi ( szCol3 ), 30 ) ;
	m_BtnRefuse.Init ( rect.left, rect.top, "Syndrefuse", 0, 0, "NULL", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "Syndshut", 0, 0, "NULL", 2 ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "ReturnSpaBtn", 0, 0, "NULL", 0 ) ;
	m_BtnReturn.EnableWindow ( false ) ;
	m_StaCount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	CDlgSynName::Reset () ;
	m_strBg = "Syndname" ;
	return TRUE;
}

void CDlgSynName::Reset()
{
	if ( !m_bCreated )
		return ;
	m_nSelIndex = 0 ;
	m_idMember = 0 ;
	m_bList603 = false ;
	::SendMessage ( m_LstMember.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	m_BtnRefuse.EnableWindow ( false ) ;
	m_StaCount.SetWindowText ( NULL ) ;
}

void CDlgSynName::SetRank(USHORT usRank)
{
	CDlgSynName::Reset () ;
	char szTitle[256] = "" ;
	char* pszRank = CPlayer::GetRankName ( usRank, g_objHero.GetDataEBC () ) ;
	sprintf ( szTitle, GameDataSetQuery()->GetStr ( 161385 ), pszRank ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
	m_usRank = usRank ;
	if ( usRank == 603 )
	{
		m_bList603 = true ;
		for ( int i = 0; i < ( int )g_objHero.m_setData63AC.size (); i++ )
		{
			char szLine[256] = "" ;
			HeroRecord63AC* pRecord = NULL ;
			if ( i >= 0 && !g_objHero.m_setData63AC.empty () && ( UINT )i < g_objHero.m_setData63AC.size () )
				pRecord = &g_objHero.m_setData63AC[i] ;
			if ( !pRecord )
				continue ;
			char* pszAssistant = g_objHero.GetDataED4 () ;
			if ( pszAssistant != NULL && strlen ( pszAssistant ) != 0 && strcmp ( pszAssistant, pRecord->strName.c_str () ) == 0 )
				continue ;
			sprintf ( szLine, "%-16s%-16d%-16s", pRecord->strName.c_str (), pRecord->nData, pszRank ) ;
			::SendMessage ( m_LstMember.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			int nLine = ::SendMessage ( m_LstMember.m_hWnd, LB_GETCOUNT, 0, 0 ) - 1 ;
			::SendMessage ( m_LstMember.m_hWnd, LB_SETITEMDATA, nLine, pRecord->idData ) ;
			m_LstMember.SetListRealIndex ( nLine, 1 ) ;
		}
	}
	else
	{
		for ( int i = 0; i < FeatureHubQuery()->GetEntry1BCAmount (); i++ )
		{
			char szLine[256] = "" ;
			FEATUREHUB_ENTRY1BC* pEntry = FeatureHubQuery()->GetEntry1BCByIndex ( i ) ;
			if ( pEntry == NULL )
				continue ;
			sprintf ( szLine, "%-16s%-16d%-16s", pEntry->szData20, ( BYTE )pEntry->nData44, pszRank ) ;
			::SendMessage ( m_LstMember.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			int nLine = ::SendMessage ( m_LstMember.m_hWnd, LB_GETCOUNT, 0, 0 ) - 1 ;
			::SendMessage ( m_LstMember.m_hWnd, LB_SETITEMDATA, nLine, pEntry->uData0C ) ;
			m_LstMember.SetListRealIndex ( nLine, 1 ) ;
		}
	}
	if ( ::SendMessage ( m_LstMember.m_hWnd, LB_GETCOUNT, 0, 0 ) >= 1 )
		m_StaCount.SetWindowText ( GameDataSetQuery()->GetStr ( 161386 ) ) ;
}

void CDlgSynName::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgSynName::OnBtnReturn()
{
}
