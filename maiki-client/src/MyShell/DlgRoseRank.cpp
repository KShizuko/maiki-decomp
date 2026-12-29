#include "stdafx.h"
#include "myshell.h"
#include "DlgRoseRank.h"
#include "Hero.h"
#include "CharmRank.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgRoseRank::CDlgRoseRank(CWnd* pParent )
	: CMyDialog(CDlgRoseRank::IDD, pParent)
{
	m_nMode = -1 ;
	m_nPage = 0 ;
	m_dwQueryTime = 0 ;
	m_dwQueryInterval = 0 ;
	m_strBg = "PosrRedRoseBG" ;
}


void CDlgRoseRank::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaNotInRank);
	DDX_Control(pDX, 2555, m_StaRoseAmount);
	DDX_Control(pDX, 2559, m_BtnRedRank);
	DDX_Control(pDX, 2549, m_StaWhiteAllNum);
	DDX_Control(pDX, 2558, m_StaWhiteGiven);
	DDX_Control(pDX, 2548, m_StaWhiteAll);
	DDX_Control(pDX, 2547, m_StaWhiteTodayNum);
	DDX_Control(pDX, 2546, m_StaWhiteToday);
	DDX_Control(pDX, 2545, m_StaRedTodayNum);
	DDX_Control(pDX, 2542, m_StaRedToday);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2556, m_StaGiverName);
	DDX_Control(pDX, 2557, m_StaRedGiven);
	DDX_Control(pDX, 2544, m_StaRedAllNum);
	DDX_Control(pDX, 2543, m_StaRedAll);
	DDX_Control(pDX, 2552, m_StaRankNo);
	DDX_Control(pDX, 2553, m_StaPlayerName);
	DDX_Control(pDX, 2554, m_StaLevel);
	DDX_Control(pDX, 1599, m_LstGiver);
	DDX_Control(pDX, 1598, m_LstRank);
	DDX_Control(pDX, 2551, m_BtnWhiteRank);
	DDX_Control(pDX, 2487, m_BtnPageUp);
	DDX_Control(pDX, 2488, m_BtnPageDown);
	DDX_Control(pDX, 2489, m_BtnTodayGiver);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgRoseRank, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2489, OnBtnTodayGiver)
	ON_BN_CLICKED(2488, OnBtnPageDown)
	ON_BN_CLICKED(2487, OnBtnPageUp)
	ON_BN_CLICKED(2551, OnBtnWhiteRank)
	ON_BN_CLICKED(2559, OnBtnRedRank)
END_MESSAGE_MAP()

