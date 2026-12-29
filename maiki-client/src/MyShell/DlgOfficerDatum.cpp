#include "stdafx.h"
#include "myshell.h"
#include "DlgOfficerDatum.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "SynPrompt.h"
#include "SynTotem.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgOfficerDatum::CDlgOfficerDatum(CWnd* pParent )
	: CMyDialog(CDlgOfficerDatum::IDD, pParent)
{
	m_pStaName[0] = &m_StaName1 ;	m_pStaName[1] = &m_StaName2 ;	m_pStaName[2] = &m_StaName3 ;	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;	m_pStaName[5] = &m_StaName6 ;	m_pStaName[6] = &m_StaName7 ;	m_pStaName[7] = &m_StaName8 ;
	m_pStaName[8] = &m_StaName9 ;	m_pStaName[9] = &m_StaName10 ;
	m_pStaNum[0] = &m_StaNum1 ;		m_pStaNum[1] = &m_StaNum2 ;		m_pStaNum[2] = &m_StaNum3 ;		m_pStaNum[3] = &m_StaNum4 ;
	m_pStaNum[4] = &m_StaNum5 ;		m_pStaNum[5] = &m_StaNum6 ;		m_pStaNum[6] = &m_StaNum7 ;		m_pStaNum[7] = &m_StaNum8 ;
	m_pStaNum[8] = &m_StaNum9 ;		m_pStaNum[9] = &m_StaNum10 ;
	m_pStaShare[0] = &m_StaShare1 ;	m_pStaShare[1] = &m_StaShare2 ;	m_pStaShare[2] = &m_StaShare3 ;	m_pStaShare[3] = &m_StaShare4 ;
	m_pStaShare[4] = &m_StaShare5 ;	m_pStaShare[5] = &m_StaShare6 ;	m_pStaShare[6] = &m_StaShare7 ;	m_pStaShare[7] = &m_StaShare8 ;
	m_pStaShare[8] = &m_StaShare9 ;	m_pStaShare[9] = &m_StaShare10 ;
	m_pBtnReach[0] = &m_BtnReach1 ;	m_pBtnReach[1] = &m_BtnReach2 ;	m_pBtnReach[2] = &m_BtnReach3 ;	m_pBtnReach[3] = &m_BtnReach4 ;
	m_pBtnReach[4] = &m_BtnReach5 ;	m_pBtnReach[5] = &m_BtnReach6 ;	m_pBtnReach[6] = &m_BtnReach7 ;	m_pBtnReach[7] = &m_BtnReach8 ;
	m_pBtnReach[8] = &m_BtnReach9 ;	m_pBtnReach[9] = &m_BtnReach10 ;
	m_pBtnVacant[0] = &m_BtnVacant1 ;	m_pBtnVacant[1] = &m_BtnVacant2 ;	m_pBtnVacant[2] = &m_BtnVacant3 ;	m_pBtnVacant[3] = &m_BtnVacant4 ;
	m_pBtnVacant[4] = &m_BtnVacant5 ;	m_pBtnVacant[5] = &m_BtnVacant6 ;	m_pBtnVacant[6] = &m_BtnVacant7 ;	m_pBtnVacant[7] = &m_BtnVacant8 ;
	m_pBtnVacant[8] = &m_BtnVacant9 ;	m_pBtnVacant[9] = &m_BtnVacant10 ;
	m_pBtnRequest[0] = &m_BtnRequest1 ;	m_pBtnRequest[1] = &m_BtnRequest2 ;	m_pBtnRequest[2] = &m_BtnRequest3 ;	m_pBtnRequest[3] = &m_BtnRequest4 ;
	m_pBtnRequest[4] = &m_BtnRequest5 ;	m_pBtnRequest[5] = &m_BtnRequest6 ;	m_pBtnRequest[6] = &m_BtnRequest7 ;	m_pBtnRequest[7] = &m_BtnRequest8 ;
	m_pBtnRequest[8] = &m_BtnRequest9 ;	m_pBtnRequest[9] = &m_BtnRequest10 ;
}


