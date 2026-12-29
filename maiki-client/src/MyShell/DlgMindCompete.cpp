#include "stdafx.h"
#include "myshell.h"
#include "DlgMindCompete.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "Quiz.h"
#include "MyGameDataImp.h"
#include "ShellExecuteThread.h"
#include "SecretText.h"
#include "FontScale.h"
#include "GameDataSetProvisional.h"
#include <algorithm>
#include <new>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgMindCompete::CDlgMindCompete(CWnd* pParent )
	: CMyDialog(CDlgMindCompete::IDD, pParent)
{
	m_bActive = 0 ;
	m_nSlide = 0 ;
	m_dwScore = 0 ;
	m_nHeight = 0 ;
	m_bMini = false ;
	m_bRightFast = false ;
	m_bShowSponsor = false ;
	m_pCurSponsor = NULL ;
	m_nNumWidth = 0x22 ;
	m_nResultMode = 0 ;
	m_nRank = -1 ;
	m_bTimeOut = false ;
	m_bGift = false ;
	for ( int i = 0; i < MINDCOMPETE_RANK_AMOUNT; i++ )
	{
		m_pStaRank[0][i] = NULL ;
		m_pStaRank[1][i] = NULL ;
		m_pStaRank[2][i] = NULL ;
	}
	m_pSponsorAlone = NULL ;
	m_setSponsor.clear () ;
	m_setSponsorDefault.clear () ;
#pragma push_macro("new")
#undef new
	m_pSecret = new ( std::nothrow ) SECRET_TEXT ;
#pragma pop_macro("new")
}


void CDlgMindCompete::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2154, m_ImgExpBall);
	DDX_Control(pDX, 3081, m_ImgTextBg2);
	DDX_Control(pDX, 2464, m_BtnSearch);
	DDX_Control(pDX, 2515, m_StaAnswerTip);
	DDX_Control(pDX, 1184, m_ImgAd);
	DDX_Control(pDX, 2514, m_StaAd3);
	DDX_Control(pDX, 2513, m_StaAd2);
	DDX_Control(pDX, 2512, m_StaAd1);
	DDX_Control(pDX, 2511, m_StaAd);
	DDX_Control(pDX, 2510, m_StaQuestionAmount);
	DDX_Control(pDX, 1183, m_BtnMini);
	DDX_Control(pDX, 1182, m_BtnBooth);
	DDX_Control(pDX, 1459, m_ImgTwoLine);
	DDX_Control(pDX, 1458, m_ImgCallBoard);
	DDX_Control(pDX, 1457, m_Img1457);
	DDX_Control(pDX, 1456, m_Img1456);
	DDX_Control(pDX, 1181, m_BtnRefer);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1590, m_ChkAnswer4);
	DDX_Control(pDX, 1589, m_ChkAnswer3);
	DDX_Control(pDX, 1588, m_ChkAnswer2);
	DDX_Control(pDX, 1587, m_ChkAnswer1);
	DDX_Control(pDX, 1704, m_StaRank3);
	DDX_Control(pDX, 1703, m_StaRank2);
	DDX_Control(pDX, 1702, m_StaRank1);
	DDX_Control(pDX, 1701, m_StaScore);
	DDX_Control(pDX, 1700, m_StaAnswer4);
	DDX_Control(pDX, 1699, m_StaAnswer3);
	DDX_Control(pDX, 1698, m_StaAnswer2);
	DDX_Control(pDX, 1697, m_StaAnswer1);
	DDX_Control(pDX, 1696, m_StaQuestion);
	DDX_Control(pDX, 1695, m_StaTime);
	DDX_Control(pDX, 1018, m_PrgTime);
	DDX_Control(pDX, 3101, m_StaSelf1);
	DDX_Control(pDX, 3105, m_StaName1_1);
	DDX_Control(pDX, 3108, m_StaName1_2);
	DDX_Control(pDX, 3111, m_StaName1_3);
	DDX_Control(pDX, 3201, m_StaSelf2);
	DDX_Control(pDX, 3205, m_StaName2_1);
	DDX_Control(pDX, 3208, m_StaName2_2);
	DDX_Control(pDX, 3211, m_StaName2_3);
	DDX_Control(pDX, 3301, m_StaSelf3);
	DDX_Control(pDX, 3305, m_StaName3_1);
	DDX_Control(pDX, 3308, m_StaName3_2);
	DDX_Control(pDX, 3311, m_StaName3_3);
	DDX_Control(pDX, 3080, m_ImgTextBg);
	DDX_Control(pDX, 3082, m_StaHistory);
}


BEGIN_MESSAGE_MAP(CDlgMindCompete, CMyDialog)
	ON_WM_TIMER()
	ON_WM_MOVE()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1181, OnBtnRefer)
	ON_BN_CLICKED(1587, OnChkAnswer1)
	ON_BN_CLICKED(1588, OnChkAnswer2)
	ON_BN_CLICKED(1589, OnChkAnswer3)
	ON_BN_CLICKED(1590, OnChkAnswer4)
	ON_BN_CLICKED(1182, OnBtnBooth)
	ON_BN_CLICKED(1183, OnBtnMini)
	ON_BN_CLICKED(2464, OnBtnSearch)
END_MESSAGE_MAP()

