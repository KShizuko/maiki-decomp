#include "stdafx.h"
#include "MyShell.h"
#include "DlgGemInlay.h"

#include "Hero.h"
#include "Item.h"
#include "ItemData.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GEM_ON_CLOSE		= 0x28 ;
const int	GEM_ON_CONFIRM		= 0xDA ;
const int	GEM_ON_ICON_DROP	= 0x13 ;
const int	GEM_DLG_GEMINLAY	= 0x3A ;
const int	GEM_CMD_PICKUP		= CMD_NORMAL + 3 ;
const int	GEM_ITEM_POS		= 0x67 ;
const int	GEM_CMD_MSG			= CMD_NORMAL + 197 ;
const DWORD	GEM_ENCHASE_COST	= 100000 ;
const int	GEM_TYPE_GEM		= 1038 ;
const int	GEM_SORT_GEM		= 9 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
static void GemPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgGemInlay::CDlgGemInlay(CWnd* pParent )
	: CMyDialog(CDlgGemInlay::IDD, pParent)
{
}


void CDlgGemInlay::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1460, m_Sta1460);
	DDX_Control(pDX, 1459, m_Sta1459);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1837, m_ImgGemBk2);
	DDX_Control(pDX, 1836, m_ImgGemBk1);
	DDX_Control(pDX, 1830, m_ImgItem);
	DDX_Control(pDX, 1832, m_ImgGem2);
	DDX_Control(pDX, 1831, m_ImgGem1);
	DDX_Control(pDX, 1616, m_BtnClose);
	DDX_Control(pDX, 1835, m_BtnCancel);
	DDX_Control(pDX, 1834, m_BtnBackout);
	DDX_Control(pDX, 1833, m_BtnEnchase);
	DDX_Control(pDX, 1113, m_BtnHelp);
}

BEGIN_MESSAGE_MAP(CDlgGemInlay, CMyDialog)
	ON_BN_CLICKED(1616, OnBtnClose)
	ON_BN_CLICKED(1833, OnBtnEnchase)
	ON_BN_CLICKED(1834, OnBtnBackout)
	ON_BN_CLICKED(1830, OnImgItem)
	ON_BN_CLICKED(1831, OnImgGem1)
	ON_BN_CLICKED(1835, OnBtnCancel)
	ON_BN_CLICKED(1832, OnImgGem2)
END_MESSAGE_MAP()

void CDlgGemInlay::OnBtnClose()
{
	m_ImgItem.RemoveImage () ;
	m_ImgGem2.RemoveImage () ;
	m_ImgGem1.RemoveImage () ;
	CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_CLOSE ) ;
	CMyDialog::EnableWindow ( false ) ;
}

void CDlgGemInlay::OnCancel()
{
	CDlgGemInlay::OnBtnClose () ;
}

void CDlgGemInlay::OnBtnCancel()
{
	this->OnCancel () ;
}

void CDlgGemInlay::OnBtnEnchase()
{
	if ( !m_ImgItem.GetImageLoadState () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120150 ) ) ;
		return ;
	}
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem == NULL )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 100031 ) ) ;
		return ;
	}
	BYTE btType = 0 ;
	if ( pItem->GetGem1 () == 0xFF )
		btType = 1 ;
	if ( pItem->GetGem2 () == 0xFF )
		btType = 2 ;
	switch ( btType )
	{
	case 0:
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120151 ), pItem->GetName () ) ;
		return ;
	case 1:
		if ( !m_ImgGem1.GetImageLoadState () )
		{
			g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120152 ), pItem->GetName () ) ;
			return ;
		}
		break ;
	case 2:
		if ( !m_ImgGem2.GetImageLoadState () && !m_ImgGem1.GetImageLoadState () )
		{
			g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120152 ), pItem->GetName () ) ;
			return ;
		}
		break ;
	}
	int nAmount = 0 ;
	if ( pItem->GetGem1 () == 0xFF && m_ImgGem1.GetImageLoadState () )
		nAmount = 1 ;
	else if ( pItem->GetGem1 () > 0 && pItem->GetGem1 () < 0xFF )
		m_idGem1 = 0 ;
	if ( pItem->GetGem2 () == 0xFF && m_ImgGem2.GetImageLoadState () )
		nAmount++ ;
	else if ( pItem->GetGem2 () > 0 && pItem->GetGem2 () < 0xFF )
		m_idGem2 = 0 ;
	if ( nAmount * GEM_ENCHASE_COST > g_objHero.GetMoney () )
	{
		CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_CONFIRM, 0 ) ;
		CDlgGemInlay::OnBtnClose () ;
		return ;
	}
	g_objHero.SendDataArray4C ( m_idItem, m_idGem1, m_idGem2 ) ;
	CDlgGemInlay::OnBtnClose () ;
}

