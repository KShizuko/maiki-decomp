#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyMaps2.h"

#include "Hero.h"
#include "RecordMap.h"
#include "3DGameMap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyMaps2::CDlgFamilyMaps2(CWnd* pParent )
	: CMyDialog(CDlgFamilyMaps2::IDD, pParent)
{
	m_pChkTab[0] = &m_ChkCircs ;
	m_pChkTab[1] = &m_ChkLucre ;
	m_pChkTab[2] = &m_ChkOccupy ;
}


void CDlgFamilyMaps2::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2548, m_StaState10);
	DDX_Control(pDX, 2547, m_StaState9);
	DDX_Control(pDX, 2546, m_StaState8);
	DDX_Control(pDX, 2545, m_StaState7);
	DDX_Control(pDX, 2544, m_StaState6);
	DDX_Control(pDX, 2543, m_StaState5);
	DDX_Control(pDX, 2542, m_StaState4);
	DDX_Control(pDX, 2541, m_StaState3);
	DDX_Control(pDX, 2540, m_StaState2);
	DDX_Control(pDX, 2539, m_StaState1);
	DDX_Control(pDX, 2537, m_StaState0);
	DDX_Control(pDX, 2558, m_BtnEnter10);
	DDX_Control(pDX, 2557, m_BtnEnter9);
	DDX_Control(pDX, 2556, m_BtnEnter8);
	DDX_Control(pDX, 2555, m_BtnEnter7);
	DDX_Control(pDX, 2554, m_BtnEnter6);
	DDX_Control(pDX, 2553, m_BtnEnter5);
	DDX_Control(pDX, 2552, m_BtnEnter4);
	DDX_Control(pDX, 2551, m_BtnEnter3);
	DDX_Control(pDX, 2550, m_BtnEnter2);
	DDX_Control(pDX, 2549, m_BtnEnter1);
	DDX_Control(pDX, 2538, m_BtnEnter0);
	DDX_Control(pDX, 2536, m_BtnHortation);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2514, m_Sta2514);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2527, m_Sta2527);
	DDX_Control(pDX, 2526, m_Sta2526);
	DDX_Control(pDX, 2525, m_Sta2525);
	DDX_Control(pDX, 2524, m_Sta2524);
	DDX_Control(pDX, 2523, m_Sta2523);
	DDX_Control(pDX, 2522, m_Sta2522);
	DDX_Control(pDX, 2521, m_Sta2521);
	DDX_Control(pDX, 2520, m_Sta2520);
	DDX_Control(pDX, 2519, m_Sta2519);
	DDX_Control(pDX, 2518, m_Sta2518);
	DDX_Control(pDX, 2517, m_Sta2517);
	DDX_Control(pDX, 2516, m_Sta2516);
	DDX_Control(pDX, 2533, m_Sta2533);
	DDX_Control(pDX, 2532, m_Sta2532);
	DDX_Control(pDX, 2531, m_Sta2531);
	DDX_Control(pDX, 2530, m_Sta2530);
	DDX_Control(pDX, 2529, m_Sta2529);
	DDX_Control(pDX, 2528, m_Sta2528);
	DDX_Control(pDX, 2507, m_Sta2507);
	DDX_Control(pDX, 2515, m_Sta2515);
	DDX_Control(pDX, 2509, m_Sta2509);
	DDX_Control(pDX, 2508, m_Sta2508);
	DDX_Control(pDX, 2506, m_Sta2506);
	DDX_Control(pDX, 2505, m_Sta2505);
	DDX_Control(pDX, 2504, m_Sta2504);
	DDX_Control(pDX, 2503, m_Sta2503);
	DDX_Control(pDX, 2502, m_Sta2502);
	DDX_Control(pDX, 2501, m_Sta2501);
	DDX_Control(pDX, 2499, m_Sta2499);
	DDX_Control(pDX, 2513, m_Sta2513);
	DDX_Control(pDX, 2512, m_Sta2512);
	DDX_Control(pDX, 2511, m_Sta2511);
	DDX_Control(pDX, 2510, m_Sta2510);
	DDX_Control(pDX, 2498, m_Sta2498);
	DDX_Control(pDX, 2535, m_ChkOccupy);
	DDX_Control(pDX, 2534, m_ChkLucre);
	DDX_Control(pDX, 2500, m_ChkCircs);
	DDX_Control(pDX, 1477, m_BtnPageUp);
}


