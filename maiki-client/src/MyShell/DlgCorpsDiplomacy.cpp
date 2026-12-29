#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsDiplomacy.h"
#include "Hero.h"
#include "Player.h"
#include "GameMsg.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static HeroSynRecord2640* GetSynRecord ( std::vector<HeroSynRecord2640*>& setRecord, int nIndex )
{
	if ( nIndex < 0 || setRecord.empty () || ( unsigned int )nIndex >= setRecord.size () )
		return NULL ;
	return setRecord[nIndex] ;
}

CDlgCorpsDiplomacy::CDlgCorpsDiplomacy(CWnd* pParent )
	: CMyDialog(CDlgCorpsDiplomacy::IDD, pParent)
{
	m_nIndex = 0 ;
	m_nList = -1 ;
	m_strSynName = "" ;
	m_nMode = -1 ;
}


void CDlgCorpsDiplomacy::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2524, m_ImgMagnifier);
	DDX_Control(pDX, 2503, m_BtnUnbund);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2434, m_StaPopuTx);
	DDX_Control(pDX, 2426, m_StaPopTi);
	DDX_Control(pDX, 2518, m_StaPopAnt);
	DDX_Control(pDX, 2517, m_StaPopAlly);
	DDX_Control(pDX, 2424, m_StaNameTx);
	DDX_Control(pDX, 2521, m_StaNameTi);
	DDX_Control(pDX, 2516, m_StaNameAnt);
	DDX_Control(pDX, 2515, m_StaNameAlly);
	DDX_Control(pDX, 2427, m_StaLevTx);
	DDX_Control(pDX, 2429, m_StaLevTi);
	DDX_Control(pDX, 2425, m_StaLeaderTx);
	DDX_Control(pDX, 2522, m_StaLeaderTi);
	DDX_Control(pDX, 2514, m_StaAntTitle);
	DDX_Control(pDX, 2513, m_StaAllyTitle);
	DDX_Control(pDX, 1599, m_LstAnt);
	DDX_Control(pDX, 1598, m_LstAlly);
	DDX_Control(pDX, 2523, m_BtnReconnoitre);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2520, m_BtnHostility);
	DDX_Control(pDX, 2519, m_BtnBasedBund);
}


BEGIN_MESSAGE_MAP(CDlgCorpsDiplomacy, CMyDialog)
	ON_BN_CLICKED(2519, OnBtnBasedBund)
	ON_BN_CLICKED(2520, OnBtnHostility)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2523, OnBtnReconnoitre)
	ON_BN_CLICKED(2503, OnBtnUnbund)
END_MESSAGE_MAP()

