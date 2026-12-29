#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAffiche.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCorpsAffiche::CDlgCorpsAffiche(CWnd* pParent )
	: CMyDialog(CDlgCorpsAffiche::IDD, pParent)
{
	m_nMode = -1 ;
	m_bEditing = false ;
}


void CDlgCorpsAffiche::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2556, m_StaTime);
	DDX_Control(pDX, 2555, m_StaWriter);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1093, m_EdtAffiche);
	DDX_Control(pDX, 2235, m_BtnReturn);
	DDX_Control(pDX, 2554, m_BtnAmend);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAffiche, CMyDialog)
	ON_BN_CLICKED(2554, OnBtnAmend)
	ON_BN_CLICKED(2235, OnBtnReturn)
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CDlgCorpsAffiche::Show()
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
		m_EdtAffiche.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWriter.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTime.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAmend.IsWindowEnabled () )
			m_BtnAmend.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsAffiche::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	CMyDialog::AddKeyDlg(this);
	m_EdtAffiche.Init(rect.left, rect.top, 1, NULL, 0, 0xFFFFFF);
	m_EdtAffiche.SetFontColor(0);
	::SendMessage(m_EdtAffiche.m_hWnd, EM_LIMITTEXT, 255, 0);
	m_StaWriter.Init(rect.left, rect.top);
	m_StaWriter.SetStaticPosType(0);
	m_StaTime.Init(rect.left, rect.top);
	m_StaTime.SetStaticPosType(0);
	m_BtnAmend.Init(rect.left, rect.top, "issuanceBtn", 0, 0, "NULL", 2);
	m_BtnReturn.Init(rect.left, rect.top, "NSreturn", 0, 0, "NULL", 2);
	this->Reset () ;

	m_strBg = "CorpsAfficheBG01";
	return TRUE;
}

void CDlgCorpsAffiche::Reset()
{
	if ( !m_bCreated )
		return ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_EdtAffiche.SetWindowText ( NULL ) ;
	m_StaWriter.SetWindowText ( NULL ) ;
	m_StaTime.SetWindowText ( NULL ) ;
	m_EdtAffiche.EnableWindow ( false ) ;
	m_BtnAmend.EnableWindow ( false ) ;
	m_bEditing = false ;
	m_BtnAmend.ChangeImage ( "amendBtn" ) ;
	m_EdtAffiche.SetFontColor ( 0 ) ;
}

void CDlgCorpsAffiche::Refresh()
{
	this->Reset () ;
	if ( m_nMode == 0 )
	{
		if ( g_objHero.GetSydicateID () == ID_NONE )
			return ;
		char szTitle[256] = "" ;
		UCHAR ucType = g_objHero.GetDataEBC () ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szTitle, pDataSet->GetStr ( 160638 ), pszRank ) ;
		m_StaTitle.SetWindowText ( szTitle ) ;

		char szAffiche[256] = "" ;
		strcpy ( szAffiche, g_objHero.GetSyndicateAnnounce () ) ;
		if ( strlen ( szAffiche ) > 0 )
		{
			m_EdtAffiche.SetWindowText ( szAffiche ) ;
			char szWriter[256] = "" ;
			UCHAR ucType2 = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet2 = GameDataSetQuery () ;
			char* pszLeader = g_objHero.GetSyndicateLeaderName () ;
			char* pszRank2 = CPlayer::GetRankName ( 1000, ucType2 ) ;
			sprintf ( szWriter, pDataSet2->GetStr ( 160639 ), pszRank2, pszLeader ) ;
			m_StaWriter.SetWindowText ( szWriter ) ;
			m_StaTime.SetWindowText ( g_objHero.GetSyndicateAnnounceTime () ) ;
		}
		if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
			m_BtnAmend.EnableWindow ( true ) ;
	}
	else if ( m_nMode == 1 )
	{
		char szTitle[256] = "" ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		UCHAR ucType = g_objHero.GetSynInfo6328Data37 () ;
		char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szTitle, pDataSet->GetStr ( 160638 ), pszRank ) ;
		m_StaTitle.SetWindowText ( szTitle ) ;

		SyndicateInfo* pInfo = g_objHero.GetSynInfo6328 () ;
		if ( pInfo != NULL )
		{
			char szAffiche[256] = "" ;
			strcpy ( szAffiche, g_objHero.m_szData64C4 ) ;
			if ( strlen ( szAffiche ) > 0 )
			{
				UCHAR ucType2 = g_objHero.GetSynInfo6328Data37 () ;
				m_EdtAffiche.SetWindowText ( szAffiche ) ;
				char szWriter[256] = "" ;
				IGameDataSet* pDataSet2 = GameDataSetQuery () ;
				char* pszRank2 = CPlayer::GetRankName ( 1000, ucType2 ) ;
				sprintf ( szWriter, pDataSet2->GetStr ( 160639 ), pszRank2, pInfo->szLeader ) ;
				m_StaWriter.SetWindowText ( szWriter ) ;
				m_StaTime.SetWindowText ( g_objHero.m_szData65C4 ) ;
			}
		}
	}
}

LRESULT CDlgCorpsAffiche::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
	{
		m_nMode = -1 ;
		CDlgCorpsAffiche::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x233, 0 ) ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgCorpsAffiche::OnBtnAmend()
{
	if ( m_nMode != 0 || ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
		return ;
	if ( !m_bEditing )
	{
		m_EdtAffiche.EnableWindow ( true ) ;
		m_bEditing = true ;
		m_BtnAmend.ChangeImage ( "issuanceBtn" ) ;
		m_EdtAffiche.SetFocus () ;
		m_EdtAffiche.SetFontColor ( strtol ( GameDataSetQuery()->GetStr ( 160754 ), NULL, 16 ) ) ;
	}
	else
	{
		char szAffiche[256] = "" ;
		m_EdtAffiche.GetWindowText ( szAffiche, 256 ) ;
		FeatureHubQuery ()->MaskMutedWord ( szAffiche ) ;
		g_objHero.SendSyndicateAnnounce ( szAffiche ) ;
		m_EdtAffiche.SetFontColor ( 0 ) ;
	}
}

void CDlgCorpsAffiche::OnBtnReturn()
{
	CDlgCorpsAffiche::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x233, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgCorpsAffiche::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtAffiche.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCorpsAffiche::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtAffiche )
		return true ;
	return false ;
}

BOOL CDlgCorpsAffiche::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONDOWN )
	{
		CRect rect ;
		::GetWindowRect ( m_EdtAffiche.m_hWnd, rect ) ;
		rect.right = m_EdtAffiche.GetWidth () + rect.left ;
		rect.bottom = m_EdtAffiche.GetHeight () + rect.top ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		if ( !m_bEditing && ::PtInRect ( rect, pt ) )
			return true ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgCorpsAffiche::OnRButtonDown(UINT nFlags, CPoint point)
{
	CMyDialog::OnRButtonDown(nFlags, point);
}
