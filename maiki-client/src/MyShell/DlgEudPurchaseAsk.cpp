#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchaseAsk.h"
#include "Hero.h"
#include "Item.h"
#include "Counsellor.h"
#include "GameMsg.h"
#include "Shop.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudPurchaseAsk::CDlgEudPurchaseAsk(CWnd* pParent )
	: CMyDialog(CDlgEudPurchaseAsk::IDD, pParent)
{
}


void CDlgEudPurchaseAsk::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1528, m_ImgCrown);
	DDX_Control(pDX, 1115, m_BtnTurnR);
	DDX_Control(pDX, 1463, m_BtnTurnL);
	DDX_Control(pDX, 1477, m_StaName);
	DDX_Control(pDX, 1389, m_StaPetName);
	DDX_Control(pDX, 1479, m_StaTypeName);
	DDX_Control(pDX, 1478, m_StaData2B0);
	DDX_Control(pDX, 1476, m_StaAmountLimit);
	DDX_Control(pDX, 1475, m_StaMonsterName);
	DDX_Control(pDX, 1474, m_StaPrice);
	DDX_Control(pDX, 1457, m_ImgMoney);
	DDX_Control(pDX, 1456, m_ImgPet);
	DDX_Control(pDX, 1460, m_ImgInfo02);
	DDX_Control(pDX, 1459, m_ImgInfo01);
	DDX_Control(pDX, 1114, m_BtnAgree);
	DDX_Control(pDX, 1258, m_BtnRefuse);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchaseAsk, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnRefuse)
	ON_BN_CLICKED(1114, OnBtnAgree)
END_MESSAGE_MAP()

BOOL CDlgEudPurchaseAsk::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	m_nSlideFrom = 0 ;
	CMyDialog::GetDlgRect(rect);

	m_StaName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaPetName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaPetName.SetStaticPosType ( 1 ) ;
	m_StaTypeName.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaData2B0.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaAmountLimit.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaMonsterName.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaPrice.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;

	m_ImgMoney.Init ( rect.left, rect.top, NULL, BG_IMAGE, -1, "NULL" ) ;
	m_ImgPet.Init ( rect.left, rect.top, "PetVrBg", BG_IMAGE, -1, "NULL" ) ;
	CRect rcPet ;
	::GetWindowRect ( m_ImgPet.m_hWnd, rcPet ) ;
	m_nPetX = rcPet.left - rect.left ;
	m_nPetY = rcPet.top - rect.top ;
	m_ImgCrown.Init ( rect.left, rect.top, "PetStyle01", BG_IMAGE, -1, "NULL" ) ;

	m_BtnTurnR.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_BtnTurnL.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnAgree.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_ImgInfo02.Init ( rect.left, rect.top, "EduPurchase-AskInfo02", BG_IMAGE, -1, "NULL" ) ;
	m_ImgInfo01.Init ( rect.left, rect.top, "EduPurchase-AskInfo01", BG_IMAGE, -1, "NULL" ) ;
	m_BtnAgree.Init ( rect.left, rect.top, "PublicAgree" ) ;
	m_BtnRefuse.Init ( rect.left, rect.top, "PublicRefuse" ) ;

	m_strBg = "EduPurchase-AskBG";
	return TRUE;
}

void CDlgEudPurchaseAsk::OnBtnRefuse()
{
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129014 ) ) ;
	EnableWindow ( false ) ;
}

void CDlgEudPurchaseAsk::OnBtnAgree()
{
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( !pItem )
	{
		pItem = g_objHero.GetPackageItem ( m_idItem ) ;
		if ( !pItem )
		{
			EnableWindow ( false ) ;
			return ;
		}
	}
	CCounsellor* pCounsellor = CounsellorQuery () ;
	COUNSELLOR_INFO* pInfo = pCounsellor->GetActive ( pItem->GetID () ) ;
	if ( pItem->m_pEudemonInfo && ( (BYTE)pItem->m_pEudemonInfo->m_usData2E4[7] & 8 ) )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 378, 0 ) ;
	}
	else if ( g_objHero.HasIdData1A30 ( pItem ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127313 ) ;
	}
	else if ( pInfo )
	{
		::PostMessage ( m_hWnd, WM_MY_MESSAGE, 0x284, pInfo->nType / 10 ) ;
	}
	else
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 268, m_idItem ) ;
	}
	EnableWindow ( false ) ;
}

BOOL CDlgEudPurchaseAsk::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_ImgPet.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_idItem )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		if ( !pItem )
			pItem = g_objHero.GetPackageItem ( m_idItem ) ;
		if ( pItem )
		{
			if ( m_btTurn == 1 )
				m_nRotate = ( m_nRotate - 10 ) % 360 ;
			else if ( m_btTurn == 2 )
				m_nRotate = ( m_nRotate + 10 ) % 360 ;
			CMyPos posPet ;
			posPet.x = m_nPetX + m_Pnt.x ;
			posPet.y = m_nPetY + m_Pnt.y ;
			m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, m_nRotate, 0, 0, 1.0f ) ;
			m_BtnTurnR.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnTurnL.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetName.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgCrown.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	m_ImgInfo02.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgInfo01.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTypeName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaData2B0.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAmountLimit.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMonsterName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRefuse.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgEudPurchaseAsk::SetEudemon(OBJID idItem)
{
	if ( !m_bCreated )
		return ;
	m_SimpleRole.Reset () ;
	m_btTurn = 0 ;
	m_idItem = idItem ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( !pItem )
		pItem = g_objHero.GetPackageItem ( m_idItem ) ;
	if ( !pItem || !pItem->GetRecord0A8 () )
	{
		EnableWindow ( false ) ;
		return ;
	}
	m_StaPetName.SetWindowText ( pItem->GetMonsterName () ) ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	m_ImgCrown.SetCurFrame ( (int)pItem->GetGem1 () - 1 ) ;

	char szText[64] = "" ;
	sprintf ( szText, "%d", ( (DWORD*)pItem->GetRecord0A8 () )[4] ) ;
	InsertComma ( szText ) ;
	m_ImgMoney.InsertImage ( ( char * )( ( (DWORD*)pItem->GetRecord0A8 () )[5] ? "PublicBtnMoney04" : "PublicBtnMoney01" ), 0, 0, false, 0xFF ) ;
	m_StaPrice.SetWindowText ( szText ) ;
	m_StaTypeName.SetWindowText ( pItem->GetName () ) ;
	sprintf ( szText, "%d", pItem->GetData2B0 () ) ;
	m_StaData2B0.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetAmountLimit () ) ;
	m_StaAmountLimit.SetWindowText ( szText ) ;
	m_StaMonsterName.SetWindowText ( pItem->GetMonsterName () ) ;
}

BOOL CDlgEudPurchaseAsk::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CPoint pt ;
			CRect rect ;
			::GetCursorPos ( &pt ) ;
			::GetWindowRect ( m_BtnTurnL.m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				m_btTurn = 1 ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
			::GetWindowRect ( m_BtnTurnR.m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
				m_btTurn = 2 ;
		}
		break ;
	case WM_LBUTTONUP:
		m_btTurn = 0 ;
		break ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}
