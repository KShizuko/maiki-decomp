#include "stdafx.h"
#include "myshell.h"
#include "DlgSellToken.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "Counsellor.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	STK_ON_ICON_DROP	= 0x13 ;
const int	STK_DLG_SELLTOKEN	= 0x6C ;
const int	STK_ON_COUNSELLOR	= 0x284 ;
const int	STK_KIND_EUDEMON	= 0 ;
const int	STK_KIND_ITEM		= 1 ;
const BYTE	STK_MODE_TOKEN		= 0 ;
const BYTE	STK_MODE_EGG		= 1 ;

CDlgSellToken::CDlgSellToken(CWnd* pParent )
	: CMyDialog(CDlgSellToken::IDD, pParent)
{
}


void CDlgSellToken::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2278, m_StaSubTitle);
	DDX_Control(pDX, 2282, m_StaText4);
	DDX_Control(pDX, 2280, m_StaText3);
	DDX_Control(pDX, 2281, m_StaText2);
	DDX_Control(pDX, 2279, m_StaText1);
	DDX_Control(pDX, 2284, m_StaInfo);
	DDX_Control(pDX, 2283, m_StaPet);
	DDX_Control(pDX, 2277, m_ImgItem);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgSellToken, CMyDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(2277, OnImgItem)
END_MESSAGE_MAP()

LRESULT CDlgSellToken::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgSellToken::OnBtnClose () ;
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSellToken::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgSellToken::IDD ) ;

	CRect rect ;
	CDlgSellToken::GetDlgRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_ImgItem.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, 2, "SmeltSash" ) ;
	m_ImgItem.SetBkOffset ( 10, 10 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141600 ) ) ;
	m_StaSubTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaSubTitle.SetFontType ( 2 ) ;
	m_StaText1.Init ( rect.left, rect.top, 3 ) ;
	m_StaText1.SetFontType ( 1 ) ;
	m_StaText2.Init ( rect.left, rect.top, 3 ) ;
	m_StaText2.SetFontType ( 1 ) ;
	m_StaText3.Init ( rect.left, rect.top, 3 ) ;
	m_StaText3.SetFontType ( 1 ) ;
	m_StaText4.Init ( rect.left, rect.top, 3 ) ;
	m_StaText4.SetFontType ( 2 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaInfo.SetFontType ( 2 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetLineHeight ( 22 ) ;
	m_StaPet.Init ( rect.left, rect.top, 1, "PetVrBg" ) ;

	CRect rectPet ;
	::GetWindowRect ( m_StaPet.m_hWnd, rectPet ) ;
	m_RolePnt.x = rectPet.left - rect.left ;
	m_RolePnt.y = rectPet.top - rect.top ;
	CDlgSellToken::ResetInfo () ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BYTE CDlgSellToken::GetMode()
{
	return m_btMode ;
}

void CDlgSellToken::SetMode(BYTE btMode)
{
	m_btMode = btMode ;
	if ( m_bCreated )
	{
		if ( btMode == STK_MODE_TOKEN )
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141600 ) ) ;
		else if ( btMode == STK_MODE_EGG )
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 110090 ) ) ;
	}
}

void CDlgSellToken::ResetInfo()
{
	m_StaSubTitle.SetWindowText ( NULL ) ;
	m_StaText1.SetWindowText ( NULL ) ;
	m_StaText2.SetWindowText ( NULL ) ;
	m_StaText3.SetWindowText ( NULL ) ;
	m_StaText4.SetWindowText ( NULL ) ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_ImgItem.RemoveImage () ;
	m_idItem = 0 ;
	m_btMode = STK_MODE_TOKEN ;
	m_dwEggCost = 0 ;
	m_bChecked = false ;
	m_bPass = true ;
	m_StaText1.SetFontColor ( 0xC69608 ) ;
	m_StaText2.SetFontColor ( 0xC69608 ) ;
	m_StaText3.SetFontColor ( 0xC69608 ) ;
	m_StaText4.SetFontColor ( 0xC69608 ) ;
	m_setFailMsg.clear () ;
}

void CDlgSellToken::Open()
{
	EnableWindow ( true ) ;
	CDlgSellToken::ResetInfo () ;
}

void CDlgSellToken::OnBtnCancel()
{
	CDlgSellToken::OnBtnClose () ;
}

void CDlgSellToken::OnBtnClose()
{
	CDlgSellToken::ResetInfo () ;
	EnableWindow ( false ) ;
}

