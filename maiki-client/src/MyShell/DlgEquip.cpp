#include "stdafx.h"
#include "myshell.h"
#include "DlgEquip.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	EQP_ON_MSGDLG_GOODS	= 0x0B ;
const int	EQP_DLG_EQUIP		= 0x33 ;
const int	EQP_ON_MSGDLG_HIDE	= 0x0C ;
const int	EQP_ON_MSGDLG_POINT	= 0x0D ;
const int	EQP_ON_MSGDLG_IMAGE	= 0x0F ;
const int	EQP_ON_ICON_PICKUP	= 0x12 ;
const int	EQP_ON_ICON_DROP	= 0x13 ;
const int	EQP_DLG_ALL			= 0x3A ;
const int	EQP_ON_ITEM_TYPE	= 0x112 ;
const int	EQP_ON_SEL_EQUIP	= 0x2A5 ;
const int	EQP_ON_SECRET		= 0x28C ;

const int	EQP_ITEMPOSITION_12	= 12 ;

CDlgEquip::CDlgEquip(CWnd* pParent )
	: CMyDialog(CDlgEquip::IDD, pParent)
{
	m_PickUpMousePnt = CPoint ( 0, 0 );
	m_pImgEquip [ 0 ] = &m_ImgShoe ;
	m_pImgEquip [ 1 ] = &m_ImgWeapon ;
	m_pImgEquip [ 2 ] = &m_ImgNeck ;
	m_pImgEquip [ 3 ] = &m_ImgHead ;
	m_pImgEquip [ 4 ] = &m_ImgGear ;
	m_pImgEquip [ 5 ] = &m_ImgBody ;
	m_nPickUpItemID = 0 ;
	m_nPickUpItemPosition = 0 ;
	m_nNoteAmount = 0 ;
	m_nNumPos [ 0 ] = 0 ;
	m_nNumPos [ 1 ] = 0 ;
	m_nNumPos [ 2 ] = 0 ;
	m_nNumPos [ 3 ] = 0 ;
	m_nSelPosition = 0 ;
	m_pImgEquip [ 7 ] = &m_ImgMantle ;
	m_pImgEquip [ 6 ] = &m_ImgMount ;
}


void CDlgEquip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3134, m_BtnSecret);
	DDX_Control(pDX, 1029, m_StaNote);
	DDX_Control(pDX, 1445, m_ImgNote);
	DDX_Control(pDX, 1444, m_ImgNoteWeapon);
	DDX_Control(pDX, 1443, m_ImgNoteShoe);
	DDX_Control(pDX, 1440, m_ImgNoteNeck);
	DDX_Control(pDX, 1439, m_ImgNoteHead);
	DDX_Control(pDX, 1441, m_ImgNoteGear);
	DDX_Control(pDX, 1442, m_ImgNoteBody);
	DDX_Control(pDX, 1115, m_BtnRight);
	DDX_Control(pDX, 1463, m_BtnLeft);
	DDX_Control(pDX, 1915, m_ImgVr);
	DDX_Control(pDX, IDC_IMG_MOUNT, m_ImgMount);
	DDX_Control(pDX, IDC_IMG_WEAPON, m_ImgWeapon);
	DDX_Control(pDX, 2154, m_ImgMantle);
	DDX_Control(pDX, IDC_IMG_SHOE, m_ImgShoe);
	DDX_Control(pDX, IDC_IMG_NECK, m_ImgNeck);
	DDX_Control(pDX, IDC_IMG_HEAD, m_ImgHead);
	DDX_Control(pDX, IDC_IMG_GEAR, m_ImgGear);
	DDX_Control(pDX, IDC_IMG_BODY, m_ImgBody);
}

