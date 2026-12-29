#include "stdafx.h"
#include "myshell.h"
#include "DlgLostStore.h"

#include "Hero.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgLostStore::CDlgLostStore(CWnd* pParent )
	: CMyDialog(CDlgLostStore::IDD, pParent)
{
	m_nPage = 0 ;
	m_nData79F4 = 0 ;
	m_pBtnGet[4] = &m_BtnGet4 ;
	m_pImgBack[0] = &m_ImgBack0 ;
	m_pImgBack[1] = &m_ImgBack1 ;
	m_pImgBack[2] = &m_ImgBack2 ;
	m_pImgBack[3] = &m_ImgBack3 ;
	m_pImgBack[4] = &m_ImgBack4 ;
	m_pStaName[0] = &m_StaName0 ;
	m_pStaName[1] = &m_StaName1 ;
	m_pStaName[2] = &m_StaName2 ;
	m_pStaName[3] = &m_StaName3 ;
	m_pStaName[4] = &m_StaName4 ;
	m_pBtnGet[0] = &m_BtnGet0 ;
	m_pBtnGet[1] = &m_BtnGet1 ;
	m_pBtnGet[2] = &m_BtnGet2 ;
	m_pBtnGet[3] = &m_BtnGet3 ;
}


void CDlgLostStore::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1477, m_BtnPageU);
	DDX_Control(pDX, 3244, m_BtnGet4);
	DDX_Control(pDX, 3243, m_BtnGet3);
	DDX_Control(pDX, 3242, m_BtnGet2);
	DDX_Control(pDX, 3241, m_BtnGet1);
	DDX_Control(pDX, 3240, m_BtnGet0);
	DDX_Control(pDX, 1478, m_BtnPageD);
	DDX_Control(pDX, 3245, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnCloseX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 2307, m_StaName4);
	DDX_Control(pDX, 2306, m_StaName3);
	DDX_Control(pDX, 2305, m_StaName2);
	DDX_Control(pDX, 2304, m_StaName1);
	DDX_Control(pDX, 2303, m_StaName0);
	DDX_Control(pDX, 3238, m_ImgBack4);
	DDX_Control(pDX, 3237, m_ImgBack3);
	DDX_Control(pDX, 3236, m_ImgBack2);
	DDX_Control(pDX, 3235, m_ImgBack1);
	DDX_Control(pDX, 3234, m_ImgBack0);
	DDX_Control(pDX, 3239, m_GridItem);
}


BEGIN_MESSAGE_MAP(CDlgLostStore, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(3245, OnBtnClose)
	ON_BN_CLICKED(1478, OnBtnPageD)
	ON_BN_CLICKED(1477, OnBtnPageU)
END_MESSAGE_MAP()

BOOL CDlgLostStore::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageU.IsWindowEnabled () )
			m_BtnPageU.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageD.IsWindowEnabled () )
			m_BtnPageD.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < LOSTSTORE_ROWS ; i++ )
		{
			m_pImgBack[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnGet[i]->IsWindowEnabled () )
				m_pBtnGet[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_GridItem.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

LRESULT CDlgLostStore::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_nPage = 0 ;
		m_nData79F4 = 0 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgLostStore::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161301 ) ) ;
	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "equip_zikuang", 0 ) ;
	m_StaTip.SetFontType ( 2 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetFontColor ( 0xFFFFFF ) ;
	m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 161302 ) ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	for ( int i = 0 ; i < LOSTSTORE_ROWS ; i++ )
	{
		m_pImgBack[i]->Init ( rect.left, rect.top, "equip_kuang", 2, -1, "NULL" ) ;
		m_pImgBack[i]->EnableWindow ( false ) ;
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pBtnGet[i]->Init ( rect.left, rect.top, "equip_getback", 0, 0, "NULL", 0 ) ;
	}
	m_GridItem.Init ( rect.left, rect.top, 5, 1, 0xD3 ) ;
	int nSpace = strtol ( GameDataSetQuery()->GetStr ( 161303 ), NULL, 10 ) ;
	if ( nSpace == 0 )
		nSpace = 5 ;
	m_GridItem.ReSetGridSpace ( 1, nSpace ) ;
	m_GridItem.SetShowType ( 1 ) ;
	m_BtnPageD.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_BtnPageU.Init ( rect.left, rect.top, "PublicBtnPageU", 0, 0, "NULL", 0 ) ;
	m_strBg = "equip_di" ;
	return TRUE;
}