BOOL CDlgRoseRank::Show()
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

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRedToday.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRedTodayNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRedAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRedAllNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWhiteToday.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWhiteTodayNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWhiteAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWhiteAllNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRedRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnWhiteRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaGiverName.IsWindowEnabled () )
			m_StaGiverName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRedGiven.IsWindowEnabled () )
			m_StaRedGiven.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaWhiteGiven.IsWindowEnabled () )
			m_StaWhiteGiven.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_LstGiver.IsWindowEnabled () )
			m_LstGiver.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRankNo.IsWindowEnabled () )
			m_StaRankNo.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaPlayerName.IsWindowEnabled () )
			m_StaPlayerName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaLevel.IsWindowEnabled () )
			m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRoseAmount.IsWindowEnabled () )
			m_StaRoseAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_LstRank.IsWindowEnabled () )
			m_LstRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUp.IsWindowEnabled () )
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown.IsWindowEnabled () )
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnTodayGiver.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRedRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnWhiteRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNotInRank.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgRoseRank::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PosClose");
	m_BtnHelp.Init(rect.left, rect.top, "PosHelp");
	m_StaTitle.Init(rect.left, rect.top, 3, NULL, "");
	m_StaRedToday.Init(rect.left, rect.top, 3, NULL, "PosRedRoseToday");
	m_StaRedTodayNum.Init(rect.left, rect.top, 3);
	m_StaRedAll.Init(rect.left, rect.top, 3, NULL, "PosRedRoseALL");
	m_StaRedAllNum.Init(rect.left, rect.top, 3);
	m_StaWhiteToday.Init(rect.left, rect.top, 3, NULL, "PosWhiteRoseToday");
	m_StaWhiteTodayNum.Init(rect.left, rect.top, 3);
	m_StaWhiteAll.Init(rect.left, rect.top, 3, NULL, "PosWhiteRoseAll");
	m_StaWhiteAllNum.Init(rect.left, rect.top, 3);
	m_BtnRedRank.Init(rect.left, rect.top, "SynRedRose");
	m_BtnWhiteRank.Init(rect.left, rect.top, "SynWhiteRose");
	m_StaGiverName.Init(rect.left, rect.top, 3, NULL, "PosGiveName");
	m_StaRedGiven.Init(rect.left, rect.top, 3, NULL, "PosrRedRose");
	m_StaWhiteGiven.Init(rect.left, rect.top, 3, NULL, "PosWhiteRose");

	m_LstGiver.Init(rect.left, rect.top, NULL, 2);
	m_LstGiver.SetListLine(3);
	m_LstGiver.SetParentCob(this);
	char szCol1[256] = "";
	char szCol2[256] = "";
	char szCol3[256] = "";
	strcpy(szCol1, GameDataSetQuery()->GetStr(160690));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160691));
	strcpy(szCol3, GameDataSetQuery()->GetStr(160692));
	m_LstGiver.SetColumn(atoi(szCol1), atoi(szCol2), atoi(szCol3), 30);

	m_StaRankNo.Init(rect.left, rect.top, 3, NULL, "PosMC");
	m_StaPlayerName.Init(rect.left, rect.top, 3, NULL, "PosPlayName");
	m_StaLevel.Init(rect.left, rect.top, 3, NULL, "PosLev");
	m_StaRoseAmount.Init(rect.left, rect.top, 3, NULL, "PosrRedRoseSL");

	m_LstRank.Init(rect.left, rect.top, NULL, 2);
	m_LstRank.SetListLine(4);
	m_LstRank.SetParentCob(this);
	char szCol4[64] = "";
	strcpy(szCol1, GameDataSetQuery()->GetStr(160693));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160694));
	strcpy(szCol3, GameDataSetQuery()->GetStr(160695));
	strcpy(szCol4, GameDataSetQuery()->GetStr(160696));
	m_LstRank.SetColumn(atoi(szCol1), atoi(szCol2), atoi(szCol3), atoi(szCol4));

	m_BtnPageDown.Init(rect.left, rect.top, "PosTurnR");
	m_BtnPageUp.Init(rect.left, rect.top, "PosTurnL");
	m_BtnTodayGiver.Init(rect.left, rect.top, "PosTodayGive");
	m_BtnOk.Init(rect.left, rect.top, "PosConfirm");

	m_StaNotInRank.Init(rect.left, rect.top, 2);
	m_StaNotInRank.SetFontType(2);
	m_StaNotInRank.SetFontColor(0xC69608);
	m_StaNotInRank.SetFontSize(7, 14);
	m_dwQueryInterval = strtol(GameDataSetQuery()->GetStr(160223), NULL, 10);
	this->ResetTexts();
	return TRUE;
}

void CDlgRoseRank::ResetTexts()
{
	if ( m_bCreated )
	{
		m_StaTitle.SetWindowText ( NULL ) ;
		m_StaRedToday.SetWindowText ( NULL ) ;
		m_StaRedAll.SetWindowText ( NULL ) ;
		m_StaWhiteToday.SetWindowText ( NULL ) ;
		m_StaWhiteAll.SetWindowText ( NULL ) ;
		m_StaRedTodayNum.SetWindowText ( NULL ) ;
		m_StaRedAllNum.SetWindowText ( NULL ) ;
		m_StaWhiteTodayNum.SetWindowText ( NULL ) ;
		m_StaWhiteAllNum.SetWindowText ( NULL ) ;
		m_StaNotInRank.SetWindowText ( NULL ) ;
		this->ResetLists () ;
	}
}

void CDlgRoseRank::ResetLists()
{
	m_LstGiver.ResetContent () ;
	m_LstRank.ResetContent () ;
	m_StaGiverName.SetWindowText ( NULL ) ;
	m_StaRedGiven.SetWindowText ( NULL ) ;
	m_StaWhiteGiven.SetWindowText ( NULL ) ;
	m_StaGiverName.EnableWindow ( false ) ;
	m_StaRedGiven.EnableWindow ( false ) ;
	m_StaWhiteGiven.EnableWindow ( false ) ;
	m_LstGiver.EnableWindow ( false ) ;
	m_StaRankNo.SetWindowText ( NULL ) ;
	m_StaPlayerName.SetWindowText ( NULL ) ;
	m_StaLevel.SetWindowText ( NULL ) ;
	m_StaRoseAmount.SetWindowText ( NULL ) ;
	m_StaRankNo.EnableWindow ( false ) ;
	m_StaPlayerName.EnableWindow ( false ) ;
	m_StaLevel.EnableWindow ( false ) ;
	m_StaRoseAmount.EnableWindow ( false ) ;
	m_LstRank.EnableWindow ( false ) ;
	m_BtnPageUp.EnableWindow ( false ) ;
	m_BtnPageDown.EnableWindow ( false ) ;
}