void CDlgSellToken::OnBtnOk()
{
	if ( m_btMode == STK_MODE_TOKEN )
	{
		if ( m_idItem != 0 && m_bChecked && m_bPass )
		{
			if ( g_objHero.GetItem ( m_idItem, true ) == NULL )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120132 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
				return ;
			}
			g_objHero.SendItemAction3D ( m_idItem, m_nKind, FALSE ) ;
			CDlgSellToken::ResetInfo () ;
			return ;
		}
		for ( UINT i = 0 ; i < m_setFailMsg.size () ; i++ )
			g_objGameMsg.AddMsg ( m_setFailMsg[i].c_str (), _TXTATR_SYSTEM, 0xFF0000 ) ;
	}
	else if ( m_btMode == STK_MODE_EGG )
	{
		if ( m_idItem == 0 )
			return ;
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		const char* pszMsg = NULL ;
		if ( pItem == NULL )
			pszMsg = GameDataSetQuery()->GetStr ( 120132 ) ;
		else if ( ( int )pItem->GetData274 () > 5 )
			pszMsg = GameDataSetQuery()->GetStr ( 129061 ) ;
		else if ( pItem->GetGem1 () == 5 )
			pszMsg = GameDataSetQuery()->GetStr ( 129062 ) ;
		else if ( pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 )
			pszMsg = GameDataSetQuery()->GetStr ( 129063 ) ;
		else if ( !g_objHero.TestEmoney ( m_dwEggCost, true ) )
			pszMsg = GameDataSetQuery()->GetStr ( 129065 ) ;
		else if ( g_objHero.GetItemAmount ( PACKAGE_EGG ) >= 6 )
			pszMsg = GameDataSetQuery()->GetStr ( 129066 ) ;
		else if ( m_dwEggCost == 0 )
			pszMsg = GameDataSetQuery()->GetStr ( 129067 ) ;
		else
		{
			g_objHero.SendPackageItemAction ( m_idItem, false ) ;
			BYTE btMode = CDlgSellToken::GetMode () ;
			CDlgSellToken::ResetInfo () ;
			CDlgSellToken::SetMode ( btMode ) ;
			return ;
		}
		g_objGameMsg.AddMsg ( pszMsg, _TXTATR_SYSTEM, 0xFF0000 ) ;
	}
}

void CDlgSellToken::OnImgItem()
{
	if ( g_bPickUp )
		CDlgSellToken::GetParent ()->PostMessage ( WM_MY_MESSAGE, STK_ON_ICON_DROP, STK_DLG_SELLTOKEN ) ;
}

void CDlgSellToken::SetItem(OBJID idItem, int nKind)
{
	if ( !m_bCreated )
		return ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem == NULL )
		return ;
	if ( pItem->TestStatus ( 0x40 ) )
	{
		if ( m_btMode == STK_MODE_EGG )
			::PostCmd ( CMD_NORMAL + 197, 0x1F14B ) ;
		else if ( m_btMode == STK_MODE_TOKEN )
			::PostCmd ( CMD_NORMAL + 197, 0x1F14C ) ;
		return ;
	}
	BYTE btMode = m_btMode ;
	if ( btMode == STK_MODE_TOKEN && pItem->m_dwData390 )
	{
		::PostCmd ( CMD_NORMAL + 2005, pItem->GetID () ) ;
		return ;
	}
	CDlgSellToken::ResetInfo () ;
	m_btMode = btMode ;
	m_nKind = nKind ;
	m_idItem = idItem ;
	if ( btMode == STK_MODE_TOKEN )
	{
		COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive ( pItem->GetID () ) ;
		if ( pItem->GetData28 () > 0 )
		{
			m_nKind = 0 ;
			m_idItem = 0 ;
			std::string strMsg = GameDataSetQuery()->GetStr ( 143205 ) ;
			CMyShellApp::StringChange ( strMsg.c_str (), 0 ) ;
			m_StaInfo.SetWindowText ( strMsg.c_str () ) ;
			return ;
		}
		if ( pInfo )
		{
			CDlgSellToken::GetParent ()->PostMessage ( WM_MY_MESSAGE, STK_ON_COUNSELLOR, pInfo->nType / 10 ) ;
			return ;
		}
		g_objHero.SendItemAction3C ( idItem, nKind ) ;
	}
	else if ( btMode == STK_MODE_EGG )
	{
		COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive ( pItem->GetID () ) ;
		if ( pItem->GetData28 () > 0 )
		{
			m_nKind = 0 ;
			m_idItem = 0 ;
			std::string strMsg = GameDataSetQuery()->GetStr ( 143206 ) ;
			CMyShellApp::StringChange ( strMsg.c_str (), 0 ) ;
			m_StaInfo.SetWindowText ( strMsg.c_str () ) ;
			return ;
		}
		if ( pInfo )
		{
			CDlgSellToken::GetParent ()->PostMessage ( WM_MY_MESSAGE, STK_ON_COUNSELLOR, pInfo->nType / 10 ) ;
			return ;
		}
		m_dwEggCost = RoleDataQuery()->GetChangeEgg ( pItem->GetTypeID () ) ;
		char szMsg[128] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129064 ), m_dwEggCost ) ;
		m_StaText2.SetWindowText ( szMsg ) ;
	}
}

