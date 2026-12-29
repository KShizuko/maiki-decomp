#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterMorph.h"
#include "Hero.h"
#include "Pet.h"
#include "ItemData.h"
#include "Gamemsg.h"
#include "Counsellor.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MPH_ON_ICON_DROP	= 0x13 ;
const int	MPH_DLG_MORPH		= 0x5C ;
const int	MPH_ON_CONFIRM		= 0xCA ;
const int	MPH_ON_MINOR_CALLED	= 0xFE ;
const int	MPH_ASK_STONE1		= 0x65 ;
const int	MPH_ASK_STONE2		= 0x67 ;
const int	MPH_DLG_LUCK		= 0x64 ;
const int	MPH_ON_SPECIAL_MAIN	= 0x255 ;
const int	MPH_ON_COUNSELLOR	= 0x284 ;
const int	MPH_ON_MASK_QUALITY	= 0x2D3 ;
const int	MPH_ON_MASK			= 0x2D4 ;
const int	MPH_ON_MINOR_LOCKED	= 0x144 ;
const int	MPH_ON_MINOR_BOUND	= 0x170 ;
const int	MPH_ON_MODE			= 0x229 ;
const UINT	MPH_TIMER_PET		= 1 ;
const UINT	MPH_TIMER_DELAY		= 200 ;
const OBJID	MPH_LUCK_STONE_LOW	= 1037170 ;
const OBJID	MPH_LUCK_STONE_HIGH	= 1037179 ;

CDlgMonsterMorph::CDlgMonsterMorph(CWnd* pParent )
	: CMyDialog(CDlgMonsterMorph::IDD, pParent)
{
	m_nPick = 0 ;
	m_bMain = false ;
	m_bMinor = false ;
	m_bLuckMonster = false ;
	m_bMouseExp = false ;
	m_nMainQuality = 0 ;
	m_pChk[0] = &m_ChkMain ;
	m_pChk[2] = &m_ChkInitial ;
	m_pChk[3] = &m_ChkLuck ;
	m_pChk[4] = &m_ChkCompose ;
	m_nMinorQuality = 0 ;
	m_nMainLevel = 0 ;
	m_nMainLuck = 0 ;
	m_bStone2 = false ;
	m_nStone = 0 ;
	m_bPetKilled = false ;
	m_nMode = 0 ;
	m_pChk[5] = &m_ChkFigure ;
	m_nCheck = 0 ;
	m_nMaskAsk = 0 ;
	m_pChk[1] = &m_ChkFit ;
}


void CDlgMonsterMorph::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2065, m_StaTip);
	DDX_Control(pDX, 2051, m_ChkFit);
	DDX_Control(pDX, 2050, m_ChkMain);
	DDX_Control(pDX, 2061, m_ChkLuck);
	DDX_Control(pDX, 2054, m_ChkInitial);
	DDX_Control(pDX, 2063, m_ChkFigure);
	DDX_Control(pDX, 2062, m_ChkCompose);
	DDX_Control(pDX, 2060, m_StaInfo);
	DDX_Control(pDX, 2056, m_BtnRight);
	DDX_Control(pDX, 2049, m_BtnLeft);
	DDX_Control(pDX, 2055, m_StaMinorStar);
	DDX_Control(pDX, 2057, m_StaMainStar);
	DDX_Control(pDX, 2053, m_StaMinorName);
	DDX_Control(pDX, 2052, m_StaMainName);
	DDX_Control(pDX, 2059, m_StaMinor);
	DDX_Control(pDX, 2058, m_StaMain);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2043, m_BtnOk);
	DDX_Control(pDX, 2044, m_BtnCancel);
	DDX_Control(pDX, 2045, m_ImgExpBg);
	DDX_Control(pDX, 2046, m_PrgExp);
	DDX_Control(pDX, 2041, m_StaTitle);
	DDX_Control(pDX, 2048, m_BtnMinor);
	DDX_Control(pDX, 2047, m_BtnMain);
	DDX_Control(pDX, 2233, m_StaLuckItemName);
	DDX_Control(pDX, 2232, m_StaLuckName);
	DDX_Control(pDX, 2231, m_StaLuckMonster);
	DDX_Control(pDX, 2040, m_ImgLuckItem);
	DDX_Control(pDX, 2230, m_ImgLuckMonster);
}

BEGIN_MESSAGE_MAP(CDlgMonsterMorph, CMyDialog)
	ON_BN_CLICKED(2047, OnBtnMain)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2048, OnBtnMinor)
	ON_BN_CLICKED(2043, OnBtnOk)
	ON_BN_CLICKED(2044, OnBtnCancel)
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_BN_CLICKED(2062, OnChkCompose)
	ON_BN_CLICKED(2063, OnChkFigure)
	ON_BN_CLICKED(2054, OnChkInitial)
	ON_BN_CLICKED(2061, OnChkLuck)
	ON_BN_CLICKED(2050, OnChkMain)
	ON_BN_CLICKED(2051, OnChkFit)
	ON_BN_CLICKED(2230, OnImgLuckMonster)
	ON_BN_CLICKED(2040, OnImgLuckItem)
END_MESSAGE_MAP()

LRESULT CDlgMonsterMorph::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
			CDlgMonsterMorph::ResetMonsters () ;
		else
			m_StaInfo.SetWindowText ( NULL ) ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
		{
			CDlgMonsterMorph::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterMorph::OnBtnMain()
{
	if ( g_bPickUp )
	{
		m_nPick = 1 ;
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_ICON_DROP, MPH_DLG_MORPH ) ;
	}
}

void CDlgMonsterMorph::OnBtnMinor()
{
	if ( g_bPickUp )
	{
		m_nPick = 2 ;
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_ICON_DROP, MPH_DLG_MORPH ) ;
	}
}

void CDlgMonsterMorph::ResetMonsters()
{
	m_3dMain.SetIndex ( -1 ) ;
	m_3dMinor.SetIndex ( -1 ) ;
	m_StaMainName.SetWindowText ( "" ) ;
	m_StaMinorName.SetWindowText ( "" ) ;
	m_StaMainStar.SetWindowText ( "" ) ;
	m_StaMinorStar.SetWindowText ( "" ) ;
	m_PrgExp.ResetValue ( 0, 100 ) ;
	m_bMain = false ;
	m_bMinor = false ;
	m_idMain = 0 ;
	m_idMinor = 0 ;
	m_nPick = 0 ;
	m_bView = false ;
	m_nStone = 0 ;
	m_bWarn[0] = false ;
	::KillTimer ( m_hWnd, MPH_TIMER_PET ) ;
}