BOOL CDlgMindCompete::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	::GetClientRect ( m_hWnd, rect ) ;
	CRect rcBrowser ( 0, 0, 0, 0 ) ;
	if ( !m_Browser.Create ( NULL, WS_CHILD | WS_VISIBLE, rcBrowser, this, 100 ) )
		return FALSE ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_PrgTime.Init ( rect.left, rect.top, "timebar-g", 0, 100, 10 ) ;
	m_StaRank3.Init ( rect.left, rect.top, 3 ) ;
	m_StaRank3.SetStaticPosType ( 0 ) ;
	m_StaRank3.SetFontColor ( 0x3E4C29 ) ;
	m_StaRank2.Init ( rect.left, rect.top, 3 ) ;
	m_StaRank2.SetStaticPosType ( 0 ) ;
	m_StaRank2.SetFontColor ( 0x3E4C29 ) ;
	m_StaRank1.Init ( rect.left, rect.top, 3 ) ;
	m_StaRank1.SetStaticPosType ( 0 ) ;
	m_StaRank1.SetFontColor ( 0x3E4C29 ) ;
	m_StaScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaScore.SetWindowText ( "" ) ;
	m_StaAnswer4.Init ( rect.left, rect.top, 3 ) ;
	m_StaAnswer4.SetStaticPosType ( 0 ) ;
	m_StaAnswer4.SetFontColor ( 0x3D1414 ) ;
	m_StaAnswer3.Init ( rect.left, rect.top, 3 ) ;
	m_StaAnswer3.SetStaticPosType ( 0 ) ;
	m_StaAnswer3.SetFontColor ( 0x3D1414 ) ;
	m_StaAnswer2.Init ( rect.left, rect.top, 3 ) ;
	m_StaAnswer2.SetStaticPosType ( 0 ) ;
	m_StaAnswer2.SetFontColor ( 0x3D1414 ) ;
	m_StaAnswer1.Init ( rect.left, rect.top, 3 ) ;
	m_StaAnswer1.SetStaticPosType ( 0 ) ;
	m_StaAnswer1.SetFontColor ( 0x3D1414 ) ;
	m_StaTime.Init ( rect.left, rect.top, 3 ) ;
	m_StaQuestion.Init ( rect.left, rect.top, 2 ) ;
	m_StaQuestion.SetStaticPosType ( 0 ) ;
	m_StaQuestion.SetFontColor ( 0xEEF6E3 ) ;
	m_StaAd.Init ( rect.left, rect.top, 2 ) ;
	m_StaAd.SetStaticPosType ( 0 ) ;
	m_StaAd.SetFontColor ( 0 ) ;
	char szText[256] = "" ;
	m_StaAd3.Init ( rect.left, rect.top, 2 ) ;
	m_StaAd3.SetStaticPosType ( 0 ) ;
	m_StaAd3.SetFontColor ( 0 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127289 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaAd3.SetWindowText ( szText ) ;
	m_StaAd2.Init ( rect.left, rect.top, 2 ) ;
	m_StaAd2.SetStaticPosType ( 0 ) ;
	m_StaAd2.SetFontColor ( 0 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127288 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaAd2.SetWindowText ( szText ) ;
	m_StaAd1.Init ( rect.left, rect.top, 2 ) ;
	m_StaAd1.SetStaticPosType ( 0 ) ;
	m_StaAd1.SetFontColor ( 0 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127287 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaAd1.SetWindowText ( szText ) ;
	m_StaQuestionAmount.Init ( rect.left, rect.top, 3 ) ;
	m_StaQuestionAmount.SetStaticPosType ( 0 ) ;
	m_StaQuestionAmount.SetFontColor ( 0x3D1414 ) ;
	m_ChkAnswer1.Init ( rect.left, rect.top, "gou", 2, "kuang" ) ;
	m_ChkAnswer2.Init ( rect.left, rect.top, "gou", 2, "kuang" ) ;
	m_ChkAnswer3.Init ( rect.left, rect.top, "gou", 2, "kuang" ) ;
	m_ChkAnswer4.Init ( rect.left, rect.top, "gou", 2, "kuang" ) ;
	m_BtnRefer.Init ( rect.left, rect.top, "refer", 0, 0, "NULL", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnMini.Init ( rect.left, rect.top, "MindCompete_miniBtn", 0, 0, "NULL", 0 ) ;
	m_Img1456.Init ( rect.left, rect.top, NULL, 0, 2, "NULL" ) ;
	m_Img1457.Init ( rect.left, rect.top, NULL, 0, 2, "NULL" ) ;
	m_ImgCallBoard.Init ( rect.left, rect.top, "call-board", 2, -1, "NULL" ) ;
	m_ImgTwoLine.Init ( rect.left, rect.top, "MindCompete_TwoLine", 2, -1, "NULL" ) ;
	m_BtnBooth.Init ( rect.left, rect.top, "ckbt", 0, 0, "NULL", 2 ) ;
	m_StaSelf1.Init ( rect.left, rect.top ) ;
	m_StaName1_1.Init ( rect.left, rect.top ) ;
	m_StaName1_2.Init ( rect.left, rect.top ) ;
	m_StaName1_3.Init ( rect.left, rect.top ) ;
	m_StaSelf2.Init ( rect.left, rect.top ) ;
	m_StaName2_1.Init ( rect.left, rect.top ) ;
	m_StaName2_2.Init ( rect.left, rect.top ) ;
	m_StaName2_3.Init ( rect.left, rect.top ) ;
	m_StaSelf3.Init ( rect.left, rect.top ) ;
	m_StaName3_1.Init ( rect.left, rect.top ) ;
	m_StaName3_2.Init ( rect.left, rect.top ) ;
	m_StaName3_3.Init ( rect.left, rect.top ) ;
	m_StaSelf1.SetFontColor ( 0xFF0000 ) ;
	m_StaName1_1.SetFontColor ( 0xFF0000 ) ;
	m_StaName1_2.SetFontColor ( 0xFF0000 ) ;
	m_StaName1_3.SetFontColor ( 0xFF0000 ) ;
	m_StaSelf2.SetFontColor ( 0xFF0000 ) ;
	m_StaName2_1.SetFontColor ( 0xFF0000 ) ;
	m_StaName2_2.SetFontColor ( 0xFF0000 ) ;
	m_StaName2_3.SetFontColor ( 0xFF0000 ) ;
	m_StaSelf3.SetFontColor ( 0xFF0000 ) ;
	m_StaName3_1.SetFontColor ( 0xFF0000 ) ;
	m_StaName3_2.SetFontColor ( 0xFF0000 ) ;
	m_StaName3_3.SetFontColor ( 0xFF0000 ) ;
	m_pStaRank[0][1] = &m_StaName1_2 ;
	m_pStaRank[0][2] = &m_StaName1_3 ;
	m_pStaRank[1][0] = &m_StaName2_1 ;
	m_pStaRank[1][1] = &m_StaName2_2 ;
	m_pStaRank[1][2] = &m_StaName2_3 ;
	m_pStaRank[2][0] = &m_StaName3_1 ;
	m_pStaRank[2][1] = &m_StaName3_2 ;
	m_pStaRank[2][2] = &m_StaName3_3 ;
	m_pStaRank[0][0] = &m_StaName1_1 ;
	m_ImgTextBg2.Init ( rect.left, rect.top, "NULL", 2, -1, "NULL" ) ;
	m_ImgTextBg.Init ( rect.left, rect.top, "NULL", 2, -1, "NULL" ) ;
	m_StaHistory.Init ( rect.left, rect.top, 2 ) ;
	m_StaHistory.SetFontName ( 1 ) ;
	m_StaHistory.SetFontType ( 0 ) ;
	m_StaHistory.SetFontColor ( 0xFF0000 ) ;
	m_BtnSearch.Init ( rect.left, rect.top, "serach", 0, 0, "NULL", 0 ) ;
	m_ImgExpBall.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	char szUrl[512] = "" ;
	if ( IniStrGet ( "ini/GameSetup.ini", "QuizSearch", "Url", szUrl, false ) )
		m_strSearchUrl = szUrl ;
	m_ImgAd.Init ( rect.left, rect.top, "", 2, -1, "NULL" ) ;
	m_StaAnswerTip.Init ( rect.left, rect.top ) ;
	m_StaAnswerTip.SetWindowText ( GameDataSetQuery()->GetStr ( 127327 ) ) ;
	m_StaAnswerTip.EnableWindow ( FALSE ) ;
	m_nNumWidth = atol ( GameDataSetQuery()->GetStr ( 146087 ) ) ;
	CRect rcAd ;
	::GetWindowRect ( m_ImgAd.m_hWnd, rcAd ) ;
	this->LoadSponsor () ;
	::SetTimer ( m_hWnd, 1000, 26, NULL ) ;
	m_strBg = "mindcompBG" ;
	return TRUE ;
}

void CDlgMindCompete::LoadSponsor()
{
	MyGameDataImpQuery()->GetSponsor ( &m_pSponsorAlone, m_setSponsor, m_setSponsorDefault ) ;
}

void CDlgMindCompete::SetMini( bool bMini )
{
	m_bMini = bMini ;
	if ( bMini )
		m_BtnBooth.EnableWindow ( TRUE ) ;
	else
		m_BtnBooth.EnableWindow ( FALSE ) ;
}

bool CDlgMindCompete::IsMini()
{
	return m_bMini ;
}

void CDlgMindCompete::SetHeight( int nHeight )
{
	m_nHeight = nHeight ;
}

int CDlgMindCompete::GetHeight()
{
	return m_nHeight ;
}

void CDlgMindCompete::SetMaxHeight( int nHeight )
{
	m_nMaxHeight = nHeight ;
}

int CDlgMindCompete::GetMaxHeight()
{
	return m_nMaxHeight ;
}

void CDlgMindCompete::SetSlide( int nSlide )
{
	m_nSlide = nSlide ;
}

void CDlgMindCompete::HideSponsor()
{
	if ( m_ImgAd.IsWindowEnabled () )
		m_ImgAd.EnableWindow ( FALSE ) ;
}

void CDlgMindCompete::UpdateQuiz()
{
	this->HideSponsor () ;
	QUIZ_MODE* pMode = g_objHero.QueryQuiz ()->GetMode () ;
	if ( pMode == NULL )
		return ;
	int nKind = pMode->nKind ;
	QUIZ_RECORD* pRecord = NULL ;
	if ( nKind == 1 )
	{
		pRecord = ( QUIZ_RECORD* )g_objHero.QueryQuiz ()->PopData () ;
		if ( pRecord == NULL )
			return ;
	}
	CMyDialog::ArrangeTop () ;
	BOOL bSlide = FALSE ;
	if ( ( m_nMode == 0 || m_nMode == nKind ) && this->GetHeight () > 0 )
		;
	else
	{
		if ( m_nMode != 5 )
			bSlide = TRUE ;
		this->SetMode ( nKind ) ;
	}
	this->HideAll () ;
	if ( m_nMode == 1 )
	{
		if ( m_Browser.GetSafeHwnd () )
		{
			m_Browser.ShowWindow ( SW_SHOWNORMAL ) ;
			COleVariant var ;
			if ( pRecord->strText.size () )
				m_Browser.Navigate ( pRecord->strText.c_str (), &var, &var, &var, &var ) ;
		}
	}
	else
	{
		if ( m_Browser.GetSafeHwnd () )
		{
			m_Browser.MoveWindow ( 0, 0, 0, 0, FALSE ) ;
			m_Browser.ShowWindow ( SW_HIDE ) ;
		}
		if ( m_nMode == 2 )
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
		else if ( m_nMode == 3 )
			this->ShowQuestion () ;
		else if ( m_nMode == 6 )
			this->ShowQuestion () ;
		else if ( m_nMode == 4 )
			this->ShowTimer () ;
	}
	if ( bSlide == 1 )
	{
		this->SetHeight ( 0 ) ;
		this->SetSlide ( 1 ) ;
	}
	if ( !this->IsWindowVisible () )
	{
		if ( !::IsIconic ( CWnd::FromHandle ( ::GetParent ( gpDlgShell->m_hWnd ) )->m_hWnd ) )
			CMyDialog::ShowWindow ( SW_SHOW ) ;
	}
	if ( !this->IsWindowEnabled () )
		this->EnableWindow ( TRUE ) ;
}

void CDlgMindCompete::HideAll()
{
	m_BtnRefer.EnableWindow ( FALSE ) ;
	m_BtnClose.EnableWindow ( FALSE ) ;
	m_BtnMini.EnableWindow ( FALSE ) ;
	m_ChkAnswer4.EnableWindow ( FALSE ) ;
	m_ChkAnswer3.EnableWindow ( FALSE ) ;
	m_ChkAnswer2.EnableWindow ( FALSE ) ;
	m_ChkAnswer1.EnableWindow ( FALSE ) ;
	m_ChkAnswer4.SetCheckValue ( 0 ) ;
	m_ChkAnswer3.SetCheckValue ( 0 ) ;
	m_ChkAnswer2.SetCheckValue ( 0 ) ;
	m_ChkAnswer1.SetCheckValue ( 0 ) ;
	m_StaAd3.EnableWindow ( FALSE ) ;
	m_StaAd2.EnableWindow ( FALSE ) ;
	m_StaAd1.EnableWindow ( FALSE ) ;
	m_StaAd.EnableWindow ( FALSE ) ;
	m_StaAnswerTip.EnableWindow ( FALSE ) ;
	m_ImgAd.EnableWindow ( FALSE ) ;
	m_bShowSponsor = false ;
	m_BtnSearch.EnableWindow ( FALSE ) ;
}

void CDlgMindCompete::ClearAd()
{
	m_StaAd.SetWindowText ( "" ) ;
}

void CDlgMindCompete::ShowTimer()
{
	this->ClearAd () ;
	if ( !m_StaAd.IsWindowEnabled () )
	{
		m_StaAd3.EnableWindow ( TRUE ) ;
		m_StaAd2.EnableWindow ( TRUE ) ;
		m_StaAd1.EnableWindow ( TRUE ) ;
		m_StaAd.EnableWindow ( TRUE ) ;
	}
	if ( !m_BtnClose.IsWindowEnabled () )
		m_BtnClose.EnableWindow ( TRUE ) ;
}

void CDlgMindCompete::ClearQuestion()
{
	m_StaRank3.SetWindowText ( "" ) ;
	m_StaRank2.SetWindowText ( "" ) ;
	m_StaRank1.SetWindowText ( "" ) ;
	m_StaAnswer4.SetWindowText ( "" ) ;
	m_StaAnswer3.SetWindowText ( "" ) ;
	m_StaAnswer2.SetWindowText ( "" ) ;
	m_StaAnswer1.SetWindowText ( "" ) ;
	m_StaQuestion.SetWindowText ( "" ) ;
	m_StaQuestionAmount.SetWindowText ( "" ) ;
	m_StaTime.SetWindowText ( "" ) ;
	if ( m_nMode != 6 )
	{
		m_StaHistory.SetWindowText ( "" ) ;
		m_StaHistory.EnableWindow ( FALSE ) ;
	}
	m_PrgTime.SetProgressID ( "timebar-g" ) ;
	m_dwData258 = 0 ;
	m_bTimeFlash = FALSE ;
	m_StaTime.SetFontColor ( 0xC69608 ) ;
	m_dwTimeFlash = 0 ;
	m_Img1456.EnableWindow ( FALSE ) ;
	m_Img1457.EnableWindow ( FALSE ) ;
	m_dwData278 = 0 ;
	m_dwScore = 0 ;
	m_dwData26C = 0 ;
	m_dwData264 = 0 ;
	m_dwData270 = 0 ;
	m_nAnswer = -1 ;
	m_bLastQuestion = false ;
	m_bTimeOut = false ;
	m_bGift = false ;
	this->HideAll () ;
}

void CDlgMindCompete::ShowQuestion()
{
	this->ClearQuestion () ;
	if ( !m_BtnRefer.IsWindowEnabled () )
		m_BtnRefer.EnableWindow ( TRUE ) ;
	if ( !m_BtnClose.IsWindowEnabled () )
		m_BtnClose.EnableWindow ( TRUE ) ;
	if ( !m_BtnMini.IsWindowEnabled () )
		m_BtnMini.EnableWindow ( TRUE ) ;
	m_Img1457.EnableWindow ( FALSE ) ;
	if ( !m_BtnRefer.IsWindowEnabled () )
		m_BtnRefer.EnableWindow ( TRUE ) ;
	m_ChkAnswer4.EnableWindow ( TRUE ) ;
	m_ChkAnswer3.EnableWindow ( TRUE ) ;
	m_ChkAnswer2.EnableWindow ( TRUE ) ;
	m_ChkAnswer1.EnableWindow ( TRUE ) ;
	m_Img1456.EnableWindow ( TRUE ) ;
	m_BtnSearch.EnableWindow ( TRUE ) ;
	SECRET_TEXT* pSecret = ( SECRET_TEXT* )g_objHero.QueryQuiz ()->PopData () ;
	if ( pSecret == NULL )
		return ;
	char szText[512] = "" ;
	sprintf ( szText, "%d", pSecret->nData208 ) ;
	m_StaTime.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127272 ), pSecret->nData20C ) ;
	m_StaQuestionAmount.SetWindowText ( szText ) ;
	*m_pSecret = *pSecret ;
	m_StaQuestion.SetSecret ( pSecret, 0 ) ;
	m_StaAnswer1.SetSecret ( pSecret, 1 ) ;
	m_StaAnswer2.SetSecret ( pSecret, 2 ) ;
	m_StaAnswer3.SetSecret ( pSecret, 3 ) ;
	m_StaAnswer4.SetSecret ( pSecret, 4 ) ;
	if ( pSecret->nNumber == pSecret->nData20C )
		m_bLastQuestion = true ;
	if ( m_nMode == 3 )
	{
		this->ShowTop3 () ;
		return ;
	}
	if ( m_nMode == 6 )
	{
		if ( pSecret->dwReserved == 1 )
		{
			this->ShowGift ( 1 ) ;
			return ;
		}
		if ( m_StaHistory.GetWindowTextLength () > 0 )
		{
			m_StaHistory.EnableWindow ( TRUE ) ;
			m_Img1457.EnableWindow ( TRUE ) ;
		}
	}
}

void CDlgMindCompete::UpdateScore()
{
	m_dwScore = g_objHero.QueryQuiz ()->GetDataA8 () ;
}

void CDlgMindCompete::ShowTop3()
{
	char szText[256] = { 0 } ;
	BOOL bFirst = FALSE ;
	QUIZ_INFO* pInfo = g_objHero.QueryQuiz ()->GetInfo ( 1, 1 ) ;
	if ( pInfo && strcmp ( pInfo->strName.c_str (), "" ) != 0 )
	{
		sprintf ( szText, "1.%s", pInfo->strName.c_str () ) ;
		m_StaRank1.SetWindowText ( szText ) ;
		bFirst = TRUE ;
	}
	pInfo = g_objHero.QueryQuiz ()->GetInfo ( 1, 2 ) ;
	if ( pInfo && strcmp ( pInfo->strName.c_str (), "" ) != 0 )
	{
		sprintf ( szText, "2.%s", pInfo->strName.c_str () ) ;
		m_StaRank2.SetWindowText ( szText ) ;
	}
	pInfo = g_objHero.QueryQuiz ()->GetInfo ( 1, 3 ) ;
	if ( pInfo && strcmp ( pInfo->strName.c_str (), "" ) != 0 )
	{
		sprintf ( szText, "3.%s", pInfo->strName.c_str () ) ;
		m_StaRank3.SetWindowText ( szText ) ;
	}
	if ( bFirst )
	{
		m_ImgCallBoard.RemoveImage () ;
		m_ImgCallBoard.InsertImage ( "call-board", 0, 0, false, 0xFF ) ;
		m_Img1457.EnableWindow ( TRUE ) ;
	}
}

void CDlgMindCompete::SetAnswerResult( int nResult, int nReserved )
{
	m_dwData268 = 0 ;
	m_nAnswerResult = nResult ;
	m_bRightFast = false ;
	m_objEffect.Clear () ;
	if ( m_nMode != 3 && m_nMode != 6 )
		this->SetMode ( 3 ) ;
	switch ( m_nAnswerResult )
	{
	case 3:
		if ( !m_objEffect.TestEffect ( "expression_error" ) )
		{
			m_objEffect.Add ( "expression_error", 0, 0, 0, 0 ) ;
			m_dwEffectTime = ::TimeGet () ;
		}
		g_objHero.QueryQuiz ()->SetData18C ( g_objHero.QueryQuiz ()->GetData18C () + 1 ) ;
		if ( !g_objHero.m_objEffect.TestEffect ( "EExpball" ) )
			g_objHero.m_objEffect.Add ( "EExpball", 0, 0, 0, 0 ) ;
		break ;
	case 2:
		if ( !m_objEffect.TestEffect ( "expression_right" ) )
		{
			QUIZ_MODE* pMode = g_objHero.QueryQuiz ()->GetMode () ;
			if ( pMode && pMode->dwDuration && ( int )( pMode->dwBegin + pMode->dwDuration - ::TimeGet () ) >= 6000 )
				m_bRightFast = true ;
			m_objEffect.Add ( "expression_right", 0, 0, 0, 0 ) ;
			m_dwEffectTime = ::TimeGet () ;
		}
		g_objHero.QueryQuiz ()->SetData188 ( g_objHero.QueryQuiz ()->GetData188 () + 1 ) ;
		if ( !g_objHero.m_objEffect.TestEffect ( "EExpball" ) )
			g_objHero.m_objEffect.Add ( "EExpball", 0, 0, 0, 0 ) ;
		break ;
	case 1:
		if ( !m_objEffect.TestEffect ( "expression_cheer" ) )
			m_objEffect.Add ( "expression_cheer", 0, 0, 0, 0 ) ;
		break ;
	}
	this->UpdateScore () ;
}

void CDlgMindCompete::SlideUp( int nFlag )
{
	this->SetSlide ( 2 ) ;
	if ( nFlag == 1 )
		this->SetHeight ( 1 ) ;
}

void CDlgMindCompete::OnTimer(UINT_PTR nIDEvent)
{
	if ( !m_bActive )
	{
		CMyDialog::OnTimer ( nIDEvent ) ;
		return ;
	}
	CRect rcShell ;
	::GetWindowRect ( gpDlgShell->m_hWnd, rcShell ) ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	if ( !( m_Browser.GetSafeHwnd () && !m_Browser.GetBusy () ) && m_nMode == 1 )
		return ;
	if ( m_nSlide == 1 )
	{
		if ( this->GetMaxHeight () > this->GetHeight () )
		{
			this->SetHeight ( this->GetHeight () + 4 > this->GetMaxHeight () ? this->GetMaxHeight () : this->GetHeight () + 4 ) ;
			this->MoveWindow ( rcShell.left, rcShell.top, rect.right - rect.left, this->GetHeight (), FALSE ) ;
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x173, this->GetHeight () ) ;
		}
		else if ( m_bShowSponsor && m_nMode == 5 && m_nResultMode == 1 && m_pCurSponsor )
		{
			if ( m_pCurSponsor->strFlash.size () && _stricmp ( m_pCurSponsor->strFlash.c_str (), "null" ) )
			{
				m_ImgAd.EnableWindow ( TRUE ) ;
				this->PlayFlash ( m_pCurSponsor->strFlash ) ;
				m_bShowSponsor = false ;
			}
			else
			{
				if ( m_pCurSponsor->strIC.size () && _stricmp ( m_pCurSponsor->strIC.c_str (), "null" ) )
				{
					m_ImgAd.EnableWindow ( TRUE ) ;
					m_ImgAd.InsertImage ( ( char* )m_pCurSponsor->strIC.c_str (), 0, 0, false, 0xFF ) ;
				}
				m_bShowSponsor = false ;
			}
		}
	}
	else if ( m_nSlide == 2 )
	{
		if ( this->GetHeight () > 0 )
		{
			if ( m_bShowSponsor )
			{
			}
			this->SetHeight ( this->GetHeight () - 4 < 0 ? 0 : this->GetHeight () - 4 ) ;
			this->MoveWindow ( rcShell.left, rcShell.top, rect.right - rect.left, this->GetHeight (), FALSE ) ;
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x173, this->GetHeight () ) ;
		}
		else
		{
			m_nSlide = 0 ;
			this->ShowWindow ( SW_HIDE ) ;
			this->EnableWindow ( FALSE ) ;
		}
	}
	if ( !m_bActive )
		return ;
	if ( m_nMode == 0 || m_nMode == 1 )
	{
		CMyDialog::OnTimer ( nIDEvent ) ;
		return ;
	}
	g_objFontScale.m_strDisplayTitle = "" ;
	const char* pszTitle = "" ;
	if ( pszTitle != NULL )
		g_objFontScale.m_strDisplayTitle = pszTitle ;
	int nLost = CMyBitmap::IfDeviceLost () ;
	if ( nLost == 1 )
		return ;
	if ( nLost == 2 )
		CMyBitmap::ResetDevice () ;
	CMyBitmap::Begin3D () ;
	CMyBitmap::ClearBuffer ( 1, 1, 0xFF000000 ) ;
	this->Show () ;
	CMyBitmap::End3D () ;
	CRect rcClient ;
	::GetClientRect ( m_hWnd, rcClient ) ;
	if ( g_objFontScale.m_bEnableFocus && gpDlgShell )
	{
		int nParentID, nID ;
		HWND hFocusWnd = g_objFontScale.GetFocusWnd ( &nParentID, &nID ) ;
		if ( hFocusWnd )
		{
			CRect rcFocus ;
			::GetWindowRect ( hFocusWnd, rcFocus ) ;
			CMyDialog::ScreenToClient ( rcFocus ) ;
			CMyBitmap::ShowRect ( rcFocus.left, rcFocus.top, rcFocus.right, rcFocus.bottom, 0xffff0000 ) ;
			if ( nID )
			{
				CMyCombo& cobTalk = gpDlgShell->m_DlgMain.m_DlgTalk.m_TalkDataCob ;
				char szText[256] ;
				if ( g_objFontScale.m_bDisplayTitle )
				{
					char szOld[256] = { 0 } ;
					strcpy ( szText, g_objFontScale.m_strDisplayTitle.c_str () ) ;
					int nSel = ( int ) strlen ( szText ) - 1 ;
					if ( szText[nSel] == ']' )
					{
						int i = nSel ;
						while ( i >= 0 && szText[i] != '[' )
							i -- ;
						nSel -= i ;
					}
					sprintf ( szText, "[%d-%d]:%s", nParentID, nID, g_objFontScale.m_strDisplayTitle.c_str () ) ;
					int nLen = ( int ) strlen ( szText ) ;
					cobTalk.GetWindowText ( szOld, 255 ) ;
					if ( strcmp ( szOld, szText ) != 0 )
					{
						cobTalk.SetWindowText ( szText ) ;
						::SendMessage ( cobTalk.m_hWnd, EM_SETSEL, nLen - nSel, nLen - 1 ) ;
						::SendMessage ( cobTalk.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
					}
				}
				else
				{
					sprintf ( szText, "/ResetGui %d %d", nParentID, nID ) ;
					char szOld[256] = { 0 } ;
					cobTalk.GetWindowText ( szOld, 255 ) ;
					if ( strcmp ( szOld, szText ) != 0 )
						cobTalk.SetWindowText ( szText ) ;
				}
			}
		}
	}
	CMyBitmap::Flip ( rcClient, NULL, this->GetSafeHwnd () ) ;
	CMyDialog::OnTimer ( nIDEvent ) ;
}