void CDlgRoseRank::SetMode(int nMode)
{
	if ( g_objHero.GetCharmRank () == NULL )
		return ;
	this->ResetTexts () ;
	m_nMode = nMode ;

	DWORD dwRedAll = 0, dwRedToday = 0, dwWhiteAll = 0, dwWhiteToday = 0 ;
	g_objHero.GetData5FF8And6000 ( dwRedAll, dwRedToday, dwWhiteAll, dwWhiteToday ) ;
	char szText[128] = "" ;
	sprintf ( szText, "%d", dwRedToday ) ;
	m_StaRedTodayNum.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", dwRedAll ) ;
	m_StaRedAllNum.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", dwWhiteToday ) ;
	m_StaWhiteTodayNum.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", dwWhiteAll ) ;
	m_StaWhiteAllNum.SetWindowText ( szText ) ;

	if ( nMode == 0 || nMode == 1 )
	{
		int nAmount = g_objHero.GetRankListAmount ( m_nPage ) ;
		if ( nAmount <= 0 )
			return ;
		m_dwQueryTime = ::TimeGet () ;
		m_StaRankNo.EnableWindow ( true ) ;
		m_StaPlayerName.EnableWindow ( true ) ;
		m_StaLevel.EnableWindow ( true ) ;
		m_StaRoseAmount.EnableWindow ( true ) ;
		m_LstRank.EnableWindow ( true ) ;
		if ( nMode == 0 )
		{
			m_strBg = "PosrRedRoseBG" ;
			m_StaRoseAmount.SetBkAni ( "PosrRedRoseSL" ) ;
		}
		else if ( nMode == 1 )
		{
			m_strBg = "PosWhiteRoseBG" ;
			m_StaRoseAmount.SetBkAni ( "PosWhiteRoseSL" ) ;
		}
		for ( int i = 0; i < nAmount; i++ )
		{
			if ( i > 10 )
				break ;
			NameRankInfo* pInfo = g_objHero.GetRankListInfo ( m_nPage, i ) ;
			if ( pInfo )
			{
				char szLine[128] = "" ;
				sprintf ( szLine, "%-16d%-16s%-16d%-16d", pInfo->nData0, pInfo->strName.c_str (), pInfo->nData4, pInfo->nData8 ) ;
				int nIndex = m_LstRank.AddString ( szLine ) ;
				const char* pszName = pInfo->strName.c_str () ;
				const char* pszHero = g_objHero.GetName () ;
				if ( strcmp ( pszName, pszHero ) == 0 )
					m_LstRank.SetListRealIndex ( nIndex, -1 ) ;
				else
					m_LstRank.SetListRealIndex ( nIndex, 4 ) ;
			}
		}
		if ( ( int )g_objHero.m_dwData649C > 1 )
		{
			m_BtnPageUp.EnableWindow ( true ) ;
			m_BtnPageDown.EnableWindow ( true ) ;
		}
	}
	else if ( nMode == 2 )
	{
		m_StaGiverName.EnableWindow ( true ) ;
		m_StaRedGiven.EnableWindow ( true ) ;
		m_StaWhiteGiven.EnableWindow ( true ) ;
		m_LstGiver.EnableWindow ( true ) ;
		int nAmount = g_objHero.m_setData64B0.size () ;
		int i = m_nPage * 10 - 10 ;
		int nEnd = 0 ;
		if ( nAmount - i > 10 )
			nEnd = i + 10 ;
		else
			nEnd = nAmount ;
		for ( ; i < nEnd; i++ )
		{
			HeroRecord64B0* pRecord = g_objHero.GetFlowerRecord ( i ) ;
			if ( pRecord )
			{
				char szLine[128] = "" ;
				sprintf ( szLine, "%-16s%-16d%-16d", pRecord->strName.c_str (), pRecord->nData10, pRecord->nData14 ) ;
				int nIndex = m_LstGiver.AddString ( szLine ) ;
				m_LstGiver.SetListRealIndex ( nIndex, 4 ) ;
			}
		}
		int nPages = ( nAmount % 10 == 0 ) ? nAmount / 10 : nAmount / 10 + 1 ;
		if ( m_nPage > 1 )
			m_BtnPageUp.EnableWindow ( true ) ;
		if ( m_nPage < nPages )
			m_BtnPageDown.EnableWindow ( true ) ;
	}
}