void CDlgMonsterMorph::SetMode(int nMode, int nParam)
{
	if ( nMode == 8 )
		return ;
	m_nMode = nMode ;
	CDlgMonsterMorph::HideControls () ;
	m_StaInfo.SetWindowText ( NULL ) ;
	switch ( nMode )
	{
	case 0:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141356 ) ) ;
		CDlgMonsterMorph::SelectCheck ( 0 ) ;
		break ;
	case 1:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141357 ) ) ;
		CDlgMonsterMorph::SelectCheck ( 1 ) ;
		break ;
	case 2:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141358 ) ) ;
		CDlgMonsterMorph::SelectCheck ( 2 ) ;
		break ;
	case 3:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141359 ) ) ;
		CDlgMonsterMorph::SelectCheck ( 3 ) ;
		break ;
	case 4:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141360 ) ) ;
		CDlgMonsterMorph::SelectCheck ( 5 ) ;
		break ;
	case 5:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141361 ) ) ;
		break ;
	case 7:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140090 ) ) ;
		m_nLuckPage = nParam ;
		CDlgMonsterMorph::SelectCheck ( 4 ) ;
		break ;
	default:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140011 ) ) ;
		break ;
	}
	if ( nMode == 7 )
	{
		m_StaLuckItemName.EnableWindow ( true ) ;
		m_StaLuckName.EnableWindow ( true ) ;
		m_StaLuckMonster.EnableWindow ( true ) ;
		m_ImgLuckMonster.EnableWindow ( true ) ;
		m_ImgLuckItem.EnableWindow ( true ) ;
		return ;
	}
	int nLev = g_objHero.GetLev () ;
	if ( nLev < 61 )
	{
		m_ChkFit.EnableWindow ( false ) ;
		m_ChkInitial.EnableWindow ( false ) ;
		m_ChkLuck.EnableWindow ( false ) ;
		m_ChkCompose.EnableWindow ( false ) ;
		m_ChkFigure.EnableWindow ( false ) ;
	}
	else if ( nLev < 67 )
	{
		m_ChkFit.EnableWindow ( true ) ;
		m_ChkInitial.EnableWindow ( true ) ;
		m_ChkLuck.EnableWindow ( true ) ;
		m_ChkCompose.EnableWindow ( true ) ;
		m_ChkFigure.EnableWindow ( true ) ;
		m_ChkFit.ChangeImage ( ( char * )"fitprime4" ) ;
		m_ChkInitial.ChangeImage ( ( char * )"initialprime4" ) ;
		m_ChkLuck.ChangeImage ( ( char * )"felicityhatch4" ) ;
		m_ChkCompose.ChangeImage ( ( char * )"felicitycompose4" ) ;
		m_ChkFigure.ChangeImage ( ( char * )"figure4" ) ;
	}
	else
	{
		m_ChkFit.EnableWindow ( true ) ;
		m_ChkInitial.EnableWindow ( true ) ;
		m_ChkLuck.EnableWindow ( true ) ;
		m_ChkCompose.EnableWindow ( true ) ;
		m_ChkFigure.EnableWindow ( true ) ;
		m_ChkFit.ChangeImage ( ( char * )"fitprime" ) ;
		m_ChkInitial.ChangeImage ( ( char * )"initialprime" ) ;
		m_ChkLuck.ChangeImage ( ( char * )"felicityhatch" ) ;
		m_ChkCompose.ChangeImage ( ( char * )"felicitycompose" ) ;
		m_ChkFigure.ChangeImage ( ( char * )"figure" ) ;
	}
	m_BtnRight.EnableWindow ( false ) ;
	m_BtnLeft.EnableWindow ( false ) ;
	m_ImgExpBg.EnableWindow ( true ) ;
	m_PrgExp.EnableWindow ( true ) ;
	m_StaMain.EnableWindow ( true ) ;
	m_StaMinor.EnableWindow ( true ) ;
	m_StaMainName.EnableWindow ( true ) ;
	m_StaMinorName.EnableWindow ( true ) ;
	m_StaMainStar.EnableWindow ( true ) ;
	m_StaMinorStar.EnableWindow ( true ) ;
	m_BtnMain.EnableWindow ( true ) ;
	m_BtnMinor.EnableWindow ( true ) ;
}

static void MphRefuse(const char* pszText)
{
	g_objGameMsg.AddMsg ( pszText, 2005, 0xff0000, 0, 0 ) ;
}