void CDlgOfficerDatum::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2578, m_StaInfo);
	DDX_Control(pDX, 2577, m_StaLevelTip);
	DDX_Control(pDX, 2511, m_StaHeadShare);
	DDX_Control(pDX, 2509, m_StaHeadName);
	DDX_Control(pDX, 2562, m_StaName9);
	DDX_Control(pDX, 2556, m_StaName8);
	DDX_Control(pDX, 2550, m_StaName7);
	DDX_Control(pDX, 2544, m_StaName6);
	DDX_Control(pDX, 2538, m_StaName5);
	DDX_Control(pDX, 2532, m_StaName4);
	DDX_Control(pDX, 2526, m_StaName3);
	DDX_Control(pDX, 2520, m_StaName2);
	DDX_Control(pDX, 2568, m_StaName10);
	DDX_Control(pDX, 2513, m_StaName1);
	DDX_Control(pDX, 2564, m_StaShare9);
	DDX_Control(pDX, 2558, m_StaShare8);
	DDX_Control(pDX, 2552, m_StaShare7);
	DDX_Control(pDX, 2546, m_StaShare6);
	DDX_Control(pDX, 2540, m_StaShare5);
	DDX_Control(pDX, 2534, m_StaShare4);
	DDX_Control(pDX, 2528, m_StaShare3);
	DDX_Control(pDX, 2522, m_StaShare2);
	DDX_Control(pDX, 2570, m_StaShare10);
	DDX_Control(pDX, 2517, m_StaShare1);
	DDX_Control(pDX, 2512, m_StaHeadNote);
	DDX_Control(pDX, 2510, m_StaHeadNum);
	DDX_Control(pDX, 2563, m_StaNum9);
	DDX_Control(pDX, 2557, m_StaNum8);
	DDX_Control(pDX, 2551, m_StaNum7);
	DDX_Control(pDX, 2545, m_StaNum6);
	DDX_Control(pDX, 2539, m_StaNum5);
	DDX_Control(pDX, 2533, m_StaNum4);
	DDX_Control(pDX, 2527, m_StaNum3);
	DDX_Control(pDX, 2521, m_StaNum2);
	DDX_Control(pDX, 2569, m_StaNum10);
	DDX_Control(pDX, 2514, m_StaNum1);
	DDX_Control(pDX, 2565, m_BtnReach9);
	DDX_Control(pDX, 2559, m_BtnReach8);
	DDX_Control(pDX, 2553, m_BtnReach7);
	DDX_Control(pDX, 2547, m_BtnReach6);
	DDX_Control(pDX, 2541, m_BtnReach5);
	DDX_Control(pDX, 2535, m_BtnReach4);
	DDX_Control(pDX, 2529, m_BtnReach3);
	DDX_Control(pDX, 2523, m_BtnReach2);
	DDX_Control(pDX, 2571, m_BtnReach10);
	DDX_Control(pDX, 2515, m_BtnReach1);
	DDX_Control(pDX, 2575, m_BtnMoreInfo);
	DDX_Control(pDX, 2567, m_BtnRequest9);
	DDX_Control(pDX, 2561, m_BtnRequest8);
	DDX_Control(pDX, 2555, m_BtnRequest7);
	DDX_Control(pDX, 2549, m_BtnRequest6);
	DDX_Control(pDX, 2543, m_BtnRequest5);
	DDX_Control(pDX, 2537, m_BtnRequest4);
	DDX_Control(pDX, 2531, m_BtnRequest3);
	DDX_Control(pDX, 2525, m_BtnRequest2);
	DDX_Control(pDX, 2573, m_BtnRequest10);
	DDX_Control(pDX, 2519, m_BtnRequest1);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2566, m_BtnVacant9);
	DDX_Control(pDX, 2560, m_BtnVacant8);
	DDX_Control(pDX, 2554, m_BtnVacant7);
	DDX_Control(pDX, 2548, m_BtnVacant6);
	DDX_Control(pDX, 2542, m_BtnVacant5);
	DDX_Control(pDX, 2536, m_BtnVacant4);
	DDX_Control(pDX, 2530, m_BtnVacant3);
	DDX_Control(pDX, 2524, m_BtnVacant2);
	DDX_Control(pDX, 2572, m_BtnVacant10);
	DDX_Control(pDX, 2518, m_BtnVacant1);
}