void CDlgGemInlay::OnBtnBackout()
{
	if ( !m_ImgItem.GetImageLoadState () )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem == NULL )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 100031 ) ) ;
		return ;
	}
	if ( pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( GEM_CMD_MSG, 127305 ) ;
		return ;
	}
	BYTE btAmount = 0 ;
	if ( pItem->GetGem1 () > 0 && pItem->GetGem1 () < 0xFF )
		btAmount = 1 ;
	if ( pItem->GetGem2 () > 0 && pItem->GetGem2 () < 0xFF )
		btAmount++ ;
	switch ( btAmount )
	{
	case 0:
		{
			if ( gpDlgShell )
				GemPlaySoundEvent ( 0x2776 ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 120153 ), pItem->GetName () ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		return ;
	case 1:
	case 2:
		if ( m_nBackoutType )
		{
			CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_CONFIRM, 1 ) ;
			CDlgGemInlay::OnBtnClose () ;
			return ;
		}
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120154 ) ) ;
		return ;
	}
}

void CDlgGemInlay::BackoutGem()
{
	if ( m_nBackoutType == 1 )
		m_wGem2 = 0 ;
	else
		m_wGem1 = 0 ;
	g_objHero.SendDataArray4D ( m_idItem, m_wGem1, m_wGem2 ) ;
}

BOOL CDlgGemInlay::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return FALSE ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_ImgItem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBackout.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEnchase.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1459.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1460.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_ImgGem1.IsWindowEnabled () )
		{
			m_ImgGemBk1.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgGem1.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_wGem1 != 0 )
			{
				ItemTypeInfo info ;
				if ( CItem::s_ItemData.GetItemTypeInfo ( ( m_wGem1 + 104823 ) * 10, info ) )
				{
					IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( info.uID, 0 ) ;
					if ( pIcon == NULL )
						return FALSE ;
					CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
					if ( pBmp == NULL )
						return FALSE ;
					pBmp->ShowEx ( m_ImgGem1.GetIntPoint ().x + m_Pnt.x, m_ImgGem1.GetIntPoint ().y + m_Pnt.y, NULL, 50, 50, 0, 0, 0 ) ;
				}
			}
			m_ImgGem1.ShowImageEffect () ;
		}
		if ( m_ImgGem2.IsWindowEnabled () )
		{
			m_ImgGemBk2.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgGem2.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_wGem2 != 0 )
			{
				ItemTypeInfo info ;
				if ( CItem::s_ItemData.GetItemTypeInfo ( ( m_wGem2 + 104823 ) * 10, info ) )
				{
					IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( info.uID, 0 ) ;
					if ( pIcon == NULL )
						return FALSE ;
					CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
					if ( pBmp == NULL )
						return FALSE ;
					pBmp->ShowEx ( m_ImgGem2.GetIntPoint ().x + m_Pnt.x, m_ImgGem2.GetIntPoint ().y + m_Pnt.y, NULL, 50, 50, 0, 0, 0 ) ;
				}
			}
			m_ImgGem2.ShowImageEffect () ;
		}
	}
	return TRUE ;
}