BOOL CDlgMonsterMorph::InsertItem(OBJID idItem)
{
	bool bPet = true ;
	if ( g_objHero.GetPetByItemID ( idItem ) == NULL && g_objHero.m_Info.dwData90 != idItem )
		bPet = false ;
	if ( m_nPick == 1 )
	{
		if ( idItem == m_idMinor )
			return false ;
		BOOL bCalled = false ;
		if ( !bPet )
		{
			for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
			{
				OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
				if ( idItem == idPetItem )
				{
					g_objHero.UnAttachEudemon ( idPetItem ) ;
					break ;
				}
			}
			int nCalled = g_objHero.GetCallPetAmount () ;
			if ( g_objHero.GetPetItemAmount () + nCalled >= (int)g_objHero.m_dwMaxPetCall )
			{
				CPet* pCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
				if ( pCalled )
					g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
				else
					g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
			}
			g_objHero.CallEudenmon ( idItem, 0 ) ;
			bCalled = true ;
		}
		CItem* pItem = g_objHero.GetItem ( idItem ) ;
		m_nMainRebirth = pItem->GetData274 () ;
		if ( pItem->IsMonsterDie () || pItem->GetWarGhostExp () == 0 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140091 ) ) ;
			return false ;
		}
		int nQuality = pItem->GetData2B0 () ;
		int nLevel = pItem->GetAmountLimit () ;
		switch ( m_nMode )
		{
		case 0:
			{
				OBJID idType = pItem->GetTypeID () ;
				if ( idType % 1000 / 10 == 7 || idType / 10 % 100 == 86 )
				{
					CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_SPECIAL_MAIN, idType ) ;
					return false ;
				}
			}
			if ( nQuality >= 1000 )
			{
				if ( nLevel < 70 )
				{
					MphRefuse ( GameDataSetQuery()->GetStr ( 140045 ) ) ;
					return false ;
				}
			}
			else if ( nQuality >= 500 )
			{
				if ( nLevel < 50 )
				{
					MphRefuse ( GameDataSetQuery()->GetStr ( 161364 ) ) ;
					return false ;
				}
			}
			else if ( nLevel < 40 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140006 ) ) ;
				return false ;
			}
			break ;
		case 1:
			if ( nLevel < 70 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140005 ) ) ;
				return false ;
			}
			break ;
		case 2:
			if ( nLevel < 70 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140035 ) ) ;
				return false ;
			}
			break ;
		case 3:
			if ( nLevel < 70 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140077 ) ) ;
				return false ;
			}
			break ;
		case 4:
			if ( nLevel < 70 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140077 ) ) ;
				return false ;
			}
			if ( pItem->GetData2AC () == 0 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 141355 ) ) ;
				return false ;
			}
			break ;
		default:
			break ;
		}
		m_idMain = idItem ;
		m_bMain = true ;
		m_nMainQuality = nQuality ;
		m_nMainLevel = nLevel ;
		m_nMainLuck = pItem->GetTypeLuck () ;
		if ( bPet )
		{
			CDlgMonsterMorph::SetMainInfo () ;
			return true ;
		}
		if ( bCalled )
			::SetTimer ( m_hWnd, MPH_TIMER_PET, MPH_TIMER_DELAY, NULL ) ;
		return true ;
	}
	if ( m_nPick != 2 )
		return true ;

	if ( !m_bView && m_nMode == 0 )
		return false ;
	if ( !m_bMain )
	{
		MphRefuse ( GameDataSetQuery()->GetStr ( 140007 ) ) ;
		return false ;
	}
	if ( m_idMain == idItem )
		return false ;
	if ( !bPet )
	{
		for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
		{
			OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
			if ( idItem == idPetItem )
			{
				g_objHero.UnAttachEudemon ( idPetItem ) ;
				break ;
			}
		}
		int nCalled = g_objHero.GetCallPetAmount () ;
		if ( g_objHero.GetPetItemAmount () + nCalled >= (int)g_objHero.m_dwMaxPetCall )
		{
			m_bPetKilled = false ;
			for ( int i = 0; i < g_objHero.GetCallPetAmount (); i++ )
			{
				CPet* pCalled = g_objHero.GetPetByIndex2 ( i ) ;
				if ( pCalled == NULL || pCalled->GetItemID () == m_idMain )
					continue ;
				g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
				m_bPetKilled = true ;
				break ;
			}
			if ( !m_bPetKilled )
			{
				for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
				{
					OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
					if ( idPetItem != m_idMain )
					{
						g_objHero.UnAttachEudemon ( idPetItem ) ;
						break ;
					}
				}
			}
		}
		g_objHero.CallEudenmon ( idItem, 0 ) ;
	}
	CItem* pMain = g_objHero.GetItem ( m_idMain ) ;
	CItem* pMinor = g_objHero.GetItem ( idItem ) ;
	if ( pMain == NULL || pMinor == NULL )
		return false ;
	if ( pMinor->TestStatus ( 0x40 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127311 ) ;
		return false ;
	}
	if ( m_nMode != 4 )
	{
		if ( pMinor->GetData28 () )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 129313 ) ) ;
			return false ;
		}
		COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActive ( pMinor->GetID () ) ;
		if ( pInfo )
		{
			CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_COUNSELLOR, pInfo->nType / 10 ) ;
			return false ;
		}
	}
	if ( pMinor->IsMonsterDie () || pMinor->GetWarGhostExp () == 0 )
	{
		MphRefuse ( GameDataSetQuery()->GetStr ( 140091 ) ) ;
		return false ;
	}
	if ( m_nMode == 4 )
	{
		if ( pMinor->GetAmountLimit () < 70 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 141350 ) ) ;
			return false ;
		}
		if ( pMinor->GetData2AC () == 0 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 141355 ) ) ;
			return false ;
		}
		m_idMinor = idItem ;
		m_bChecked = false ;
		CDlgMonsterMorph::CheckWarning () ;
		CDlgMonsterMorph::SetMinor () ;
		return true ;
	}
	int nQuality = pMinor->GetData2B0 () ;
	char szMsg[256] ;
	if ( m_nMode == 0 )
	{
		int nNeedLevel = g_objHero.m_dwData4F30[0] ;
		int nNeedLoyalty = g_objHero.m_dwData4F30[2] ;
		int nNeedQuality = g_objHero.m_dwData4F30[1] ;
		int nNeedGem = g_objHero.m_dwData4F30[3] ;
		if ( pMinor->GetAmountLimit () < nNeedLevel )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140050 ), nNeedLevel ) ;
			MphRefuse ( szMsg ) ;
			return false ;
		}
		if ( pMinor->GetAmount () < nNeedLoyalty )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140051 ), nNeedLoyalty ) ;
			MphRefuse ( szMsg ) ;
			return false ;
		}
		if ( nNeedQuality != 0 && nQuality < nNeedQuality )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140052 ), nNeedQuality ) ;
			MphRefuse ( szMsg ) ;
			return false ;
		}
		int nGem = pMinor->GetGem1 () ;
		if ( nNeedGem != 0 && nNeedGem != nGem && nNeedGem != 5 && nGem != 5 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140053 ) ) ;
			return false ;
		}
	}
	OBJID idMinorType = pMinor->GetTypeID () ;
	OBJID idMainType = pMain->GetTypeID () ;
	BOOL bSameKind = true ;
	if ( m_nMode != 1 && m_nMode != 2 && pMinor->IsType9899 () )
	{
		if ( pMain->IsType9899 () )
		{
			if ( m_nMode != 0 && m_nMode != 3 )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140048 ), pMinor->GetName () ) ;
				MphRefuse ( szMsg ) ;
				return false ;
			}
			if ( idMinorType != idMainType && !pMain->TestData270 ( 2 ) )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140046 ), pMinor->GetName () ) ;
				MphRefuse ( szMsg ) ;
				return false ;
			}
		}
	}
	else
	{
		bSameKind = ( (int)idMinorType % 1000 / 10 == (int)idMainType % 1000 / 10 ) ;
		if ( !bSameKind && ( m_nMode == 1 || m_nMode == 2 ) && pMain->IsType7073 () && pMinor->IsType9899 () )
			bSameKind = true ;
	}
	if ( !bSameKind )
	{
		MphRefuse ( GameDataSetQuery()->GetStr ( 140009 ) ) ;
		return false ;
	}
	if ( m_nMaskAsk < 2 )
	{
		if ( (int)pMain->GetData2B0 () / 100 <= 15 && pMain->IsType9899 () && pMain->m_dwData390 == 0 )
		{
			if ( pMinor->TestData390 ( 0x1000000 ) || pMinor->TestData390 ( 0x2000000 ) )
			{
				m_nMaskAsk++ ;
				if ( m_nMaskAsk < 2 && (int)pMain->GetData2B0 () < (int)pMinor->GetData2B0 () )
				{
					CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MASK_QUALITY,
						( ( pMinor->GetData2B0 () & 0xFFFF ) << 16 ) | ( pMain->GetData2B0 () & 0xFFFF ) ) ;
					return false ;
				}
				m_nMaskAsk++ ;
				CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MASK, pMinor->m_dwData390 ) ;
				return false ;
			}
		}
	}
	m_nMaskAsk = 0 ;
	int nLevel = pMinor->GetAmountLimit () ;
	if ( m_nMode == 1 )
	{
		if ( nLevel < 40 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140034 ) ) ;
			return false ;
		}
	}
	else if ( m_nMode == 2 )
	{
		if ( nLevel < 40 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140036 ) ) ;
			return false ;
		}
		BOOL bBetter = ( (int)pMinor->GetData2C4 () > (int)pMain->GetData2C4 () ) ;
		bBetter = bBetter || (int)( pMinor->GetData2B8 () / 100 % 100 ) > (int)( pMain->GetData2B8 () / 100 % 100 ) ;
		bBetter = bBetter || (int)( pMinor->GetData2B8 () % 100 ) > (int)( pMain->GetData2B8 () % 100 ) ;
		bBetter = bBetter || (int)( pMinor->GetData2C0 () / 100 % 100 ) > (int)( pMain->GetData2C0 () / 100 % 100 ) ;
		bBetter = bBetter || (int)( pMinor->GetData2C0 () % 100 ) > (int)( pMain->GetData2C0 () % 100 ) ;
		if ( !bBetter )
		{
			if ( pMain->IsType7071 () )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 129356 ) ) ;
				return false ;
			}
			bBetter = (int)( pMinor->GetData2BC () / 100 % 100 ) > (int)( pMain->GetData2BC () / 100 % 100 ) ;
			bBetter = bBetter || (int)( pMinor->GetData2BC () % 100 ) > (int)( pMain->GetData2BC () % 100 ) ;
		}
		if ( !bBetter )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140044 ) ) ;
			return false ;
		}
	}
	else if ( m_nMode == 3 )
	{
		if ( nLevel < 40 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140078 ) ) ;
			return false ;
		}
		if ( pMinor->GetTypeLuck () <= m_nMainLuck )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140079 ) ) ;
			return false ;
		}
	}
	if ( nQuality >= 100 )
	{
		if ( !pMinor->IsType9899 () && ( m_nMode != 0 || nQuality * 10 >= (int)g_objHero.m_dwData4F30[1] * 15 ) )
			m_bWarn[0] = true ;
	}
	m_nMinorQuality = nQuality ;
	if ( pMinor->m_pEudemonInfo && ( (BYTE)pMinor->m_pEudemonInfo->m_usData2E4[7] & 2 ) )
	{
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MINOR_LOCKED, pMinor->GetID () ) ;
		return false ;
	}
	if ( pMinor->m_pEudemonInfo && ( (BYTE)pMinor->m_pEudemonInfo->m_usData2E4[7] & 8 ) )
	{
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MINOR_BOUND, 0 ) ;
		return false ;
	}
	m_idMinor = idItem ;
	m_bChecked = false ;
	CDlgMonsterMorph::CheckWarning () ;
	CDlgMonsterMorph::SetMinor () ;
	return true ;
}

