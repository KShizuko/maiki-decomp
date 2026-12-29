#include "stdafx.h"
#include "myshell.h"
#include "DlgSpecialRepair.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SRP_ON_MSGDLG_HIDE	= 0x0C ;
const int	SRP_ON_MSGDLG_POINT	= 0x0D ;
const int	SRP_ON_MSGDLG_IMAGE	= 0x0F ;
const int	SRP_ON_MSGDLG_GOODS	= 0x0B ;
const int	SRP_DLG_IDENTIFY	= 0x35 ;
const int	SRP_ON_ICON_DROP	= 0x13 ;
const int	SRP_DLG_ALL			= 0x3A ;
const int	SRP_CMD_PICKUP		= CMD_NORMAL + 3 ;
const int	SRP_ON_REPAIR_CLOSE	= 0xBD ;
const OBJID	SRP_ORE_IRON_MIN	= 1040004 ;
const OBJID	SRP_ORE_IRON_MAX	= 1040009 ;
const OBJID	SRP_ORE_COPPER_MIN	= 1040014 ;
const OBJID	SRP_ORE_COPPER_MAX	= 1040019 ;
const OBJID	SRP_ORE_SILVER_MIN	= 1040024 ;
const OBJID	SRP_ORE_SILVER_MAX	= 1040029 ;
const OBJID	SRP_ORE_GOLD_MIN	= 1040034 ;
const OBJID	SRP_ORE_GOLD_MAX	= 1040039 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
static void SrpPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgSpecialRepair::CDlgSpecialRepair(CWnd* pParent )
	: CMyDialog(CDlgSpecialRepair::IDD, pParent)
{
	m_bReady = false ;
}


void CDlgSpecialRepair::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1459, m_StaOre);
	DDX_Control(pDX, 2146, m_StaItem);
	DDX_Control(pDX, 2033, m_StaCost);
	DDX_Control(pDX, 1480, m_ImgItem);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1708, m_StaInfo);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1929, m_ImgHammer);
	DDX_Control(pDX, 1481, m_ImgOre);
}

BEGIN_MESSAGE_MAP(CDlgSpecialRepair, CMyDialog)
	ON_BN_CLICKED(1480, OnImgItem)
	ON_BN_CLICKED(1481, OnImgOre)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgSpecialRepair::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSpecialRepair::GetDlgRect ( rect ) ;

	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaCost.Init ( rect.left, rect.top ) ;
	m_ImgOre.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, -1, "SmeltSash" ) ;
	m_ImgOre.SetBkOffset ( 16, 16 ) ;
	m_ImgItem.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, -1, "SmeltSash" ) ;
	m_ImgItem.SetBkOffset ( 16, 16 ) ;
	m_ImgHammer.Init ( rect.left, rect.top, "ShopRepair", BG_IMAGE, -1, "NULL" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaOre.Init ( rect.left, rect.top, 3 ) ;
	m_StaOre.SetWindowText ( GameDataSetQuery()->GetStr ( 120124 ) ) ;
	m_StaItem.Init ( rect.left, rect.top, 3 ) ;
	m_StaItem.SetWindowText ( GameDataSetQuery()->GetStr ( 120125 ) ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_strBg = "SmeltBG" ;

	return TRUE;
}

LRESULT CDlgSpecialRepair::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 110012 ) ) ;
			CDlgSpecialRepair::ResetInfo () ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case SRP_ON_MSGDLG_HIDE:
			CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_MSGDLG_HIDE ) ;
			break ;
		case SRP_ON_MSGDLG_POINT:
			CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_MSGDLG_POINT, lParam ) ;
			break ;
		case SRP_ON_MSGDLG_IMAGE:
			CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_MSGDLG_GOODS, SRP_DLG_IDENTIFY ) ;
			break ;
		default:
			break ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSpecialRepair::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaOre.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaItem.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnOk.IsWindowEnabled () )
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHammer.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaCost.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgOre.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgSpecialRepair::SetPickUpItemID(OBJID idItem)
{
	m_idPickItem = idItem ;
}

OBJID CDlgSpecialRepair::GetPickUpItemID()
{
	return m_idPickItem ;
}

