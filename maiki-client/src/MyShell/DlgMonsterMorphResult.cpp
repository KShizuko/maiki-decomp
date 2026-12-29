#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterMorphResult.h"
#include "Hero.h"
#include "Pet.h"
#include "Gamemsg.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include <string>
#include <vector>
#include "SayHello.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	MPR_TEXT_COLOR		= 0xc69608 ;
const int	MPR_MORPH_MODE		= 8 ;
const int	MPR_PACKAGE_HIDE	= 0x165 ;
const int	MPR_PACKAGE_LEVEL	= 80 ;

CDlgMonsterMorphResult::CDlgMonsterMorphResult(CWnd* pParent )
	: CMyDialog(CDlgMonsterMorphResult::IDD, pParent)
{
	m_bResult = false ;
	m_bSuccess = false ;
	m_btData6C = 0 ;
	m_bPackage = false ;
	m_nPackageLevel = 0 ;
	m_bStarEffect = false ;
}


void CDlgMonsterMorphResult::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2058, m_StaSuccess);
	DDX_Control(pDX, 2056, m_StaMain);
	DDX_Control(pDX, 2057, m_StaName);
	DDX_Control(pDX, 2055, m_StaInfo);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2062, m_BtnOk);
	DDX_Control(pDX, 2060, m_StaTitle);
	DDX_Control(pDX, 2053, m_StaHead);
}

BEGIN_MESSAGE_MAP(CDlgMonsterMorphResult, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2062, OnBtnOk)
END_MESSAGE_MAP()

BOOL CDlgMonsterMorphResult::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgMonsterMorphResult::IDD ) ;
	CRect rect;
	CDlgMonsterMorphResult::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnOk.EnableWindow ( false ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140012 ) ) ;
	m_StaMain.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_StaMain.SetFontType ( 2 ) ;
	m_StaMain.SetWindowText ( "" ) ;
	m_StaName.Init ( rect.left, rect.top, 0 ) ;
	m_StaName.SetWindowText ( "" ) ;
	m_StaInfo.Init ( rect.left, rect.top, 0 ) ;
	m_StaInfo.SetWindowText ( "" ) ;
	m_StaSuccess.Init ( rect.left, rect.top, 0 ) ;
	m_StaSuccess.SetWindowText ( "" ) ;
	m_StaHead.Init ( rect.left, rect.top, 1, "PetVrBg" ) ;
	CRect rcCtrl ;
	m_StaHead.GetWindowRect ( rcCtrl ) ;
	m_posRole.x = rcCtrl.left - rect.left ;
	m_posRole.y = rcCtrl.top - rect.top ;
	m_StaInfo.GetWindowRect ( rcCtrl ) ;
	m_posText.x = rcCtrl.left - rect.left ;
	m_posText.y = rcCtrl.top - rect.top ;
	return TRUE;
}

