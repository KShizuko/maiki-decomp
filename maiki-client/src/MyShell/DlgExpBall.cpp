#include "stdafx.h"
#include "myshell.h"
#include "DlgExpBall.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "GameMsg.h"
#include "3dgamemap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	EXB_ON_ICON_DROP	= 0x13 ;
const int	EXB_DLG_EXPBALL		= 0x61 ;
const int	EXB_CMD_TIMES		= CMD_NORMAL + 197 ;
const int	EXB_TIMES_STR		= 0x22476 ;
const int	EXB_ON_OPEN_MONSTER	= 0x146 ;
const OBJID	EXB_EUDEMON_CLASS	= 107 ;

CDlgExpBall::CDlgExpBall(CWnd* pParent )
	: CMyDialog(CDlgExpBall::IDD, pParent)
{
	m_bTarget = false ;
	m_bBall = false ;
	m_nPickTarget = 0 ;
	m_nData120 = 0 ;
	m_bSpecialBall = false ;
}


void CDlgExpBall::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2158, m_StaTitle);
	DDX_Control(pDX, 2157, m_BtnSwitch);
	DDX_Control(pDX, 2148, m_Sta2148);
	DDX_Control(pDX, 2147, m_StaBallExp);
	DDX_Control(pDX, 2153, m_Sta2153);
	DDX_Control(pDX, 2155, m_ImgRole);
	DDX_Control(pDX, 2156, m_ImgBall);
	DDX_Control(pDX, 2146, m_StaName);
	DDX_Control(pDX, 2154, m_StaResult);
	DDX_Control(pDX, 2150, m_Sta2150);
	DDX_Control(pDX, 2149, m_StaTimes);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2151, m_BtnOk);
	DDX_Control(pDX, 2152, m_BtnCancel);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgExpBall, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2152, OnBtnCancel)
	ON_BN_CLICKED(2151, OnBtnOk)
	ON_BN_CLICKED(2156, OnImgBall)
	ON_BN_CLICKED(2155, OnImgRole)
	ON_BN_CLICKED(2157, OnBtnSwitch)
END_MESSAGE_MAP()

LRESULT CDlgExpBall::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			m_bSpecialBall = false ;
			m_idPet = 0 ;
		}
		else
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgExpBall::OnBtnClose () ;
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgExpBall::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_StaBallExp.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_Sta2153.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2153.SetFontType ( 2 ) ;
	m_Sta2153.SetWindowText ( GameDataSetQuery()->GetStr ( 140300 ) ) ;
	m_ImgRole.Init ( rect.left, rect.top, "PetVrBg", BG_IMAGE, -1, "NULL" ) ;
	m_ImgBall.Init ( rect.left, rect.top, "SmeltSash", BG_IMAGE, -1, "NULL" ) ;
	m_StaTimes.Init ( rect.left, rect.top, 3 ) ;
	m_StaTimes.SetFontType ( 2 ) ;
	m_Sta2150.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2150.SetFontType ( 2 ) ;
	m_Sta2150.SetWindowText ( GameDataSetQuery()->GetStr ( 140302 ) ) ;
	m_StaResult.Init ( rect.left, rect.top, 3 ) ;
	m_StaResult.SetFontType ( 2 ) ;
	m_Sta2148.Init ( rect.left, rect.top ) ;
	m_BtnSwitch.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_StaTitle.Init ( rect.left, rect.top ) ;
	m_StaTitle.SetWindowText ( "" ) ;
	m_StaTitle.SetFontColor ( 0xC69608 ) ;

	CRect rectRole ;
	::GetWindowRect ( m_ImgRole.m_hWnd, rectRole ) ;
	m_RolePnt.x = rectRole.left - rect.left ;
	m_RolePnt.y = rectRole.top - rect.top ;

	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgExpBall::OnBtnClose()
{
	CMyDialog::EnableWindow ( false ) ;
}

void CDlgExpBall::OnBtnCancel()
{
	CDlgExpBall::OnBtnClose () ;
}

void CDlgExpBall::OnBtnOk()
{
	if ( !m_bTarget || !m_bBall )
		return ;
	char szMsg[256] ;
	if ( m_nMode == 0 )
	{
		m_i64Exp = g_objHero.GetExp () ;
		g_objHero.SendItemAction ( g_objHero.GetID (), m_idBall, 1, m_nData120 ) ;
	}
	else if ( m_nMode == 1 )
	{
		CPet* pPet = g_objHero.GetPetByItem ( m_idPet, 0 ) ;
		if ( pPet != NULL )
		{
			WORD wTimes = g_objHero.m_wData5244 ;
			g_objHero.GetItem ( m_idBall, true ) ;
			if ( !m_bSpecialBall && wTimes >= 5 )
			{
				CDlgExpBall::OnBtnClose () ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140307 ), pPet->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
				return ;
			}
			g_objHero.SendItemAction ( pPet->GetID (), m_idBall, 1, m_nData120 ) ;
		}
	}
	m_StaResult.SetWindowText ( NULL ) ;
	m_StaBallExp.SetWindowText ( NULL ) ;
	m_StaTimes.SetWindowText ( NULL ) ;
	m_bResult = false ;
	m_bBall = false ;
	m_bSpecialBall = false ;
}