BOOL CDlgMindCompete::Show()
{
	char szBg[128] = "mindcompBG" ;
	if ( m_nMode == 4 )
		strcpy ( szBg, "mindcomloca" ) ;
	else if ( m_nMode == 5 )
		strcpy ( szBg, m_nResultMode == 2 ? "mind_zljsBG" : "mindcompBG_answe" ) ;
	m_strBg = szBg ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szBg, EXIGENCE_IMMEDIATE ) ;
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, 0, 0 ) ;
	if ( m_nMode == 2 )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "RoleVrBG", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, 0, 0 ) ;
		CMyPos posDummy = { 70, 95 } ;
		g_objHero.m_objDummy.ShowDummy ( posDummy, 70, 0, 0 ) ;
		CMyBitmap::ShowString ( m_nPosX + 0x13, m_nPosY + 0x14, 0xffffffff, "szStr", NULL, 0, 0 ) ;
		return true ;
	}
	if ( m_nMode != 3 && m_nMode != 6 )
	{
		if ( m_nMode == 4 )
		{
			if ( m_BtnClose.IsWindowEnabled () )
				m_BtnClose.Show ( 0, 0 ) ;
			QUIZ_MODE* pMode = g_objHero.QueryQuiz ()->GetMode () ;
			QUIZ_TIME* pTime = ( QUIZ_TIME* )g_objHero.QueryQuiz ()->PopData () ;
			if ( pTime && pMode && pMode->dwDuration )
			{
				int nLeft = ( int )( pMode->dwBegin + pMode->dwDuration - ::TimeGet () ) ;
				if ( nLeft < 0 )
					nLeft = 0 ;
				char szText[512] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127274 ), nLeft / 1000, pTime->nData1 / 60, pTime->nData2 ) ;
				m_StaAd.SetWindowText ( szText ) ;
			}
			m_StaAd.Show ( 0, 0 ) ;
			m_StaAd3.Show ( 0, 0 ) ;
			m_StaAd2.Show ( 0, 0 ) ;
			m_StaAd1.Show ( 0, 0 ) ;
			return true ;
		}
		if ( m_nMode == 5 )
			this->ShowResultPage () ;
		return true ;
	}
	if ( m_dwScore != 0 )
	{
		CRect rcScore ;
		::GetWindowRect ( m_StaScore.m_hWnd, rcScore ) ;
		CPoint pt ( rcScore.left, rcScore.top ) ;
		::ScreenToClient ( this->GetSafeHwnd (), &pt ) ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "add", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, pt.x - 4, pt.y ) ;
		pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "num04", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
		{
			char szNum[64] = "" ;
			sprintf ( szNum, "%u", m_dwScore ) ;
			for ( UINT i = 0; i < strlen ( szNum ); i++ )
				pAni->Show ( szNum[i] - '0', pt.x + ( i + 1 ) * m_nNumWidth, pt.y ) ;
		}
	}
	m_StaScore.Show ( 0, 0 ) ;
	m_ImgTwoLine.Show ( 0, 0 ) ;
	if ( m_BtnBooth.IsWindowEnabled () )
		m_BtnBooth.Show ( 0, 0 ) ;
	int nPercent = 0 ;
	QUIZ_MODE* pMode = g_objHero.QueryQuiz ()->GetMode () ;
	if ( pMode && pMode->dwDuration )
	{
		DWORD dwDuration = pMode->dwDuration ;
		int nLeft = ( int )( pMode->dwBegin + dwDuration - ::TimeGet () ) ;
		if ( nLeft < 0 )
			nLeft = 0 ;
		int nRate = nLeft * 100 / dwDuration ;
		if ( nRate < 0 )
			nRate = 0 ;
		char szNum[64] = { 0 } ;
		int nSecond = nLeft / 1000 ;
		sprintf ( szNum, "%d", nSecond ) ;
		if ( nSecond <= 5 )
		{
			if ( m_dwTimeFlash < ::TimeGet () )
			{
				m_dwTimeFlash = ::TimeGet () + 300 ;
				if ( m_bTimeFlash )
				{
					m_StaTime.SetFontColor ( 0xFF0000 ) ;
					m_bTimeFlash = FALSE ;
				}
				else
				{
					m_StaTime.SetFontColor ( 0xFFFFFF ) ;
					m_bTimeFlash = TRUE ;
				}
			}
			m_PrgTime.SetProgressID ( "timebar" ) ;
		}
		if ( nSecond <= 3 )
			m_bTimeOut = true ;
		m_StaTime.SetWindowText ( szNum ) ;
		nPercent = nRate ;
	}
	if ( !m_bTimeFlash )
		m_PrgTime.Show ( 0, 0, nPercent, nPercent, 0xFF, false ) ;
	if ( m_Img1456.IsWindowEnabled () && this->GetMaxHeight () == this->GetHeight () )
	{
		CRect rcImg ;
		::GetWindowRect ( m_Img1456.m_hWnd, rcImg ) ;
		CPoint pt ( rcImg.left, rcImg.top ) ;
		::ScreenToClient ( this->GetSafeHwnd (), &pt ) ;
		if ( m_dwEffectTime && ::TimeGet () - m_dwEffectTime >= 3000 )
		{
			m_dwEffectTime = 0 ;
			this->SetAnswerResult ( 1, 0 ) ;
		}
		switch ( m_nAnswerResult )
		{
		case 3:
			if ( !m_objEffect.TestEffect ( "expression_error" ) && !m_objEffect.TestEffect ( "intellect_error" ) )
				m_objEffect.Add ( "intellect_error", 0, 0, 0, 0 ) ;
			break ;
		case 2:
			if ( !m_objEffect.TestEffect ( "expression_right" ) && !m_objEffect.TestEffect ( "intellect_right" ) )
			{
				if ( m_bRightFast )
				{
					m_bRightFast = false ;
					m_objEffect.Add ( "intellect_interface", 0, 0, 0, 0 ) ;
				}
				else if ( !m_objEffect.TestEffect ( "intellect_interface" ) )
					m_objEffect.Add ( "intellect_right", 0, 0, 0, 0 ) ;
			}
			break ;
		case 1:
			if ( !m_objEffect.TestEffect ( "expression_cheer" ) && !m_objEffect.TestEffect ( "intellect_cheer" ) )
				m_objEffect.Add ( "intellect_cheer", 0, 0, 0, 0 ) ;
			break ;
		}
		m_objEffect.Process () ;
		int nWorldX, nWorldY ;
		g_objGameMap.Screen2World ( pt.x, pt.y, nWorldX, nWorldY ) ;
		int nBgX, nBgY ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		m_objEffect.Show ( nBgX, nBgY, 0 ) ;
	}
	if ( m_Img1457.IsWindowEnabled () )
	{
		this->GetMaxHeight () ;
		this->GetHeight () ;
	}
	m_StaAnswer4.Show ( 0, 0 ) ;
	m_StaAnswer3.Show ( 0, 0 ) ;
	m_StaAnswer2.Show ( 0, 0 ) ;
	m_StaAnswer1.Show ( 0, 0 ) ;
	m_StaQuestion.Show ( 0, 0 ) ;
	m_StaQuestionAmount.Show ( 0, 0 ) ;
	m_StaTime.Show ( 0, 0 ) ;
	m_ChkAnswer1.Show ( 0, 0 ) ;
	m_ChkAnswer2.Show ( 0, 0 ) ;
	m_ChkAnswer3.Show ( 0, 0 ) ;
	m_ChkAnswer4.Show ( 0, 0 ) ;
	m_BtnSearch.Show ( 0, 0 ) ;
	if ( m_BtnRefer.IsWindowEnabled () )
		m_BtnRefer.Show ( 0, 0 ) ;
	m_StaQuestion.Show ( 0, 0 ) ;
	if ( m_BtnClose.IsWindowEnabled () )
		m_BtnClose.Show ( 0, 0 ) ;
	if ( m_BtnMini.IsWindowEnabled () )
		m_BtnMini.Show ( 0, 0 ) ;
	if ( m_ImgAd.IsWindowEnabled () )
		m_ImgAd.Show ( 0, 0 ) ;
	if ( m_nMode == 3 )
		this->ShowReward ( 0 ) ;
	return true ;
}