LRESULT CDlgMonsterMorphResult::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( !wParam )
		{
			CDlgMonsterMorphResult::SetStarEffect ( false ) ;
			CDlgMonsterMorphResult::ClearResult () ;
			if ( m_bPackage )
				::PostMessage ( CDlgMonsterMorphResult::GetParent ()->m_hWnd, WM_MY_MESSAGE, MPR_PACKAGE_HIDE, wParam ) ;
		}
		else
		{
			m_btData6C = 0 ;
			m_3dRole.SetIndex ( -1 ) ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
		{
			CDlgMonsterMorphResult::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterMorphResult::SetStarEffect(BOOL bOn)
{
	if ( bOn )
	{
		CItem* pItem = g_objHero.GetItem ( m_idMain, true ) ;
		if ( !pItem )
			return ;
		int nQuality = ( int )pItem->GetData2B0 () ;
		const StarUpInfo* pInfo = RoleDataQueryEx()->GetStarUpInfo ( nQuality / 100 ) ;
		if ( !pInfo || pInfo->nDigit[3] <= 0 )
			return ;
		m_bStarEffect = bOn ;
		m_BtnHelp.ChangeImage ( ( char* )"PublicBtnHelp" ) ;
		m_BtnClose.ChangeImage ( ( char* )"PublicBtnClose" ) ;
		const char* pszStar[4] = { "risestarG", "risestarY", "risestarR", "risestarP" } ;
		m_BtnClose.AddEffect ( pszStar[pInfo->nDigit[3] - 1], true ) ;
	}
	else if ( m_bStarEffect )
	{
		m_BtnHelp.ChangeImage ( ( char* )"PetHatchHelp" ) ;
		m_BtnClose.ChangeImage ( ( char* )"PetHatchClose" ) ;
		m_BtnClose.m_objEffect.Clear () ;
	}
}

BOOL CDlgMonsterMorphResult::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	CPoint posBg = m_Pnt ;
	m_strBg = "PublicBG03" ;
	if ( m_bStarEffect )
	{
		m_strBg = "PetHatchBG1" ;
		posBg.x -= 15 ;
		posBg.y -= 5 ;
	}
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, posBg.x, posBg.y ) ;
	if ( m_nMode == 4 )
	{
		char szTag[256] ;
		CItem* pMain = g_objHero.GetItem ( m_idMain ) ;
		CItem* pMinor = g_objHero.GetItem ( m_idMinor ) ;
		if ( pMain && pMinor )
		{
			strcpy ( szTag, GameDataSetQuery()->GetStr ( 141352 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 60, MPR_TEXT_COLOR, szTag, GameDataSetQuery()->GetStr ( 50000 ), 20 ) ;
			sprintf ( szTag, GameDataSetQuery()->GetStr ( 141353 ), pMain->GetMonsterName (), pMain->GetData2AC () ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 30, m_Pnt.y + 120, MPR_TEXT_COLOR, szTag, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
			sprintf ( szTag, GameDataSetQuery()->GetStr ( 141353 ), pMinor->GetMonsterName (), pMinor->GetData2AC () ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 30, m_Pnt.y + 170, MPR_TEXT_COLOR, szTag, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
		}
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	else
	{
		m_StaHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		CItem* pItem = NULL ;
		if ( m_bResult )
		{
			if ( m_bPackage )
				pItem = g_objHero.GetPackageItem ( m_idMain ) ;
			else
				pItem = g_objHero.GetItem ( m_idMain ) ;
		}
		char szText[256] ;
		if ( pItem )
		{
			CMyPos posRole = { m_posRole.x + m_Pnt.x, m_posRole.y + m_Pnt.y } ;
			m_3dRole.ShowPet ( pItem->GetTypeID () % 10000, posRole ) ;
			int nStr = 0 ;
			float fDelta[7] ;
			if ( m_nMode == 0 || m_nMode == 1 )
			{
				fDelta[0] = ( float ) pItem->GetData2C8 ( 0 ) * 0.01f ;
				fDelta[1] = ( float ) pItem->GetData2C8 ( 1 ) * 0.001f ;
				fDelta[2] = ( float ) pItem->GetData2C8 ( 2 ) * 0.001f ;
				fDelta[3] = ( float ) pItem->GetData2C8 ( 3 ) * 0.001f ;
				fDelta[4] = ( float ) pItem->GetData2C8 ( 4 ) * 0.001f ;
				fDelta[5] = ( float ) pItem->GetData2C8 ( 5 ) * 0.001f ;
				fDelta[6] = ( float ) pItem->GetData2C8 ( 6 ) * 0.001f ;
				nStr = m_nMode ? 140016 : 140057 ;
			}
			else if ( m_nMode == 2 )
			{
				nStr = 140037 ;
				fDelta[0] = ( float ) pItem->GetData2E4 ( 6 ) ;
				fDelta[1] = ( float ) pItem->GetData2E4 ( 0 ) ;
				fDelta[2] = ( float ) pItem->GetData2E4 ( 1 ) ;
				fDelta[3] = ( float ) pItem->GetData2E4 ( 2 ) ;
				fDelta[4] = ( float ) pItem->GetData2E4 ( 3 ) ;
				fDelta[5] = ( float ) pItem->GetData2E4 ( 4 ) ;
				fDelta[6] = ( float ) pItem->GetData2E4 ( 5 ) ;
			}
			CMySize sizeFont ;
			CMyBitmap::GetFontSize ( sizeFont ) ;
			int nPosX = m_posText.x + m_Pnt.x ;
			int nPosY = m_posText.y + m_Pnt.y ;
			int nLine = 0 ;
			if ( m_bSuccess )
			{
				if ( m_nStone & 1 )
				{
					nLine = 1 ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 140054 ), ( LPCTSTR )m_strStone ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + sizeFont.iHeight + 5, MPR_TEXT_COLOR, szText ) ;
				}
				else if ( m_nStone & 2 )
				{
					nLine = 1 ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 160036 ), ( LPCTSTR )m_strStone ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + sizeFont.iHeight + 5, MPR_TEXT_COLOR, szText ) ;
				}
			}
			if ( m_bSuccess && ( m_nMode == 0 || m_nMode == 2 || m_nMode == 1 ) )
			{
				for ( int i = 0; i < 7; i++, nStr++ )
				{
					double dDelta = fDelta[i] ;
					if ( dDelta > 0.00001 )
					{
						nLine++ ;
						if ( m_nMode == 0 )
						{
							sprintf ( szText, GameDataSetQuery()->GetStr ( nStr ) ) ;
							CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
							int nTextWidth = strlen ( szText ) * sizeFont.iWidth ;
							int nDiceWidth = 0 ;
							IAni* pDice = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DICE", EXIGENCE_IMMEDIATE ) ;
							if ( pDice )
							{
								CMyBitmap* pBmp = pDice->GetFrame ( 0 ) ;
								if ( pBmp )
								{
									int nBmpHeight = pBmp->GetHeight () ;
									CRect rcSrc ;
									rcSrc.right = pBmp->GetWidth () ;
									rcSrc.left = 0 ;
									rcSrc.top = 0 ;
									rcSrc.bottom = nBmpHeight ;
									pDice->ShowEx ( ( short )g_objHero.m_wData4F44[i], nPosX + nTextWidth,
													nPosY + nLine * sizeFont.iHeight * 3 / 2 - 2, rcSrc, pBmp->GetWidth (), pBmp->GetHeight () ) ;
									nDiceWidth = pBmp->GetWidth () ;
								}
							}
							sprintf ( szText, GameDataSetQuery()->GetStr ( 140064 ), dDelta ) ;
							CMyBitmap::ShowString ( m_posText.x + nDiceWidth + nTextWidth + m_Pnt.x + 1, nPosY + nLine * sizeFont.iHeight * 3 / 2,
													MPR_TEXT_COLOR, szText ) ;
						}
						else if ( m_nMode == 2 || m_nMode == 1 )
						{
							sprintf ( szText, GameDataSetQuery()->GetStr ( nStr ), dDelta ) ;
							CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
						}
					}
				}
			}
			if ( m_nMode == 0 || m_nMode == 2 || m_nMode == 1 )
			{
				int nLevel = 0 ;
				if ( !m_bPackage )
				{
					__int64 i64Next = 0 ;
					__int64 i64Exp = 0 ;
					CPet* pPet = g_objHero.GetPetByItem ( pItem->GetID (), 0 ) ;
					if ( pPet )
					{
						i64Next = g_objHero.GetNextLevelExp ( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData31C : 1, pPet->GetLev () ) ;
						i64Exp = pPet->GetExp () ;
					}
					nLevel = ( int )( i64Exp / ( i64Next + 1 ) ) + m_nLevel ;
				}
				else
				{
					if ( ( DWORD )m_nPackageLevel >= MPR_PACKAGE_LEVEL )
						nLevel = m_nPackageLevel ;
					else if ( ( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData80 : 0 ) / 100000 < MPR_PACKAGE_LEVEL )
						nLevel = MPR_PACKAGE_LEVEL ;
					else
						nLevel = ( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData80 : 0 ) / 100000 ;
				}
				if ( m_bSuccess )
				{
					CRect rcSuccess ;
					m_StaSuccess.GetWindowRect ( rcSuccess ) ;
					CDlgMonsterMorphResult::ScreenToClient ( rcSuccess ) ;
					int nY = rcSuccess.top + m_Pnt.y ;
					int nX = rcSuccess.left + m_Pnt.x ;
					DWORD idType = pItem->GetTypeID () ;
					int nBound = RoleDataQueryEx()->GetMergeInfo ( idType ) + ( int )( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData14 : 0 ) ;
					if ( m_nRebirth >= nBound )
						sprintf ( szText, GameDataSetQuery()->GetStr ( 140094 ), ( int )pItem->GetData2B0 () - m_nQuality ) ;
					else
						sprintf ( szText, GameDataSetQuery()->GetStr ( 140023 ), ( int )pItem->GetData2B0 () - m_nQuality ) ;
					CMyBitmap::ShowString ( nX, nY, MPR_TEXT_COLOR, szText ) ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 140024 ), pItem->GetMonsterName (), nLevel ) ;
					CMyBitmap::ShowString ( nX, nY + sizeFont.iHeight + 5, MPR_TEXT_COLOR, szText ) ;
				}
				else
				{
					DWORD idType = pItem->GetTypeID () ;
					int nBound = RoleDataQueryEx()->GetMergeInfo ( idType ) + ( int )( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData14 : 0 ) ;
					if ( m_nRebirth >= nBound )
						strcpy ( szText, GameDataSetQuery()->GetStr ( 140095 ) ) ;
					else
						strcpy ( szText, GameDataSetQuery()->GetStr ( 140025 ) ) ;
					char szAll[256] ;
					strcpy ( szAll, szText ) ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 140024 ), pItem->GetMonsterName (), nLevel ) ;
					strcat ( szAll, szText ) ;
					std::vector<std::string> setLine ;
					CutText ( std::string ( szAll ), 14, &setLine ) ;
					for ( UINT j = 0; j < setLine.size (); j++ )
						CMyBitmap::ShowString ( nPosX, nPosY + (int)j * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, setLine[j].c_str () ) ;
				}
			}
			else if ( m_nMode == 3 )
			{
				strcpy ( szText, GameDataSetQuery()->GetStr ( 140065 ) ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
				nLine += 2 ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 140066 ), pItem->GetTypeLuck () - m_nLuck ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
				nLine += 2 ;
				DWORD idType = pItem->GetTypeID () ;
				int nBound = RoleDataQueryEx()->GetMergeInfo ( idType ) + ( int )( pItem->m_pEudemonInfo ? pItem->m_pEudemonInfo->m_dwData14 : 0 ) ;
				if ( m_nRebirth >= nBound )
					strcpy ( szText, GameDataSetQuery()->GetStr ( 140096 ) ) ;
				else
					strcpy ( szText, GameDataSetQuery()->GetStr ( 140067 ) ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
				nLine += 2 ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 140068 ), pItem->GetMonsterName () ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + nLine * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 140069 ) ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + ( nLine + 1 ) * sizeFont.iHeight * 3 / 2, MPR_TEXT_COLOR, szText ) ;
			}
		}
		m_StaMain.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.ShowEffect () ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterMorphResult::OnBtnOk()
{
	CDlgMonsterMorphResult::ClearResult () ;
	CDlgMonsterMorphResult::OnBtnClose () ;
}

