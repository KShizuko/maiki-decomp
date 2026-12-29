#include "stdafx.h"
#include "myshell.h"
#include "DlgSynPrompt.h"

#include "Hero.h"
#include "SynPrompt.h"
#include "Item.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSynPrompt::CDlgSynPrompt(CWnd* pParent )
	: CMyDialog(CDlgSynPrompt::IDD, pParent)
{
	m_dwTime = 0 ;
	m_dwPeriod = 0 ;
	m_pStaTip[0] = &m_StaTip0 ;	m_pStaTip[1] = &m_StaTip1 ;	m_pStaTip[2] = &m_StaTip2 ;
	m_pStaTip[3] = &m_StaTip3 ;	m_pStaTip[4] = &m_StaTip4 ;	m_pStaTip[5] = &m_StaTip5 ;
	m_pStaTip[6] = &m_StaTip6 ;	m_pStaTip[7] = &m_StaTip7 ;	m_pStaTip[8] = &m_StaTip8 ;
	m_pBtnClose[0] = &m_BtnClose0 ;	m_pBtnClose[1] = &m_BtnClose1 ;	m_pBtnClose[2] = &m_BtnClose2 ;
	m_pBtnClose[3] = &m_BtnClose3 ;	m_pBtnClose[4] = &m_BtnClose4 ;	m_pBtnClose[5] = &m_BtnClose5 ;
	m_pBtnClose[6] = &m_BtnClose6 ;	m_pBtnClose[7] = &m_BtnClose7 ;	m_pBtnClose[8] = &m_BtnClose8 ;
	m_pBtnNext[0] = &m_BtnNext0 ;	m_pBtnNext[1] = &m_BtnNext1 ;	m_pBtnNext[2] = &m_BtnNext2 ;
	m_pBtnNext[3] = &m_BtnNext3 ;	m_pBtnNext[4] = &m_BtnNext4 ;	m_pBtnNext[5] = &m_BtnNext5 ;
	m_pBtnNext[6] = &m_BtnNext6 ;	m_pBtnNext[7] = &m_BtnNext7 ;	m_pBtnNext[8] = &m_BtnNext8 ;
	m_pBtnOpen[0] = &m_BtnOpen0 ;	m_pBtnOpen[1] = &m_BtnOpen1 ;	m_pBtnOpen[2] = &m_BtnOpen2 ;
	m_pBtnOpen[3] = &m_BtnOpen3 ;	m_pBtnOpen[4] = &m_BtnOpen4 ;	m_pBtnOpen[5] = &m_BtnOpen5 ;
	m_pBtnOpen[6] = &m_BtnOpen6 ;	m_pBtnOpen[7] = &m_BtnOpen7 ;	m_pBtnOpen[8] = &m_BtnOpen8 ;
	m_pBtnMore[0] = &m_BtnMore0 ;	m_pBtnMore[1] = &m_BtnMore1 ;	m_pBtnMore[2] = &m_BtnMore2 ;
	m_pBtnMore[3] = &m_BtnMore3 ;	m_pBtnMore[4] = &m_BtnMore4 ;	m_pBtnMore[5] = &m_BtnMore5 ;
	m_pBtnMore[6] = &m_BtnMore6 ;	m_pBtnMore[7] = &m_BtnMore7 ;	m_pBtnMore[8] = &m_BtnMore8 ;
	m_strBg = "SynTotemLowBG" ;
	m_nType = -1 ;
	m_idItem = 0 ;
}


