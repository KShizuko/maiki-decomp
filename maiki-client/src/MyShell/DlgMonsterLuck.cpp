#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterLuck.h"
#include "Hero.h"
#include "Pet.h"
#include "ItemData.h"
#include "Gamemsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	LCK_ON_ICON_DROP	= 0x13 ;
const int	LCK_DLG_LUCK		= 0x64 ;

CDlgMonsterLuck::CDlgMonsterLuck(CWnd* pParent )
	: CMyDialog(CDlgMonsterLuck::IDD, pParent)
{
	m_nPick = 0;
	CDlgMonsterLuck::ResetCompose () ;
}


void CDlgMonsterLuck::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2233, m_StaItemName);
	DDX_Control(pDX, 2232, m_StaMonsterName);
	DDX_Control(pDX, 2231, m_StaMonster);
	DDX_Control(pDX, 2040, m_ImgItem);
	DDX_Control(pDX, 2230, m_ImgMonster);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMonsterLuck, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2230, OnImgMonster)
	ON_BN_CLICKED(2040, OnImgItem)
END_MESSAGE_MAP()

LRESULT CDlgMonsterLuck::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
			m_StaItemName.SetWindowText ( "" ) ;
			m_StaMonsterName.SetWindowText ( "" ) ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
		{
			CDlgMonsterLuck::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterLuck::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterLuck::GetDlgRect(rect);

	m_StaItemName.Init ( rect.left, rect.top, 3 ) ;
	m_StaItemName.SetFontType ( 2 ) ;
	m_StaMonsterName.Init ( rect.left, rect.top, 3 ) ;
	m_StaMonsterName.SetFontType ( 2 ) ;
	m_StaMonster.Init ( rect.left, rect.top, 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140090 ) ) ;
	m_ImgMonster.Init ( rect.left, rect.top, "PetVrBg", BG_IMAGE ) ;
	m_ImgItem.Init ( rect.left, rect.top, "SmeltSash", BG_IMAGE ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgMonsterLuck::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaItemName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMonsterName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMonster.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rcItem ;
	m_ImgItem.GetWindowRect ( rcItem ) ;
	CDlgMonsterLuck::ScreenToClient ( rcItem ) ;
	if ( m_nMode == 0 )
	{
		m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bItem )
		{
			CItem* pItem = g_objHero.GetItem ( m_idItem ) ;
			if ( pItem )
			{
				char szIcon[256] = "" ;
				sprintf ( szIcon, "%u", pItem->GetTypeID () ) ;
				IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( pItem->GetTypeID (), 0 ) ;
				if ( pIcon == NULL )
					return false ;
				CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
				if ( pBmp == NULL )
					return false ;
				int nWidth, nHeight ;
				pBmp->GetSize ( nWidth, nHeight ) ;
				int nHalfWidth = pBmp->GetWidth () / 2 ;
				int nX = ( rcItem.right - rcItem.left ) / 2 - nHalfWidth + rcItem.left + m_Pnt.x ;
				int nHalfHeight = pBmp->GetHeight () / 2 ;
				int nY = ( rcItem.bottom - rcItem.top ) / 2 - nHalfHeight + m_Pnt.y + rcItem.top ;
				pBmp->ShowEx ( nX, nY, NULL, nWidth / 2, nHeight / 2 ) ;
			}
		}
	}
	else if ( m_nMode == 1 )
	{
		int nX = rcItem.left + m_Pnt.x ;
		int nY = rcItem.top + m_Pnt.y ;
		char szText[256] ;
		if ( m_bSuccess )
		{
			strcpy ( szText, GameDataSetQuery()->GetStr ( 141200 ) ) ;
			CMyBitmap::ShowString ( nX, nY, 0xc69608, szText ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 141201 ) ) ;
			CMyBitmap::ShowString ( nX, nY + 25, 0xc69608, szText ) ;
		}
		else
		{
			CItem* pMonster = g_objHero.GetItem ( m_idMonster ) ;
			if ( pMonster )
			{
				int nLuck = pMonster->GetTypeLuck () ;
				if ( nLuck >= 100 )
				{
					strcpy ( szText, GameDataSetQuery()->GetStr ( 141202 ) ) ;
					CMyBitmap::ShowString ( nX, nY, 0xc69608, szText ) ;
					strcpy ( szText, GameDataSetQuery()->GetStr ( 141203 ) ) ;
					CMyBitmap::ShowString ( nX, nY + 25, 0xc69608, szText ) ;
				}
				else if ( nLuck >= 70 )
				{
					strcpy ( szText, GameDataSetQuery()->GetStr ( 141202 ) ) ;
					CMyBitmap::ShowString ( nX, nY, 0xc69608, szText ) ;
				}
			}
		}
	}

	CRect rcMonster ;
	m_StaMonster.GetWindowRect ( rcMonster ) ;
	CDlgMonsterLuck::ScreenToClient ( rcMonster ) ;
	if ( m_bMonster )
	{
		CItem* pMonster = g_objHero.GetItem ( m_idMonster ) ;
		if ( pMonster )
		{
			CMyPos posMonster = { rcMonster.left + m_Pnt.x, rcMonster.top + m_Pnt.y } ;
			m_3dMonster.ShowPet ( pMonster->GetTypeID () % 10000, posMonster ) ;
		}
	}
	return true ;
}

void CDlgMonsterLuck::OnBtnCancel()
{
	CDlgMonsterLuck::OnBtnClose () ;
}

void CDlgMonsterLuck::OnBtnClose()
{
	CDlgMonsterLuck::ResetCompose () ;
	EnableWindow ( false ) ;
}

void CDlgMonsterLuck::OnBtnOk()
{
	if ( m_nMode == 0 )
	{
		if ( m_bItem && m_bMonster )
		{
			g_objHero.SendAction2620 ( m_idMonster, m_idItem ) ;
			EnableWindow ( false ) ;
		}
		return ;
	}
	if ( m_nMode == 1 )
		CDlgMonsterLuck::OnBtnClose () ;
	EnableWindow ( false ) ;
}

void CDlgMonsterLuck::ResetCompose()
{
	m_idItem = 0 ;
	m_idMonster = 0 ;
	m_bItem = false ;
	m_bMonster = false ;
}

void CDlgMonsterLuck::OnImgMonster()
{
	if ( m_nMode != 1 && g_bPickUp )
	{
		m_nPick = 1 ;
		CDlgMonsterLuck::GetParent ()->PostMessage ( WM_MY_MESSAGE, LCK_ON_ICON_DROP, LCK_DLG_LUCK ) ;
	}
}

void CDlgMonsterLuck::OnImgItem()
{
	if ( m_nMode != 1 && g_bPickUp )
	{
		m_nPick = 2 ;
		CDlgMonsterLuck::GetParent ()->PostMessage ( WM_MY_MESSAGE, LCK_ON_ICON_DROP, LCK_DLG_LUCK ) ;
	}
}