void CDlgMonsterMorph::CheckWarning()
{
	for ( int i = 0; i < 1; i++ )
	{
		if ( m_bWarn[i] )
		{
			m_bWarn[i] = false ;
			CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_CONFIRM, i + 1 ) ;
			return ;
		}
	}
	CItem* pMain = g_objHero.GetItem ( m_idMain ) ;
	CItem* pMinor = g_objHero.GetItem ( m_idMinor ) ;
	if ( pMain && pMinor && !m_bChecked && (int)pMinor->GetData2B0 () > (int)pMain->GetData2B0 () && m_nMode != 4 )
	{
		int nAmount = g_objHero.GetItemAmount ( PACKAGE_PET ) ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_PET ) ;
			if ( pItem->GetID () == pMinor->GetID () )
			{
				CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MINOR_CALLED, i + 1 ) ;
				return ;
			}
		}
	}
	m_bChecked = true ;
}

void CDlgMonsterMorph::SetMinor()
{
	m_bMinor = true ;
	CDlgMonsterMorph::SetMinorInfo () ;
}

void CDlgMonsterMorph::ResetMinor()
{
	m_bMinor = false ;
	m_idMinor = 0 ;
	m_nMinorQuality = 0 ;
	::SetWindowText ( m_StaMinorName.m_hWnd, "" ) ;
	::SetWindowText ( m_StaMinorStar.m_hWnd, "" ) ;
	m_bWarn[0] = false ;
}

void CDlgMonsterMorph::OnBtnClose()
{
	CDlgMonsterMorph::ResetLuck () ;
	CMyDialog::EnableWindow ( false ) ;
}