void CDlgMindCompete::SetMode( int nMode )
{
	m_nMode = nMode ;
}

LRESULT CDlgMindCompete::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW || message == WM_ENABLE )
	{
		m_bActive = ( DWORD )wParam ;
		if ( message == WM_ENABLE && !wParam )
		{
		}
	}
	switch ( message )
	{
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMindCompete::OnMove(int x, int y)
{
	CMyDialog::OnMove(x, y);
	m_nPosY = y ;
	m_nPosX = x ;
}

void CDlgMindCompete::OnSize(UINT nType, int cx, int cy)
{
	CMyDialog::OnSize(nType, cx, cy);
	if ( m_Browser.GetSafeHwnd () && ::IsWindowVisible ( m_Browser.m_hWnd ) )
	{
		CRect rcClient ;
		::GetClientRect ( m_hWnd, rcClient ) ;
		m_Browser.MoveWindow ( rcClient.left, rcClient.top, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top, FALSE ) ;
	}
}

HBRUSH CDlgMindCompete::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}

void CDlgMindCompete::StopFlash()
{
}

void CDlgMindCompete::ShowSponsor()
{
	if ( m_nMode == 5 && m_nResultMode == 1 && m_pCurSponsor )
	{
		if ( m_pCurSponsor->strFlash.size () && _stricmp ( m_pCurSponsor->strFlash.c_str (), "null" ) )
		{
			this->PlayFlash ( m_pCurSponsor->strFlash ) ;
			return ;
		}
		if ( m_pCurSponsor->strIC.size () && _stricmp ( m_pCurSponsor->strIC.c_str (), "null" ) )
		{
			m_ImgAd.EnableWindow ( TRUE ) ;
			m_ImgAd.InsertImage ( ( char* )m_pCurSponsor->strIC.c_str (), 0, 0, false, 0xFF ) ;
		}
	}
}