BOOL CDlgGemInlay::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgGemInlay::GetDlgRect ( rect ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 120173 ) ) ;
	m_Sta1459.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1459.SetWindowText ( GameDataSetQuery()->GetStr ( 127026 ) ) ;
	m_Sta1460.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1460.SetWindowText ( GameDataSetQuery()->GetStr ( 127027 ) ) ;

	m_ImgItem.Init ( rect.left, rect.top, NULL, 17, -1, "SmeltSash" ) ;
	m_ImgItem.SetItemPos ( GEM_ITEM_POS ) ;
	m_ImgItem.SetBkOffset ( 21, 21 ) ;
	m_ImgGem2.Init ( rect.left, rect.top, NULL, 1, -1, "NULL" ) ;
	m_ImgGem1.Init ( rect.left, rect.top, NULL, 1, -1, "NULL" ) ;
	m_ImgGemBk1.Init ( rect.left, rect.top, "SmeltSash", 0, -1, "NULL" ) ;
	m_ImgGemBk2.Init ( rect.left, rect.top, "SmeltSash", 0, -1, "NULL" ) ;
	m_ImgGemBk1.EnableWindow ( false ) ;
	m_ImgGemBk2.EnableWindow ( false ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnBackout.Init ( rect.left, rect.top, "backout" ) ;
	m_BtnEnchase.Init ( rect.left, rect.top, "enchase" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_strBg = "PublicBG03";

	return TRUE;
}

void CDlgGemInlay::ResetInfo()
{
	m_idItem = 0 ;
	m_idGem1 = 0 ;
	m_wGem1 = 0 ;
	m_idGem2 = 0 ;
	m_wGem2 = 0 ;
	m_ImgGem1.EnableWindow ( false ) ;
	m_ImgGem2.EnableWindow ( false ) ;
	m_idPickUpItem = 0 ;
	m_nBackoutType = 0 ;
	m_ImgGem1.RemoveImage () ;
	m_ImgGem2.RemoveImage () ;
	m_ImgGem1.DelImageEffect ( "" ) ;
	m_ImgGem2.DelImageEffect ( "" ) ;
}

void CDlgGemInlay::OnImgItem()
{
	if ( !g_bPickUp )
		return ;
	if ( m_ImgItem.GetImageLoadState () )
		return ;
	if ( m_idPickUpItem == 0 )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idPickUpItem, true ) ;
	if ( pItem == NULL )
		return ;
	if ( !pItem->IsEquipment () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120156 ) ) ;
		return ;
	}
	if ( pItem->GetGem1 () == 0 )
	{
		if ( gpDlgShell )
			GemPlaySoundEvent ( 0x2777 ) ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120155 ) ) ;
		return ;
	}
	if ( pItem->GetGem1 () > 0 && pItem->GetGem1 () <= 0xFF )
	{
		m_ImgGem1.EnableWindow ( true ) ;
		if ( pItem->GetGem1 () != 0xFF )
			m_wGem1 = pItem->GetGem1 () ;
		if ( pItem->GetGem2 () > 0 && pItem->GetGem2 () <= 0xFF )
		{
			m_ImgGem2.EnableWindow ( true ) ;
			if ( pItem->GetGem2 () != 0xFF )
				m_wGem2 = pItem->GetGem2 () ;
		}
	}
	m_idItem = pItem->GetID () ;
	m_ImgItem.InsertImage ( NULL, m_idItem, 0, true ) ;
	CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_ICON_DROP, GEM_DLG_GEMINLAY ) ;
	CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_CMD_PICKUP, 0 ) ;
}

LRESULT CDlgGemInlay::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			CDlgGemInlay::ResetInfo () ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 0x0C:
			CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x0C, 0 ) ;
			break ;
		case 0x0D:
			CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x0D, lParam ) ;
			break ;
		case 0x0F:
			CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x0B, GEM_ITEM_POS ) ;
			break ;
		}
	}
	else if ( message == WM_LBUTTONDOWN )
	{
		if ( g_bPickUp && m_ImgItem.GetImageLoadState () )
		{
			CItem* pGem = g_objHero.GetItem ( m_idPickUpItem, true ) ;
			if ( pGem && pGem->GetSort () == GEM_SORT_GEM && pGem->GetSubType () == 0 )
			{
				CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
				if ( pItem )
				{
					if ( pItem->GetGem1 () == 0xFF )
						CDlgGemInlay::OnImgGem1 () ;
					else if ( pItem->GetGem2 () == 0xFF )
						CDlgGemInlay::OnImgGem2 () ;
					else
						g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120157 ), pItem->GetName (), pItem->GetName () ) ;
				}
			}
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

OBJID CDlgGemInlay::GetMouseMoveId()
{
	if ( m_ImgItem.m_bMouseMove )
		return m_idItem ;
	if ( m_ImgGem1.m_bMouseMove )
		return m_idGem1 ;
	return m_idGem2 ;
}