void CDlgSynPrompt::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2524, m_StaTip8);
	DDX_Control(pDX, 2523, m_StaTip7);
	DDX_Control(pDX, 2522, m_StaTip6);
	DDX_Control(pDX, 2521, m_StaTip5);
	DDX_Control(pDX, 2520, m_StaTip4);
	DDX_Control(pDX, 2519, m_StaTip3);
	DDX_Control(pDX, 2518, m_StaTip2);
	DDX_Control(pDX, 2517, m_StaTip1);
	DDX_Control(pDX, 2516, m_StaTip0);
	DDX_Control(pDX, 2551, m_BtnOpen8);
	DDX_Control(pDX, 2550, m_BtnOpen7);
	DDX_Control(pDX, 2549, m_BtnOpen6);
	DDX_Control(pDX, 2548, m_BtnOpen5);
	DDX_Control(pDX, 2547, m_BtnOpen4);
	DDX_Control(pDX, 2546, m_BtnOpen3);
	DDX_Control(pDX, 2545, m_BtnOpen2);
	DDX_Control(pDX, 2544, m_BtnOpen1);
	DDX_Control(pDX, 2543, m_BtnOpen0);
	DDX_Control(pDX, 2542, m_BtnNext8);
	DDX_Control(pDX, 2541, m_BtnNext7);
	DDX_Control(pDX, 2540, m_BtnNext6);
	DDX_Control(pDX, 2539, m_BtnNext5);
	DDX_Control(pDX, 2538, m_BtnNext4);
	DDX_Control(pDX, 2537, m_BtnNext3);
	DDX_Control(pDX, 2536, m_BtnNext2);
	DDX_Control(pDX, 2535, m_BtnNext1);
	DDX_Control(pDX, 2534, m_BtnNext0);
	DDX_Control(pDX, 2560, m_BtnMore8);
	DDX_Control(pDX, 2559, m_BtnMore7);
	DDX_Control(pDX, 2558, m_BtnMore6);
	DDX_Control(pDX, 2557, m_BtnMore5);
	DDX_Control(pDX, 2556, m_BtnMore4);
	DDX_Control(pDX, 2555, m_BtnMore3);
	DDX_Control(pDX, 2554, m_BtnMore2);
	DDX_Control(pDX, 2553, m_BtnMore1);
	DDX_Control(pDX, 2552, m_BtnMore0);
	DDX_Control(pDX, 2533, m_BtnClose8);
	DDX_Control(pDX, 2532, m_BtnClose7);
	DDX_Control(pDX, 2531, m_BtnClose6);
	DDX_Control(pDX, 2530, m_BtnClose5);
	DDX_Control(pDX, 2529, m_BtnClose4);
	DDX_Control(pDX, 2528, m_BtnClose3);
	DDX_Control(pDX, 2527, m_BtnClose2);
	DDX_Control(pDX, 2526, m_BtnClose1);
	DDX_Control(pDX, 2525, m_BtnClose0);
}


BEGIN_MESSAGE_MAP(CDlgSynPrompt, CMyDialog)
END_MESSAGE_MAP()

BOOL CDlgSynPrompt::Show()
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
	for ( int i = 0; i < 9; i++ )
	{
		if ( m_pBtnClose[i]->IsWindowEnabled () )
			m_pBtnClose[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnNext[i]->IsWindowEnabled () )
			m_pBtnNext[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnOpen[i]->IsWindowEnabled () )
			m_pBtnOpen[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnMore[i]->IsWindowEnabled () )
			m_pBtnMore[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaTip[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	DWORD dwNow = ::TimeGet () ;
	if ( m_dwTime + m_dwPeriod < dwNow )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F6, 0 ) ;
	return true ;
}

BOOL CDlgSynPrompt::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	for ( int i = 0; i < 9; i++ )
	{
		m_pStaTip[i]->Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
		m_pStaTip[i]->SetFontSize ( 7, 14 ) ;
		m_pStaTip[i]->SetFontColor ( 0 ) ;
		m_pStaTip[i]->SetFontName ( 1 ) ;
		m_pStaTip[i]->SetStaticPosType ( 0 ) ;
		m_pBtnClose[i]->Init ( rect.left, rect.top, "SynShowClose", 0, 0, "NULL", 0 ) ;
		m_pBtnNext[i]->Init ( rect.left, rect.top, "SynNextPage", 0, 0, "NULL", 2 ) ;
		m_pBtnOpen[i]->Init ( rect.left, rect.top, "SynCheckIn", 0, 0, "NULL", 0 ) ;
		m_pBtnMore[i]->Init ( rect.left, rect.top, "SynMoreInfo", 0, 0, "NULL", 0 ) ;
	}
	m_dwPeriod = 2000 ;
	m_dwPeriod = atoi ( GameDataSetQuery()->GetStr ( 160688 ) ) ;
	CDlgSynPrompt::Reset () ;
	return TRUE;
}