void CDlgExpBall::QueryExp()
{
	if ( !m_bTarget || !m_bBall )
		return ;
	if ( m_nMode == 0 )
	{
		g_objHero.SendItemAction ( g_objHero.GetID (), m_idBall, 0, 0 ) ;
	}
	else if ( m_nMode == 1 )
	{
		CPet* pPet = g_objHero.GetPetByItem ( m_idPet, 0 ) ;
		if ( pPet != NULL )
			g_objHero.SendItemAction ( pPet->GetID (), m_idBall, 0, 0 ) ;
	}
}

void CDlgExpBall::OnImgBall()
{
	if ( g_bPickUp )
	{
		m_nPickTarget = 2 ;
		CDlgExpBall::GetParent ()->PostMessage ( WM_MY_MESSAGE, EXB_ON_ICON_DROP, EXB_DLG_EXPBALL ) ;
	}
}

void CDlgExpBall::OnImgRole()
{
	if ( g_bPickUp )
	{
		m_nPickTarget = 1 ;
		CDlgExpBall::GetParent ()->PostMessage ( WM_MY_MESSAGE, EXB_ON_ICON_DROP, EXB_DLG_EXPBALL ) ;
	}
}

void CDlgExpBall::ResetInfo()
{
	m_StaResult.SetWindowText ( NULL ) ;
	m_StaTimes.SetWindowText ( NULL ) ;
	m_bResult = false ;
	if ( m_nMode == 0 && !m_bSpecialBall )
	{
		g_objHero.SendItemAction ( g_objHero.GetID (), 1, 2, 0 ) ;
		return ;
	}
	m_StaName.SetWindowText ( NULL ) ;
}

void CDlgExpBall::SetType(int nMode, int nData)
{
	m_nMode = nMode ;
	m_nData120 = nData ;
	EnableWindow ( true ) ;
	CDlgExpBall::ResetInfo () ;
	m_StaBallExp.SetWindowText ( NULL ) ;
	if ( nMode == 0 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160042 ) ) ;
		m_bTarget = true ;
		m_bBall = false ;
		m_StaName.SetWindowText ( g_objHero.GetName () ) ;
	}
	else if ( nMode == 1 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160043 ) ) ;
		m_bTarget = false ;
		m_bBall = false ;
		CDlgExpBall::GetParent ()->PostMessage ( WM_MY_MESSAGE, EXB_ON_OPEN_MONSTER, 0 ) ;
	}
}

BOOL CDlgExpBall::DropItem(OBJID idItem)
{
	if ( m_nPickTarget == 1 )
	{
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( m_nMode == 0 && ( pItem->GetTypeID () % 10000000 ) / 10000 != EXB_EUDEMON_CLASS )
			return true ;
		m_nMode = 1 ;
		char szTitle[256] = "" ;
		strcpy ( szTitle, GameDataSetQuery()->GetStr ( 160043 ) ) ;
		m_StaTitle.SetWindowText ( szTitle ) ;
		CPet* pPet = g_objHero.GetPetByItem ( idItem, 0 ) ;
		if ( pPet == NULL || !pPet->IsMyPet () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140002 ) ) ;
			return false ;
		}
		int nHeroX, nHeroY ;
		g_objHero.GetPos ( nHeroX, nHeroY ) ;
		CMyPos posHero = { nHeroX, nHeroY } ;
		if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
		{
			if ( g_objHero.GetPetByItemID ( pPet->GetItemID () ) == NULL )
			{
				for ( int i = 0 ; i < g_objHero.GetPetItemAmount () ; i++ )
				{
					OBJID idAttached = g_objHero.GetPetItemID ( i ) ;
					if ( pPet->GetItemID () == idAttached )
					{
						g_objHero.UnAttachEudemon ( idAttached ) ;
						break ;
					}
				}
				if ( g_objHero.GetPetItemAmount () + g_objHero.GetCallPetAmount () < ( int )g_objHero.m_dwMaxPetCall )
				{
					g_objHero.CallEudenmon ( pPet->GetItemID (), 0 ) ;
				}
				else
				{
					CPet* pCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
					if ( pCalled != NULL )
						g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
					else
						g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
					g_objHero.CallEudenmon ( pPet->GetItemID (), 0 ) ;
				}
			}
		}
		else if ( g_objHero.GetPetRole ( pPet->GetID () ) == NULL )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140404 ) ) ;
			return false ;
		}
		pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem != NULL )
		{
			if ( pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140405 ) ) ;
				return false ;
			}
			CDlgExpBall::SetTimes () ;
			m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
			if ( !m_bSpecialBall )
				g_objHero.SendItemAction ( pPet->GetID (), 1, 2, 0 ) ;
			m_bTarget = true ;
			m_idPet = idItem ;
		}
	}
	else if ( m_nPickTarget == 2 )
	{
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem == NULL || !pItem->IsExpball () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140304 ) ) ;
			return false ;
		}
		if ( ( int )pItem->GetData318 () < 1000000 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142260 ) ) ;
			return false ;
		}
		m_bBall = true ;
		char szMsg[256] ;
		int nPoint = ( int )pItem->GetData318 () ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140305 ), ( double )nPoint * 0.0001f ) ;
		m_StaBallExp.SetWindowText ( szMsg ) ;
		m_idBall = idItem ;
		if ( pItem->IsSpecialExpball () )
		{
			m_bSpecialBall = true ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160079 ), GameDataSetQuery()->GetStr ( 160077 ) ) ;
			m_StaTimes.SetWindowText ( szMsg ) ;
		}
		else
			m_bSpecialBall = false ;
		if ( !m_bSpecialBall )
		{
			if ( m_nMode == 0 )
			{
				g_objHero.SendItemAction ( g_objHero.GetID (), 1, 2, 0 ) ;
			}
			else if ( m_nMode == 1 )
			{
				CPet* pPet = g_objHero.GetPetByItem ( m_idPet, 0 ) ;
				if ( pPet != NULL )
					g_objHero.SendItemAction ( pPet->GetID (), 1, 2, 0 ) ;
			}
		}
	}
	CDlgExpBall::QueryExp () ;
	return true ;
}

