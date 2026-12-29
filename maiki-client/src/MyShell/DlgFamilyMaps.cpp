#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyMaps.h"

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

CDlgFamilyMaps::CDlgFamilyMaps(CWnd* pParent )
	: CMyDialog(CDlgFamilyMaps::IDD, pParent)
{
}


void CDlgFamilyMaps::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2518, m_BtnEnter8);
	DDX_Control(pDX, 2517, m_BtnEnter7);
	DDX_Control(pDX, 2516, m_BtnEnter6);
	DDX_Control(pDX, 2515, m_BtnEnter5);
	DDX_Control(pDX, 2514, m_BtnEnter4);
	DDX_Control(pDX, 2513, m_BtnEnter3);
	DDX_Control(pDX, 2512, m_BtnEnter2);
	DDX_Control(pDX, 2511, m_BtnEnter1);
	DDX_Control(pDX, 2510, m_BtnEnter0);
	DDX_Control(pDX, 2509, m_StaState8);
	DDX_Control(pDX, 2508, m_StaState7);
	DDX_Control(pDX, 2507, m_StaState6);
	DDX_Control(pDX, 2506, m_StaState5);
	DDX_Control(pDX, 2505, m_StaState4);
	DDX_Control(pDX, 2504, m_StaState3);
	DDX_Control(pDX, 2503, m_StaState2);
	DDX_Control(pDX, 2502, m_StaState1);
	DDX_Control(pDX, 2501, m_StaState0);
	DDX_Control(pDX, 2499, m_BtnHortation);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2500, m_BtnPageDown);
	DDX_Control(pDX, 2496, m_ChkCircs);
	DDX_Control(pDX, 2498, m_ChkOccupy);
	DDX_Control(pDX, 2497, m_ChkLucre);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2483, m_Sta2483);
	DDX_Control(pDX, 2473, m_Sta2473);
	DDX_Control(pDX, 2466, m_Sta2466);
	DDX_Control(pDX, 2491, m_Sta2491);
	DDX_Control(pDX, 2490, m_Sta2490);
	DDX_Control(pDX, 2489, m_Sta2489);
	DDX_Control(pDX, 2488, m_Sta2488);
	DDX_Control(pDX, 2487, m_Sta2487);
	DDX_Control(pDX, 2486, m_Sta2486);
	DDX_Control(pDX, 2485, m_Sta2485);
	DDX_Control(pDX, 2484, m_Sta2484);
	DDX_Control(pDX, 2494, m_Sta2494);
	DDX_Control(pDX, 2495, m_Sta2495);
	DDX_Control(pDX, 2493, m_Sta2493);
	DDX_Control(pDX, 2492, m_Sta2492);
	DDX_Control(pDX, 2479, m_Sta2479);
	DDX_Control(pDX, 2478, m_Sta2478);
	DDX_Control(pDX, 2477, m_Sta2477);
	DDX_Control(pDX, 2476, m_Sta2476);
	DDX_Control(pDX, 2475, m_Sta2475);
	DDX_Control(pDX, 2474, m_Sta2474);
	DDX_Control(pDX, 2482, m_Sta2482);
	DDX_Control(pDX, 2481, m_Sta2481);
	DDX_Control(pDX, 2480, m_Sta2480);
	DDX_Control(pDX, 2471, m_Sta2471);
	DDX_Control(pDX, 2468, m_Sta2468);
	DDX_Control(pDX, 2470, m_Sta2470);
	DDX_Control(pDX, 2467, m_Sta2467);
	DDX_Control(pDX, 2472, m_Sta2472);
	DDX_Control(pDX, 2469, m_Sta2469);
}


