#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterDrop.h"

#include "Hero.h"
#include "Item.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DRP_ON_MONSTER_DROP		= 0x9E ;
const int	DRP_MSG_DROP			= 0x9F ;
const int	DRP_MSG_BOUND			= 0x171 ;

CDlgMonsterDrop::CDlgMonsterDrop(CWnd* pParent )
	: CMyDialog(CDlgMonsterDrop::IDD, pParent)
{
	m_nMonster = 0 ;
}


void CDlgMonsterDrop::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2185, m_ImgMood);
	DDX_Control(pDX, 2184, m_StaHead);
	DDX_Control(pDX, 2181, m_StaRace);
	DDX_Control(pDX, 2180, m_StaQuality);
	DDX_Control(pDX, 2176, m_StaName2);
	DDX_Control(pDX, 2178, m_StaLevel);
	DDX_Control(pDX, 2177, m_StaIdent);
	DDX_Control(pDX, 2183, m_BtnType);
	DDX_Control(pDX, 2182, m_BtnTurnR);
	DDX_Control(pDX, 2175, m_BtnTurnL);
	DDX_Control(pDX, 2174, m_StaName);
	DDX_Control(pDX, 2173, m_ImgBg);
	DDX_Control(pDX, 2043, m_BtnOk);
	DDX_Control(pDX, 2044, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMonsterDrop, CMyDialog)
	ON_BN_CLICKED(2044, OnBtnCancel)
	ON_BN_CLICKED(2043, OnBtnOk)
END_MESSAGE_MAP()

void CDlgMonsterDrop::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgMonsterDrop::OnBtnOk()
{
	CItem* pItem = g_objHero.GetItemByIndex ( m_nMonster, PACKAGE_PET ) ;
	if ( pItem == NULL )
	{
		EnableWindow ( false ) ;
		return ;
	}
	if ( pItem->HasRank () )
		CDlgMonsterDrop::GetParent ()->PostMessage ( WM_MY_MESSAGE, DRP_ON_MONSTER_DROP, -2 ) ;
	else if ( (BYTE)pItem->GetData2E4 ( 7 ) & 8 )
		CDlgMonsterDrop::GetParent ()->PostMessage ( WM_MY_MESSAGE, DRP_MSG_BOUND, 0 ) ;
	else
		CDlgMonsterDrop::GetParent ()->PostMessage ( WM_MY_MESSAGE, DRP_MSG_DROP, 0 ) ;
	EnableWindow ( false ) ;
}