LRESULT CDlgRoseRank::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgRoseRank::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgRoseRank::OnBtnHelp()
{
}

void CDlgRoseRank::OnBtnTodayGiver()
{
	m_nPage = 1 ;
	this->SetMode ( 2 ) ;
}

void CDlgRoseRank::OnBtnPageDown()
{
	if ( m_nMode == 0 || m_nMode == 1 )
	{
		int nOldPage = m_nPage ;
		m_nPage = ( nOldPage == 1 ) ? ( int )g_objHero.m_dwData649C : nOldPage - 1 ;
		if ( !g_objHero.HasRankList ( m_nPage ) )
		{
			if ( ::TimeGet () - m_dwQueryTime < m_dwQueryInterval )
			{
				m_nPage = nOldPage ;
				return ;
			}
		}
		int nType = 1000 ;
		if ( m_nMode == 1 )
			nType = 2000 ;
		if ( !g_objHero.HasRankList ( m_nPage ) )
			g_objHero.SendNameRank ( nType, m_nPage ) ;
		else
			this->SetMode ( m_nMode ) ;
	}
	else if ( m_nMode == 2 )
	{
		int nAmount = g_objHero.m_setData64B0.size () ;
		int nPages = ( nAmount % 10 == 0 ) ? nAmount / 10 : nAmount / 10 + 1 ;
		if ( m_nPage < nPages )
		{
			m_nPage++ ;
			this->SetMode ( 2 ) ;
		}
	}
}

void CDlgRoseRank::OnBtnPageUp()
{
	if ( m_nMode == 0 || m_nMode == 1 )
	{
		int nOldPage = m_nPage ;
		m_nPage = ( nOldPage == ( int )g_objHero.m_dwData649C ) ? 1 : nOldPage + 1 ;
		if ( !g_objHero.HasRankList ( m_nPage ) )
		{
			if ( ::TimeGet () - m_dwQueryTime < m_dwQueryInterval )
			{
				m_nPage = nOldPage ;
				return ;
			}
		}
		int nType = 1000 ;
		if ( m_nMode == 1 )
			nType = 2000 ;
		if ( !g_objHero.HasRankList ( m_nPage ) )
			g_objHero.SendNameRank ( nType, m_nPage ) ;
		else
			this->SetMode ( m_nMode ) ;
	}
	else if ( m_nMode == 2 )
	{
		if ( m_nPage > 1 )
		{
			m_nPage-- ;
			this->SetMode ( 2 ) ;
		}
	}
}

void CDlgRoseRank::OnBtnWhiteRank()
{
	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank == NULL )
		return ;
	int nRedRank = 0, nRedToday = 0, nWhiteRank = 0, nWhiteToday = 0 ;
	pRank->GetRank ( &nRedRank, &nRedToday, &nWhiteRank, &nWhiteToday ) ;
	if ( nWhiteRank > 0 && nWhiteRank <= 100 )
	{
		m_StaNotInRank.SetWindowText ( NULL ) ;
		int nPage = nWhiteRank / 10 + ( nWhiteRank % 10 != 0 ) ;
		g_objHero.ClearRankList () ;
		g_objHero.SendNameRank ( 2000, nPage ) ;
		m_nPage = nPage ;
	}
	else
	{
		m_StaNotInRank.SetWindowText ( GameDataSetQuery()->GetStr ( 160698 ) ) ;
		this->ResetLists () ;
	}
}

void CDlgRoseRank::OnBtnRedRank()
{
	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank == NULL )
		return ;
	int nRedRank = 0, nRedToday = 0, nWhiteRank = 0, nWhiteToday = 0 ;
	pRank->GetRank ( &nRedRank, &nRedToday, &nWhiteRank, &nWhiteToday ) ;
	if ( nRedRank > 0 && nRedRank <= 100 )
	{
		m_StaNotInRank.SetWindowText ( NULL ) ;
		int nPage = nRedRank / 10 + ( nRedRank % 10 != 0 ) ;
		g_objHero.ClearRankList () ;
		g_objHero.SendNameRank ( 1000, nPage ) ;
		m_nPage = nPage ;
	}
	else
	{
		m_StaNotInRank.SetWindowText ( GameDataSetQuery()->GetStr ( 160697 ) ) ;
		this->ResetLists () ;
	}
}