BOOL CDlgMonsterMorph::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterMorph::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PetClose", 0, 0, "NULL", 2 ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PetHelp", 0, 0, "NULL", 2 ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PetHatchensure", 0, 0, "NULL", 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PetHatchclose", 0, 0, "NULL", 2 ) ;
	m_BtnRight.Init ( rect.left, rect.top, "PublicSelectR" ) ;
	m_BtnLeft.Init ( rect.left, rect.top, "PublicSelectL" ) ;
	m_ImgExpBg.Init ( rect.left, rect.top, "PetExpBg", BG_IMAGE, -1, "NULL" ) ;
	m_PrgExp.Init ( rect.left, rect.top, "PetExp", 0, 100, 0, false, CPoint ( 0, 0 ) ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140011 ) ) ;
	m_StaMain.Init ( rect.left, rect.top, 3 ) ;
	m_StaMain.SetWindowText ( "" ) ;
	m_StaMinor.Init ( rect.left, rect.top, 3 ) ;
	m_StaMinor.SetWindowText ( "" ) ;
	m_StaMainName.Init ( rect.left, rect.top, 0, NULL, "PetHatchRim" ) ;
	m_StaMinorName.Init ( rect.left, rect.top, 0, NULL, "PetHatchRim" ) ;
	m_StaMainStar.Init ( rect.left, rect.top, 0 ) ;
	m_StaMinorStar.Init ( rect.left, rect.top, 0 ) ;
	m_BtnMain.Init ( rect.left, rect.top, "PetHatchMain" ) ;
	m_BtnMinor.Init ( rect.left, rect.top, "PetHatchFit" ) ;
	CRect rcHead ;
	m_BtnMain.GetWindowRect ( rcHead ) ;
	m_posMain.x = rcHead.left - rect.left ;
	m_posMain.y = rcHead.top - rect.top ;
	m_BtnMinor.GetWindowRect ( rcHead ) ;
	m_posMinor.x = rcHead.left - rect.left ;
	m_posMinor.y = rcHead.top - rect.top ;
	m_StaInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaInfo.SetWindowText ( "" ) ;
	m_StaInfo.SetFontType ( 2 ) ;
	m_StaInfo.SetFontColor ( 0xAEAFB1 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetWindowText ( "" ) ;
	m_StaTip.SetFontType ( 2 ) ;
	m_StaTip.SetFontColor ( 0xAEAFB1 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_ChkMain.Init ( rect.left, rect.top, ( char * )"mainprime", 3, "NULL" ) ;
	m_ChkFit.Init ( rect.left, rect.top, ( char * )"fitprime", 3, "NULL" ) ;
	m_ChkInitial.Init ( rect.left, rect.top, ( char * )"initialprime", 3, "NULL" ) ;
	m_ChkLuck.Init ( rect.left, rect.top, ( char * )"felicityhatch", 3, "NULL" ) ;
	m_ChkCompose.Init ( rect.left, rect.top, ( char * )"felicitycompose", 3, "NULL" ) ;
	m_ChkFigure.Init ( rect.left, rect.top, ( char * )"figure", 3, "NULL" ) ;
	m_StaLuckItemName.Init ( rect.left, rect.top, 3 ) ;
	m_StaLuckItemName.SetFontType ( 2 ) ;
	m_StaLuckName.Init ( rect.left, rect.top, 3 ) ;
	m_StaLuckName.SetFontType ( 2 ) ;
	m_StaLuckMonster.Init ( rect.left, rect.top, 0 ) ;
	m_ImgLuckMonster.Init ( rect.left, rect.top, "PetVrBg", BG_IMAGE, -1, "NULL" ) ;
	m_ImgLuckItem.Init ( rect.left, rect.top, "SmeltSash", BG_IMAGE, -1, "NULL" ) ;
	m_strBg = "PetHatchBG2" ;
	CRect rcCheck ;
	m_ChkMain.GetWindowRect ( rcCheck ) ;
	CDlgMonsterMorph::ScreenToClient ( rcCheck ) ;
	CRect rcCheck2 ;
	m_ChkInitial.GetWindowRect ( rcCheck2 ) ;
	CDlgMonsterMorph::ScreenToClient ( rcCheck2 ) ;
	return TRUE;
}

BOOL CDlgMonsterMorph::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	if ( m_nMode != 7 )
	{
		if ( m_StaMainStar.IsWindowEnabled () )
			m_StaMainStar.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaMinorStar.IsWindowEnabled () )
			m_StaMinorStar.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaMainName.IsWindowEnabled () )
			m_StaMainName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaMinorName.IsWindowEnabled () )
			m_StaMinorName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnMain.IsWindowEnabled () )
			m_BtnMain.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnMinor.IsWindowEnabled () )
			m_BtnMinor.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bMinor )
		{
			CItem* pMinor = g_objHero.GetItem ( m_idMinor ) ;
			if ( pMinor )
			{
				CMyPos posMinor = { m_posMinor.x + m_Pnt.x, m_posMinor.y + m_Pnt.y } ;
				m_3dMinor.ShowPet ( pMinor->GetTypeID () % 10000, posMinor ) ;
			}
		}
		CItem* pMain = NULL ;
		if ( m_bMain )
			pMain = g_objHero.GetItem ( m_idMain ) ;
		if ( pMain )
		{
			CMyPos posMain = { m_posMain.x + m_Pnt.x, m_posMain.y + m_Pnt.y } ;
			m_3dMain.ShowPet ( pMain->GetTypeID () % 10000, posMain ) ;
			__int64 i64Next = g_objHero.GetNextLevelExp ( pMain->m_pEudemonInfo ? pMain->m_pEudemonInfo->m_dwData31C : 1, pMain->GetAmountLimit () ) ;
			double dPercent = 0 ;
			if ( i64Next != 0 )
			{
				__int64 i64Exp = 0 ;
				if ( pMain->m_pEudemonInfo )
					i64Exp = ( (__int64)pMain->m_pEudemonInfo->m_dwData34 << 32 ) | pMain->m_pEudemonInfo->m_dwData30 ;
				dPercent = (double)Int64MulDiv ( i64Exp, i64Next, 100000 ) * 0.001 ;
			}
			m_PrgExp.ResetValue ( 0, 100 ) ;
			m_ImgExpBg.Show ( m_Pnt.x, m_Pnt.y ) ;
			int nPercent = (int)dPercent ;
			m_PrgExp.Show ( m_Pnt.x, m_Pnt.y, nPercent, nPercent, 0xff, false ) ;
			char szTip[256] = "" ;
			if ( m_bMouseExp )
			{
				CRect rcBar ;
				m_PrgExp.GetWindowRect ( rcBar ) ;
				CDlgMonsterMorph::ScreenToClient ( rcBar ) ;
				int nX = rcBar.right + m_Pnt.x ;
				int nY = m_Pnt.y + rcBar.top + 20 ;
				int nLevel = pMain->GetAmountLimit () ;
				int nAdd = 0 ;
				if ( i64Next != 0 )
				{
					__int64 i64Exp = 0 ;
					if ( pMain->m_pEudemonInfo )
						i64Exp = ( (__int64)pMain->m_pEudemonInfo->m_dwData34 << 32 ) | pMain->m_pEudemonInfo->m_dwData30 ;
					nAdd = Int64MulDiv ( i64Exp, i64Next, 100000 ) / 100000 ;
				}
				sprintf ( szTip, GameDataSetQuery()->GetStr ( 140015 ), nAdd + nLevel ) ;
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				IAni* pTipAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pTipAni )
				{
					CMyBitmap* pBmp = pTipAni->GetFrame ( 0 ) ;
					if ( pBmp )
					{
						int nBmpHeight = pBmp->GetHeight () ;
						CRect rcSrc ;
						rcSrc.right = pBmp->GetWidth () ;
						rcSrc.left = 0 ;
						rcSrc.top = 0 ;
						rcSrc.bottom = nBmpHeight ;
						pTipAni->ShowEx ( 0, nX - 2, nY - 2, rcSrc, strlen ( szTip ) * sizeFont.iWidth + 4, sizeFont.iHeight + 4 ) ;
					}
				}
				DWORD dwColor = ( m_nMinorQuality <= m_nMainQuality ) ? 0xffffffff : 0xffff0000 ;
				CMyBitmap::ShowString ( nX, nY, dwColor, szTip ) ;
			}
			if ( m_nMode == 0 && m_bView )
			{
				CRect rcHead ;
				m_BtnMinor.GetWindowRect ( rcHead ) ;
				CDlgMonsterMorph::ScreenToClient ( rcHead ) ;
				int nLineHeight = ( rcHead.bottom - rcHead.top - 10 ) / 5 ;
				int nX = rcHead.left + m_Pnt.x + 15 ;
				int nY = m_Pnt.y + rcHead.top + 10 ;
				int nNeedLevel = g_objHero.m_dwData4F30[0] ;
				int nNeedLoyalty = g_objHero.m_dwData4F30[2] ;
				int nNeedGem = g_objHero.m_dwData4F30[3] ;
				int nNeedQuality = g_objHero.m_dwData4F30[1] ;
				char szInfo[256] = "" ;
				sprintf ( szInfo, GameDataSetQuery()->GetStr ( 160015 ), g_objHero.m_dwData4F30[4] ) ;
				m_StaInfo.SetWindowText ( szInfo ) ;
				m_StaInfo.SetFontColor ( 0xff0000 ) ;
				if ( !m_bMinor )
				{
					CMyBitmap::ShowString ( nX, nY, 0xffffffff, GameDataSetQuery()->GetStr ( 140070 ) ) ;
					sprintf ( szTip, GameDataSetQuery()->GetStr ( 140071 ), nNeedLevel ) ;
					CMyBitmap::ShowString ( nX, nY + nLineHeight, 0xffffffff, szTip ) ;
					if ( nNeedQuality == 0 )
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 140075 ) ) ;
					else
						sprintf ( szTip, GameDataSetQuery()->GetStr ( 140072 ), nNeedQuality ) ;
					CMyBitmap::ShowString ( nX, nY + nLineHeight * 2, 0xffffffff, szTip ) ;
					sprintf ( szTip, GameDataSetQuery()->GetStr ( 140073 ), nNeedLoyalty ) ;
					CMyBitmap::ShowString ( nX, nY + nLineHeight * 3, 0xffffffff, szTip ) ;
					if ( nNeedGem == 0 )
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 140076 ) ) ;
					else
						sprintf ( szTip, GameDataSetQuery()->GetStr ( 140074 ), GameDataSetQuery()->GetStr ( 140119 + nNeedGem ) ) ;
					CMyBitmap::ShowString ( nX, nY + nLineHeight * 4, 0xffffffff, szTip ) ;
				}
			}
		}
	}
	else
	{
		if ( m_StaLuckItemName.IsWindowEnabled () )
			m_StaLuckItemName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaLuckName.IsWindowEnabled () )
			m_StaLuckName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaLuckMonster.IsWindowEnabled () )
			m_StaLuckMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgLuckMonster.IsWindowEnabled () )
			m_ImgLuckMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
		CRect rc ;
		m_ImgLuckItem.GetWindowRect ( rc ) ;
		CDlgMonsterMorph::ScreenToClient ( rc ) ;
		if ( m_nLuckPage == 0 )
		{
			if ( m_ImgLuckItem.IsWindowEnabled () )
				m_ImgLuckItem.Show ( m_Pnt.x, m_Pnt.y ) ;
			CItem* pStone = NULL ;
			if ( m_bLuckMonster )
				pStone = g_objHero.GetItem ( m_idLuckItem ) ;
			if ( pStone )
			{
				char szType[256] = "" ;
				sprintf ( szType, "%u", pStone->GetTypeID () ) ;
				IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( pStone->GetTypeID (), 0 ) ;
				if ( pIcon == NULL )
					return false ;
				CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
				if ( pBmp == NULL )
					return false ;
				int nWidth, nHeight ;
				pBmp->GetSize ( nWidth, nHeight ) ;
				int nPosX = rc.Width () / 2 - pBmp->GetWidth () / 2 + m_Pnt.x + rc.left ;
				int nPosY = rc.Height () / 2 - pBmp->GetHeight () / 2 + m_Pnt.y + rc.top ;
				pBmp->ShowEx ( nPosX, nPosY, NULL, pBmp->GetWidth (), pBmp->GetHeight (), 0, 0, 0 ) ;
			}
		}
		else if ( m_nLuckPage == 1 || m_nLuckPage == 2 )
		{
			int nX = m_Pnt.x + rc.left ;
			int nY = m_Pnt.y + rc.top ;
			char szText[256] = "" ;
			if ( m_nLuckPage == 1 )
			{
				strcpy ( szText, GameDataSetQuery()->GetStr ( 141200 ) ) ;
				CMyBitmap::ShowString ( nX, nY, 0xC69608, szText ) ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 141201 ) ) ;
				CMyBitmap::ShowString ( nX, nY + 25, 0xC69608, szText ) ;
			}
			else
			{
				CItem* pMonster = g_objHero.GetItem ( m_idLuckMonster ) ;
				if ( pMonster )
				{
					int nLuck = pMonster->GetTypeLuck () ;
					if ( nLuck >= 100 )
					{
						strcpy ( szText, GameDataSetQuery()->GetStr ( 141202 ) ) ;
						CMyBitmap::ShowString ( nX, nY, 0xC69608, szText ) ;
						strcpy ( szText, GameDataSetQuery()->GetStr ( 141203 ) ) ;
						CMyBitmap::ShowString ( nX, nY + 25, 0xC69608, szText ) ;
					}
					else if ( nLuck >= 70 )
					{
						strcpy ( szText, GameDataSetQuery()->GetStr ( 141202 ) ) ;
						CMyBitmap::ShowString ( nX, nY, 0xC69608, szText ) ;
					}
				}
			}
		}
		m_StaLuckMonster.GetWindowRect ( rc ) ;
		CDlgMonsterMorph::ScreenToClient ( rc ) ;
		if ( m_bLuckMonster )
		{
			CItem* pMonster = g_objHero.GetItem ( m_idLuckMonster ) ;
			if ( pMonster )
			{
				CMyPos posMonster = { m_Pnt.x + rc.left, m_Pnt.y + rc.top } ;
				m_3dLuckMonster.ShowPet ( pMonster->GetTypeID () % 10000, posMonster ) ;
			}
		}
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( i != m_nCheck && m_pChk[i]->IsWindowEnabled () )
			m_pChk[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_pChk[m_nCheck]->IsWindowEnabled () )
		m_pChk[m_nCheck]->Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaInfo.IsWindowEnabled () )
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip.IsWindowEnabled () )
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	int idTip[6] = { 160757, 160720, 160721, 160722, 160723, 160724 } ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( m_pChk[i]->IsWindowEnabled () && m_pChk[i]->IsMouseFocus () )
		{
			{
				std::string strTip = GameDataSetQuery()->GetStr ( idTip[i] ) ;
				CMyShellApp::StringChange ( strTip.c_str (), 0 ) ;
				m_StaTip.SetWindowText ( strTip.c_str () ) ;
				m_StaTip.SetFontColor ( 0xC69608 ) ;
			}
			m_StaTip.EnableWindow ( true ) ;
			m_StaInfo.EnableWindow ( false ) ;
			return true ;
		}
	}
	m_StaTip.EnableWindow ( false ) ;
	m_StaInfo.EnableWindow ( true ) ;
	return true ;
}