BOOL CDlgCorpsDiplomacy::Show()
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
		m_StaAllyTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAntTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameAlly.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameAnt.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopAlly.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopAnt.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameAlly.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstAlly.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstAnt.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameTi.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopTi.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopuTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLeaderTi.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLeaderTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevTi.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevTx.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_BtnReconnoitre.IsWindowEnabled () )
			m_BtnReconnoitre.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgMagnifier.IsWindowEnabled () )
			m_ImgMagnifier.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBasedBund.IsWindowEnabled () )
			m_BtnBasedBund.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHostility.IsWindowEnabled () )
			m_BtnHostility.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnUnbund.IsWindowEnabled () )
			m_BtnUnbund.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsDiplomacy::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaAllyTitle.Init(rect.left, rect.top, 3, NULL, "Character02");
	m_StaAllyTitle.SetWindowText("");
	m_StaAntTitle.Init(rect.left, rect.top, 3, NULL, "Character01");
	m_StaAntTitle.SetWindowText("");
	m_StaNameAlly.Init(rect.left, rect.top, 0);
	m_StaNameAlly.SetFontColor(0xAEAFB1);
	m_StaNameAnt.Init(rect.left, rect.top, 0);
	m_StaNameAnt.SetFontColor(0xAEAFB1);
	m_StaPopAlly.Init(rect.left, rect.top, 0);
	m_StaPopAlly.SetFontColor(0xAEAFB1);
	m_StaPopAlly.SetWindowText(GameDataSetQuery()->GetStr(160644));
	m_StaPopAnt.Init(rect.left, rect.top, 0);
	m_StaPopAnt.SetFontColor(0xAEAFB1);
	m_StaPopAnt.SetWindowText(GameDataSetQuery()->GetStr(160644));

	m_LstAlly.Init(rect.left, rect.top, NULL, 2);
	m_LstAlly.SetListLine(2);
	m_LstAlly.SetParentCob(this);
	char szCol1[256] = "";
	char szCol2[256] = "";
	strcpy(szCol1, GameDataSetQuery()->GetStr(160642));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160643));
	m_LstAlly.SetColumn(atoi(szCol1), atoi(szCol2), 20, 30);
	m_LstAnt.Init(rect.left, rect.top, NULL, 2);
	m_LstAnt.SetListLine(2);
	m_LstAnt.SetParentCob(this);
	strcpy(szCol1, GameDataSetQuery()->GetStr(160647));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160648));
	m_LstAnt.SetColumn(atoi(szCol1), atoi(szCol2), 20, 30);

	m_BtnBasedBund.Init(rect.left, rect.top, "BasedBund");
	m_BtnHostility.Init(rect.left, rect.top, "Hostility");
	m_StaNameTi.Init(rect.left, rect.top, 0);
	m_StaNameTi.SetFontColor(0xAEAFB1);
	m_StaNameTx.Init(rect.left, rect.top, 3);
	m_StaPopTi.Init(rect.left, rect.top, 0);
	m_StaPopTi.SetFontColor(0xAEAFB1);
	m_StaPopuTx.Init(rect.left, rect.top, 3);
	m_StaLeaderTi.Init(rect.left, rect.top, 0);
	m_StaLeaderTi.SetFontColor(0xAEAFB1);
	m_StaLeaderTx.Init(rect.left, rect.top, 3);
	m_StaLevTi.Init(rect.left, rect.top, 0);
	m_StaLevTi.SetFontColor(0xAEAFB1);
	m_StaLevTx.Init(rect.left, rect.top, 3);
	m_BtnReconnoitre.Init(rect.left, rect.top, "Reconnoitre");
	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");
	m_BtnUnbund.Init(rect.left, rect.top, "unbund");
	m_ImgMagnifier.Init(rect.left, rect.top, "magnifier", BG_IMAGE, -1, "NULL");

	this->ClearPage () ;
	m_strBg = "CorpsDiplomatismBG" ;
	return TRUE;
}