void CDlgSellToken::SetCheckResult()
{
	if ( !m_bCreated )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem == NULL )
		return ;
	m_bChecked = true ;
	char szMsg[256] ;
	char szItem[256] ;
	if ( m_nKind == STK_KIND_EUDEMON )
	{
		m_StaSubTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141601 ) ) ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141603 ), pItem->GetAmountLimit () ) ;
		int nCheckStr[3] = { 141609, 141608, 141615 } ;
		DWORD dwCheck = g_objHero.GetCheckData ( 1 ) ;
		strcat ( szMsg, GameDataSetQuery()->GetStr ( nCheckStr[dwCheck] ) ) ;
		if ( dwCheck == 0 )
		{
			m_bPass = false ;
			m_StaText1.SetFontColor ( 0xFF0000 ) ;
			{
				std::string str = szMsg ;
				m_setFailMsg.push_back ( str ) ;
			}
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142401 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
		}
		m_StaText1.SetWindowText ( szMsg ) ;

		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141604 ), pItem->GetName () ) ;
		dwCheck = g_objHero.GetCheckData ( 0 ) ;
		strcat ( szMsg, GameDataSetQuery()->GetStr ( nCheckStr[dwCheck] ) ) ;
		if ( dwCheck == 0 )
		{
			m_bPass = false ;
			m_StaText2.SetFontColor ( 0xFF0000 ) ;
			std::string str = szMsg ;
			m_setFailMsg.push_back ( str ) ;
		}
		m_StaText2.SetWindowText ( szMsg ) ;

		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141605 ), pItem->GetRankName () ) ;
		dwCheck = g_objHero.GetCheckData ( 2 ) ;
		strcat ( szMsg, GameDataSetQuery()->GetStr ( nCheckStr[dwCheck] ) ) ;
		if ( dwCheck == 0 )
		{
			m_bPass = false ;
			m_StaText3.SetFontColor ( 0xFF0000 ) ;
			std::string str = szMsg ;
			m_setFailMsg.push_back ( str ) ;
		}
		m_StaText3.SetWindowText ( szMsg ) ;

		if ( m_bPass )
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141610 ), g_objHero.m_dwData52D8 ) ;
		else
		{
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 141606 ) ) ;
			m_StaText4.SetFontColor ( 0xFF0000 ) ;
			std::string str = szMsg ;
			m_setFailMsg.push_back ( str ) ;
		}
		m_StaText4.SetWindowText ( szMsg ) ;
	}
	else if ( m_nKind == STK_KIND_ITEM )
	{
		m_StaSubTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141602 ) ) ;
		sprintf ( szItem, GameDataSetQuery()->GetStr ( 141607 ), pItem->GetName () ) ;
		if ( g_objHero.GetCheckData ( 0 ) )
			strcat ( szItem, GameDataSetQuery()->GetStr ( 141608 ) ) ;
		else
		{
			m_bPass = false ;
			m_StaText2.SetFontColor ( 0xFF0000 ) ;
			strcat ( szItem, GameDataSetQuery()->GetStr ( 141609 ) ) ;
			std::string str = szItem ;
			m_setFailMsg.push_back ( str ) ;
		}
		m_StaText2.SetWindowText ( szItem ) ;

		if ( m_bPass )
			sprintf ( szItem, GameDataSetQuery()->GetStr ( 141610 ), g_objHero.m_dwData52D8 ) ;
		else
		{
			strcpy ( szItem, GameDataSetQuery()->GetStr ( 141606 ) ) ;
			m_StaText4.SetFontColor ( 0xFF0000 ) ;
			std::string str = szItem ;
			m_setFailMsg.push_back ( str ) ;
		}
		m_StaText4.SetWindowText ( szItem ) ;
		m_ImgItem.InsertImage ( NULL, m_idItem, 0, true ) ;
	}
}

BOOL CDlgSellToken::Show()
{
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSubTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_idItem != 0 && m_nKind == STK_KIND_EUDEMON )
		{
			CRect rect ;
			::GetWindowRect ( m_StaPet.m_hWnd, rect ) ;
			CDlgSellToken::ScreenToClient ( rect ) ;
			m_StaPet.Show ( m_Pnt.x, m_Pnt.y ) ;
			CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
			if ( pItem != NULL )
			{
				CMyPos posPet ;
				posPet.x = m_RolePnt.x + m_Pnt.x ;
				posPet.y = m_RolePnt.y + m_Pnt.y ;
				m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, 0, 0 ) ;
			}
		}
	}
	return true ;
}
