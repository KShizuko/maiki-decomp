#include "stdafx.h"
#include "myshell.h"
#include "DlgMarketRepair.h"

#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MRP_ON_MSGDLG_HIDE	= 0x0C ;
const int	MRP_ON_MSGDLG_POINT	= 0x0D ;
const int	MRP_ON_MSGDLG_IMAGE	= 0x0F ;
const int	MRP_ON_MSGDLG_GOODS	= 0x0B ;
const int	MRP_DLG_IDENTIFY	= 0x35 ;
const int	MRP_ON_ICON_DROP	= 0x13 ;
const int	MRP_DLG_ALL			= 0x3A ;
const int	MRP_ON_REPAIR_CLOSE	= 0xBE ;
const double MRP_PRICE_RATE		= 1.5 ;

CDlgMarketRepair::CDlgMarketRepair(CWnd* pParent )
	: CMyDialog(CDlgMarketRepair::IDD, pParent)
{
	m_bPriced = false ;
}


void CDlgMarketRepair::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1094, m_EdtMoney);
	DDX_Control(pDX, 1116, m_ImgMoney);
	DDX_Control(pDX, 2037, m_ImgItemBk);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2040, m_ImgItem);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMarketRepair, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(2040, OnBtnItem)
END_MESSAGE_MAP()

void CDlgMarketRepair::OnBtnCancel()
{
	CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_ICON_DROP, MRP_DLG_ALL ) ;
	m_idItem = -1 ;
	m_ImgItem.RemoveImage () ;
	CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_REPAIR_CLOSE, 0 ) ;
}

void CDlgMarketRepair::OnBtnClose()
{
	CDlgMarketRepair::OnBtnCancel () ;
}

void CDlgMarketRepair::OnBtnHelp()
{
}

void CDlgMarketRepair::OnBtnOk()
{
	if ( m_ImgItem.GetImageLoadState () && m_bPriced )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		if ( pItem == NULL )
			return ;
		if ( g_objHero.GetMoney () < ( DWORD ) ( pItem->GetRepairCost () * MRP_PRICE_RATE ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160012 ) ) ;
			return ;
		}
		g_objHero.RepairItem ( m_idItem, 2, m_dwRepairData ) ;
		m_ImgItem.RemoveImage () ;
		EnableWindow ( false ) ;
	}
}

void CDlgMarketRepair::OnBtnItem()
{
	if ( m_idItem == -1 || m_ImgItem.GetImageLoadState () )
		return ;

	m_bPriced = false ;
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem == NULL || !( BYTE )pItem->IsEquipment () )
	{
		m_idItem = -1 ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160011 ) ) ;
		CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_ICON_DROP, MRP_DLG_ALL ) ;
		return ;
	}
	if ( pItem->GetAmount () == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160009 ) ) ;
		return ;
	}
	if ( pItem->GetAmount () == pItem->GetAmountLimit () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160010 ) ) ;
		return ;
	}
	if ( pItem->GetRepairCost () * MRP_PRICE_RATE > g_objHero.GetMoney () )
	{
		m_idItem = -1 ;
		CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_ICON_DROP, MRP_DLG_ALL ) ;
		PostCmd ( CMD_NORMAL + 197, 160012 ) ;
		return ;
	}
	m_ImgItem.InsertImage ( NULL, m_idItem, 0, true ) ;
	CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_ICON_DROP, MRP_DLG_ALL ) ;
	char szMoney[64] ;
	sprintf ( szMoney, "%d", ( int ) ( pItem->GetRepairCost () * MRP_PRICE_RATE ) ) ;
	m_EdtMoney.SetWindowText ( szMoney ) ;
	m_bPriced = true ;
}

BOOL CDlgMarketRepair::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMarketRepair::GetDlgRect ( rect ) ;

	m_ImgItem.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, -1, "NULL" ) ;
	m_ImgItemBk.Init ( rect.left, rect.top, "SmeltSash", NORMAL_IMAGE, -1, "NULL" ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_ImgMoney.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE, -1, "NULL" ) ;
	m_EdtMoney.Init ( rect.left, rect.top, false, "PublicSashMoney01", 0x000000, 0xffffff ) ;
	m_EdtMoney.LimitText ( 12 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_strBg = "SmeltBG" ;

	return TRUE;
}

LRESULT CDlgMarketRepair::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_dwRepairData = 0 ;
			m_idItem = -1 ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160008 ) ) ;
			m_EdtMoney.SetWindowText ( "" ) ;
			m_ImgItem.RemoveImage () ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case MRP_ON_MSGDLG_HIDE:
			CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_MSGDLG_HIDE ) ;
			break ;
		case MRP_ON_MSGDLG_POINT:
			CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_MSGDLG_POINT, lParam ) ;
			break ;
		case MRP_ON_MSGDLG_IMAGE:
			CDlgMarketRepair::GetParent()->PostMessage( WM_MY_MESSAGE, MRP_ON_MSGDLG_GOODS, MRP_DLG_IDENTIFY ) ;
			break ;
		default:
			break ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMarketRepair::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgItemBk.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_EdtMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
			return false ;
	}
	return true ;
}

void CDlgMarketRepair::SetRepairData(DWORD dwData)
{
	m_dwRepairData = dwData ;
}

void CDlgMarketRepair::SetPickUpItemID(OBJID idItem)
{
	m_idItem = idItem ;
}