void CDlgCorpsDiplomacy::ClearPage()
{
	if ( !m_bCreated )
		return ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaNameAlly.SetWindowText ( NULL ) ;
	m_StaNameAnt.SetWindowText ( NULL ) ;
	m_StaNameTi.SetWindowText ( NULL ) ;
	m_StaNameTx.SetWindowText ( NULL ) ;
	m_StaPopTi.SetWindowText ( NULL ) ;
	m_StaPopuTx.SetWindowText ( NULL ) ;
	m_StaLeaderTi.SetWindowText ( NULL ) ;
	m_StaLeaderTx.SetWindowText ( NULL ) ;
	m_StaLevTi.SetWindowText ( NULL ) ;
	m_StaLevTx.SetWindowText ( NULL ) ;
	m_BtnBasedBund.EnableWindow ( false ) ;
	m_BtnHostility.EnableWindow ( false ) ;
	m_BtnUnbund.EnableWindow ( false ) ;
	m_BtnReconnoitre.EnableWindow ( false ) ;
	m_ImgMagnifier.EnableWindow ( false ) ;
	::SendMessage ( m_LstAlly.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	::SendMessage ( m_LstAnt.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	m_nIndex = 0 ;
	m_nList = -1 ;
	m_strSynName = "" ;
}

void CDlgCorpsDiplomacy::SetMode(int nMode)
{
	this->ClearPage () ;
	m_nMode = nMode ;
	UCHAR ucType = 0 ;
	if ( nMode == 0 )
		ucType = g_objHero.GetDataEBC () ;
	else if ( nMode == 1 )
		ucType = g_objHero.GetSynInfo6328Data37 () ;
	char szTitle[256] = "" ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szTitle, pDataSet->GetStr ( 160645 ), pszRank ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
	pDataSet = GameDataSetQuery () ;
	pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szTitle, pDataSet->GetStr ( 160646 ), pszRank ) ;
	m_StaNameAlly.SetWindowText ( szTitle ) ;
	m_StaNameAnt.SetWindowText ( szTitle ) ;

	if ( ( USHORT )g_objHero.GetSyndicateRank () == 1000 && m_nMode == 0 )
	{
		m_BtnBasedBund.EnableWindow ( true ) ;
		m_BtnHostility.EnableWindow ( true ) ;
	}
	if ( m_nMode == 0 )
	{
		m_BtnReconnoitre.EnableWindow ( true ) ;
		m_ImgMagnifier.EnableWindow ( true ) ;
	}

	if ( nMode == 0 )
	{
		int nAmount = ( int )g_objHero.m_setData2640.size () ;
		for ( int i = 0 ; i < nAmount ; i++ )
		{
			HeroSynRecord2640* pRecord = GetSynRecord ( g_objHero.m_setData2640, i ) ;
			if ( pRecord )
			{
				char szLine[256] = "" ;
				sprintf ( szLine, "%-16s%-16d", pRecord->szName, pRecord->nData18 ) ;
				::SendMessage ( m_LstAlly.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				m_LstAlly.SetListRealIndex ( i, 4 ) ;
			}
		}
		for ( int j = 0 ; j < ( int )g_objHero.m_setData2650.size () ; j++ )
		{
			HeroSynRecord2640* pRecord = GetSynRecord ( g_objHero.m_setData2650, j ) ;
			if ( pRecord )
			{
				char szLine[256] = "" ;
				sprintf ( szLine, "%-16s%-16d", pRecord->szName, pRecord->nData18 ) ;
				::SendMessage ( m_LstAnt.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				m_LstAnt.SetListRealIndex ( j, 4 ) ;
			}
		}
	}
	else if ( nMode == 1 )
	{
		int nAmount = ( int )g_objHero.m_setData6624.size () ;
		for ( int i = 0 ; i < nAmount ; i++ )
		{
			HeroSynRecord2640* pRecord = GetSynRecord ( g_objHero.m_setData6624, i ) ;
			if ( pRecord )
			{
				char szLine[256] = "" ;
				sprintf ( szLine, "%-16s%-16d", pRecord->szName, pRecord->nData18 ) ;
				::SendMessage ( m_LstAlly.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				m_LstAlly.SetListRealIndex ( i, 4 ) ;
			}
		}
		for ( int j = 0 ; j < ( int )g_objHero.m_setData6634.size () ; j++ )
		{
			HeroSynRecord2640* pRecord = GetSynRecord ( g_objHero.m_setData6634, j ) ;
			if ( pRecord )
			{
				char szLine[256] = "" ;
				sprintf ( szLine, "%-16s%-16d", pRecord->szName, pRecord->nData18 ) ;
				::SendMessage ( m_LstAnt.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				m_LstAnt.SetListRealIndex ( j, 4 ) ;
			}
		}
	}
}

LRESULT CDlgCorpsDiplomacy::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == LB_SETSEL && ( wParam == 0 || wParam == ( WPARAM )-1 ) && lParam != -1 )
	{
		m_nIndex = lParam ;
		CPoint pt ;
		CRect rcAlly ;
		CRect rcAnt ;
		::GetCursorPos ( &pt ) ;
		::GetWindowRect ( m_LstAlly.m_hWnd, &rcAlly ) ;
		::GetWindowRect ( m_LstAnt.m_hWnd, &rcAnt ) ;
		HeroSynRecord2640* pRecord = NULL ;
		if ( ::PtInRect ( &rcAlly, pt ) )
		{
			m_nList = 0 ;
			if ( m_nMode == 0 )
				pRecord = GetSynRecord ( g_objHero.m_setData2640, m_nIndex ) ;
			else if ( m_nMode == 1 )
				pRecord = GetSynRecord ( g_objHero.m_setData6624, m_nIndex ) ;
			m_LstAnt.SetLastClkIndex ( -1 ) ;
		}
		else if ( ::PtInRect ( &rcAnt, pt ) )
		{
			m_nList = 1 ;
			if ( m_nMode == 0 )
				pRecord = GetSynRecord ( g_objHero.m_setData2650, m_nIndex ) ;
			else if ( m_nMode == 1 )
				pRecord = GetSynRecord ( g_objHero.m_setData6634, m_nIndex ) ;
			m_LstAlly.SetLastClkIndex ( -1 ) ;
		}
		if ( pRecord && pRecord->idData )
		{
			g_objHero.SendAction257E ( pRecord->idData ) ;
			m_strSynName = pRecord->szName ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCorpsDiplomacy::ShowSynInfo()
{
	if ( !m_bCreated )
		return ;
	SyndicateInfo* pInfo = g_objHero.GetReturnSyndicateInfo () ;
	if ( !pInfo )
		return ;
	UCHAR ucType = 0 ;
	if ( m_nMode == 0 )
		ucType = g_objHero.GetDataEBC () ;
	else if ( m_nMode == 1 )
		ucType = g_objHero.GetSynInfo6328Data37 () ;
	char szText[256] = "" ;
	if ( m_nList == 0 )
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160649 ), pszRank ) ;
		m_StaNameTi.SetWindowText ( szText ) ;
		m_StaNameTx.SetWindowText ( pInfo->szName ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160651 ) ) ;
		m_StaPopTi.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pInfo->dwSyndicatePopulation ) ;
		m_StaPopuTx.SetWindowText ( szText ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160653 ) ) ;
		m_StaLeaderTi.SetWindowText ( szText ) ;
		m_StaLeaderTx.SetWindowText ( pInfo->szLeader ) ;
		pDataSet = GameDataSetQuery () ;
		pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160655 ), pszRank ) ;
		m_StaLevTi.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pInfo->usRank ) ;
		m_StaLevTx.SetWindowText ( szText ) ;
		if ( ( USHORT )g_objHero.GetSyndicateRank () == 1000 && m_nMode == 0 )
		{
			m_BtnUnbund.ChangeImage ( "unbund" ) ;
			m_BtnUnbund.EnableWindow ( true ) ;
		}
	}
	else if ( m_nList == 1 )
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160650 ), pszRank ) ;
		m_StaNameTi.SetWindowText ( szText ) ;
		m_StaNameTx.SetWindowText ( pInfo->szName ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160652 ) ) ;
		m_StaPopTi.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pInfo->dwSyndicatePopulation ) ;
		m_StaPopuTx.SetWindowText ( szText ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160654 ) ) ;
		m_StaLeaderTi.SetWindowText ( szText ) ;
		m_StaLeaderTx.SetWindowText ( pInfo->szLeader ) ;
		pDataSet = GameDataSetQuery () ;
		pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160655 ), pszRank ) ;
		m_StaLevTi.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pInfo->usRank ) ;
		m_StaLevTx.SetWindowText ( szText ) ;
		if ( ( USHORT )g_objHero.GetSyndicateRank () == 1000 && m_nMode == 0 )
		{
			m_BtnUnbund.ChangeImage ( "unrivalry" ) ;
			m_BtnUnbund.EnableWindow ( true ) ;
		}
	}
}

void CDlgCorpsDiplomacy::OnBtnBasedBund()
{
	if ( ( USHORT )g_objHero.GetSyndicateRank () != 1000 )
		return ;
	if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 162, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160253 ) ) ;
}

void CDlgCorpsDiplomacy::OnBtnHostility()
{
	if ( ( USHORT )g_objHero.GetSyndicateRank () != 1000 )
		return ;
	if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 164, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160253 ) ) ;
}

void CDlgCorpsDiplomacy::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCorpsDiplomacy::OnBtnReconnoitre()
{
	if ( m_strSynName.size () > 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 466, 1 ) ;
		this->EnableWindow ( false ) ;
	}
}

void CDlgCorpsDiplomacy::OnBtnUnbund()
{
	if ( ( USHORT )g_objHero.GetSyndicateRank () != 1000 )
		return ;
	if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
	{
		if ( m_nList == 0 )
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 389, 0 ) ;
		else if ( m_nList == 1 )
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 389, 1 ) ;
		return ;
	}
	char szMsg[256] = "" ;
	strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160253 ) ) ;
	g_objGameMsg.AddMsg ( szMsg ) ;
}