BEGIN_MESSAGE_MAP(CDlgFamilyMaps, CMyDialog)
	ON_BN_CLICKED(2497, OnChkLucre)
	ON_BN_CLICKED(2498, OnChkOccupy)
	ON_BN_CLICKED(2496, OnChkCircs)
	ON_BN_CLICKED(2500, OnBtnPageDown)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgFamilyMaps::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgFamilyMaps::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160428 ) ) ;
	m_ChkCircs.Init ( rect.left, rect.top, "Fam-OccupyCircs", 2, "NULL" ) ;
	m_ChkLucre.Init ( rect.left, rect.top, "Fam-OccupyLucre", 2, "NULL" ) ;
	m_ChkOccupy.Init ( rect.left, rect.top, "Fam-Occupy", 2, "NULL" ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHortation.Init ( rect.left, rect.top, "Fam-SeriesHortation", 0, 0, "NULL", 0 ) ;
	m_Sta2466.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2466.SetFontType ( 2 ) ;
	m_Sta2473.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2473.SetFontType ( 2 ) ;
	m_Sta2483.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2483.SetFontType ( 2 ) ;
	m_pStaMap1[0][0] = &m_Sta2467 ;	m_pStaMap1[0][1] = &m_Sta2470 ;
	m_pStaMap1[1][0] = &m_Sta2468 ;	m_pStaMap1[1][1] = &m_Sta2471 ;
	m_pStaMap1[2][0] = &m_Sta2469 ;	m_pStaMap1[2][1] = &m_Sta2472 ;
	m_pStaMap2[0][0] = &m_Sta2474 ;	m_pStaMap2[0][1] = &m_Sta2475 ;	m_pStaMap2[0][2] = &m_Sta2476 ;
	m_pStaMap2[1][0] = &m_Sta2477 ;	m_pStaMap2[1][1] = &m_Sta2478 ;	m_pStaMap2[1][2] = &m_Sta2479 ;
	m_pStaMap2[2][0] = &m_Sta2480 ;	m_pStaMap2[2][1] = &m_Sta2481 ;	m_pStaMap2[2][2] = &m_Sta2482 ;
	m_pStaMap3[0][0] = &m_Sta2484 ;	m_pStaMap3[0][1] = &m_Sta2485 ;	m_pStaMap3[0][2] = &m_Sta2486 ;	m_pStaMap3[0][3] = &m_Sta2487 ;
	m_pStaMap3[1][0] = &m_Sta2488 ;	m_pStaMap3[1][1] = &m_Sta2489 ;	m_pStaMap3[1][2] = &m_Sta2490 ;	m_pStaMap3[1][3] = &m_Sta2491 ;
	m_pStaMap3[2][0] = &m_Sta2492 ;	m_pStaMap3[2][1] = &m_Sta2493 ;	m_pStaMap3[2][2] = &m_Sta2494 ;	m_pStaMap3[2][3] = &m_Sta2495 ;
	m_pChkTab[0] = &m_ChkCircs ;
	m_pChkTab[1] = &m_ChkLucre ;
	m_pChkTab[2] = &m_ChkOccupy ;
	m_pBtnEnter[0] = &m_BtnEnter0 ;	m_pBtnEnter[1] = &m_BtnEnter1 ;	m_pBtnEnter[2] = &m_BtnEnter2 ;
	m_pBtnEnter[3] = &m_BtnEnter3 ;	m_pBtnEnter[4] = &m_BtnEnter4 ;	m_pBtnEnter[5] = &m_BtnEnter5 ;
	m_pBtnEnter[6] = &m_BtnEnter6 ;	m_pBtnEnter[7] = &m_BtnEnter7 ;	m_pBtnEnter[8] = &m_BtnEnter8 ;
	m_pStaState[0] = &m_StaState0 ;	m_pStaState[1] = &m_StaState1 ;	m_pStaState[2] = &m_StaState2 ;
	m_pStaState[3] = &m_StaState3 ;	m_pStaState[4] = &m_StaState4 ;	m_pStaState[5] = &m_StaState5 ;
	m_pStaState[6] = &m_StaState6 ;	m_pStaState[7] = &m_StaState7 ;	m_pStaState[8] = &m_StaState8 ;
	int i ;
	for ( i = 0 ; i < 2 ; i++ )
	{
		m_pStaMap1[0][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap1[0][i]->SetFontName ( 1 ) ;
		m_pStaMap1[1][i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaMap1[1][i]->SetStaticPosType ( 0 ) ;
		m_pStaMap1[1][i]->SetFontName ( 1 ) ;
		m_pStaMap1[2][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap1[2][i]->SetFontName ( 1 ) ;
	}
	for ( i = 0 ; i < 3 ; i++ )
	{
		m_pStaMap2[0][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap2[0][i]->SetFontName ( 1 ) ;
		m_pStaMap2[1][i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaMap2[1][i]->SetStaticPosType ( 0 ) ;
		m_pStaMap2[1][i]->SetFontName ( 1 ) ;
		m_pStaMap2[2][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap2[2][i]->SetFontName ( 1 ) ;
	}
	for ( i = 0 ; i < 4 ; i++ )
	{
		m_pStaMap3[0][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap3[0][i]->SetFontName ( 1 ) ;
		m_pStaMap3[1][i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaMap3[1][i]->SetStaticPosType ( 0 ) ;
		m_pStaMap3[1][i]->SetFontName ( 1 ) ;
		m_pStaMap3[2][i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMap3[2][i]->SetFontName ( 1 ) ;
	}
	for ( i = 0 ; i < 9 ; i++ )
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

BOOL CDlgFamilyMaps::Show()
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
	for ( i = 0 ; i < 2 ; i++ )
	{
		m_pStaMap1[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap1[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap1[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 3 ; i++ )
	{
		m_pStaMap2[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap2[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap2[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 4 ; i++ )
	{
		m_pStaMap3[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap3[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMap3[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 9 ; i++ )
	{
		if ( m_pBtnEnter[i]->IsWindowEnabled () )
			m_pBtnEnter[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaState[i]->IsWindowEnabled () )
			m_pStaState[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_Sta2466.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2473.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2483.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkCircs.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkLucre.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkOccupy.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHortation.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgFamilyMaps::OnChkLucre()
{
	this->SetTab ( 1 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BD, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgFamilyMaps::OnChkOccupy()
{
	this->SetTab ( 2 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BE, 0 ) ;
}

void CDlgFamilyMaps::OnChkCircs()
{
	this->SetTab ( 0 ) ;
}

void CDlgFamilyMaps::Reset()
{
	if ( !m_bCreated )
		return ;
	int i ;
	for ( i = 0 ; i < 2 ; i++ )
	{
		m_pStaMap1[0][i]->SetWindowText ( "" ) ;
		m_pStaMap1[1][i]->SetWindowText ( "" ) ;
		m_pStaMap1[2][i]->SetWindowText ( "" ) ;
	}
	for ( i = 0 ; i < 3 ; i++ )
	{
		m_pStaMap2[0][i]->SetWindowText ( "" ) ;
		m_pStaMap2[1][i]->SetWindowText ( "" ) ;
		m_pStaMap2[2][i]->SetWindowText ( "" ) ;
	}
	for ( i = 0 ; i < 4 ; i++ )
	{
		m_pStaMap3[0][i]->SetWindowText ( "" ) ;
		m_pStaMap3[1][i]->SetWindowText ( "" ) ;
		m_pStaMap3[2][i]->SetWindowText ( "" ) ;
	}
	for ( i = 0 ; i < 9 ; i++ )
	{
		m_pStaState[i]->EnableWindow ( false ) ;
		m_pBtnEnter[i]->EnableWindow ( false ) ;
	}
	m_Sta2466.SetWindowText ( "" ) ;
	m_Sta2473.SetWindowText ( "" ) ;
	m_Sta2483.SetWindowText ( "" ) ;
}

void CDlgFamilyMaps::Refresh()
{
	this->Reset () ;
	this->SetTab ( 0 ) ;
	IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
	if ( pEntryMap == NULL )
		return ;
	int i ;
	m_Sta2466.SetWindowText ( GameDataSetQuery()->GetStr ( 160429 ) ) ;
	VEC_ENTRYMAPINFO* pSet = pEntryMap->GetEntrySet ( 1 ) ;
	if ( pSet != NULL )
	{
		for ( i = 0 ; ( UINT ) i < pSet->size () && i < 2 ; i++ )
		{
			GameMapFileInfo* pMap = GetGameMapFile ( ( *pSet )[i].dwData0 ) ;
			if ( pMap != NULL )
				m_pStaMap1[0][i]->SetWindowText ( pMap->strName.c_str () ) ;
			m_pStaMap1[1][i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160435 ) ) ;
			m_pStaMap1[2][i]->SetWindowText ( ( *pSet )[i].szName4 ) ;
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
					m_pStaState[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127271 ) ) ;
					m_pStaState[i]->SetFontColor ( 0xFF0000 ) ;
					m_pStaState[i]->EnableWindow ( true ) ;
				}
			}
		}
	}
	m_Sta2473.SetWindowText ( GameDataSetQuery()->GetStr ( 160430 ) ) ;
	pSet = pEntryMap->GetEntrySet ( 2 ) ;
	if ( pSet != NULL )
	{
		for ( i = 0 ; ( UINT ) i < pSet->size () && i < 3 ; i++ )
		{
			GameMapFileInfo* pMap = GetGameMapFile ( ( *pSet )[i].dwData0 ) ;
			if ( pMap != NULL )
				m_pStaMap2[0][i]->SetWindowText ( pMap->strName.c_str () ) ;
			m_pStaMap2[1][i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160435 ) ) ;
			m_pStaMap2[2][i]->SetWindowText ( ( *pSet )[i].szName4 ) ;
			if ( ( *pSet )[i].nData18 )
			{
				m_pStaState[2 + i]->SetWindowText ( GameDataSetQuery()->GetStr ( 161543 ) ) ;
				m_pStaState[2 + i]->SetFontColor ( 0xFF00 ) ;
				m_pStaState[2 + i]->EnableWindow ( true ) ;
			}
			else if ( ( *pSet )[i].nData14 )
			{
				if ( g_objHero.QueryEntryMap ()->GetData14 () )
					m_pBtnEnter[2 + i]->EnableWindow ( true ) ;
				else
				{
					m_pStaState[2 + i]->EnableWindow ( true ) ;
					m_pStaState[2 + i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127271 ) ) ;
					m_pStaState[2 + i]->SetFontColor ( 0xFF0000 ) ;
				}
			}
		}
	}
	m_Sta2483.SetWindowText ( GameDataSetQuery()->GetStr ( 160431 ) ) ;
	pSet = pEntryMap->GetEntrySet ( 3 ) ;
	if ( pSet == NULL )
		return ;
	for ( i = 0 ; ( UINT ) i < pSet->size () && i < 4 ; i++ )
	{
		GameMapFileInfo* pMap = GetGameMapFile ( ( *pSet )[i].dwData0 ) ;
		if ( pMap != NULL )
			m_pStaMap3[0][i]->SetWindowText ( pMap->strName.c_str () ) ;
		m_pStaMap3[1][i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160435 ) ) ;
		m_pStaMap3[2][i]->SetWindowText ( ( *pSet )[i].szName4 ) ;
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

void CDlgFamilyMaps::SetTab ( int nTab )
{
	if ( nTab < 0 || nTab >= 3 )
		return ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_pChkTab[i]->SetCheckValue ( 0 ) ;
	m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgFamilyMaps::OnBtnPageDown()
{
	IEntryMap* pEntryMap = g_objHero.QueryEntryMap () ;
	if ( pEntryMap != NULL && pEntryMap->GetEntrySet ( 4 ) == NULL )
	{
		pEntryMap->SendMsg2051Act1B ( 2 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BF, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgFamilyMaps::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

void CDlgFamilyMaps::OnBtnHelp()
{
}

BOOL CDlgFamilyMaps::PreTranslateMessage(MSG* pMsg)
{
	if ( m_bShow && pMsg->message == WM_LBUTTONDOWN )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0 ; i < 9 ; i++ )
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
				VEC_ENTRYMAPINFO* pSet = g_objHero.QueryEntryMap ()->GetEntrySet ( 3 ) ;
				if ( pSet == NULL )
					break ;
				idMap = ( *pSet )[i - 5].dwData0 ;
			}
			else if ( i >= 2 )
			{
				VEC_ENTRYMAPINFO* pSet = g_objHero.QueryEntryMap ()->GetEntrySet ( 2 ) ;
				if ( pSet == NULL )
					break ;
				idMap = ( *pSet )[i - 2].dwData0 ;
			}
			else
			{
				VEC_ENTRYMAPINFO* pSet = g_objHero.QueryEntryMap ()->GetEntrySet ( 1 ) ;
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