void CDlgMonsterMorph::SendMorph()
{
	CPet* pMain = g_objHero.GetPetByItemID ( m_idMain ) ;
	CPet* pMinor = g_objHero.GetPetByItemID ( m_idMinor ) ;
	if ( pMain == NULL )
	{
		if ( m_idMain == g_objHero.m_Info.dwData90 )
			pMain = g_objHero.GetPetByItem ( m_idMain, 0 ) ;
		if ( pMain == NULL )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140003 ) ) ;
			return ;
		}
	}
	if ( pMinor == NULL )
	{
		MphRefuse ( GameDataSetQuery()->GetStr ( 140008 ) ) ;
		return ;
	}
	m_bStone1 = false ;
	m_bStone2 = false ;
	if ( m_nMode == 0 )
	{
		int nAmount = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
			if ( pItem == NULL )
				continue ;
			if ( pItem->IsRebuildLuckGrass () )
			{
				m_strStone1 = pItem->GetName () ;
				m_bStone1 = true ;
				break ;
			}
			if ( pItem->IsRebuildCurseGrass () )
			{
				m_strStone2 = pItem->GetName () ;
				m_bStone2 = true ;
			}
		}
	}
	if ( ( m_nStone & 1 ) && !m_bStone1 )
		m_nStone ^= 1 ;
	if ( ( m_nStone & 2 ) && !m_bStone2 )
		m_nStone ^= 2 ;
	g_objHero.SendDialogAction ( pMain->GetID (), pMinor->GetID (), m_nMode ) ;
}

