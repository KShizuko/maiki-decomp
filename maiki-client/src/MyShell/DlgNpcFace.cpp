#include "stdafx.h"
#include "myshell.h"
#include "DlgNpcFace.h"

#include "Role.h"
#include "Hero.h"
#include "Shop.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NFC_NPCFACE_CLOSE	= 0x29 ;

CDlgNpcFace::CDlgNpcFace(CWnd* pParent )
	: CMyDialog(CDlgNpcFace::IDD, pParent)
{
	m_nCurrentAmount = 0 ;
	m_uFocusImage = 0 ;
	m_nMaleFaceAmount = 0 ;
	m_nFemaleFaceAmount = 0 ;
	m_idShopNpc = 0 ;
}


void CDlgNpcFace::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1217, m_BtnHelp);
	DDX_Control(pDX, 1862, m_StaPrice);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, IDC_NPCFACE_BTN_UP, m_NpcFaceBtnUp);
	DDX_Control(pDX, 1216, m_NpcFaceBtnDown);
	DDX_Control(pDX, IDC_NPCFACE_IMA6, m_NpcFaceIma6);
	DDX_Control(pDX, IDC_NPCFACE_IMA5, m_NpcFaceIma5);
	DDX_Control(pDX, IDC_NPCFACE_IMA4, m_NpcFaceIma4);
	DDX_Control(pDX, 1208, m_NpcFaceIma3);
	DDX_Control(pDX, 1207, m_NpcFaceIma2);
	DDX_Control(pDX, IDC_NPCFACE_IMA1, m_NpcFaceIma1);
	DDX_Control(pDX, IDC_NPCFACE_BTN_CLOSE, m_NpcFaceBtnClose);
	DDX_Control(pDX, IDC_NPCFACE_BTN_AGREE, m_NpcFaceBtnAgree);
}

BEGIN_MESSAGE_MAP(CDlgNpcFace, CMyDialog)
	ON_BN_CLICKED(IDC_NPCFACE_IMA1, OnNpcfaceIma1)
	ON_BN_CLICKED(1207, OnNpcfaceIma2)
	ON_BN_CLICKED(1208, OnNpcfaceIma3)
	ON_BN_CLICKED(IDC_NPCFACE_IMA4, OnNpcfaceIma4)
	ON_BN_CLICKED(IDC_NPCFACE_IMA5, OnNpcfaceIma5)
	ON_BN_CLICKED(IDC_NPCFACE_IMA6, OnNpcfaceIma6)
	ON_BN_CLICKED(IDC_NPCFACE_BTN_UP, OnNpcfaceBtnUp)
	ON_BN_CLICKED(1216, OnNpcfaceBtnDown)
	ON_BN_CLICKED(IDC_NPCFACE_BTN_AGREE, OnNpcfaceBtnAgree)
	ON_BN_CLICKED(IDC_NPCFACE_BTN_CLOSE, OnNpcfaceBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgNpcFace::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			m_NpcFaceIma1.RemoveImage ( ) ;
			m_NpcFaceIma2.RemoveImage ( ) ;
			m_NpcFaceIma3.RemoveImage ( ) ;
			m_NpcFaceIma4.RemoveImage ( ) ;
			m_NpcFaceIma5.RemoveImage ( ) ;
			m_NpcFaceIma6.RemoveImage ( ) ;
			if ( CDlgNpcFace::OpenFaceShop ( g_objHero.GetData1C60 () ) == 1 )
				CDlgNpcFace::InitNpcFace ( ( BYTE ) g_objHero.GetSex () ) ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgNpcFace::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 1 ;

	CRect rect ;
	CDlgNpcFace::GetDlgRect ( rect ) ;

	if ( !m_NpcFaceBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) )
		return false ;
	if ( !m_NpcFaceBtnAgree.Init ( rect.left, rect.top, "PublicConfirm" ) )
		return false ;
	if ( !m_NpcFaceBtnUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) )
		return false ;
	if ( !m_NpcFaceBtnDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) )
		return false ;

	if ( ! m_NpcFaceIma1.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;
	if ( ! m_NpcFaceIma2.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;
	if ( ! m_NpcFaceIma3.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;
	if ( ! m_NpcFaceIma4.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;
	if ( ! m_NpcFaceIma5.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;
	if ( ! m_NpcFaceIma6.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE ) )
		return false ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaPrice.Init ( rect.left, rect.top, 3 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_strBg = "PublicBG03" ;

	return TRUE;
}

BOOL CDlgNpcFace::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		else
			return false ;

		m_NpcFaceBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceBtnAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceBtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceBtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_NpcFaceIma1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceIma2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceIma3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceIma4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceIma5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcFaceIma6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice.Show ( m_Pnt.x, m_Pnt.y ) ;

		switch ( m_uFocusImage )
		{
		case 1:
			m_NpcFaceIma1.ShowFocus () ;
			break ;
		case 2:
			m_NpcFaceIma2.ShowFocus () ;
			break ;
		case 3:
			m_NpcFaceIma3.ShowFocus () ;
			break ;
		case 4:
			m_NpcFaceIma4.ShowFocus () ;
			break ;
		case 5:
			m_NpcFaceIma5.ShowFocus () ;
			break ;
		case 6:
			m_NpcFaceIma6.ShowFocus () ;
			break ;
		}
	}
	return true ;
}

void CDlgNpcFace::InitNpcFace(BYTE btType)
{
	m_nMaleFaceAmount = 0 ;
	m_nFemaleFaceAmount = 0 ;
	m_nCurrentAmount = 0 ;
	m_uFocusImage = 0 ;
	switch ( btType )
	{
	case SEX_MALE:
		{
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && ( pItem->GetSexRequried () == SEX_MALE || pItem->GetSexRequried () == SEX_NONE ) )
				{
					if ( m_nMaleFaceAmount >= m_nCurrentAmount && m_nMaleFaceAmount < m_nCurrentAmount + 6 )
						CDlgNpcFace::InsertNpcFace ( m_nMaleFaceAmount + 1, i ) ;
					m_nMaleFaceAmount++ ;
				}
			}
		}
		break ;
	case SEX_FEMALE:
		{
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && ( pItem->GetSexRequried () == SEX_FEMALE || pItem->GetSexRequried () == SEX_NONE ) )
				{
					if ( m_nFemaleFaceAmount >= m_nCurrentAmount && m_nFemaleFaceAmount < m_nCurrentAmount + 6 )
						CDlgNpcFace::InsertNpcFace ( m_nFemaleFaceAmount + 1, i ) ;
					m_nFemaleFaceAmount++ ;
				}
			}
		}
		break ;
	}
}