BOOL CDlgExpBall::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return FALSE ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_Sta2153.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgRole.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBall.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSwitch.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;

		CRect rect ;
		::GetWindowRect ( m_Sta2148.m_hWnd, rect ) ;
		CDlgExpBall::ScreenToClient ( rect ) ;
		if ( m_bTarget )
		{
			if ( m_nMode == 0 )
			{
				CMyPos posRole ;
				posRole.x = rect.left + m_Pnt.x ;
				posRole.y = m_Pnt.y + rect.bottom ;
				g_objHero.m_objDummy.ShowDummy ( posRole, 100, 0, 30 ) ;
			}
			else if ( m_nMode == 1 )
			{
				CItem* pItem = g_objHero.GetItem ( m_idPet, true ) ;
				if ( pItem != NULL )
				{
					CMyPos posPet ;
					posPet.x = m_RolePnt.x + m_Pnt.x ;
					posPet.y = m_RolePnt.y + m_Pnt.y ;
					m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, 0, 0, 0, 1.0f ) ;
				}
			}
		}
		m_StaBallExp.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_bBall )
		{
			::GetWindowRect ( m_ImgBall.m_hWnd, rect ) ;
			CDlgExpBall::ScreenToClient ( rect ) ;
			int nX = rect.left + m_Pnt.x ;
			int nY = m_Pnt.y + rect.top ;
			CItem* pItem = g_objHero.GetItem ( m_idBall, false ) ;
			if ( pItem != NULL )
			{
				char szTitle[52] ;
				const char* pszTitle = NULL ;
				if ( m_bSpecialBall == 0 )
				{
					int nLevel = ( int )pItem->GetData318 () / 10000 ;
					if ( nLevel < 25 )
						pszTitle = "EXPball00" ;
					else if ( nLevel < 50 )
						pszTitle = "EXPball25" ;
					else if ( nLevel < 75 )
						pszTitle = "EXPball50" ;
					else if ( nLevel < 100 )
						pszTitle = "EXPball75" ;
					else
						pszTitle = "EXPball100" ;
				}
				else if ( m_bSpecialBall == 1 )
				{
					int nLevel = ( int )pItem->GetData318 () / 10000 ;
					if ( nLevel < 25 )
						pszTitle = "ball00" ;
					else if ( nLevel < 50 )
						pszTitle = "ball25" ;
					else if ( nLevel < 75 )
						pszTitle = "ball50" ;
					else if ( nLevel < 100 )
						pszTitle = "ball75" ;
					else
						pszTitle = "ball100" ;
				}
				if ( pszTitle != NULL )
				{
					strcpy ( szTitle, pszTitle ) ;
					IAni* pBallAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szTitle, EXIGENCE_IMMEDIATE ) ;
					if ( pBallAni != NULL )
						pBallAni->ShowEx ( 0, nX + rect.Width () / 2 - 32, nY + rect.Height () / 2 - 32, NULL, 64, 64 ) ;
				}
			}
		}
		m_StaTimes.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bResult )
		{
			m_StaResult.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_Sta2150.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return TRUE ;
}