void CDlgMindCompete::OnBtnClose()
{
	if ( m_nMode == 6 )
	{
		if ( !m_bGift )
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x174, 2 ) ;
		else
			::PostCmd ( ::CMD_NORMAL + 426, 1 ) ;
		return ;
	}
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x174, 0 ) ;
}

void CDlgMindCompete::OnBtnRefer()
{
	if ( g_objHero.IsDead () || g_objHero.IsGhost () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129335 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false, false ) ;
		return ;
	}
	if ( m_nAnswer == -1 )
		return ;
	m_ChkAnswer4.EnableWindow ( FALSE ) ;
	m_ChkAnswer3.EnableWindow ( FALSE ) ;
	m_ChkAnswer2.EnableWindow ( FALSE ) ;
	m_ChkAnswer1.EnableWindow ( FALSE ) ;
	if ( m_nMode != 6 )
	{
		g_objHero.QueryQuiz ()->SendAction3 ( m_nAnswer ) ;
		if ( !m_bLastQuestion && !m_bTimeOut )
			this->ShowResult ( 1 ) ;
	}
	else
		g_objHero.QueryQuiz ()->SendAction16 ( m_nAnswer ) ;
	m_nAnswer = -1 ;
	m_BtnRefer.EnableWindow ( FALSE ) ;
}