LRESULT CDlgSynPrompt::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgSynPrompt::Reset()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < 9; i++ )
	{
		m_pStaTip[i]->SetWindowText ( NULL ) ;
		m_pBtnClose[i]->EnableWindow ( false ) ;
		m_pBtnNext[i]->EnableWindow ( false ) ;
		m_pBtnOpen[i]->EnableWindow ( false ) ;
		m_pBtnMore[i]->EnableWindow ( false ) ;
	}
	m_nType = -1 ;
	m_idItem = 0 ;
}

void CDlgSynPrompt::SetPrompt(int nType, int nIndex)
{
	if ( nType < 0 || nType >= 9 )
		return ;
	m_dwTime = ::TimeGet () ;
	CDlgSynPrompt::Reset () ;
	char szTip[256] = "" ;
	m_nType = nType ;
	switch ( nType )
	{
	case 0:
		{
			m_strBg = "SynPetTotemBG" ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank1 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			char* pszRank2 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			sprintf ( szTip, pDataSet->GetStr ( 160579 ), pszRank2, pszRank1 ) ;
			m_pStaTip[0]->SetWindowText ( szTip ) ;
			if ( g_objHero.GetSyndicateRank () >= 900 )
			{
				m_pBtnOpen[0]->ChangeImage ( "SynTurnOn" ) ;
				m_pBtnOpen[0]->EnableWindow ( true ) ;
			}
		}
		break ;
	case 1:
		{
			if ( g_objHero.GetSyndicateRank () < 400 )
			{
				m_strBg = "ContributeUPBG01" ;
				SynPromptRankInfo* pRank = g_objHero.QuerySynPrompt ()->GetRankInfo ( nIndex ) ;
				if ( pRank != NULL )
				{
					const char* pszRankA = pRank->strRank.c_str () ;
					const char* pszTypeA = pRank->strType.c_str () ;
					const char* pszRankB = pRank->strRank.c_str () ;
					const char* pszTypeB = pRank->strType.c_str () ;
					sprintf ( szTip, GameDataSetQuery()->GetStr ( 160597 ), pszTypeB, pszRankB, pszTypeA, pszRankA ) ;
				}
			}
			else
			{
				m_strBg = "ContributeUPBG02" ;
				SynPromptRankInfo* pRank = g_objHero.QuerySynPrompt ()->GetRankInfo ( nIndex ) ;
				if ( pRank != NULL )
				{
					const char* pszRankA = pRank->strRank.c_str () ;
					const char* pszTypeA = pRank->strType.c_str () ;
					const char* pszRankB = pRank->strRank.c_str () ;
					const char* pszTypeB = pRank->strType.c_str () ;
					sprintf ( szTip, GameDataSetQuery()->GetStr ( 160598 ), pszTypeB, pszRankB, pszTypeA, pszRankA ) ;
				}
			}
			m_pStaTip[1]->SetWindowText ( szTip ) ;
		}
		break ;
	case 2:
		{
			m_strBg = "PetEnrolBG" ;
			SynPromptInfo* pInfo = g_objHero.QuerySynPrompt ()->GetInfo ( nIndex ) ;
			CItem* pItem = g_objHero.GetItem ( pInfo->idItem, true ) ;
			if ( pInfo == NULL || pItem == NULL )
				break ;
			m_idItem = pInfo->idItem ;
			if ( pInfo->dwData10[2] != 0 && pInfo->dwData10[2] != ( DWORD )g_objHero.GetSyndicateRank () && !g_objHero.IsHeroSpecialRank () )
			{
				char* pszRank = CPlayer::GetRankName ( ( USHORT )pInfo->dwData10[2], g_objHero.GetDataEBC () ) ;
				if ( pszRank != NULL )
				{
					if ( pInfo->nData08 > 0 && pInfo->nData08 <= 100 )
					{
						IGameDataSet* pDataSet = GameDataSetQuery () ;
						char* pszRank9999 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
						char* pszMonster = pItem->GetMonsterName () ;
						sprintf ( szTip, pDataSet->GetStr ( 160596 ), pszMonster, pInfo->nData08, pszRank9999, pInfo->dwData10[1], pszRank ) ;
					}
					else
					{
						IGameDataSet* pDataSet = GameDataSetQuery () ;
						char* pszMonster = pItem->GetMonsterName () ;
						sprintf ( szTip, pDataSet->GetStr ( 160687 ), pszMonster, pInfo->dwData10[1], pszRank ) ;
					}
				}
			}
			else
			{
				if ( pInfo->nData08 > 0 && pInfo->nData08 <= 100 )
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszRank9999 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
					char* pszMonster = pItem->GetMonsterName () ;
					sprintf ( szTip, pDataSet->GetStr ( 160595 ), pszMonster, pInfo->nData08, pszRank9999, pInfo->dwData10[1] ) ;
				}
				else
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszMonster = pItem->GetMonsterName () ;
					sprintf ( szTip, pDataSet->GetStr ( 160686 ), pszMonster, pInfo->dwData10[1] ) ;
				}
			}
			m_pStaTip[2]->SetWindowText ( szTip ) ;
			m_pBtnOpen[2]->ChangeImage ( "SynCheckIn" ) ;
			m_pBtnOpen[2]->EnableWindow ( true ) ;
		}
		break ;
	case 3:
		{
			m_strBg = "PetTotemBG" ;
			SynPromptInfo* pInfo = g_objHero.QuerySynPrompt ()->GetInfo ( nIndex ) ;
			CItem* pItem = g_objHero.GetItem ( pInfo->idItem, true ) ;
			if ( pInfo == NULL || pItem == NULL )
				break ;
			if ( pInfo->dwData10[2] != 0 && pInfo->dwData10[2] != ( DWORD )g_objHero.GetSyndicateRank () && !g_objHero.IsHeroSpecialRank () )
			{
				char* pszRank = CPlayer::GetRankName ( ( USHORT )pInfo->dwData10[2], g_objHero.GetDataEBC () ) ;
				if ( pszRank != NULL )
				{
					char* pszItem = pItem->GetName () ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszMonster = pItem->GetMonsterName () ;
					sprintf ( szTip, pDataSet->GetStr ( 160594 ), pszItem, pszMonster, pInfo->nData08, pInfo->dwData10[1], pszRank ) ;
				}
			}
			else
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszMonster = pItem->GetMonsterName () ;
				sprintf ( szTip, pDataSet->GetStr ( 160593 ), pszMonster, pInfo->nData08, pInfo->dwData10[1] ) ;
			}
			m_pStaTip[3]->SetWindowText ( szTip ) ;
			m_pBtnOpen[3]->ChangeImage ( "SynTurnOn" ) ;
			m_pBtnOpen[3]->EnableWindow ( true ) ;
		}
		break ;
	case 4:
		{
			m_strBg = "PetStarUPBG" ;
			SynPromptStarInfo* pStar = g_objHero.QuerySynPrompt ()->GetStarInfo ( nIndex ) ;
			if ( pStar == NULL )
				break ;
			const char* pszList = pStar->strList.c_str () ;
			const char* pszName = pStar->strName.c_str () ;
			const char* pszOwner = pStar->strOwner.c_str () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			sprintf ( szTip, pDataSet->GetStr ( 160592 ), pszOwner, pszName, pszList, pStar->nRank, pszRank ) ;
			m_pStaTip[4]->SetWindowText ( szTip ) ;
		}
		break ;
	case 5:
		{
			m_strBg = "SynLevUpBG" ;
			UCHAR ucSynRank = g_objHero.GetSyndicateSynRank () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank1 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			char* pszRank2 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			sprintf ( szTip, pDataSet->GetStr ( 160577 ), pszRank2, ucSynRank, pszRank1 ) ;
			m_pStaTip[5]->SetWindowText ( szTip ) ;
			m_pBtnOpen[5]->ChangeImage ( "SynJobInfo" ) ;
			m_pBtnOpen[5]->EnableWindow ( true ) ;
		}
		break ;
	case 6:
		{
			m_strBg = "SynLevDownBG" ;
			UCHAR ucSynRank = g_objHero.GetSyndicateSynRank () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank1 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			char* pszRank2 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			sprintf ( szTip, pDataSet->GetStr ( 160578 ), pszRank2, pszRank1, ucSynRank ) ;
			m_pStaTip[6]->SetWindowText ( szTip ) ;
		}
		break ;
	case 7:
		{
			m_strBg = "SynTotemLowBG" ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank1 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			char* pszRank2 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			char* pszRank3 = CPlayer::GetRankName ( 9999, g_objHero.GetDataEBC () ) ;
			sprintf ( szTip, pDataSet->GetStr ( 160590 ), pszRank3, pszRank2, pszRank1 ) ;
			m_pStaTip[7]->SetWindowText ( szTip ) ;
			if ( g_objHero.GetSyndicateRank () >= 900 )
			{
				m_pBtnOpen[7]->ChangeImage ( "SynTurnOn" ) ;
				m_pBtnOpen[7]->EnableWindow ( true ) ;
			}
		}
		break ;
	default:
		break ;
	}
	m_pBtnClose[nType]->EnableWindow ( true ) ;
	m_pBtnMore[nType]->EnableWindow ( true ) ;
	if ( !g_objHero.QuerySynPrompt ()->IsPromptEmpty () )
		m_pBtnNext[nType]->EnableWindow ( true ) ;
}