BEGIN_MESSAGE_MAP(CDlgEquip, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(1463, OnBtnLeft)
	ON_BN_CLICKED(1115, OnBtnRight)
	ON_BN_CLICKED(3134, OnBtnSecret)
	ON_BN_CLICKED(1438, OnImgEquip)
	ON_BN_CLICKED(1471, OnImgEquip)
	ON_BN_CLICKED(1472, OnImgEquip)
	ON_BN_CLICKED(1915, OnImgEquip)
	ON_BN_CLICKED(1449, OnImgEquip)
	ON_BN_CLICKED(1565, OnImgEquip)
END_MESSAGE_MAP()

LRESULT CDlgEquip::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_MSGDLG_HIDE);
		}
		else
		{
			m_btTurn = 0 ;
			m_nRotate = 30 ;
			CRect rect ;
			CMyDialog::GetDlgRect( rect ) ;
			CDlgEquip::FlashEquip() ;
			CDlgEquip::SetRoleInfo();
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case WM_LBUTTONDOWN:
			{
				if ( m_nPickUpItemID != -1 )
				{
					if ( g_objHero.TryItem( m_nPickUpItemID, lParam ) )
					{
						CItem* pItem = g_objHero.GetItem ( m_nPickUpItemID, true ) ;
						if ( pItem != NULL )
							CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ITEM_TYPE, pItem->GetTypeID () ) ;
						CDlgEquip::HeroEquipItem( lParam ) ;
					}
					else
					{
						return true;
					}
				}
				else
				{
					CItem* pEquip = g_objHero.GetEquipment ( m_nPickUpItemPosition ) ;
					if ( pEquip != NULL )
						CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ITEM_TYPE, pEquip->GetTypeID () ) ;
					CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ICON_DROP, EQP_DLG_ALL ) ;
					CDlgEquip::FlashEquip() ;
				}
			}
			break ;
		case WM_RBUTTONDBLCLK:
			{
				if ( m_nPickUpItemID != -1 )
				{
					if ( g_objHero.TryItem( m_nPickUpItemID, lParam ) )
					{
						g_objHero.UnequipItem( lParam ) ;
						CItem* pItem = g_objHero.GetItem ( m_nPickUpItemID, true ) ;
						if ( pItem != NULL )
							CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ITEM_TYPE, pItem->GetTypeID () ) ;
						CDlgEquip::HeroEquipItem( lParam ) ;
					}
					else
					{
						return true ;
					}
				}
			}
			break ;
		case WM_RBUTTONDOWN:
			{
				g_objHero.UnequipItem( lParam ) ;
				CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ICON_DROP, EQP_DLG_ALL ) ;
			}
			break ;
		case WM_LBUTTONDBLCLK:
			{
				if ( gpDlgShell->m_uCmd == CMyShellDlg::CMD_DATA33 || gpDlgShell->m_uCmd == CMyShellDlg::CMD_DATA34 )
					break ;
				m_nPickUpItemPosition = lParam ;
				::GetCursorPos( &m_PickUpMousePnt ) ;
				CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ICON_PICKUP, EQP_DLG_EQUIP ) ;
				m_nPickUpItemID = -1 ;
			}
			break ;
		case EQP_ON_MSGDLG_POINT:
			CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_MSGDLG_POINT, lParam ) ;
			break;
		case EQP_ON_MSGDLG_IMAGE:
			{
				m_nMouseMovePosition = lParam ;
				CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_MSGDLG_GOODS, EQP_DLG_EQUIP ) ;
			}
			break ;
		case EQP_ON_MSGDLG_HIDE:
			CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_MSGDLG_HIDE);
			break;
		default:
			break ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEquip::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_ImgVr.Init ( rect.left, rect.top, NULL, BG_IMAGE, -1, "RoleVrBG" ) ;
	m_ImgMantle.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "NULL" ) ;
	m_ImgMantle.SetBkOffset ( 5, 5 ) ;
	m_ImgMantle.SetItemPos( EQP_ITEMPOSITION_12 ) ;
	m_ImgShoe.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash06" );
	m_ImgShoe.SetBkOffset ( 10, 10 ) ;
	m_ImgShoe.SetItemPos( ITEMPOSITION_SHOES ) ;
	m_ImgWeapon.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash05" );
	m_ImgWeapon.SetBkOffset ( 10, 10 ) ;
	m_ImgWeapon.SetItemPos( ITEMPOSITION_WEAPONR ) ;
	m_ImgNeck.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash02" );
	m_ImgNeck.SetBkOffset ( 10, 10 ) ;
	m_ImgNeck.SetItemPos( ITEMPOSITION_NECKLACE ) ;
	m_ImgHead.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash01" );
	m_ImgHead.SetBkOffset ( 10, 10 ) ;
	m_ImgHead.SetItemPos( ITEMPOSITION_HELMET ) ;
	m_ImgGear.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash04" );
	m_ImgGear.SetBkOffset ( 10, 10 ) ;
	m_ImgGear.SetItemPos( ITEMPOSITION_TREASURE ) ;
	m_ImgBody.Init ( rect.left, rect.top, NULL, EQUIPITEM_IMAGE, -1, "RoleInfoSash03" );
	m_ImgBody.SetBkOffset ( 10, 10 ) ;
	m_ImgBody.SetItemPos( ITEMPOSITION_ARMOR ) ;
	m_ImgMount.Init(rect.left,rect.top,NULL,EQUIPITEM_IMAGE,-1,"RoleInfoSash07");
	m_ImgMount.SetBkOffset ( 5, 5 ) ;
	m_ImgMount.SetItemPos(ITEMPOSITION_MOUNT);
	m_BtnLeft.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnRight.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_ImgNoteHead.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNoteShoe.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNoteNeck.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNoteWeapon.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNoteGear.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNoteBody.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_ImgNote.Init ( rect.left, rect.top, "ROleNote", 0, -1, "NULL" ) ;
	m_StaNote.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaNote.SetFontName ( 1 ) ;
	m_BtnSecret.Init ( rect.left, rect.top, "bat_secretBtn", 0, 0, "NULL", 0 ) ;
	m_nNumPos [ 0 ] = strtol ( GameDataSetQuery()->GetStr ( 161417 ), NULL, 10 ) ;
	if ( m_nNumPos [ 0 ] == 0 )
		m_nNumPos [ 0 ] = 60 ;
	m_nNumPos [ 1 ] = strtol ( GameDataSetQuery()->GetStr ( 161414 ), NULL, 10 ) ;
	if ( m_nNumPos [ 1 ] == 0 )
		m_nNumPos [ 1 ] = 0 ;
	m_nNumPos [ 2 ] = strtol ( GameDataSetQuery()->GetStr ( 161415 ), NULL, 10 ) ;
	if ( m_nNumPos [ 2 ] == 0 )
		m_nNumPos [ 2 ] = 12 ;
	m_nNumPos [ 3 ] = strtol ( GameDataSetQuery()->GetStr ( 161416 ), NULL, 10 ) ;
	if ( m_nNumPos [ 3 ] == 0 )
		m_nNumPos [ 3 ] = 28 ;
	return TRUE;
}