void CDlgExpBall::SetTimes()
{
	if ( !m_bCreated )
		return ;
	char szMsg[255] = "" ;
	if ( m_bSpecialBall == 0 )
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140301 ), g_objHero.m_wData5244 ) ;
	else if ( m_bSpecialBall == 1 )
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160079 ), GameDataSetQuery()->GetStr ( 160077 ) ) ;
	m_StaTimes.SetWindowText ( szMsg ) ;
}

void CDlgExpBall::SetExpResult()
{
	int nLevel = 0 ;
	double dPercent = 0 ;
	if ( m_nMode == 0 )
	{
		nLevel = g_objHero.GetLev () ;
		__int64 i64Next = g_objHero.GetNextLevelExp ( 0, g_objHero.GetLev () ) ;
		__int64 i64Exp = g_objHero.GetExp () ;
		if ( i64Next != 0 )
			dPercent = ( double )i64Exp / ( double )i64Next ;
	}
	else if ( m_nMode == 1 )
	{
		CItem* pItem = g_objHero.GetItem ( m_idPet, true ) ;
		if ( pItem != NULL )
		{
			nLevel = pItem->GetAmountLimit () ;
			__int64 i64Next = g_objHero.GetNextLevelExp ( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData31C : 1, nLevel ) ;
			if ( i64Next != 0 )
			{
				__int64 i64Exp = 0 ;
				if ( pItem->QueryEudemonInfo () )
					i64Exp = ( ( __int64 )pItem->QueryEudemonInfo ()->m_dwData34 << 32 ) | pItem->QueryEudemonInfo ()->m_dwData30 ;
				dPercent = ( double )Int64MulDiv ( i64Exp, i64Next, 100000 ) * 0.00001 ;
			}
		}
	}
	char szMsg[256] ;
	unsigned __int64 u64Add = g_objHero.m_dwData5240 ;
	int nNewLevel = ( WORD )g_objHero.m_wData523C + nLevel ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140303 ),
			  nLevel + dPercent,
			  nNewLevel + ( double )( __int64 )u64Add * 0.00001f ) ;
	m_StaResult.SetWindowText ( szMsg ) ;
	g_objHero.GetItem ( m_idBall, true ) ;
	if ( !m_bSpecialBall && g_objHero.m_wData5244 == 5 && m_nMode == 0 )
		::PostCmd ( EXB_CMD_TIMES, EXB_TIMES_STR ) ;
	m_bResult = true ;
}

void CDlgExpBall::OnBtnSwitch()
{
	if ( m_nMode == 1 )
	{
		char szTitle[255] = "" ;
		m_nMode = 0 ;
		m_bTarget = true ;
		CDlgExpBall::ResetInfo () ;
		CDlgExpBall::SetTimes () ;
		strcpy ( szTitle, GameDataSetQuery()->GetStr ( 160042 ) ) ;
		m_StaTitle.SetWindowText ( szTitle ) ;
		m_StaName.SetWindowText ( g_objHero.GetName () ) ;
		CDlgExpBall::QueryExp () ;
	}
	else if ( m_nMode == 0 )
	{
		m_nMode = 1 ;
		char szTitle[255] = "" ;
		strcpy ( szTitle, GameDataSetQuery()->GetStr ( 160043 ) ) ;
		m_StaTitle.SetWindowText ( szTitle ) ;
		m_StaTimes.SetWindowText ( "" ) ;
		CDlgExpBall::ResetInfo () ;
		if ( m_idPet != 0 )
		{
			CItem* pItem = g_objHero.GetItem ( m_idPet, true ) ;
			if ( pItem != NULL && ( pItem->GetTypeID () % 10000000 ) / 10000 == EXB_EUDEMON_CLASS )
				m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
			CDlgExpBall::SetTimes () ;
			CPet* pPet = g_objHero.GetPetByItem ( m_idPet, 0 ) ;
			if ( pPet != NULL )
				g_objHero.SendItemAction ( pPet->GetID (), 1, 2, 0 ) ;
			CDlgExpBall::QueryExp () ;
		}
		CDlgExpBall::GetParent ()->PostMessage ( WM_MY_MESSAGE, EXB_ON_OPEN_MONSTER, 0 ) ;
	}
}

void CDlgExpBall::SetSpecialBall(int nSpecial)
{
	if ( nSpecial == 0 )
		m_bSpecialBall = nSpecial ;
	else if ( nSpecial == 1 )
		m_bSpecialBall = nSpecial ;
}

void CDlgExpBall::DropBall(OBJID idItem)
{
	m_nPickTarget = 2 ;
	CDlgExpBall::DropItem ( idItem ) ;
}