void CDlgMindCompete::OnChkAnswer1()
{
	if ( m_ChkAnswer1.GetCheckValue () == 1 )
	{
		m_ChkAnswer4.SetCheckValue ( 0 ) ;
		m_ChkAnswer3.SetCheckValue ( 0 ) ;
		m_ChkAnswer2.SetCheckValue ( 0 ) ;
		m_nAnswer = 1 ;
	}
	else
		m_ChkAnswer1.SetCheckValue ( 1 ) ;
}

void CDlgMindCompete::OnChkAnswer2()
{
	if ( m_ChkAnswer2.GetCheckValue () == 1 )
	{
		m_ChkAnswer4.SetCheckValue ( 0 ) ;
		m_ChkAnswer3.SetCheckValue ( 0 ) ;
		m_ChkAnswer1.SetCheckValue ( 0 ) ;
		m_nAnswer = 2 ;
	}
	else
		m_ChkAnswer2.SetCheckValue ( 1 ) ;
}

void CDlgMindCompete::OnChkAnswer3()
{
	if ( m_ChkAnswer3.GetCheckValue () == 1 )
	{
		m_ChkAnswer4.SetCheckValue ( 0 ) ;
		m_ChkAnswer1.SetCheckValue ( 0 ) ;
		m_ChkAnswer2.SetCheckValue ( 0 ) ;
		m_nAnswer = 3 ;
	}
	else
		m_ChkAnswer3.SetCheckValue ( 1 ) ;
}

void CDlgMindCompete::OnChkAnswer4()
{
	if ( m_ChkAnswer4.GetCheckValue () == 1 )
	{
		m_ChkAnswer1.SetCheckValue ( 0 ) ;
		m_ChkAnswer3.SetCheckValue ( 0 ) ;
		m_ChkAnswer2.SetCheckValue ( 0 ) ;
		m_nAnswer = 4 ;
	}
	else
		m_ChkAnswer4.SetCheckValue ( 1 ) ;
}

void CDlgMindCompete::OnBtnBooth()
{
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x217, 0 ) ;
}

void CDlgMindCompete::OnBtnMini()
{
	if ( this->IsMini () == 1 )
	{
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x217, 1 ) ;
		return ;
	}
	m_bShowSponsor = true ;
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x22C, 0 ) ;
}

void CDlgMindCompete::ClearResult()
{
	m_StaSelf1.SetWindowText ( "" ) ;
	m_StaName1_1.SetWindowText ( "" ) ;
	m_StaName1_2.SetWindowText ( "" ) ;
	m_StaName1_3.SetWindowText ( "" ) ;
	m_StaSelf2.SetWindowText ( "" ) ;
	m_StaName2_1.SetWindowText ( "" ) ;
	m_StaName2_2.SetWindowText ( "" ) ;
	m_StaName2_3.SetWindowText ( "" ) ;
	m_StaSelf3.SetWindowText ( "" ) ;
	m_StaName3_1.SetWindowText ( "" ) ;
	m_StaName3_2.SetWindowText ( "" ) ;
	m_StaName3_3.SetWindowText ( "" ) ;
	m_StaHistory.SetWindowText ( "" ) ;
	m_StaSelf1.EnableWindow ( FALSE ) ;
	m_StaName1_1.EnableWindow ( FALSE ) ;
	m_StaName1_2.EnableWindow ( FALSE ) ;
	m_StaName1_3.EnableWindow ( FALSE ) ;
	m_StaSelf2.EnableWindow ( FALSE ) ;
	m_StaName2_1.EnableWindow ( FALSE ) ;
	m_StaName2_2.EnableWindow ( FALSE ) ;
	m_StaName2_3.EnableWindow ( FALSE ) ;
	m_StaSelf3.EnableWindow ( FALSE ) ;
	m_StaName3_1.EnableWindow ( FALSE ) ;
	m_StaName3_2.EnableWindow ( FALSE ) ;
	m_StaName3_3.EnableWindow ( FALSE ) ;
	m_StaHistory.EnableWindow ( FALSE ) ;
	m_ImgTextBg.RemoveImage () ;
	m_ImgTextBg2.RemoveImage () ;
	m_ImgCallBoard.EnableWindow ( FALSE ) ;
}