void CDlgEquip::Show(int x,int y)
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		m_ImgVr.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_BtnLeft.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_BtnRight.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgHead.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgNeck.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgGear.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgBody.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgShoe.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgWeapon.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgMount.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ImgMantle.Show(m_Pnt.x+x, m_Pnt.y +y) ;
		m_ImgVr.ShowImageEffect () ;
		if ( m_btTurn == 1 )
			m_nRotate = ( m_nRotate - 10 ) % 360 ;
		else if ( m_btTurn == 2 )
			m_nRotate = ( m_nRotate + 10 ) % 360 ;
		CMyPos RolePos;
		RolePos.x = x + 110;
		RolePos.y = 270;
		g_objHero.m_objDummy.ShowDummy(RolePos,130,0,m_nRotate);
		if ( m_ImgNoteHead.IsWindowEnabled () )
			m_ImgNoteHead.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNoteNeck.IsWindowEnabled () )
			m_ImgNoteNeck.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNoteBody.IsWindowEnabled () )
			m_ImgNoteBody.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNoteWeapon.IsWindowEnabled () )
			m_ImgNoteWeapon.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNoteGear.IsWindowEnabled () )
			m_ImgNoteGear.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNoteShoe.IsWindowEnabled () )
			m_ImgNoteShoe.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_ImgNote.IsWindowEnabled () )
			m_ImgNote.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
		if ( m_StaNote.IsWindowEnabled () )
		{
			m_StaNote.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
			if ( m_nNoteAmount > 0 )
			{
				CRect rect ;
				::GetWindowRect ( m_StaNote.m_hWnd, rect ) ;
				CDlgEquip::ScreenToClient ( rect ) ;
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				int nPosX = m_nNumPos [ 0 ] + rect.left + x + m_Pnt.x ;
				int nPosY = m_nNumPos [ 1 ] + rect.top + y + m_Pnt.y ;
				char szNum[64] = "" ;
				_itoa ( m_nNoteAmount, szNum, 10 ) ;
				CMyBitmap::ShowString ( nPosX, nPosY, 0xff0000, szNum, GameDataSetQuery()->GetStr ( 10049 ), 12, false ) ;
				nPosX = m_nNumPos [ 2 ] + rect.left + x + m_Pnt.x ;
				nPosY = m_nNumPos [ 3 ] + rect.top + y + m_Pnt.y ;
				memset ( szNum, 0, sizeof ( szNum ) ) ;
				_itoa ( 6 - m_nNoteAmount, szNum, 10 ) ;
				CMyBitmap::ShowString ( nPosX, nPosY, 0xff0000, szNum, GameDataSetQuery()->GetStr ( 10049 ), 12, false ) ;
			}
		}
		m_BtnSecret.Show ( m_Pnt.x+x, m_Pnt.y +y) ;
	}
}