void CDlgNpcFace::OnNpcfaceIma1()
{
	if ( m_NpcFaceIma1.GetImageLoadState () )
	{
		m_uFocusImage = 1 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount ) ;
	}
}

void CDlgNpcFace::OnNpcfaceIma2()
{
	if ( m_NpcFaceIma2.GetImageLoadState () )
	{
		m_uFocusImage = 2 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount + 1 ) ;
	}
}

void CDlgNpcFace::OnNpcfaceIma3()
{
	if ( m_NpcFaceIma3.GetImageLoadState () )
	{
		m_uFocusImage = 3 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount + 2 ) ;
	}
}

void CDlgNpcFace::OnNpcfaceIma4()
{
	if ( m_NpcFaceIma4.GetImageLoadState () )
	{
		m_uFocusImage = 4 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount + 3 ) ;
	}
}

void CDlgNpcFace::OnNpcfaceIma5()
{
	if ( m_NpcFaceIma5.GetImageLoadState () )
	{
		m_uFocusImage = 5 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount + 4 ) ;
	}
}

void CDlgNpcFace::OnNpcfaceIma6()
{
	if ( m_NpcFaceIma6.GetImageLoadState () )
	{
		m_uFocusImage = 6 ;
		CDlgNpcFace::ShowFacePrice ( m_nCurrentAmount + 5 ) ;
	}
}

void CDlgNpcFace::OnNpcfaceBtnUp()
{
	if ( m_nCurrentAmount > 0 )
	{
		m_nCurrentAmount -= 6 ;
		if ( m_nMaleFaceAmount != 0 )
		{
			m_NpcFaceIma1.RemoveImage ( ) ;
			m_NpcFaceIma2.RemoveImage ( ) ;
			m_NpcFaceIma3.RemoveImage ( ) ;
			m_NpcFaceIma4.RemoveImage ( ) ;
			m_NpcFaceIma5.RemoveImage ( ) ;
			m_NpcFaceIma6.RemoveImage ( ) ;
			int nFace = 0 ;
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && ( pItem->GetSexRequried () == SEX_MALE || pItem->GetSexRequried () == SEX_NONE ) )
				{
					if ( nFace >= m_nCurrentAmount && nFace < m_nCurrentAmount + 6 )
						CDlgNpcFace::InsertNpcFace ( nFace - m_nCurrentAmount + 1, i ) ;
					nFace++ ;
				}
			}
			m_uFocusImage = 0 ;
		}
		else if ( m_nFemaleFaceAmount != 0 )
		{
			m_NpcFaceIma1.RemoveImage ( ) ;
			m_NpcFaceIma2.RemoveImage ( ) ;
			m_NpcFaceIma3.RemoveImage ( ) ;
			m_NpcFaceIma4.RemoveImage ( ) ;
			m_NpcFaceIma5.RemoveImage ( ) ;
			m_NpcFaceIma6.RemoveImage ( ) ;
			int nFace = 0 ;
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && ( pItem->GetSexRequried () == SEX_FEMALE || pItem->GetSexRequried () == SEX_NONE ) )
				{
					if ( nFace >= m_nCurrentAmount && nFace < m_nCurrentAmount + 6 )
						CDlgNpcFace::InsertNpcFace ( nFace - m_nCurrentAmount + 1, i ) ;
					nFace++ ;
				}
			}
			m_uFocusImage = 0 ;
		}
	}
}