void CDlgMindCompete::ShowResult( int nMode )
{
	this->HideAll () ;
	this->ClearResult () ;
	m_nMode = 5 ;
	m_nResultMode = nMode ;
	if ( nMode == 1 )
	{
		m_ImgTextBg.EnableWindow ( TRUE ) ;
		this->PickSponsor () ;
		QUIZ_INFO* pInfo = g_objHero.QueryQuiz ()->GetInfo ( 0, 0 ) ;
		if ( pInfo == NULL )
			return ;
		char szText[256] = { 0 } ;
		int nMinute = pInfo->nData1 / 60 ;
		int nSecond = pInfo->nData1 % 60 ;
		m_nRank = pInfo->nData2 ;
		if ( m_nRank >= 1 && m_nRank <= 50 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127380 ), pInfo->nData0, nMinute, nSecond, m_nRank ) ;
			if ( strlen ( szText ) )
				m_StaSelf1.SetWindowText ( szText ) ;
			m_ImgTextBg.InsertImage ( ( char* )GameDataSetQuery()->GetStr ( 161340 ), 0, 0, false, 0xFF ) ;
		}
		else
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127381 ), pInfo->nData0, nMinute, nSecond ) ;
			if ( strlen ( szText ) )
				m_StaSelf1.SetWindowText ( szText ) ;
			m_ImgTextBg.InsertImage ( ( char* )GameDataSetQuery()->GetStr ( 161341 ), 0, 0, false, 0xFF ) ;
		}
		m_StaSelf1.EnableWindow ( TRUE ) ;
		m_StaAnswerTip.EnableWindow ( TRUE ) ;
		m_Img1457.EnableWindow ( FALSE ) ;
		this->ShowRank ( 1 ) ;
		m_StaName1_1.EnableWindow ( TRUE ) ;
	}
	else if ( nMode == 2 )
	{
		m_ImgTextBg2.EnableWindow ( TRUE ) ;
		QUIZ_INFO* pInfo = g_objHero.QueryQuiz ()->GetInfo ( 0, 0 ) ;
		if ( pInfo == NULL )
			return ;
		char szText[256] = { 0 } ;
		int nMinute = pInfo->nData1 / 60 ;
		int nSecond = pInfo->nData1 % 60 ;
		if ( pInfo->nData2 <= 3 && pInfo->nData2 >= 1 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127382 ), pInfo->nData0, nMinute, nSecond, pInfo->nData2 ) ;
			if ( strlen ( szText ) )
				m_StaSelf2.SetWindowText ( szText ) ;
			this->ShowRank ( 2 ) ;
			m_ImgTextBg2.InsertImage ( "mind_wz1", 0, 0, false, 0xFF ) ;
			m_StaSelf2.EnableWindow ( TRUE ) ;
			m_StaName2_1.EnableWindow ( TRUE ) ;
			m_StaName2_2.EnableWindow ( TRUE ) ;
			m_StaName2_3.EnableWindow ( TRUE ) ;
		}
		else
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127383 ), pInfo->nData0, nMinute, nSecond ) ;
			if ( strlen ( szText ) )
				m_StaSelf3.SetWindowText ( szText ) ;
			this->ShowRank ( 3 ) ;
			m_ImgTextBg2.InsertImage ( "mind_wz2", 0, 0, false, 0xFF ) ;
			m_StaSelf3.EnableWindow ( TRUE ) ;
			m_StaName3_1.EnableWindow ( TRUE ) ;
			m_StaName3_2.EnableWindow ( TRUE ) ;
			m_StaName3_3.EnableWindow ( TRUE ) ;
		}
	}
	m_BtnClose.EnableWindow ( TRUE ) ;
	m_BtnMini.EnableWindow ( TRUE ) ;
}

void CDlgMindCompete::ShowResultPage()
{
	if ( m_ImgTextBg.IsWindowEnabled () )
		m_ImgTextBg.Show ( 0, 0 ) ;
	if ( m_ImgTextBg2.IsWindowEnabled () )
		m_ImgTextBg2.Show ( 0, 0 ) ;
	if ( m_StaAnswerTip.IsWindowEnabled () )
		m_StaAnswerTip.Show ( 0, 0 ) ;
	if ( m_Img1457.IsWindowEnabled () )
	{
		this->GetMaxHeight () ;
		this->GetHeight () ;
	}
	if ( m_nResultMode == 1 )
	{
		if ( m_StaSelf1.IsWindowEnabled () )
			m_StaSelf1.Show ( 0, 0 ) ;
		if ( m_StaName1_1.IsWindowEnabled () )
			m_StaName1_1.Show ( 0, 0 ) ;
		if ( m_StaName1_2.IsWindowEnabled () )
			m_StaName1_2.Show ( 0, 0 ) ;
		if ( m_StaName1_3.IsWindowEnabled () )
			m_StaName1_3.Show ( 0, 0 ) ;
		if ( m_ImgAd.IsWindowEnabled () )
			m_ImgAd.Show ( 0, 0 ) ;
	}
	else if ( m_nResultMode == 2 )
	{
		QUIZ_INFO* pInfo = g_objHero.QueryQuiz ()->GetInfo ( 0, 0 ) ;
		if ( pInfo == NULL )
			return ;
		if ( pInfo->nData2 <= 3 && pInfo->nData2 >= 1 )
		{
			if ( m_StaSelf2.IsWindowEnabled () )
				m_StaSelf2.Show ( 0, 0 ) ;
			if ( m_StaName2_1.IsWindowEnabled () )
				m_StaName2_1.Show ( 0, 0 ) ;
			if ( m_StaName2_2.IsWindowEnabled () )
				m_StaName2_2.Show ( 0, 0 ) ;
			if ( m_StaName2_3.IsWindowEnabled () )
				m_StaName2_3.Show ( 0, 0 ) ;
		}
		else
		{
			if ( m_StaSelf3.IsWindowEnabled () )
				m_StaSelf3.Show ( 0, 0 ) ;
			if ( m_StaName3_1.IsWindowEnabled () )
				m_StaName3_1.Show ( 0, 0 ) ;
			if ( m_StaName3_2.IsWindowEnabled () )
				m_StaName3_2.Show ( 0, 0 ) ;
			if ( m_StaName3_3.IsWindowEnabled () )
				m_StaName3_3.Show ( 0, 0 ) ;
		}
	}
	if ( m_BtnClose.IsWindowEnabled () )
		m_BtnClose.Show ( 0, 0 ) ;
	if ( m_BtnMini.IsWindowEnabled () )
		m_BtnMini.Show ( 0, 0 ) ;
	this->ShowReward ( m_nResultMode ) ;
}