BEGIN_MESSAGE_MAP(CDlgOfficerDatum, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2575, OnBtnMoreInfo)
END_MESSAGE_MAP()

LRESULT CDlgOfficerDatum::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgOfficerDatum::Show()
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
	int i ;
	for ( i = 0; i < 10; i++ )
	{
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaNum[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaShare[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnReach[i]->IsWindowEnabled () )
			m_pBtnReach[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnVacant[i]->IsWindowEnabled () )
			m_pBtnVacant[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnRequest[i]->IsWindowEnabled () )
			m_pBtnRequest[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_StaHeadName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHeadNum.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHeadShare.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHeadNote.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnMoreInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevelTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rect ;
	for ( i = 0; i < 10; i++ )
	{
		if ( m_pBtnReach[i]->IsWindowEnabled () && m_pBtnReach[i]->IsMouseFocus () && m_strReachTip[i] != "" )
		{
			::GetWindowRect ( m_pBtnReach[i]->m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( m_strReachTip[i].c_str (), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
		}
		if ( m_pBtnVacant[i]->IsWindowEnabled () && m_pBtnVacant[i]->IsMouseFocus () && m_strVacantTip[i] != "" )
		{
			::GetWindowRect ( m_pBtnVacant[i]->m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( m_strVacantTip[i].c_str (), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
		}
		if ( m_pBtnRequest[i]->IsWindowEnabled () && m_pBtnRequest[i]->IsMouseFocus () && m_strRequestTip[i] != "" )
		{
			::GetWindowRect ( m_pBtnRequest[i]->m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( m_strRequestTip[i].c_str (), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
		}
	}
	return true ;
}

BOOL CDlgOfficerDatum::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnMoreInfo.Init ( rect.left, rect.top, "SynMoreInfo", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "SynShowClose", 0, 0, "NULL", 0 ) ;

	m_StaHeadName.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaHeadName.SetWindowText ( GameDataSetQuery()->GetStr ( 160563 ) ) ;
	m_StaHeadName.SetFontColor ( 0 ) ;
	m_StaHeadName.SetFontSize ( 7, 14 ) ;
	m_StaHeadName.SetFontName ( 1 ) ;
	m_StaHeadName.SetStaticPosType ( 0 ) ;

	m_StaHeadNum.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaHeadNum.SetFontSize ( 7, 14 ) ;
	m_StaHeadNum.SetFontColor ( 0 ) ;
	m_StaHeadNum.SetFontName ( 1 ) ;
	m_StaHeadNum.SetStaticPosType ( 0 ) ;
	std::string strText ( GameDataSetQuery()->GetStr ( 160564 ) ) ;
	CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
	m_StaHeadNum.SetWindowText ( strText.c_str () ) ;

	m_StaHeadShare.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaHeadShare.SetFontSize ( 7, 14 ) ;
	m_StaHeadShare.SetFontColor ( 0 ) ;
	m_StaHeadShare.SetFontName ( 1 ) ;
	m_StaHeadShare.SetStaticPosType ( 0 ) ;
	strText = GameDataSetQuery()->GetStr ( 160565 ) ;
	CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
	m_StaHeadShare.SetWindowText ( strText.c_str () ) ;

	m_StaHeadNote.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaHeadNote.SetFontSize ( 7, 14 ) ;
	m_StaHeadNote.SetStaticPosType ( 0 ) ;
	m_StaHeadNote.SetFontColor ( 0 ) ;
	m_StaHeadNote.SetFontName ( 1 ) ;
	m_StaHeadNote.SetWindowText ( GameDataSetQuery()->GetStr ( 160566 ) ) ;

	m_StaLevelTip.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLevelTip.SetFontColor ( 0 ) ;
	m_StaLevelTip.SetFontSize ( 7, 14 ) ;
	m_StaLevelTip.SetStaticPosType ( 0 ) ;
	m_StaLevelTip.SetFontName ( 1 ) ;

	m_StaInfo.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetStaticPosType ( 0 ) ;
	m_StaInfo.SetFontColor ( 0 ) ;
	m_StaInfo.SetFontName ( 1 ) ;

	for ( int i = 0; i < 10; i++ )
	{
		m_pStaName[i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaName[i]->SetFontSize ( 7, 14 ) ;
		m_pStaName[i]->SetStaticPosType ( 0 ) ;
		m_pStaName[i]->SetFontColor ( 0 ) ;
		m_pStaName[i]->SetFontName ( 1 ) ;
		m_pStaNum[i]->Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
		m_pStaNum[i]->SetFontSize ( 7, 14 ) ;
		m_pStaNum[i]->SetStaticPosType ( 0 ) ;
		m_pStaNum[i]->SetFontColor ( 0 ) ;
		m_pStaNum[i]->SetFontName ( 1 ) ;
		m_pStaShare[i]->Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
		m_pStaShare[i]->SetFontSize ( 7, 14 ) ;
		m_pStaShare[i]->SetStaticPosType ( 0 ) ;
		m_pStaShare[i]->SetFontColor ( 0 ) ;
		m_pStaShare[i]->SetFontName ( 1 ) ;
		m_pBtnReach[i]->Init ( rect.left, rect.top, "SynReachask", 0, 0, "NULL", 2 ) ;
		m_pBtnVacant[i]->Init ( rect.left, rect.top, "Synvacant", 0, 0, "NULL", 2 ) ;
		m_pBtnRequest[i]->Init ( rect.left, rect.top, "SynRequest", 0, 0, "NULL", 0 ) ;
	}
	CDlgOfficerDatum::ClearRows () ;
	m_strBg = "OfficerDatumBG" ;
	return TRUE;
}

void CDlgOfficerDatum::ClearRows()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < 10; i++ )
	{
		m_StaLevelTip.SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaNum[i]->SetWindowText ( NULL ) ;
		m_pStaShare[i]->SetWindowText ( NULL ) ;
		m_pBtnReach[i]->EnableWindow ( false ) ;
		m_pBtnVacant[i]->EnableWindow ( false ) ;
		m_pBtnRequest[i]->EnableWindow ( false ) ;
		m_strReachTip[i] = "" ;
		m_strVacantTip[i] = "" ;
		m_strRequestTip[i] = "" ;
	}
}

void CDlgOfficerDatum::Refresh()
{
	if ( !m_bCreated )
		return ;
	CDlgOfficerDatum::ClearRows () ;
	CSynPrompt* pPrompt = g_objHero.QuerySynPrompt () ;
	if ( pPrompt == NULL )
		return ;
	char szText[256] = "" ;
	{
		UCHAR ucSynRank = g_objHero.GetSyndicateSynRank () ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszLast = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
		char* pszFirst = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
		sprintf ( szText, pDataSet->GetStr ( 160568 ), pszFirst, ucSynRank, pszLast ) ;
		m_StaInfo.SetWindowText ( szText ) ;
	}
	if ( g_objHero.GetSyndicateSynRank () != 10 )
	{
		memset ( szText, 0, sizeof ( szText ) ) ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szText, pDataSet->GetStr ( 160567 ), CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ) ;
		m_StaLevelTip.SetWindowText ( szText ) ;
	}
	for ( int i = 0; i < pPrompt->GetInfo0CAmount (); i++ )
	{
		if ( i >= 10 )
			break ;
		SynPromptInfo0C* pInfo = pPrompt->GetInfo0C ( i ) ;
		if ( pInfo == NULL )
			continue ;
		char* pszRank = CPlayer::GetRankName ( pInfo->usKey, g_objHero.GetDataEBC () ) ;
		if ( pszRank != NULL )
			m_pStaName[i]->SetWindowText ( pszRank ) ;
		char szNum[256] = "" ;
		sprintf ( szNum, "%d/%d", pInfo->dwData04, pInfo->dwData08 ) ;
		m_pStaNum[i]->SetWindowText ( szNum ) ;
		memset ( szNum, 0, sizeof ( szNum ) ) ;
		DWORD dwPower = RoleDataQueryEx()->GetTotemPower ( pInfo->usKey ) ;
		int nData94 = g_objHero.QuerySynTotem ()->GetData94 () ;
		sprintf ( szNum, "%d", ( int )( nData94 * dwPower ) / 100 ) ;
		m_pStaShare[i]->SetWindowText ( szNum ) ;
		if ( pInfo->usKey == 890 || pInfo->usKey == 850 || pInfo->usKey == 690 || pInfo->usKey == 590 || pInfo->usKey == 490 )
		{
			m_pBtnRequest[i]->EnableWindow ( true ) ;
			memset ( szNum, 0, sizeof ( szNum ) ) ;
			if ( pInfo->usKey != 850 )
			{
				__int64 i64Value = ( int )g_objHero.GetSynAttr636C ( pInfo->usKey, 0 ) ;
				if ( i64Value != -1 )
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					sprintf ( szNum, pDataSet->GetStr ( 160570 ), pszRank, i64Value ) ;
				}
				else
				{
					strcpy ( szNum, "overflow" ) ;
				}
				m_strRequestTip[i] = szNum ;
				memset ( szNum, 0, sizeof ( szNum ) ) ;
				int nNeed = 0 ;
				if ( CDlgOfficerDatum::GetReachInfo ( g_objHero.GetSyndicateRank (), 1, pInfo->usKey, &nNeed ) )
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszName = CPlayer::GetRankName ( pInfo->usKey, g_objHero.GetDataEBC () ) ;
					sprintf ( szNum, pDataSet->GetStr ( 160574 ), nNeed, pszName ) ;
					m_strReachTip[i] = szNum ;
					m_pBtnReach[i]->EnableWindow ( true ) ;
				}
			}
			else if ( g_objHero.GetSyndicateSynRank () >= 4 )
			{
				DWORD dwAttr2 = g_objHero.GetSynAttr637C ( 2, 0 ) ;
				DWORD dwAttr3 = g_objHero.GetSynAttr637C ( 3, 0 ) ;
				DWORD dwAttr4 = g_objHero.GetSynAttr637C ( 4, 0 ) ;
				DWORD dwAttr5 = g_objHero.GetSynAttr637C ( 5, 0 ) ;
				DWORD dwAttr6 = g_objHero.GetSynAttr637C ( 6, 0 ) ;
				if ( dwAttr2 != ( DWORD )-1 )
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					sprintf ( szNum, pDataSet->GetStr ( 160571 ), pszRank, dwAttr2, dwAttr3, dwAttr4, dwAttr5, dwAttr6 ) ;
				}
				else
				{
					strcpy ( szNum, "overflow" ) ;
				}
				m_strRequestTip[i] = szNum ;
				memset ( szNum, 0, sizeof ( szNum ) ) ;
				int nType = 0 ;
				if ( CDlgOfficerDatum::GetReachInfo ( g_objHero.GetSyndicateRank (), 2, 850, &nType ) )
				{
					char szRankName[256] = "" ;
					if ( CPlayer::GetRankName ( 850, g_objHero.GetDataEBC () ) != NULL )
						strcpy ( szRankName, CPlayer::GetRankName ( 850, g_objHero.GetDataEBC () ) ) ;
					int nStrId = nType + 160460 ;
					if ( nType == 6 )
						nStrId = 161293 ;
					IGameDataSet* pDataSetType = GameDataSetQuery () ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					const char* pszType = pDataSetType->GetStr ( nStrId ) ;
					DWORD dwNeed6 = g_objHero.GetSynAttr637C ( 6, 0 ) ;
					DWORD dwNeed5 = g_objHero.GetSynAttr637C ( 5, 0 ) ;
					DWORD dwNeed4 = g_objHero.GetSynAttr637C ( 4, 0 ) ;
					DWORD dwNeed3 = g_objHero.GetSynAttr637C ( 3, 0 ) ;
					DWORD dwNeed2 = g_objHero.GetSynAttr637C ( 2, 0 ) ;
					sprintf ( szNum, pDataSet->GetStr ( 160575 ), dwNeed2, dwNeed3, dwNeed4, dwNeed5, dwNeed6, szRankName, pszType ) ;
					m_strReachTip[i] = szNum ;
					m_pBtnReach[i]->EnableWindow ( true ) ;
				}
			}
		}
		if ( pInfo->usKey == 980 || pInfo->usKey == 880 || pInfo->usKey == 840 || pInfo->usKey == 680 )
		{
			m_pBtnVacant[i]->EnableWindow ( true ) ;
			memset ( szNum, 0, sizeof ( szNum ) ) ;
			int nSpecial = g_objHero.GetSpecialRankValue ( pInfo->usKey ) ;
			if ( ( int )pInfo->dwData04 >= ( int )pInfo->dwData08 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszLegion = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
				sprintf ( szNum, pDataSet->GetStr ( 160572 ), pszLegion, pInfo->dwData08, pszRank, pszRank, nSpecial ) ;
			}
			else
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszLeader = CPlayer::GetRankName ( 1000, g_objHero.GetDataEBC () ) ;
				char* pszLegion = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
				sprintf ( szNum, pDataSet->GetStr ( 160573 ), pszLegion, pInfo->dwData08, pszRank,
					pInfo->dwData08 - pInfo->dwData04, pszLeader, nSpecial ) ;
			}
			m_strVacantTip[i] = szNum ;
		}
	}
}

BOOL CDlgOfficerDatum::GetReachInfo(USHORT usHeroRank, int nMode, USHORT usRank, int* pResult)
{
	if ( g_objHero.IsHeroSpecialRank () )
		return false ;
	if ( nMode == 1 )
	{
		__int64 i64Value = ( int )g_objHero.GetSynAttr636C ( usRank, 0 ) ;
		if ( i64Value == -1 )
			return false ;
		if ( usHeroRank >= usRank )
			return false ;
		if ( g_objHero.GetData2768Sum () <= i64Value )
			return false ;
		*pResult = ( int )i64Value ;
		return true ;
	}
	int nType[5] ;
	int nValue[5] ;
	nType[0] = 2 ;	nValue[0] = g_objHero.GetData2768 () ;
	nType[1] = 3 ;	nValue[1] = g_objHero.GetData2774 () ;
	nType[2] = 4 ;	nValue[2] = g_objHero.GetData276C () ;
	nType[3] = 5 ;	nValue[3] = g_objHero.GetData2770 () ;
	nType[4] = 6 ;	nValue[4] = g_objHero.GetProfferEmoney () ;
	for ( UINT i = 0; i < 5; i++ )
	{
		int nAttr = ( int )g_objHero.GetSynAttr637C ( nType[i], 0 ) ;
		if ( usHeroRank < 850 && nValue[i] > nAttr && nAttr != -1 )
		{
			*pResult = nType[i] ;
			return true ;
		}
	}
	return false ;
}

BOOL CDlgOfficerDatum::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgOfficerDatum::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgOfficerDatum::OnBtnMoreInfo()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1FC, 0 ) ;
}