void CDlgNpcFace::OnNpcfaceBtnDown()
{
	if ( m_nMaleFaceAmount != 0 && m_nMaleFaceAmount > m_nCurrentAmount + 6 )
	{
		m_NpcFaceIma1.RemoveImage ( ) ;
		m_NpcFaceIma2.RemoveImage ( ) ;
		m_NpcFaceIma3.RemoveImage ( ) ;
		m_NpcFaceIma4.RemoveImage ( ) ;
		m_NpcFaceIma5.RemoveImage ( ) ;
		m_NpcFaceIma6.RemoveImage ( ) ;
		m_nCurrentAmount += 6 ;
		int nFace = 0 ;
		for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
		{
			CItem* pItem = g_objShop.GetItem ( i ) ;
			if ( pItem && ( pItem->GetSexRequried () == SEX_MALE || pItem->GetSexRequried () == SEX_NONE ) )
			{
				if ( nFace >= m_nCurrentAmount && nFace < m_nCurrentAmount + 6 )
					CDlgNpcFace::InsertNpcFace ( nFace - m_nCurrentAmount + 1, i ) ;
				nFace++ ;
			}
		}
		m_uFocusImage = 0 ;
	}
	else if ( m_nFemaleFaceAmount != 0 && m_nFemaleFaceAmount > m_nCurrentAmount + 6 )
	{
		m_NpcFaceIma1.RemoveImage ( ) ;
		m_NpcFaceIma2.RemoveImage ( ) ;
		m_NpcFaceIma3.RemoveImage ( ) ;
		m_NpcFaceIma4.RemoveImage ( ) ;
		m_NpcFaceIma5.RemoveImage ( ) ;
		m_NpcFaceIma6.RemoveImage ( ) ;
		m_nCurrentAmount += 6 ;
		int nFace = 0 ;
		for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
		{
			CItem* pItem = g_objShop.GetItem ( i ) ;
			if ( pItem && ( pItem->GetSexRequried () == SEX_FEMALE || pItem->GetSexRequried () == SEX_NONE ) )
			{
				if ( nFace >= m_nCurrentAmount && nFace < m_nCurrentAmount + 6 )
					CDlgNpcFace::InsertNpcFace ( nFace - m_nCurrentAmount + 1, i ) ;
				nFace++ ;
			}
		}
		m_uFocusImage = 0 ;
	}
}

void CDlgNpcFace::OnNpcfaceBtnAgree()
{
	if ( m_uFocusImage > 0 )
	{
		CItem* pItem = g_objShop.GetItem ( m_nCurrentAmount + m_uFocusImage - 1 ) ;
		if ( pItem == NULL )
			return ;
		if ( pItem->GetPrice () <= g_objHero.GetMoney () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10024 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
			return ;
		}
		g_objHero.m_objEffect.Add ( "ChangeFace" ) ;
		g_objHero.BuyItem ( pItem->GetTypeID () ) ;
	}
}

void CDlgNpcFace::OnNpcfaceBtnClose()
{
	CDlgNpcFace::EnableWindow ( false ) ;
	CDlgNpcFace::GetParent ()->PostMessage ( WM_MY_MESSAGE, NFC_NPCFACE_CLOSE ) ;
}

void CDlgNpcFace::InsertNpcFace(int nImgIndex, int nFaceIndex)
{
	CItem* pItem = g_objShop.GetItem ( nFaceIndex ) ;
	if ( pItem == NULL )
		return ;
	switch ( nImgIndex )
	{
	case 1:
		m_NpcFaceIma1.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	case 2:
		m_NpcFaceIma2.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	case 3:
		m_NpcFaceIma3.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	case 4:
		m_NpcFaceIma4.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	case 5:
		m_NpcFaceIma5.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	case 6:
		m_NpcFaceIma6.InsertImage ( NULL, nFaceIndex, pItem->GetTypeID (), true ) ;
		break ;
	}
}

BOOL CDlgNpcFace::OpenFaceShop(OBJID idNpc)
{
	if ( !g_objShop.Open ( idNpc ) )
		return false ;
	m_idShopNpc = idNpc ;
	m_StaTitle.SetWindowText ( g_objShop.GetShopName () ) ;
	return true ;
}

void CDlgNpcFace::ShowFacePrice(int nIndex)
{
	CItem* pItem = g_objShop.GetItem ( nIndex ) ;
	if ( pItem != NULL )
	{
		char szPrice[256] = "" ;
		sprintf ( szPrice, GameDataSetQuery()->GetStr ( 61071 ), pItem->GetPrice () ) ;
		m_StaPrice.SetWindowText ( szPrice ) ;
	}
}