void CDlgLostStore::ClearRows()
{
	if ( m_bCreated )
	{
		for ( int i = 0 ; i < LOSTSTORE_ROWS ; i++ )
		{
			m_pStaName[i]->SetWindowText ( NULL ) ;
			m_pBtnGet[i]->EnableWindow ( false ) ;
		}
		m_BtnPageD.EnableWindow ( false ) ;
		m_BtnPageU.EnableWindow ( false ) ;
		m_GridItem.RemoveIcon ( 0, 0, true ) ;
	}
}

void CDlgLostStore::Refresh()
{
	this->ClearRows () ;
	int nAmount = g_objHero.GetPackageItemAmount () ;
	int nBegin = m_nPage * LOSTSTORE_ROWS ;
	int nEnd ;
	if ( nAmount - nBegin > LOSTSTORE_ROWS )
		nEnd = nBegin + LOSTSTORE_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nBegin ; i < nEnd ; i++ )
	{
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pItem == NULL )
			continue ;
		int nRow = i % LOSTSTORE_ROWS ;
		int nIndex = m_GridItem.InsertIcon ( 1, 1, pItem->GetTypeID (), i, 6, 1 ) ;
		m_GridItem.SetIconRealID ( nIndex, pItem->GetID () ) ;
		m_pStaName[nRow]->SetWindowText ( pItem->GetName () ) ;
		m_pBtnGet[nRow]->EnableWindow ( true ) ;
		if ( ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 )
			FeatureHubQuery ()->SendNameE3 ( pItem->GetID () ) ;
	}
	if ( m_nPage > 0 )
		m_BtnPageU.EnableWindow ( true ) ;
	int nPages = ( nAmount % LOSTSTORE_ROWS == 0 ) ? nAmount / LOSTSTORE_ROWS : nAmount / LOSTSTORE_ROWS + 1 ;
	if ( m_nPage + 1 < nPages )
		m_BtnPageD.EnableWindow ( true ) ;
}

void CDlgLostStore::OnBtnPageD()
{
	int nAmount = g_objHero.GetPackageItemAmount () ;
	int nPages = ( nAmount % LOSTSTORE_ROWS == 0 ) ? nAmount / LOSTSTORE_ROWS : nAmount / LOSTSTORE_ROWS + 1 ;
	if ( m_nPage + 1 < nPages )
	{
		m_nPage++ ;
		this->Refresh () ;
	}
}

void CDlgLostStore::OnBtnPageU()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		this->Refresh () ;
	}
}

BOOL CDlgLostStore::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0 ; i < LOSTSTORE_ROWS ; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pBtnGet[i]->m_hWnd, rect ) ;
			if ( m_pBtnGet[i]->IsWindowEnabled () && m_pBtnGet[i]->IsMouseFocus () )
			{
				OBJID idItem = m_GridItem.GetIconRealID ( i ) ;
				CItem* pItem = g_objHero.GetPackageItem ( idItem ) ;
				if ( pItem == NULL )
					continue ;
				int nGroup = ( pItem->GetTypeID () % 10000000 ) / 10000 ;
				if ( nGroup == 108 )
				{
					if ( g_objHero.GetItemAmount ( PACKAGE_EGG ) >= 6 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161311 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				}
				else if ( nGroup == 107 )
				{
					if ( g_objHero.GetItemAmount ( PACKAGE_PET ) >= 12 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161312 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				}
				else
				{
					int nBag = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
					if ( nBag >= g_objHero.GetPackageLimit ( PACKAGE_BAG ) )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161313 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				}
				g_objHero.CheckOutItem ( idItem ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgLostStore::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgLostStore::OnBtnHelp()
{
}