void CDlgEquip::HeroEquipItem(int nPos)
{
	g_objHero.EquipItem( nPos, m_nPickUpItemID ) ;
	g_bPickUp = false ;
	m_nPickUpItemID = 0 ;

	CDlgEquip::GetParent ()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ICON_DROP,  EQP_DLG_ALL) ;
}

void CDlgEquip::FlashEquip()
{
	if ( !m_bCreated )
		return ;
	CDlgEquip::ResetEquipNote () ;

	CItem *pEquip = NULL ;
	bool bMasterWork = true ;

	m_ImgVr.DelImageEffect ( "", 0 ) ;

	m_ImgShoe.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_SHOES ) ;
	if ( pEquip != NULL )
	{
		m_ImgShoe.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgShoe.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgShoe.SetBkID ( "RoleInfoSash06" ) ;
	}

	m_ImgWeapon.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_WEAPONR ) ;
	if ( pEquip != NULL )
	{
		m_ImgWeapon.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgWeapon.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgWeapon.SetBkID ( "RoleInfoSash05" ) ;
	}


	m_ImgNeck.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_NECKLACE ) ;
	if ( pEquip != NULL )
	{
		m_ImgNeck.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgNeck.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgNeck.SetBkID ( "RoleInfoSash02" ) ;
	}


	m_ImgHead.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_HELMET ) ;
	if ( pEquip != NULL )
	{
		m_ImgHead.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgHead.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgHead.SetBkID ( "RoleInfoSash01" ) ;
	}

	m_ImgGear.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_TREASURE ) ;
	if ( pEquip != NULL )
	{
		m_ImgGear.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgGear.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgGear.SetBkID ( "RoleInfoSash04" ) ;
	}

	m_ImgBody.RemoveImage() ;
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_ARMOR ) ;
	if ( pEquip != NULL )
	{
		m_ImgBody.InsertImage( NULL, pEquip->GetID(),pEquip->GetTypeID () );
		m_ImgBody.SetBkID ( "PublicSash64" ) ;
		if ( pEquip->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgBody.SetBkID ( "RoleInfoSash03" ) ;
	}

	m_ImgMount.RemoveImage();
	pEquip = g_objHero.GetEquipment( ITEMPOSITION_MOUNT );
	if (pEquip != NULL )
	{
		m_ImgMount.InsertImage(NULL,pEquip->GetID(),pEquip->GetTypeID ());
		m_ImgMount.SetBkID ( "RoleSash" ) ;
	}
	else
		m_ImgMount.SetBkID ( "RoleInfoSash07" ) ;

	m_ImgMantle.RemoveImage();
	pEquip = g_objHero.GetEquipment(EQP_ITEMPOSITION_12);
	if (pEquip != NULL )
	{
		m_ImgMantle.InsertImage(NULL,pEquip->GetID(),pEquip->GetTypeID ());
		m_ImgMantle.SetBkID ( "RoleSash" ) ;
	}
	else
		m_ImgMantle.SetBkID ( "RoleInfoSash09" ) ;

	if ( bMasterWork )
	{
		if ( g_objHero.GetProfession () == 10 )
			m_ImgVr.AddImageEffect ( "MasterWork02", true, false ) ;
		else if ( g_objHero.GetProfession () == 20 )
			m_ImgVr.AddImageEffect ( "MasterWork01", true, false ) ;
		else
			m_ImgVr.AddImageEffect ( "MasterWork03", true, false ) ;
	}
	CDlgEquip::CheckEquipNote () ;
}

CPoint CDlgEquip::GetPickUpMousePnt()
{
	return m_PickUpMousePnt ;
}

int CDlgEquip::GetPickUpPosition()
{
	return m_nPickUpItemPosition ;
}

int CDlgEquip::GetMouseMovePosition()
{
	return m_nMouseMovePosition ;
}

void CDlgEquip::SetRoleInfo()
{
}