void CDlgMonsterMorphResult::ClearResult()
{
	CItem* pItem = g_objHero.GetItem ( m_idMain ) ;
	if ( pItem )
	{
		for ( int i = 0; i < 7; i++ )
			pItem->SetData2C8 ( i, 0 ) ;
		pItem->SetData2E4 ( 6, 0 ) ;
		for ( int k = 0; k < 6; k++ )
			pItem->SetData2E4 ( k, 0 ) ;
	}
	m_bResult = false ;
	m_nPackageLevel = 0 ;
}

void CDlgMonsterMorphResult::SetResult(int nMode, BOOL bSuccess, int nLevel, int nQuality, int nStone, CString strStone, int nLuck,
									   OBJID idMain, OBJID idMinor, int nRebirth, BOOL bPackage, int nPackageLevel)
{
	m_bPackage = bPackage ;
	CItem* pItem = NULL ;
	if ( bPackage )
	{
		pItem = g_objHero.GetPackageItem ( idMain ) ;
		m_nPackageLevel = nPackageLevel ;
	}
	else
		pItem = g_objHero.GetItem ( idMain ) ;
	if ( pItem == NULL )
		return ;
	m_nMode = nMode ;
	m_nQuality = nQuality ;
	m_nLevel = nLevel ;
	m_bSuccess = bSuccess ;
	m_bResult = true ;
	m_nStone = nStone ;
	m_strStone = strStone ;
	m_nLuck = nLuck ;
	m_idMain = idMain ;
	m_idMinor = idMinor ;
	m_nRebirth = nRebirth ;
	if ( m_nQuality / 100 != ( int )pItem->GetData2B0 () / 100 )
		CDlgMonsterMorphResult::SetStarEffect ( true ) ;
	if ( bSuccess )
	{
		char szMsg[255] = "" ;
		if ( m_nStone & 1 )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141354 ), ( LPCTSTR )m_strStone ) ;
			g_objGameMsg.AddMsg ( szMsg, 2005, 0xff0000, 0, 0 ) ;
			CPet* pPet = g_objHero.GetPetByItemID ( m_idMain ) ;
			if ( pPet && !pPet->m_objEffect.TestEffect ( "LuckBB" ) )
				pPet->m_objEffect.Add ( "LuckBB", 0, 0, pPet->GetLook (), 0 ) ;
		}
		else if ( m_nStone & 2 )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160035 ), ( LPCTSTR )m_strStone ) ;
			g_objGameMsg.AddMsg ( szMsg, 2005, 0xff0000, 0, 0 ) ;
		}
	}
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	m_BtnOk.EnableWindow ( m_nMode == 4 ) ;
}

void CDlgMonsterMorphResult::OnBtnClose()
{
	::PostCmd ( CMD_NORMAL + 199, MPR_MORPH_MODE ) ;
	CDlgMonsterMorphResult::EnableWindow ( false ) ;
}

void CDlgMonsterMorphResult::OnBtnHelp()
{
}