void CDlgMindCompete::ShowRank( int nMode )
{
	if ( nMode < 1 || nMode > 3 )
		return ;
	char szText[256] = { 0 } ;
	for ( int i = 1; i <= MINDCOMPETE_RANK_AMOUNT; i++ )
	{
		QUIZ_INFO* pInfo = g_objHero.QueryQuiz ()->GetInfo ( 1, i ) ;
		if ( pInfo == NULL || i != pInfo->nData2 )
			return ;
		char szName[16] = "" ;
		strcpy ( szName, pInfo->strName.c_str () ) ;
		switch ( nMode )
		{
		case 1:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127384 ), szName, pInfo->nData0, pInfo->nData1 / 60, pInfo->nData1 % 60 ) ;
			m_pStaRank[0][i - 1]->SetWindowText ( szText ) ;
			return ;
		case 2:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127385 ), szName, pInfo->nData0, pInfo->nData1 / 60, pInfo->nData1 % 60 ) ;
			m_pStaRank[1][i - 1]->SetWindowText ( szText ) ;
			break ;
		case 3:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127385 ), szName, pInfo->nData0, pInfo->nData1 / 60, pInfo->nData1 % 60 ) ;
			m_pStaRank[2][i - 1]->SetWindowText ( szText ) ;
			break ;
		}
	}
}

void CDlgMindCompete::ShowGift( int nType )
{
	if ( m_bGift )
		return ;
	switch ( nType )
	{
	case 1:
		m_StaHistory.SetWindowText ( GameDataSetQuery()->GetStr ( 127365 ) ) ;
		m_StaHistory.EnableWindow ( TRUE ) ;
		m_bGift = false ;
		break ;
	case 2:
		m_StaHistory.SetWindowText ( GameDataSetQuery()->GetStr ( 127370 ) ) ;
		m_StaHistory.EnableWindow ( TRUE ) ;
		m_bGift = true ;
		break ;
	case 3:
		m_StaHistory.SetWindowText ( GameDataSetQuery()->GetStr ( 127366 ) ) ;
		m_StaHistory.EnableWindow ( TRUE ) ;
		break ;
	case 4:
		m_StaHistory.SetWindowText ( GameDataSetQuery()->GetStr ( 127367 ) ) ;
		m_StaHistory.EnableWindow ( TRUE ) ;
		m_bGift = true ;
		break ;
	case 5:
		m_StaHistory.SetWindowText ( GameDataSetQuery()->GetStr ( 127368 ) ) ;
		m_StaHistory.EnableWindow ( TRUE ) ;
		m_bGift = true ;
		m_ChkAnswer4.EnableWindow ( FALSE ) ;
		m_ChkAnswer3.EnableWindow ( FALSE ) ;
		m_ChkAnswer2.EnableWindow ( FALSE ) ;
		m_ChkAnswer1.EnableWindow ( FALSE ) ;
		m_BtnRefer.EnableWindow ( FALSE ) ;
		break ;
	}
	m_Img1457.EnableWindow ( TRUE ) ;
}

void CDlgMindCompete::OnBtnSearch()
{
	CString strUrl ;
	char szQuestion[512] = "" ;
	SECRET_TEXT* pSecret = m_pSecret ;
	for ( int j = 0; j < 512; j++ )
	{
		if ( ( UINT )j >= pSecret->uSecondLen )
			break ;
		szQuestion[j] = pSecret->GetFirstChar ( j ) ;
	}
	if ( szQuestion[0] )
	{
		if ( strcmp ( GameDataSetQuery ()->GetVersionInfo (), "English" ) == 0 )
		{
			CString strText ( szQuestion ) ;
			strText.Replace ( "~", "%20" ) ;
			memset ( szQuestion, 0, sizeof ( szQuestion ) ) ;
			CopyText ( szQuestion, strText, strText.GetLength () + 1 ) ;
		}
		strUrl.Format ( "%s%s", m_strSearchUrl.c_str (), szQuestion ) ;
		CShellExecuteThread objThread ;
		objThread.Execute ( NULL, NULL, strUrl, NULL, NULL, SW_SHOW ) ;
		FeatureHubQuery ()->ReportSearch ( ::GetPrivateProfileInt ( "QuizSearch", "Type", 1, "ini/GameSetup.Ini" ) ) ;
	}
}

void CDlgMindCompete::PickSponsor()
{
	QUIZ_MODE* pMode = g_objHero.QueryQuiz ()->GetMode () ;
	if ( pMode && pMode->dwDuration && ( int )( pMode->dwBegin + pMode->dwDuration - ::TimeGet () ) < 6000 )
		return ;
	m_pCurSponsor = NULL ;
	if ( m_pSponsorAlone )
		m_pCurSponsor = m_pSponsorAlone ;
	else if ( m_setSponsor.size () )
	{
		std::random_shuffle ( m_setSponsor.begin (), m_setSponsor.end () ) ;
		m_pCurSponsor = m_setSponsor.front () ;
		m_setSponsor.pop_front () ;
	}
	else if ( m_setSponsorDefault.size () )
	{
		std::random_shuffle ( m_setSponsorDefault.begin (), m_setSponsorDefault.end () ) ;
		m_pCurSponsor = m_setSponsorDefault.front () ;
	}
	if ( m_pCurSponsor == NULL )
		return ;
	if ( m_pCurSponsor->strFlash.size () && _stricmp ( m_pCurSponsor->strFlash.c_str (), "null" ) )
	{
		this->PlayFlash ( m_pCurSponsor->strFlash ) ;
		return ;
	}
	if ( m_pCurSponsor->strIC.size () && _stricmp ( m_pCurSponsor->strIC.c_str (), "null" ) )
	{
		m_ImgAd.EnableWindow ( TRUE ) ;
		m_ImgAd.InsertImage ( ( char* )m_pCurSponsor->strIC.c_str (), 0, 0, false, 0xFF ) ;
	}
}

void CDlgMindCompete::PlayFlash( std::string strFile )
{
	if ( strFile.size () > 0 )
	{
		char szDir[260] = "" ;
		::GetCurrentDirectory ( 260, szDir ) ;
		char szFile[260] = { 0 } ;
		sprintf ( szFile, "%s%s", szDir, strFile.c_str () ) ;
		CRect rcAd ;
		::GetWindowRect ( m_ImgAd.m_hWnd, rcAd ) ;
	}
}

void CDlgMindCompete::GetSponsorRect( LPRECT lpHostRect, LPRECT lpAdRect )
{
	::GetWindowRect ( m_ImgAd.m_hWnd, lpAdRect ) ;
}

void CDlgMindCompete::ShowReward( int nMode )
{
	DWORD dwRight = g_objHero.QueryQuiz ()->GetData188 () ;
	DWORD dwWrong = g_objHero.QueryQuiz ()->GetData18C () ;
	int nExp ;
	if ( g_objHero.GetLev () < 120 )
		nExp = ( dwWrong + dwRight * 2 ) * 20 ;
	else
		nExp = ( dwWrong + dwRight * 2 ) * 40 ;
	float fExp = ( float )nExp * MINDCOMPETE_EXP_RATE + MINDCOMPETE_EXP_BASE ;
	int nTextX = 0, nTextY = 0, nImgX = 0, nImgY = 0 ;
	int nPlace, nFormat, nFont, nFontSize ;
	switch ( nMode )
	{
	case 0:	nPlace = 127723 ; nFormat = 127722 ; nFont = 50000 ; nFontSize = 16 ; break ;
	case 1:	nPlace = 127724 ; nFormat = 127720 ; nFont = 10049 ; nFontSize = 14 ; break ;
	case 2:	nPlace = 127725 ; nFormat = 127721 ; nFont = 10049 ; nFontSize = 14 ; break ;
	default:
		return ;
	}
	if ( sscanf ( GameDataSetQuery()->GetStr ( nPlace ), "%d %d %d %d", &nTextX, &nTextY, &nImgX, &nImgY ) != 4 )
		return ;
	m_ImgExpBall.MoveImage ( nImgX, nImgY, 30, 30, TRUE ) ;
	if ( m_ImgExpBall.IsWindowEnabled () )
		m_ImgExpBall.Show ( 0, 0 ) ;
	char szText[256] = { 0 } ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( nFormat ), ( double )fExp ) ;
	ShowColorText ( nTextX, nTextY, szText, GameDataSetQuery()->GetStr ( nFont ), nFontSize, 0 ) ;
}