void CDlgEquip::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_nPickUpItemID != -1 )
	{
		CItem* pItem = g_objHero.GetItem(m_nPickUpItemID, true);
		if (pItem && g_objHero.TryItem(pItem)
			&& (pItem->GetSort() == ITEMSORT_HELMET
			|| pItem->GetSort() == ITEMSORT_TREASURE
			|| pItem->GetSort() == ITEMSORT_WEAPON_SINGLE_HAND|| pItem->GetSort() == ITEMSORT_WEAPON_DOUBLE_HAND
			|| pItem->GetSort() == ITEMSORT_RING
			|| pItem->GetSort() == ITEMSORT_ARMOR
			|| pItem->GetSort() == ITEMSORT_NECKLACE
			|| pItem->GetSort() == ITEMSORT_MOUNT
			|| pItem->GetSort() == 14
			|| pItem->GetSort() == ITEMSORT_SHOES))
		{
			g_objHero.UseItem(pItem->GetID(), 0);
			CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_ICON_DROP, EQP_DLG_ALL ) ;
			CDlgEquip::FlashEquip() ;
		}
	}
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgEquip::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgEquip::GetParent()->PostMessage(WM_MOUSEMOVE,nFlags,lParam);
	CMyDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgEquip::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			const int nPosition[8] = { ITEMPOSITION_SHOES, ITEMPOSITION_WEAPONR, ITEMPOSITION_NECKLACE, ITEMPOSITION_HELMET,
				ITEMPOSITION_TREASURE, ITEMPOSITION_ARMOR, ITEMPOSITION_MOUNT, EQP_ITEMPOSITION_12 } ;
			CRect rect ;
			for ( int i = 0 ; i < 8 ; i++ )
			{
				::GetWindowRect ( m_pImgEquip [ i ]->m_hWnd, rect ) ;
				if ( ::PtInRect ( rect, pt ) )
				{
					if ( g_objHero.GetEquipment ( nPosition [ i ] ) != NULL )
					{
						m_nSelPosition = nPosition [ i ] ;
						CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_SEL_EQUIP, 0 ) ;
					}
					break ;
				}
			}
			if ( gpDlgShell->m_uCmd == CMyShellDlg::CMD_DATA33 || gpDlgShell->m_uCmd == CMyShellDlg::CMD_DATA34 )
				break ;
			::GetWindowRect ( m_BtnLeft.m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
				m_btTurn = 1 ;
			else
			{
				::GetWindowRect ( m_BtnRight.m_hWnd, rect ) ;
				if ( ::PtInRect ( rect, pt ) )
					m_btTurn = 2 ;
			}
			if ( pMsg->hwnd != m_hWnd )
				::PostMessage ( m_hWnd, WM_LBUTTONDOWN, pMsg->wParam, pMsg->lParam ) ;
		}
		break ;
	case WM_LBUTTONUP:
		m_btTurn = 0 ;
		return CMyDialog::PreTranslateMessage(pMsg);
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgEquip::OnBtnLeft()
{
}

void CDlgEquip::OnBtnRight()
{
}

void CDlgEquip::OnBtnSecret()
{
	CDlgEquip::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, EQP_ON_SECRET, 1 ) ;
}

void CDlgEquip::OnImgEquip()
{
}

BOOL CDlgEquip::TestEmbedGem( CItem* pItem, CItem* pGem )
{
	if ( pItem == NULL || pGem == NULL )
		return false ;
	if ( !pItem->IsEquipment () || pItem->GetSort () == 14 || pItem->GetSort () == ITEMSORT_WEAPON_SINGLE_HAND )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141411 ) ) ;
		return false ;
	}
	if ( pItem->TestStatus ( 1 ) )
	{
		char szMsg[255] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141414 ), pGem->GetName () ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
		return false ;
	}
	if ( pGem->IsMoonBoxEx () )
	{
		if ( pItem->GetGem1 () != 0 && pItem->GetGem2 () != 0 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142211 ) ) ;
			return false ;
		}
		if ( pItem->GetGem1 () == 0 && pItem->GetGem2 () == 0 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142210 ) ) ;
			return false ;
		}
	}
	else if ( pItem->GetGem1 () != 0 || pItem->GetGem2 () != 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141412 ) ) ;
		return false ;
	}
	if ( pItem->GetAmount () < pItem->GetAmountLimit () )
	{
		char szMsg[255] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141413 ), pGem->GetName () ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
		return false ;
	}
	return true ;
}