void CDlgMonsterMorph::OnBtnOk()
{
	if ( m_nMode == 7 )
	{
		if ( m_nLuckPage != 0 )
			return ;
		if ( !m_bLuckMonster )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 160753 ) ) ;
			return ;
		}
		if ( !m_bMinor )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 160755 ) ) ;
			return ;
		}
		g_objHero.SendAction2620 ( m_idLuckMonster, m_idLuckItem ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	if ( !m_bChecked )
		return ;
	if ( !m_bMinor || !m_bMain )
	{
		MphRefuse ( GameDataSetQuery()->GetStr ( 160752 ) ) ;
		return ;
	}
	m_bStone1 = false ;
	m_bStone2 = false ;
	if ( m_nMode == 0 )
	{
		int nAmount = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
			if ( pItem == NULL )
				continue ;
			if ( pItem->IsRebuildLuckGrass () )
			{
				m_strStone1 = pItem->GetName () ;
				m_bStone1 = true ;
				break ;
			}
			if ( pItem->IsRebuildCurseGrass () )
			{
				m_strStone2 = pItem->GetName () ;
				m_bStone2 = true ;
			}
		}
	}
	if ( m_bStone1 )
	{
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_CONFIRM, MPH_ASK_STONE1 ) ;
		m_nStone = 1 ;
		m_strStone = m_strStone1 ;
		return ;
	}
	if ( m_bStone2 )
	{
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_CONFIRM, MPH_ASK_STONE2 ) ;
		m_nStone = 2 ;
		m_strStone = m_strStone2 ;
		return ;
	}
	CDlgMonsterMorph::SendMorph () ;
	CDlgMonsterMorph::OnBtnClose () ;
}

void CDlgMonsterMorph::OnBtnCancel()
{
	CDlgMonsterMorph::ResetMonsters () ;
	CDlgMonsterMorph::OnBtnClose () ;
}

void CDlgMonsterMorph::SetMainInfo()
{
	CItem* pMain = g_objHero.GetItem ( m_idMain ) ;
	if ( pMain == NULL )
		return ;
	m_StaMainName.SetWindowText ( pMain->GetMonsterName () ) ;
	if ( m_nMode == 4 )
	{
		char szText[256] ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 141351 ), pMain->GetData2AC () ) ;
		m_StaMainStar.SetWindowText ( szText ) ;
	}
	else if ( (int)pMain->GetData274 () > 0 || pMain->GetTypeID () % 10 != 0 )
		m_StaMainStar.SetWindowText ( pMain->GetRankName () ) ;
	if ( m_nMode != 0 )
		return ;
	CPet* pPet = g_objHero.GetPetByItemID ( m_idMain ) ;
	if ( pPet == NULL )
	{
		if ( m_idMain != g_objHero.m_Info.dwData90 )
			return ;
		pPet = g_objHero.GetPetByItem ( m_idMain, 0 ) ;
		if ( pPet == NULL )
			return ;
	}
	g_objHero.SendDialogAction ( pPet->GetID (), 0, 6 ) ;
}

void CDlgMonsterMorph::SetMinorInfo()
{
	CItem* pMinor = g_objHero.GetItem ( m_idMinor ) ;
	if ( pMinor == NULL )
		return ;
	m_StaMinorName.SetWindowText ( pMinor->GetMonsterName () ) ;
	if ( m_nMode == 4 )
	{
		char szText[256] ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 141351 ), pMinor->GetData2AC () ) ;
		m_StaMinorStar.SetWindowText ( szText ) ;
		return ;
	}
	if ( (int)pMinor->GetData274 () > 0 || pMinor->GetTypeID () % 10 != 0 )
		m_StaMinorStar.SetWindowText ( pMinor->GetRankName () ) ;
}

