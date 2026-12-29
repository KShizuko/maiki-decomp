#include "stdafx.h"
#include "myshell.h"
#include "DlgGetAward.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GAW_ON_ICON_DROP	= 0x13 ;
const int	GAW_DLG_GETAWARD	= 0x74 ;
const int	GAW_CMD_NOITEM		= CMD_NORMAL + 197 ;
const int	GAW_NOITEM_STR		= 110053 ;
const DWORD	GAW_EUDEMON_SORT	= 107 ;

CDlgGetAward::CDlgGetAward(CWnd* pParent )
	: CMyDialog(CDlgGetAward::IDD, pParent)
{
	m_idItem = 0 ;
	m_bItem = false ;
	m_RolePnt.x = 0 ;
	m_RolePnt.y = 0 ;
}


void CDlgGetAward::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2293, m_ImgRole);
	DDX_Control(pDX, 2288, m_StaName);
	DDX_Control(pDX, 2291, m_StaType);
	DDX_Control(pDX, 2289, m_Sta2289);
	DDX_Control(pDX, 2292, m_Sta2292);
	DDX_Control(pDX, 2290, m_Sta2290);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2287, m_StaTitle);
	DDX_Control(pDX, 2182, m_BtnRight);
	DDX_Control(pDX, 2175, m_BtnLeft);
}

BEGIN_MESSAGE_MAP(CDlgGetAward, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2293, OnImgRole)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2234, OnBtnOk)
END_MESSAGE_MAP()

BOOL CDlgGetAward::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgGetAward::GetDlgRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140011 ) ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_StaName.SetStaticPosType ( 1 ) ;
	m_ImgRole.Init ( rect.left, rect.top, "PetVrBg", BG_IMAGE, -1, "NULL" ) ;
	m_Sta2289.Init ( rect.left, rect.top ) ;
	m_StaType.Init ( rect.left, rect.top ) ;
	m_Sta2292.Init ( rect.left, rect.top ) ;
	m_Sta2290.Init ( rect.left, rect.top ) ;
	m_BtnLeft.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnRight.Init ( rect.left, rect.top, "PublicTurnR" ) ;

	CRect rectRole ;
	::GetWindowRect ( m_ImgRole.m_hWnd, rectRole ) ;
	m_RolePnt.y = rectRole.top - rect.top ;
	m_RolePnt.x = rectRole.left - rect.left ;
	CDlgGetAward::LoadAwardMask () ;
	m_strBg = "PublicBG03";
	return TRUE;
}

LRESULT CDlgGetAward::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nTurn = 0 ;
			m_nRotate = 0 ;
			m_bItem = false ;
			m_SimpleRole.SetIndex ( -1 ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 110047 ) ) ;
			m_Sta2289.SetWindowText ( "" ) ;
			m_StaType.SetWindowText ( "" ) ;
			m_Sta2290.SetWindowText ( "" ) ;
			m_Sta2292.SetWindowText ( "" ) ;
			m_StaName.SetWindowText ( "" ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgGetAward::OnBtnClose () ;
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgGetAward::OnBtnClose()
{
	CMyDialog::EnableWindow ( false ) ;
}

void CDlgGetAward::OnBtnCancel()
{
	CDlgGetAward::OnBtnClose () ;
}

BOOL CDlgGetAward::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return FALSE ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2289.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgRole.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaType.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2292.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2290.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rect ;
	int nPosX, nPosY ;
	if ( m_bItem )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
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
		}
		::GetWindowRect ( m_Sta2292.m_hWnd, rect ) ;
		CDlgGetAward::ScreenToClient ( rect ) ;
		nPosX = rect.left + m_Pnt.x ;
		nPosY = rect.top + m_Pnt.y ;
		for ( int i = 0; i < 4; i++ )
		{
			CMyBitmap::ShowString ( nPosX, nPosY, 0xffff00, GameDataSetQuery()->GetStr ( 110076 + i ) ) ;
			nPosY += CMyBitmap::GetFontSize () * 3 / 2 ;
		}
	}
	else
	{
		::GetWindowRect ( m_Sta2290.m_hWnd, rect ) ;
		CDlgGetAward::ScreenToClient ( rect ) ;
		nPosX = rect.left + m_Pnt.x ;
		nPosY = rect.top + m_Pnt.y ;
		for ( int i = 0; i < 6; i++ )
		{
			CMyBitmap::ShowString ( nPosX, nPosY, 0xffff00, GameDataSetQuery()->GetStr ( 110070 + i ) ) ;
			nPosY += CMyBitmap::GetFontSize () * 3 / 2 ;
		}
	}
	return TRUE ;
}

void CDlgGetAward::DropItem(OBJID idItem)
{
	if ( m_bItem )
		return ;
	CPet* pPet = g_objHero.GetPetByItem ( idItem ) ;
	if ( pPet != NULL && pPet->IsMyPet () )
	{
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem != NULL && ( pItem->GetTypeID () % 10000000 ) / 10000 == GAW_EUDEMON_SORT )
		{
			if ( !CDlgGetAward::TestAwardMask ( pItem->GetTypeID () ) )
			{
				char szMsg[256] = { 0 } ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110046 ), pItem->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, 0 ) ;
				return ;
			}
			m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
			char szText[256] = { 0 } ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 110051 ), pItem->GetMonsterName () ) ;
			m_Sta2289.SetWindowText ( szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 110052 ), pItem->GetName () ) ;
			m_StaType.SetWindowText ( szText ) ;
			m_idItem = idItem ;
			g_bPickUp = false ;
			m_bItem = true ;
			return ;
		}
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110045 ), 0x7D5, 0xFF0000, 0, 0 ) ;
}

void CDlgGetAward::OnImgRole()
{
	if ( g_bPickUp )
		CDlgGetAward::GetParent ()->PostMessage ( WM_MY_MESSAGE, GAW_ON_ICON_DROP, GAW_DLG_GETAWARD ) ;
}

void CDlgGetAward::LoadAwardMask()
{
	m_mapAwardMask.clear () ;
	char szFile[] = "ini/AwardMask.ini" ;
	FILE* fp = fopen ( szFile, "r" ) ;
	if ( fp == NULL )
	{
		::ErrorMsg ( "Can't Open ini/AwardMask.ini" ) ;
		return ;
	}
	char szLine[1024] ;
	int nType ;
	while ( fgets ( szLine, 1023, fp ) )
	{
		sscanf ( szLine, "%u", &nType ) ;
		m_mapAwardMask[nType] = 0 ;
	}
	fclose ( fp ) ;
}

BOOL CDlgGetAward::TestAwardMask(int nType)
{
	return m_mapAwardMask.find ( nType ) == m_mapAwardMask.end () ;
}

BOOL CDlgGetAward::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CRect rect ;
			CPoint pt ;
			::GetWindowRect ( m_BtnLeft.m_hWnd, rect ) ;
			::GetCursorPos ( &pt ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				m_nTurn = 1 ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			::GetWindowRect ( m_BtnRight.m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
				m_nTurn = 2 ;
		}
		break ;
	case WM_LBUTTONUP:
		m_nTurn = 0 ;
		break ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgGetAward::OnBtnOk()
{
	if ( !m_bItem )
	{
		::PostCmd ( GAW_CMD_NOITEM, GAW_NOITEM_STR ) ;
		return ;
	}
	g_objHero.SendAction2663 ( m_idItem ) ;
	CDlgGetAward::OnBtnClose () ;
}