void CDlgEquip::CheckEquipNote()
{
	BOOL bAllEquip = true ;
	BOOL bNoNote = true ;
	const int nPosition[6] = { ITEMPOSITION_HELMET, ITEMPOSITION_NECKLACE, ITEMPOSITION_ARMOR, ITEMPOSITION_WEAPONR,
		ITEMPOSITION_TREASURE, ITEMPOSITION_SHOES } ;
	std::vector<int> setNote ;
	std::vector<int> setEmpty ;
	for ( int i = 0 ; i < 6 ; i++ )
	{
		CItem* pItem = g_objHero.GetEquipment ( nPosition [ i ] ) ;
		if ( pItem != NULL )
		{
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( pItem->GetTypeID () + 10, infoType ) )
			{
				if ( ( DWORD ) infoType.ucRequiredLevel <= g_objHero.GetLev () )
				{
					bNoNote = false ;
					setNote.push_back ( nPosition [ i ] ) ;
				}
			}
		}
		else
		{
			bAllEquip = false ;
			bNoNote = false ;
			setEmpty.push_back ( nPosition [ i ] ) ;
		}
	}
	char szText[255] = "" ;
	if ( !bAllEquip )
	{
		for ( UINT i = 0 ; i < setEmpty.size () ; i++ )
			CDlgEquip::SetEquipNote ( setEmpty [ i ], 0 ) ;
	}
	if ( !bNoNote )
	{
		for ( UINT i = 0 ; i < setNote.size () ; i++ )
			CDlgEquip::SetEquipNote ( setNote [ i ], 1 ) ;
	}
	if ( bAllEquip && bNoNote )
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160229 ) ) ;
		m_StaNote.SetWindowText ( szText ) ;
		m_StaNote.SetFontColor ( 0xe6b400 ) ;
	}
	else
	{
		m_nNoteAmount = setEmpty.size () + setNote.size () ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160228 ), m_nNoteAmount, 6 - m_nNoteAmount ) ;
		m_StaNote.SetWindowText ( szText ) ;
		m_StaNote.SetFontColor ( 0xffff ) ;
		m_ImgNote.EnableWindow ( true ) ;
	}
	m_StaNote.EnableWindow ( true ) ;
}

void CDlgEquip::SetEquipNote( int nPosition, int nMode )
{
	CMyImage* pImg = NULL ;
	CMyImage* pNote = NULL ;
	switch ( nPosition )
	{
	case ITEMPOSITION_HELMET:
		pImg = &m_ImgHead ;
		pNote = &m_ImgNoteHead ;
		break ;
	case ITEMPOSITION_NECKLACE:
		pImg = &m_ImgNeck ;
		pNote = &m_ImgNoteNeck ;
		break ;
	case ITEMPOSITION_ARMOR:
		pImg = &m_ImgBody ;
		pNote = &m_ImgNoteBody ;
		break ;
	case ITEMPOSITION_WEAPONR:
		pImg = &m_ImgWeapon ;
		pNote = &m_ImgNoteWeapon ;
		break ;
	case ITEMPOSITION_TREASURE:
		pImg = &m_ImgGear ;
		pNote = &m_ImgNoteGear ;
		break ;
	case ITEMPOSITION_SHOES:
		pImg = &m_ImgShoe ;
		pNote = &m_ImgNoteShoe ;
		break ;
	default:
		return ;
	}
	if ( nMode == 0 )
	{
		pImg->ChangeImageType ( 0 ) ;
		pImg->SetBkID ( "PublicSash64" ) ;
		pImg->RemoveImage () ;
		pImg->InsertImage ( "ROleNote", 0, 0, false, 0xFF ) ;
	}
	else if ( nMode == 1 )
		pNote->EnableWindow ( true ) ;
}

void CDlgEquip::ResetEquipNote()
{
	if ( !m_bCreated )
		return ;
	m_ImgHead.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgShoe.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgNeck.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgWeapon.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgGear.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgBody.ChangeImageType ( EQUIPITEM_IMAGE ) ;
	m_ImgNoteHead.EnableWindow ( false ) ;
	m_ImgNoteShoe.EnableWindow ( false ) ;
	m_ImgNoteNeck.EnableWindow ( false ) ;
	m_ImgNoteWeapon.EnableWindow ( false ) ;
	m_ImgNoteGear.EnableWindow ( false ) ;
	m_ImgNoteBody.EnableWindow ( false ) ;
	m_ImgNote.EnableWindow ( false ) ;
	m_StaNote.SetWindowText ( "" ) ;
	m_nNoteAmount = 0 ;
}