BEGIN_MESSAGE_MAP(CDlgFamilyMaps2, CMyDialog)
	ON_BN_CLICKED(1477, OnBtnPageUp)
	ON_BN_CLICKED(2500, OnChkCircs)
	ON_BN_CLICKED(2534, OnChkLucre)
	ON_BN_CLICKED(2535, OnChkOccupy)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

void CDlgFamilyMaps2::OnBtnPageUp()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1C0, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgFamilyMaps2::OnChkCircs()
{
	this->SetTab ( 0 ) ;
}

void CDlgFamilyMaps2::OnChkLucre()
{
	this->SetTab ( 1 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BD, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgFamilyMaps2::OnChkOccupy()
{
	this->SetTab ( 2 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BE, 0 ) ;
}

BOOL CDlgFamilyMaps2::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160428 ) ) ;
	m_Sta2498.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2498.SetFontType ( 2 ) ;
	m_Sta2515.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2515.SetFontType ( 2 ) ;
	m_ChkCircs.Init ( rect.left, rect.top, "Fam-OccupyCircs", 2, "NULL" ) ;
	m_ChkLucre.Init ( rect.left, rect.top, "Fam-OccupyLucre", 2, "NULL" ) ;
	m_ChkOccupy.Init ( rect.left, rect.top, "Fam-Occupy", 2, "NULL" ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageU", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHortation.Init ( rect.left, rect.top, "Fam-SeriesHortation", 0, 0, "NULL", 0 ) ;
	m_pStaMap4[0][0] = &m_Sta2499 ;	m_pStaMap4[0][1] = &m_Sta2501 ;	m_pStaMap4[0][2] = &m_Sta2502 ;	m_pStaMap4[0][3] = &m_Sta2503 ;	m_pStaMap4[0][4] = &m_Sta2504 ;
	m_pStaMap4[1][0] = &m_Sta2505 ;	m_pStaMap4[1][1] = &m_Sta2506 ;	m_pStaMap4[1][2] = &m_Sta2507 ;	m_pStaMap4[1][3] = &m_Sta2508 ;	m_pStaMap4[1][4] = &m_Sta2509 ;
	m_pStaMap4[2][0] = &m_Sta2510 ;	m_pStaMap4[2][1] = &m_Sta2511 ;	m_pStaMap4[2][2] = &m_Sta2512 ;	m_pStaMap4[2][3] = &m_Sta2513 ;	m_pStaMap4[2][4] = &m_Sta2514 ;
	m_pStaMap5[0][0] = &m_Sta2516 ;	m_pStaMap5[0][1] = &m_Sta2517 ;	m_pStaMap5[0][2] = &m_Sta2518 ;	m_pStaMap5[0][3] = &m_Sta2519 ;	m_pStaMap5[0][4] = &m_Sta2520 ;	m_pStaMap5[0][5] = &m_Sta2521 ;
	m_pStaMap5[1][0] = &m_Sta2522 ;	m_pStaMap5[1][1] = &m_Sta2523 ;	m_pStaMap5[1][2] = &m_Sta2524 ;	m_pStaMap5[1][3] = &m_Sta2525 ;	m_pStaMap5[1][4] = &m_Sta2526 ;	m_pStaMap5[1][5] = &m_Sta2527 ;
	m_pStaMap5[2][0] = &m_Sta2528 ;	m_pStaMap5[2][1] = &m_Sta2529 ;	m_pStaMap5[2][2] = &m_Sta2530 ;	m_pStaMap5[2][3] = &m_Sta2531 ;	m_pStaMap5[2][4] = &m_Sta2532 ;	m_pStaMap5[2][5] = &m_Sta2533 ;
	m_pStaState[0] = &m_StaState0 ;	m_pStaState[1] = &m_StaState1 ;	m_pStaState[2] = &m_StaState2 ;	m_pStaState[3] = &m_StaState3 ;
	m_pStaState[4] = &m_StaState4 ;	m_pStaState[5] = &m_StaState5 ;	m_pStaState[6] = &m_StaState6 ;	m_pStaState[7] = &m_StaState7 ;
	m_pStaState[8] = &m_StaState8 ;	m_pStaState[9] = &m_StaState9 ;	m_pStaState[10] = &m_StaState10 ;
	m_pBtnEnter[0] = &m_BtnEnter0 ;	m_pBtnEnter[1] = &m_BtnEnter1 ;	m_pBtnEnter[2] = &m_BtnEnter2 ;	m_pBtnEnter[3] = &m_BtnEnter3 ;
	m_pBtnEnter[4] = &m_BtnEnter4 ;	m_pBtnEnter[5] = &m_BtnEnter5 ;	m_pBtnEnter[6] = &m_BtnEnter6 ;	m_pBtnEnter[7] = &m_BtnEnter7 ;
	m_pBtnEnter[8] = &m_BtnEnter8 ;	m_pBtnEnter[9] = &m_BtnEnter9 ;	m_pBtnEnter[10] = &m_BtnEnter10 ;
	int i ;
	for ( i = 0 ; i < 5 ; i++ )
	{
		m_pStaMap4[0][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap4[0][i]->SetFontName ( 1 ) ;
		m_pStaMap4[1][i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaMap4[1][i]->SetFontName ( 1 ) ;
		m_pStaMap4[1][i]->SetStaticPosType ( 0 ) ;
		m_pStaMap4[2][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap4[2][i]->SetFontName ( 1 ) ;
	}
	for ( i = 0 ; i < 6 ; i++ )
	{
		m_pStaMap5[0][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap5[0][i]->SetFontName ( 1 ) ;
		m_pStaMap5[1][i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaMap5[1][i]->SetFontName ( 1 ) ;
		m_pStaMap5[1][i]->SetStaticPosType ( 0 ) ;
		m_pStaMap5[2][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap5[2][i]->SetFontName ( 1 ) ;
	}
	for ( i = 0 ; i < 11 ; i++ )
	{
		m_pStaState[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaState[i]->SetFontColor ( 0xFF0000 ) ;
		m_pStaState[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127271 ) ) ;
		m_pBtnEnter[i]->Init ( rect.left, rect.top, "Fam-jrzc", 0, 0, "NULL", 0 ) ;
	}
	this->Reset () ;
	m_strBg = "SyndicateBG" ;
	return TRUE;
}

LRESULT CDlgFamilyMaps2::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgFamilyMaps2::Show()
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
	for ( i = 0 ; i < 5 ; i++ )
	{
		m_pStaMap4[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap4[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap4[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 6 ; i++ )
	{
		m_pStaMap5[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap5[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap5[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 11 ; i++ )
	{
		if ( m_pBtnEnter[i]->IsWindowEnabled () )
			m_pBtnEnter[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaState[i]->IsWindowEnabled () )
			m_pStaState[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_Sta2498.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2515.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkCircs.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkLucre.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkOccupy.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHortation.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgFamilyMaps2::Reset()
{
	if ( !m_bCreated )
		return ;
	int i ;
	for ( i = 0 ; i < 5 ; i++ )
	{
		m_pStaMap4[0][i]->SetWindowText ( "" ) ;
		m_pStaMap4[1][i]->SetWindowText ( "" ) ;
		m_pStaMap4[2][i]->SetWindowText ( "" ) ;
	}
	for ( i = 0 ; i < 6 ; i++ )
	{
		m_pStaMap5[0][i]->SetWindowText ( "" ) ;
		m_pStaMap5[1][i]->SetWindowText ( "" ) ;
		m_pStaMap5[2][i]->SetWindowText ( "" ) ;
	}
	for ( i = 0 ; i < 11 ; i++ )
	{
		m_pStaState[i]->EnableWindow ( false ) ;
		m_pBtnEnter[i]->EnableWindow ( false ) ;
	}
	m_Sta2498.SetWindowText ( "" ) ;
	m_Sta2515.SetWindowText ( "" ) ;
}

void CDlgFamilyMaps2::Refresh()
{
	this->Reset () ;
	this->SetTab ( 0 ) ;
	IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
	if ( pEntryMap == NULL )
		return ;
	int i ;
	m_Sta2498.SetWindowText ( GameDataSetQuery()->GetStr ( 160432 ) ) ;
	VEC_ENTRYMAPINFO* pSet = pEntryMap->GetEntrySet ( 4 ) ;
	if ( pSet != NULL )
	{
		for ( i = 0 ; ( UINT ) i < pSet->size () && i < 5 ; i++ )
		{
			GameMapFileInfo* pMap = GetGameMapFile ( ( *pSet )[i].dwData0 ) ;
			if ( pMap != NULL )
				m_pStaMap4[0][i]->SetWindowText ( pMap->strName.c_str () ) ;
			m_pStaMap4[1][i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160435 ) ) ;
			m_pStaMap4[2][i]->SetWindowText ( ( *pSet )[i].szName4 ) ;
			if ( ( *pSet )[i].nData18 )
			{
				m_pStaState[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 161543 ) ) ;
				m_pStaState[i]->SetFontColor ( 0xFF00 ) ;
				m_pStaState[i]->EnableWindow ( true ) ;
			}
			else if ( ( *pSet )[i].nData14 )
			{
				if ( g_objHero.QueryEntryMap ()->GetData14 () )
					m_pBtnEnter[i]->EnableWindow ( true ) ;
				else
				{
					m_pStaState[i]->EnableWindow ( true ) ;
					m_pStaState[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127271 ) ) ;
					m_pStaState[i]->SetFontColor ( 0xFF0000 ) ;
				}
			}
		}
	}
	m_Sta2515.SetWindowText ( GameDataSetQuery()->GetStr ( 160433 ) ) ;
	pSet = pEntryMap->GetEntrySet ( 5 ) ;
	if ( pSet == NULL )
		return ;
	for ( i = 0 ; ( UINT ) i < pSet->size () && i < 6 ; i++ )
	{
		GameMapFileInfo* pMap = GetGameMapFile ( ( *pSet )[i].dwData0 ) ;
		if ( pMap != NULL )
			m_pStaMap5[0][i]->SetWindowText ( pMap->strName.c_str () ) ;
		m_pStaMap5[1][i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160435 ) ) ;
		m_pStaMap5[2][i]->SetWindowText ( ( *pSet )[i].szName4 ) ;
		if ( ( *pSet )[i].nData18 )
		{
			m_pStaState[5 + i]->SetWindowText ( GameDataSetQuery()->GetStr ( 161543 ) ) ;
			m_pStaState[5 + i]->SetFontColor ( 0xFF00 ) ;
			m_pStaState[5 + i]->EnableWindow ( true ) ;
		}
		else if ( ( *pSet )[i].nData14 )
		{
			if ( g_objHero.QueryEntryMap ()->GetData14 () )
				m_pBtnEnter[5 + i]->EnableWindow ( true ) ;
			else
			{
				m_pStaState[5 + i]->EnableWindow ( true ) ;
				m_pStaState[5 + i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127271 ) ) ;
				m_pStaState[5 + i]->SetFontColor ( 0xFF0000 ) ;
			}
		}
	}
}

void CDlgFamilyMaps2::SetTab ( int nTab )
{
	if ( nTab < 0 || nTab >= 3 )
		return ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_pChkTab[i]->SetCheckValue ( 0 ) ;
	m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgFamilyMaps2::OnBtnHelp()
{
}

void CDlgFamilyMaps2::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

BOOL CDlgFamilyMaps2::PreTranslateMessage(MSG* pMsg)
{
	if ( m_bShow && pMsg->message == WM_LBUTTONDOWN )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0 ; i < 11 ; i++ )
		{
			RECT rect ;
			::GetWindowRect ( m_pBtnEnter[i]->m_hWnd, &rect ) ;
			if ( !::PtInRect ( &rect, pt ) )
				continue ;
			if ( !m_pBtnEnter[i]->IsWindowEnabled () )
				break ;
			OBJID idMap ;
			if ( i >= 5 )
			{
				VEC_ENTRYMAPINFO* pSet = g_objHero.QueryEntryMap ()->GetEntrySet ( 5 ) ;
				if ( pSet == NULL )
					break ;
				idMap = ( *pSet )[i - 5].dwData0 ;
			}
			else
			{
				VEC_ENTRYMAPINFO* pSet = g_objHero.QueryEntryMap ()->GetEntrySet ( 4 ) ;
				if ( pSet == NULL )
					break ;
				idMap = ( *pSet )[i].dwData0 ;
			}
			if ( idMap == 0 )
				break ;
			g_objHero.SetData1440 ( idMap ) ;
			g_objHero.Send2051Action24 () ;
			this->EnableWindow ( false ) ;
			return true ;
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}