void CDlgSpecialRepair::OnImgOre()
{
	char szMsg[256] = "" ;
	if ( g_bPickUp && m_ImgItem.GetImageLoadState () && !m_ImgOre.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		if ( pItem == NULL )
			return ;
		CItem* pOre = g_objHero.GetItem ( m_idPickItem, true ) ;
		if ( pOre == NULL )
			return ;
		switch ( pItem->GetTypeID () % 10 )
		{
		case 1:
			if ( ( pOre->GetTypeID () < SRP_ORE_IRON_MIN || pOre->GetTypeID () > SRP_ORE_IRON_MAX ) && pOre->GetTypeID () != SRP_ORE_GOLD_MAX )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120113 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
				return ;
			}
			goto LABEL_ORE ;
		case 2:
			if ( ( pOre->GetTypeID () < SRP_ORE_COPPER_MIN || pOre->GetTypeID () > SRP_ORE_COPPER_MAX ) && pOre->GetTypeID () != SRP_ORE_GOLD_MAX )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120114 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
				return ;
			}
			goto LABEL_ORE ;
		case 3:
			if ( ( pOre->GetTypeID () < SRP_ORE_SILVER_MIN || pOre->GetTypeID () > SRP_ORE_SILVER_MAX ) && pOre->GetTypeID () != SRP_ORE_GOLD_MAX )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120115 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
				return ;
			}
			goto LABEL_ORE ;
		case 4:
			if ( pOre->GetTypeID () < SRP_ORE_GOLD_MIN || pOre->GetTypeID () > SRP_ORE_GOLD_MAX )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120116 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
				return ;
			}
		case 0:
		LABEL_ORE:
			m_idOre = m_idPickItem ;
			m_ImgOre.InsertImage ( NULL, m_idPickItem, 0, true ) ;
			CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_ICON_DROP, SRP_DLG_ALL ) ;
			CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_CMD_PICKUP, 0 ) ;
			break ;
		default:
			m_idOre = 0 ;
			break ;
		}
		if ( pItem->GetTypeID () % 10 != 0 )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120117 ), pItem->GetRepairCost () * 2 ) ;
			m_StaInfo.SetWindowText ( szMsg ) ;
		}
		m_bReady = true ;
		return ;
	}
	if ( !m_ImgItem.GetImageLoadState () )
	{
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120118 ) ) ;
		m_StaInfo.SetWindowText ( szMsg ) ;
	}
}

void CDlgSpecialRepair::OnImgItem()
{
	if ( m_idPickItem == -1 || m_ImgItem.GetImageLoadState () )
		return ;

	m_bReady = false ;
	CItem* pItem = g_objHero.GetItem ( m_idPickItem, true ) ;
	if ( pItem == NULL || !( BYTE )pItem->IsEquipment () )
	{
		if ( gpDlgShell )
			SrpPlaySoundEvent ( 10110 ) ;
		m_idPickItem = -1 ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110007 ), _TXTATR_SYSTEM, 0xFF0000 ) ;
		CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_ICON_DROP, SRP_DLG_ALL ) ;
		return ;
	}
	char szMsg[256] = "" ;
	m_StaCost.SetWindowText ( "" ) ;
	if ( pItem->GetAmount () > 0 )
	{
		if ( gpDlgShell )
			SrpPlaySoundEvent ( 10109 ) ;
		m_StaInfo.SetWindowText ( GameDataSetQuery()->GetStr ( 110008 ) ) ;
		return ;
	}
	if ( g_objHero.GetMoney () < pItem->GetRepairCost () * 2 )
	{
		char szCost[256] = "" ;
		sprintf ( szCost, "%d", pItem->GetRepairCost () * 2 ) ;
		int nLen = strlen ( szCost ) ;
		memset ( szCost, ' ', nLen ) ;
		szCost[nLen] = 0 ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110009 ), szCost ) ;
		m_StaInfo.SetWindowText ( szMsg ) ;
		sprintf ( szCost, "%d", pItem->GetRepairCost () * 2 ) ;
		m_StaCost.SetWindowText ( szCost ) ;
		m_StaCost.SetFontColor ( 0xFF0000 ) ;
		return ;
	}
	if ( pItem->GetAmount () > 0 )
	{
		m_StaInfo.SetWindowText ( GameDataSetQuery()->GetStr ( 120119 ) ) ;
		return ;
	}
	m_ImgItem.InsertImage ( NULL, m_idPickItem, 0, true ) ;
	m_idItem = m_idPickItem ;
	CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_ICON_DROP, SRP_DLG_ALL ) ;
	switch ( pItem->GetTypeID () % 10 )
	{
	case 1:
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120120 ) ) ;
		break ;
	case 2:
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120121 ) ) ;
		break ;
	case 3:
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120122 ) ) ;
		break ;
	case 4:
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120123 ) ) ;
		break ;
	default:
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110010 ), pItem->GetRepairCost () * 2 ) ;
		m_bReady = true ;
		break ;
	}
	m_StaInfo.SetWindowText ( szMsg ) ;
}

void CDlgSpecialRepair::ResetInfo()
{
	m_ImgItem.RemoveImage () ;
	m_ImgOre.RemoveImage () ;
	m_idPickItem = -1 ;
	m_idItem = -1 ;
	m_idOre = 0 ;
	m_bReady = false ;
	m_StaInfo.SetWindowText ( GameDataSetQuery()->GetStr ( 110013 ) ) ;
	m_StaCost.SetWindowText ( "" ) ;
}

void CDlgSpecialRepair::OnBtnOk()
{
	if ( m_ImgItem.GetImageLoadState () && m_bReady == 1 )
	{
		g_objHero.SendItemAction35 ( m_idItem, m_idOre, m_idNpc ) ;
		CDlgSpecialRepair::ResetInfo () ;
	}
}

void CDlgSpecialRepair::OnBtnCancel()
{
	CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_ICON_DROP, SRP_DLG_ALL ) ;
	CDlgSpecialRepair::GetParent()->PostMessage( WM_MY_MESSAGE, SRP_ON_REPAIR_CLOSE, 0 ) ;
}

void CDlgSpecialRepair::OnBtnClose()
{
	CDlgSpecialRepair::OnBtnCancel () ;
}