LRESULT CDlgMonsterDrop::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam != 0 )
		{
			m_nTurn = 0 ;
			m_nRotate = 0 ;
			m_SimpleRole.SetIndex ( -1 ) ;
			m_StaRace.SetWindowText ( "" ) ;
			m_StaQuality.SetWindowText ( "" ) ;
			m_StaName2.SetWindowText ( "" ) ;
			m_StaLevel.SetWindowText ( "" ) ;
			m_StaIdent.SetWindowText ( "" ) ;
			m_StaName.SetWindowText ( "" ) ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterDrop::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMonsterDrop::GetDlgRect ( rect ) ;
	m_StaHead.Init ( rect.left, rect.top ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaQuality.Init ( rect.left, rect.top ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaName2.Init ( rect.left, rect.top ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaHead.SetFontType ( 1 ) ;
	m_StaRace.SetFontType ( 1 ) ;
	m_StaQuality.SetFontType ( 1 ) ;
	m_StaName.SetFontType ( 1 ) ;
	m_StaName2.SetFontType ( 1 ) ;
	m_StaLevel.SetFontType ( 1 ) ;
	m_StaIdent.SetFontType ( 1 ) ;
	m_StaHead.SetFontColor ( 0xff8b00 ) ;
	m_StaRace.SetFontColor ( 0xff8b00 ) ;
	m_StaQuality.SetFontColor ( 0xff8b00 ) ;
	m_StaName.SetFontColor ( 0xff8b00 ) ;
	m_StaName2.SetFontColor ( 0xff8b00 ) ;
	m_StaLevel.SetFontColor ( 0xff8b00 ) ;
	m_StaIdent.SetFontColor ( 0xff8b00 ) ;
	m_BtnType.Init ( rect.left, rect.top, "PetStyle01", 2 ) ;
	m_ImgBg.Init ( rect.left, rect.top, "PetDropBG", 2 ) ;
	m_ImgMood.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnTurnL.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnTurnR.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	CRect rcHead ;
	m_StaHead.GetWindowRect ( rcHead ) ;
	m_StaHead.SetWindowText ( "" ) ;
	m_RolePnt.x = rcHead.left - rect.left ;
	m_RolePnt.y = rcHead.top - rect.top ;
	return TRUE;
}

BOOL CDlgMonsterDrop::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	m_ImgBg.Show ( m_Pnt.x, m_Pnt.y ) ;
	CItem* pItem = g_objHero.GetItemByIndex ( m_nMonster, PACKAGE_PET ) ;
	if ( pItem != NULL )
	{
		CMyPos posPet ;
		posPet.x = m_RolePnt.x + m_Pnt.x ;
		posPet.y = m_RolePnt.y + m_Pnt.y ;
		if ( m_nTurn == 1 )
			m_nRotate = ( m_nRotate - 10 ) % 360 ;
		else if ( m_nTurn == 2 )
			m_nRotate = ( m_nRotate + 10 ) % 360 ;
		m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, m_nRotate, 0 ) ;
		if ( m_ImgMood.IsMouseFocus () )
		{
			char szTip[32] ;
			sprintf ( szTip, "%d", pItem->GetAmount () ) ;
			CRect rcMood ;
			m_ImgMood.GetWindowRect ( rcMood ) ;
			CDlgMonsterDrop::ScreenToClient ( rcMood ) ;
			CMyBitmap::ShowString ( m_Pnt.x + rcMood.left + 0x20, rcMood.top + m_Pnt.y + 4, 0xffffff, szTip ) ;
		}
	}
	m_ImgMood.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaQuality.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnType.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnTurnR.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnTurnL.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterDrop::SetMonster(int nIndex)
{
	m_nMonster = nIndex ;
	CItem* pItem = g_objHero.GetItemByIndex ( nIndex, PACKAGE_PET ) ;
	if ( pItem == NULL )
		return ;
	char* pszName = pItem->GetMonsterName () ;
	m_StaName.SetWindowText ( pszName ) ;
	m_StaName2.SetWindowText ( pszName ) ;
	m_BtnType.SetCurFrame ( pItem->GetGem1 () - 1 ) ;
	char szText[52] ;
	DWORD dwIdent = pItem->GetData2AC () ;
	sprintf ( szText, "%d", dwIdent ) ;
	if ( dwIdent == 0 )
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
	m_StaIdent.SetWindowText ( szText ) ;
	_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
	m_StaLevel.SetWindowText ( szText ) ;
	m_StaQuality.SetWindowText ( pItem->GetRankName () ) ;
	m_StaRace.SetWindowText ( pItem->GetName () ) ;
	int nLoyalty = pItem->GetAmount () ;
	m_ImgMood.InsertImage ( "Mood" ) ;
	int nFrame = 0 ;
	if ( nLoyalty < 50 )
		nFrame = 0 ;
	else if ( nLoyalty < 80 )
		nFrame = 1 ;
	else if ( nLoyalty < 100 )
		nFrame = 2 ;
	else
		nFrame = 3 + ( nLoyalty >= 120 ) ;
	m_ImgMood.SetCurFrame ( nFrame ) ;
}

BOOL CDlgMonsterDrop::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CRect rect ;
			CPoint point ;
			m_BtnTurnL.GetWindowRect ( rect ) ;
			::GetCursorPos ( &point ) ;
			if ( rect.PtInRect ( point ) )
			{
				m_nTurn = 1 ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			m_BtnTurnR.GetWindowRect ( rect ) ;
			if ( rect.PtInRect ( point ) )
				m_nTurn = 2 ;
		}
		break ;
	case WM_LBUTTONUP:
		m_nTurn = 0 ;
		return CMyDialog::PreTranslateMessage(pMsg);
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}