BOOL CDlgMonsterMorph::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_MOUSEMOVE )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		CRect rc ;
		m_ImgExpBg.GetWindowRect ( rc ) ;
		if ( ::PtInRect ( rc, pt ) )
		{
			m_bMouseExp = true ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		m_bMouseExp = false ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgMonsterMorph::OnBtnHelp()
{
}

void CDlgMonsterMorph::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgMonsterMorph::SetView()
{
	m_bView = true ;
}

void CDlgMonsterMorph::OnTimer(UINT nIDEvent)
{
	if ( g_objHero.GetPetByItemID ( m_idMain ) )
	{
		CDlgMonsterMorph::SetMainInfo () ;
		::KillTimer ( m_hWnd, MPH_TIMER_PET ) ;
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgMonsterMorph::OnChkCompose()
{
	if ( g_objHero.GetLev () >= 67 )
		CDlgMonsterMorph::ChangeMode ( 7, 0 ) ;
}

void CDlgMonsterMorph::OnChkFigure()
{
	if ( g_objHero.GetLev () >= 67 )
		CDlgMonsterMorph::ChangeMode ( 4, 0 ) ;
}

void CDlgMonsterMorph::OnChkInitial()
{
	if ( g_objHero.GetLev () >= 67 )
		CDlgMonsterMorph::ChangeMode ( 2, 0 ) ;
}

void CDlgMonsterMorph::OnChkLuck()
{
	if ( g_objHero.GetLev () >= 67 )
		CDlgMonsterMorph::ChangeMode ( 3, 0 ) ;
}

void CDlgMonsterMorph::OnChkMain()
{
	CDlgMonsterMorph::ChangeMode ( 0, 0 ) ;
}

void CDlgMonsterMorph::OnChkFit()
{
	if ( g_objHero.GetLev () >= 67 )
		CDlgMonsterMorph::ChangeMode ( 1, 0 ) ;
}

void CDlgMonsterMorph::SelectCheck(int nIndex)
{
	if ( nIndex < 0 || nIndex > 5 )
		return ;
	for ( int i = 0; i <= 5; i++ )
	{
		if ( i == nIndex )
		{
			m_pChk[i]->SetCheckValue ( 1 ) ;
			m_nCheck = i ;
		}
		else
			m_pChk[i]->SetCheckValue ( 0 ) ;
	}
}

void CDlgMonsterMorph::ChangeMode(int nMode, int nParam)
{
	CDlgMonsterMorph::ResetMonsters () ;
	CDlgMonsterMorph::ResetLuck () ;
	CDlgMonsterMorph::SetMode ( nMode, nParam ) ;
	CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_MODE, nMode ) ;
}

void CDlgMonsterMorph::HideControls()
{
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaLuckItemName.SetWindowText ( NULL ) ;
	m_StaLuckName.SetWindowText ( NULL ) ;
	m_StaLuckMonster.SetWindowText ( NULL ) ;
	m_StaLuckItemName.EnableWindow ( false ) ;
	m_StaLuckName.EnableWindow ( false ) ;
	m_StaLuckMonster.EnableWindow ( false ) ;
	m_ImgLuckMonster.EnableWindow ( false ) ;
	m_ImgLuckItem.EnableWindow ( false ) ;
	m_BtnRight.EnableWindow ( false ) ;
	m_BtnLeft.EnableWindow ( false ) ;
	m_ImgExpBg.EnableWindow ( false ) ;
	m_PrgExp.EnableWindow ( false ) ;
	m_StaMain.EnableWindow ( false ) ;
	m_StaMinor.EnableWindow ( false ) ;
	m_StaMainName.EnableWindow ( false ) ;
	m_StaMinorName.EnableWindow ( false ) ;
	m_StaMainStar.EnableWindow ( false ) ;
	m_StaMinorStar.EnableWindow ( false ) ;
	m_BtnMain.EnableWindow ( false ) ;
	m_BtnMinor.EnableWindow ( false ) ;
	m_bChecked = true ;
}

void CDlgMonsterMorph::OnImgLuckMonster()
{
	if ( m_nLuckPage != 1 && m_nLuckPage != 2 && g_bPickUp )
	{
		m_nPick = 1 ;
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_ICON_DROP, MPH_DLG_LUCK ) ;
	}
}

void CDlgMonsterMorph::OnImgLuckItem()
{
	if ( m_nLuckPage != 1 && m_nLuckPage != 2 && g_bPickUp )
	{
		m_nPick = 2 ;
		CDlgMonsterMorph::GetParent ()->PostMessage ( WM_MY_MESSAGE, MPH_ON_ICON_DROP, MPH_DLG_LUCK ) ;
	}
}

BOOL CDlgMonsterMorph::InsertLuckItem(OBJID idItem)
{
	if ( m_nLuckPage == 1 || m_nLuckPage == 2 )
		return false ;
	if ( m_nPick == 1 )
	{
		CDlgMonsterMorph::CallPet ( idItem ) ;
		CPet* pPet = g_objHero.GetPetByItem ( idItem, 0 ) ;
		CItem* pItem = g_objHero.GetItem ( idItem ) ;
		if ( pPet == NULL || pItem == NULL )
			return false ;
		if ( pItem->TestStatus ( 0x40 ) )
		{
			::PostCmd ( CMD_NORMAL + 197, 127332 ) ;
			return false ;
		}
		if ( !pPet->IsMyPet () )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140081 ) ) ;
			return false ;
		}
		int nLuck = pItem->GetTypeLuck () ;
		if ( nLuck < 70 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140080 ) ) ;
			return false ;
		}
		if ( nLuck >= 120 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140092 ) ) ;
			return false ;
		}
		if ( pItem->GetAmountLimit () < 70 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140083 ) ) ;
			return false ;
		}
		if ( pItem->GetTypeID () % 10 == 0 && (int)pItem->GetData274 () <= 0 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140084 ) ) ;
			return false ;
		}
		if ( pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140405 ) ) ;
			return false ;
		}
		m_StaLuckName.SetWindowText ( pItem->GetMonsterName () ) ;
		m_bLuckMonster = true ;
		m_idLuckMonster = idItem ;
		return true ;
	}
	if ( m_nPick == 2 )
	{
		if ( !m_bLuckMonster )
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140085 ) ) ;
			return false ;
		}
		CItem* pMonster = g_objHero.GetItem ( m_idLuckMonster ) ;
		CItem* pItem = g_objHero.GetItem ( idItem ) ;
		int nLuck = 0 ;
		if ( pMonster )
			nLuck = pMonster->GetTypeLuck () ;
		if ( pItem->IsShootingStar () )
		{
			if ( nLuck >= 110 )
			{
				ItemTypeInfo info ;
				if ( CItem::s_ItemData.GetItemTypeInfo ( MPH_LUCK_STONE_HIGH, info ) )
				{
					char szMsg[256] ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140086 ), info.szName.GetString () ) ;
					MphRefuse ( szMsg ) ;
				}
				return false ;
			}
			if ( nLuck < 70 )
			{
				MphRefuse ( GameDataSetQuery()->GetStr ( 140087 ) ) ;
				return false ;
			}
		}
		else if ( pItem->IsDragonHeart () )
		{
			if ( nLuck < 110 )
			{
				if ( nLuck < 70 )
				{
					MphRefuse ( GameDataSetQuery()->GetStr ( 140087 ) ) ;
					return false ;
				}
				ItemTypeInfo info ;
				if ( CItem::s_ItemData.GetItemTypeInfo ( MPH_LUCK_STONE_LOW, info ) )
				{
					char szMsg[256] ;
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140088 ), info.szName.GetString () ) ;
					MphRefuse ( szMsg ) ;
				}
				return false ;
			}
		}
		else
		{
			MphRefuse ( GameDataSetQuery()->GetStr ( 140089 ) ) ;
			return false ;
		}
		m_bMinor = true ;
		m_idLuckItem = idItem ;
		return true ;
	}
	return true ;
}

void CDlgMonsterMorph::CallPet(OBJID idItem)
{
	if ( g_objHero.GetPetByItemID ( idItem ) )
		return ;
	for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
	{
		OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
		if ( idItem == idPetItem )
		{
			g_objHero.UnAttachEudemon ( idPetItem ) ;
			break ;
		}
	}
	int nCalled = g_objHero.GetCallPetAmount () ;
	if ( g_objHero.GetPetItemAmount () + nCalled >= (int)g_objHero.m_dwMaxPetCall )
	{
		CPet* pCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
		if ( pCalled )
		{
			g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
			g_objHero.CallEudenmon ( idItem, 0 ) ;
			return ;
		}
		g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
	}
	g_objHero.CallEudenmon ( idItem, 0 ) ;
}

void CDlgMonsterMorph::ResetLuck()
{
	m_idLuckItem = 0 ;
	m_idLuckMonster = 0 ;
	m_bMinor = false ;
	m_bLuckMonster = false ;
}

void CDlgMonsterMorph::ClearMaskAsk()
{
	m_nMaskAsk = 0 ;
}
