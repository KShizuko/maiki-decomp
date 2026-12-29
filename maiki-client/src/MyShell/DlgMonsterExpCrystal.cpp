#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterExpCrystal.h"
#include "Gamemsg.h"

#include "Hero.h"
#include "Item.h"
#include "ItemData.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	XCR_ON_ICON_DROP		= 0x13 ;
const int	XCR_DLG_EXPCRYSTAL		= 0x62 ;
const int	XCR_MSG_QUALITY4		= 0xD4 ;

CDlgMonsterExpCrystal::CDlgMonsterExpCrystal(CWnd* pParent )
	: CMyDialog(CDlgMonsterExpCrystal::IDD, pParent)
{
}


void CDlgMonsterExpCrystal::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2196, m_StaTitle);
	DDX_Control(pDX, 2199, m_StaText3);
	DDX_Control(pDX, 2198, m_StaText2);
	DDX_Control(pDX, 2197, m_StaText1);
	DDX_Control(pDX, 2195, m_ImgItem);
	DDX_Control(pDX, 2200, m_BtnOk);
	DDX_Control(pDX, 2201, m_BtnCancel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgMonsterExpCrystal, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2201, OnBtnCancel)
	ON_BN_CLICKED(2200, OnBtnOk)
	ON_BN_CLICKED(2195, OnImgItem)
END_MESSAGE_MAP()

LRESULT CDlgMonsterExpCrystal::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam != 0 )
			CDlgMonsterExpCrystal::ResetItem () ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
		{
			CDlgMonsterExpCrystal::OnBtnClose () ;
			return true ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterExpCrystal::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgMonsterExpCrystal::OnBtnCancel()
{
	CDlgMonsterExpCrystal::OnBtnClose () ;
}

void CDlgMonsterExpCrystal::OnBtnOk()
{
	if ( m_idItem != 0 && m_nCost > 0 )
	{
		g_objHero.SendItemAction38 ( m_idItem ) ;
		CDlgMonsterExpCrystal::OnBtnClose () ;
	}
}

void CDlgMonsterExpCrystal::OnImgItem()
{
	if ( g_bPickUp )
		CDlgMonsterExpCrystal::GetParent ()->PostMessage ( WM_MY_MESSAGE, XCR_ON_ICON_DROP, XCR_DLG_EXPCRYSTAL ) ;
}

BOOL CDlgMonsterExpCrystal::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMonsterExpCrystal::GetDlgRect ( rect ) ;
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
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140850 ) ) ;
	m_StaText1.Init ( rect.left, rect.top, 3 ) ;
	m_StaText1.SetFontType ( 2 ) ;
	m_StaText1.SetWindowText ( GameDataSetQuery()->GetStr ( 140851 ) ) ;
	m_StaText2.Init ( rect.left, rect.top, 3 ) ;
	m_StaText2.SetFontType ( 2 ) ;
	m_StaText2.SetWindowText ( "" ) ;
	m_StaText3.Init ( rect.left, rect.top, 3 ) ;
	m_StaText3.SetFontType ( 2 ) ;
	m_StaText3.SetWindowText ( GameDataSetQuery()->GetStr ( 140853 ) ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgMonsterExpCrystal::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return false ;
	pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterExpCrystal::SetItem(OBJID idItem)
{
	char szMsg[256] ;
	if ( g_objHero.GetMoney () < 10000 )
	{
		CItem* pItem = g_objHero.GetItem ( idItem ) ;
		if ( pItem == NULL )
			return ;
		ItemTypeInfo info ;
		if ( CItem::s_ItemData.GetItemTypeInfo ( pItem->GetTypeID (), info ) )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140873 ), info.szName.GetString () ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		return ;
	}
	CItem* pItem = g_objHero.GetItem ( idItem ) ;
	if ( pItem == NULL )
		return ;
	if ( pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F145 ) ;
		return ;
	}
	if ( pItem->m_dwData390 )
	{
		::PostCmd ( CMD_NORMAL + 2004, pItem->GetID () ) ;
		return ;
	}
	if ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x276C5 ) ;
		return ;
	}
	if ( !FeatureHubQuery ()->TestData2F4 ( 0xFF ) && pItem->IsBestEquipment () )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F29A ) ;
		return ;
	}
	int nCost = 0 ;
	switch ( pItem->GetQuality () )
	{
	case 1:
		nCost = 100 ;
		break ;
	case 2:
		nCost = 400 ;
		break ;
	case 3:
		nCost = 2000 ;
		break ;
	case 4:
		nCost = 18000 ;
		CDlgMonsterExpCrystal::GetParent ()->PostMessage ( WM_MY_MESSAGE, XCR_MSG_QUALITY4, 1 ) ;
		break ;
	}
	nCost += pItem->GetMagic3 () * 2000 ;
	int nGems = 0 ;
	if ( pItem->GetGem1 () != 0 )
		nGems = 1 ;
	if ( pItem->GetGem2 () != 0 )
		nGems++ ;
	if ( nGems == 1 )
		nCost += 8000 ;
	else if ( nGems == 2 )
		nCost += 20000 ;
	if ( nCost <= 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140857 ) ) ;
		return ;
	}
	m_nCost = nCost ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140852 ), m_nCost / 10 ) ;
	m_StaText2.SetWindowText ( szMsg ) ;
	m_idItem = idItem ;
	m_ImgItem.InsertImage ( NULL, idItem, 0, true ) ;
}

void CDlgMonsterExpCrystal::ResetItem()
{
	if ( !m_bCreated )
		return ;
	m_nCost = 0 ;
	m_StaText2.SetWindowText ( "" ) ;
	m_ImgItem.RemoveImage () ;
	m_idItem = 0 ;
}