BOOL CDlgSynPrompt::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0; i < 9; i++ )
		{
			if ( m_pBtnClose[i]->IsWindowEnabled () && m_pBtnClose[i]->IsMouseFocus () )
			{
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F6, 0 ) ;
			}
			else if ( m_pBtnNext[i]->IsWindowEnabled () && m_pBtnNext[i]->IsMouseFocus () )
			{
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F6, 0 ) ;
			}
			else if ( m_pBtnOpen[i]->IsWindowEnabled () && m_pBtnOpen[i]->IsMouseFocus () )
			{
				if ( i == 5 )
				{
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F7, 0 ) ;
				}
				else if ( i == 0 )
				{
					::PostCmd ( CMD_NORMAL + 835, 0 ) ;
				}
				else if ( i == 7 || i == 3 )
				{
					if ( g_objHero.QuerySynPrompt ()->GetData09 () )
						::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1FD, 0 ) ;
					else
						::PostCmd ( CMD_NORMAL + 835, 0 ) ;
				}
				else if ( i == 2 )
				{
					if ( m_idItem != 0 )
						::PostCmd ( CMD_NORMAL + 421, m_idItem ) ;
				}
			}
			else if ( m_pBtnMore[i]->IsWindowEnabled () && m_pBtnMore[i]->IsMouseFocus () )
			{
				DWORD idStr[9] = { 160580, 160581, 160582, 160583, 160584, 160585, 160586, 160587, 160588 } ;
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1F8, idStr[i] ) ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgSynPrompt::RefreshNext()
{
	if ( !m_bCreated )
		return ;
	if ( !g_objHero.QuerySynPrompt ()->IsPromptEmpty () )
		m_pBtnNext[2]->EnableWindow ( true ) ;
}

void CDlgSynPrompt::ResetCheckIn()
{
	if ( !m_bCreated )
		return ;
	if ( m_pBtnOpen[2]->IsWindowEnabled () )
		m_pBtnOpen[2]->SetCurFrame ( 0 ) ;
}
