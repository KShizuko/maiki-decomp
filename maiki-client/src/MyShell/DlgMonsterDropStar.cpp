#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterDropStar.h"

#include "Hero.h"
#include "Item.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DST_MSG_DROP			= 0x9F ;
const int	DST_MSG_STAR			= 0xFE ;
const int	DST_MSG_BOUND			= 0x171 ;

CDlgMonsterDropStar::CDlgMonsterDropStar(CWnd* pParent )
	: CMyDialog(CDlgMonsterDropStar::IDD, pParent)
{
	m_nMonster = 0 ;
}


void CDlgMonsterDropStar::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2295, m_StaText1);
	DDX_Control(pDX, 2296, m_StaText2);
	DDX_Control(pDX, 2287, m_ImgMood);
	DDX_Control(pDX, 2282, m_StaHead);
	DDX_Control(pDX, 2289, m_StaRace);
	DDX_Control(pDX, 2288, m_StaQuality);
	DDX_Control(pDX, 2284, m_StaName2);
	DDX_Control(pDX, 2286, m_StaLevel);
	DDX_Control(pDX, 2285, m_StaIdent);
	DDX_Control(pDX, 2283, m_BtnType);
	DDX_Control(pDX, 2293, m_BtnTurnR);
	DDX_Control(pDX, 2294, m_BtnTurnL);
	DDX_Control(pDX, 2292, m_StaName);
	DDX_Control(pDX, 2281, m_ImgBg);
	DDX_Control(pDX, 2291, m_BtnOk);
	DDX_Control(pDX, 2290, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMonsterDropStar, CMyDialog)
	ON_BN_CLICKED(2290, OnBtnCancel)
	ON_BN_CLICKED(2291, OnBtnOk)
END_MESSAGE_MAP()

void CDlgMonsterDropStar::OnBtnCancel()
{
	if ( m_nType == 1 )
		CDlgMonsterDropStar::GetParent ()->PostMessage ( WM_MY_MESSAGE, DST_MSG_STAR, -1 ) ;
	EnableWindow ( false ) ;
}

void CDlgMonsterDropStar::OnBtnOk()
{
	CItem* pItem = g_objHero.GetItemByIndex ( m_nMonster, PACKAGE_PET ) ;
	if ( pItem == NULL )
	{
		EnableWindow ( false ) ;
		return ;
	}
	if ( m_nType == 0 )
	{
		if ( (BYTE)pItem->GetData2E4 ( 7 ) & 8 )
		{
			CDlgMonsterDropStar::GetParent ()->PostMessage ( WM_MY_MESSAGE, DST_MSG_BOUND, 0 ) ;
			EnableWindow ( false ) ;
			return ;
		}
		CDlgMonsterDropStar::GetParent ()->PostMessage ( WM_MY_MESSAGE, DST_MSG_DROP, 0 ) ;
		EnableWindow ( false ) ;
		return ;
	}
	if ( m_nType == 1 )
		CDlgMonsterDropStar::GetParent ()->PostMessage ( WM_MY_MESSAGE, DST_MSG_STAR, -2 ) ;
	EnableWindow ( false ) ;
}

LRESULT CDlgMonsterDropStar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CDlgMonsterDropStar::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMonsterDropStar::GetDlgRect ( rect ) ;
	m_StaHead.Init ( rect.left, rect.top ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaQuality.Init ( rect.left, rect.top ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaName2.Init ( rect.left, rect.top ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaText1.Init ( rect.left, rect.top, 3 ) ;
	m_StaText2.Init ( rect.left, rect.top, 3 ) ;
	m_StaText1.SetWindowText ( GameDataSetQuery()->GetStr ( 141920 ) ) ;
	m_StaText2.SetWindowText ( GameDataSetQuery()->GetStr ( 141921 ) ) ;
	m_StaText1.SetFontColor ( 0 ) ;
	m_StaText2.SetFontColor ( 0 ) ;
	m_StaHead.SetFontType ( 0 ) ;
	m_StaRace.SetFontType ( 0 ) ;
	m_StaQuality.SetFontType ( 0 ) ;
	m_StaName.SetFontType ( 0 ) ;
	m_StaName2.SetFontType ( 0 ) ;
	m_StaLevel.SetFontType ( 0 ) ;
	m_StaIdent.SetFontType ( 0 ) ;
	m_StaHead.SetFontColor ( 0 ) ;
	m_StaRace.SetFontColor ( 0 ) ;
	m_StaQuality.SetFontColor ( 0 ) ;
	m_StaName.SetFontColor ( 0 ) ;
	m_StaName2.SetFontColor ( 0 ) ;
	m_StaLevel.SetFontColor ( 0 ) ;
	m_StaIdent.SetFontColor ( 0 ) ;
	m_BtnType.Init ( rect.left, rect.top, "PetStyle01", 2 ) ;
	m_ImgBg.Init ( rect.left, rect.top, "PetDropBG_Golden", 2 ) ;
	m_ImgMood.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm_Golden" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel_Golden" ) ;
	m_BtnTurnL.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnTurnR.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	CRect rcHead ;
	m_StaHead.GetWindowRect ( rcHead ) ;
	m_StaHead.SetWindowText ( "" ) ;
	m_RolePnt.x = rcHead.left - rect.left ;
	m_RolePnt.y = rcHead.top - rect.top ;
	return TRUE;
}

BOOL CDlgMonsterDropStar::Show()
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
			CDlgMonsterDropStar::ScreenToClient ( rcMood ) ;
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
	if ( m_StaText1.IsWindowEnabled () )
		m_StaText1.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaText2.IsWindowEnabled () )
		m_StaText2.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterDropStar::SetMonster(int nIndex, int nType)
{
	m_nType = nType ;
	m_nMonster = nIndex ;
	CItem* pItem = g_objHero.GetItemByIndex ( nIndex, PACKAGE_PET ) ;
	if ( pItem == NULL )
		return ;
	if ( nType == 0 )
	{
		m_ImgBg.InsertImage ( "PetDropBG_Golden" ) ;
		m_StaText1.EnableWindow ( false ) ;
		m_StaText2.EnableWindow ( false ) ;
	}
	else if ( nType == 1 )
	{
		m_StaText1.EnableWindow ( true ) ;
		m_StaText2.EnableWindow ( true ) ;
		m_ImgBg.InsertImage ( "BGGolden" ) ;
	}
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

BOOL CDlgMonsterDropStar::PreTranslateMessage(MSG* pMsg)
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