void CDlgGemInlay::OnImgGem1()
{
	char szMsg[256] ;
	if ( !m_ImgItem.GetImageLoadState () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120158 ) ) ;
		return ;
	}
	if ( m_idGem2 == m_idPickUpItem )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120172 ) ) ;
		return ;
	}
	if ( m_ImgGem1.GetImageLoadState () || m_wGem1 != 0 )
	{
		m_nBackoutType = 1 ;
		m_ImgGem1.AddImageEffect ( "Sbackout", false, false ) ;
		m_ImgGem2.DelImageEffect ( "" ) ;
		if ( gpDlgShell )
			GemPlaySoundEvent ( 0x2778 ) ;
		return ;
	}
	if ( !g_bPickUp || !m_ImgItem.GetImageLoadState () )
		return ;
	CItem* pGem = g_objHero.GetItem ( m_idPickUpItem, true ) ;
	if ( pGem && pGem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( GEM_CMD_MSG, 127304 ) ;
		g_bPickUp = false ;
		::PostCmd ( GEM_CMD_PICKUP, 0 ) ;
		return ;
	}
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem != NULL )
	{
		if ( pGem == NULL )
			return ;
		if ( pItem->IsEquipment () )
		{
			if ( ( pItem->GetSort () == 1 && !( pGem->GetGem1 () & 0x01 ) )
				|| ( pItem->GetSort () == 2 && !( pGem->GetGem1 () & 0x02 ) )
				|| ( pItem->GetSort () == 3 && !( pGem->GetGem1 () & 0x08 ) )
				|| ( pItem->GetSort () == 4 && !( pGem->GetGem1 () & 0x20 ) )
				|| ( pItem->GetSort () == 12 && !( pGem->GetGem1 () & 0x04 ) )
				|| ( pItem->GetSort () == 8 && !( pGem->GetGem1 () & 0x10 ) ) )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110026 ), pItem->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
				g_bPickUp = false ;
				PostCmd ( GEM_CMD_PICKUP ) ;
				return ;
			}
		}
	}
	if ( pGem == NULL )
		return ;
	if ( pGem->GetTypeID () / 1000 == GEM_TYPE_GEM )
	{
		m_idGem1 = m_idPickUpItem ;
		m_ImgGem1.InsertImage ( NULL, m_idPickUpItem, 0, true ) ;
		CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_ICON_DROP, GEM_DLG_GEMINLAY ) ;
		CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_CMD_PICKUP, 0 ) ;
	}
}

void CDlgGemInlay::OnImgGem2()
{
	char szMsg[256] ;
	if ( !m_ImgItem.GetImageLoadState () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120158 ) ) ;
		return ;
	}
	if ( m_idGem1 == m_idPickUpItem )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120172 ) ) ;
		return ;
	}
	if ( m_ImgGem2.GetImageLoadState () || m_wGem2 != 0 )
	{
		m_nBackoutType = 2 ;
		m_ImgGem2.AddImageEffect ( "Sbackout", false, false ) ;
		m_ImgGem1.DelImageEffect ( "" ) ;
		if ( gpDlgShell )
			GemPlaySoundEvent ( 0x2778 ) ;
		return ;
	}
	if ( !g_bPickUp || !m_ImgItem.GetImageLoadState () )
		return ;
	CItem* pGem = g_objHero.GetItem ( m_idPickUpItem, true ) ;
	if ( pGem && pGem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( GEM_CMD_MSG, 127304 ) ;
		g_bPickUp = false ;
		::PostCmd ( GEM_CMD_PICKUP, 0 ) ;
		return ;
	}
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem != NULL )
	{
		if ( pGem == NULL )
			return ;
		if ( pItem->IsEquipment () )
		{
			if ( ( pItem->GetSort () == 1 && !( pGem->GetGem1 () & 0x01 ) )
				|| ( pItem->GetSort () == 2 && !( pGem->GetGem1 () & 0x02 ) )
				|| ( pItem->GetSort () == 3 && !( pGem->GetGem1 () & 0x08 ) )
				|| ( pItem->GetSort () == 4 && !( pGem->GetGem1 () & 0x20 ) )
				|| ( pItem->GetSort () == 12 && !( pGem->GetGem1 () & 0x04 ) )
				|| ( pItem->GetSort () == 8 && !( pGem->GetGem1 () & 0x10 ) ) )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110026 ), pItem->GetName () ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
				g_bPickUp = false ;
				PostCmd ( GEM_CMD_PICKUP ) ;
				return ;
			}
		}
	}
	if ( pGem == NULL )
		return ;
	if ( pGem->GetTypeID () / 1000 == GEM_TYPE_GEM )
	{
		m_idGem2 = m_idPickUpItem ;
		m_ImgGem2.InsertImage ( NULL, m_idPickUpItem, 0, true ) ;
		CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_ON_ICON_DROP, GEM_DLG_GEMINLAY ) ;
		CDlgGemInlay::GetParent ()->PostMessage ( WM_MY_MESSAGE, GEM_CMD_PICKUP, 0 ) ;
		return ;
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120159 ) ) ;
}
