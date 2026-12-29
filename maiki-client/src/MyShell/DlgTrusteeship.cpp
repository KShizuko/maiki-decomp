#include "stdafx.h"
#include "myshell.h"
#include "DlgTrusteeship.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	PACKAGE_TRUSTEESHIP		= 90 ;

static int TrusteeLeftSeconds ( CItem* pItem )
{
	return ( int )( pItem->GetAvailabeTime () - ( TimeGet () - pItem->GetData2A4 () ) / 1000 ) ;
}

CDlgTrusteeship::CDlgTrusteeship(CWnd* pParent )
	: CMyDialog(CDlgTrusteeship::IDD, pParent)
{
	for ( int i = 0; i < 4; i++ )
	{
		m_idItem[i] = 0 ;
		m_idType[i] = 0 ;
		m_dwLimit[i] = 0 ;
		m_bTimed[i] = 0 ;
	}
	m_idSelItem = 0 ;
	m_dwSelLimit = 0 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pImgEud[0] = &m_ImgEud1 ;
	m_pImgEud[1] = &m_ImgEud2 ;
	m_pImgEud[2] = &m_ImgEud3 ;
	m_pImgEud[3] = &m_ImgEud4 ;
	m_pStaScore[0] = &m_StaScore1 ;
	m_pStaScore[1] = &m_StaScore2 ;
	m_pStaScore[2] = &m_StaScore3 ;
	m_pStaScore[3] = &m_StaScore4 ;
	m_pStaTime[0] = &m_StaTime1 ;
	m_pStaTime[1] = &m_StaTime2 ;
	m_pStaTime[2] = &m_StaTime3 ;
	m_pStaTime[3] = &m_StaTime4 ;
	m_pBtnView[0] = &m_BtnView1 ;
	m_pBtnView[1] = &m_BtnView2 ;
	m_pBtnView[2] = &m_BtnView3 ;
	m_pBtnView[3] = &m_BtnView4 ;
	m_pStaTip[0] = &m_StaTip1 ;
	m_pStaTip[1] = &m_StaTip2 ;
	m_pStaTip[2] = &m_StaTip3 ;
	m_pStaTip[3] = &m_StaTip4 ;
	m_pBtnModel[0] = &m_BtnModel1 ;
	m_pBtnModel[1] = &m_BtnModel2 ;
	m_pBtnModel[2] = &m_BtnModel3 ;
	m_pBtnModel[3] = &m_BtnModel4 ;
}


void CDlgTrusteeship::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2441, m_ImgEud4);
	DDX_Control(pDX, 2440, m_ImgEud3);
	DDX_Control(pDX, 2439, m_ImgEud2);
	DDX_Control(pDX, 2438, m_ImgEud1);
	DDX_Control(pDX, 2437, m_BtnModel4);
	DDX_Control(pDX, 2436, m_BtnModel3);
	DDX_Control(pDX, 2435, m_BtnModel2);
	DDX_Control(pDX, 2434, m_BtnModel1);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2421, m_StaScore4);
	DDX_Control(pDX, 2420, m_StaScore3);
	DDX_Control(pDX, 2419, m_StaScore2);
	DDX_Control(pDX, 2418, m_StaScore1);
	DDX_Control(pDX, 2433, m_StaTip4);
	DDX_Control(pDX, 2432, m_StaTip3);
	DDX_Control(pDX, 2431, m_StaTip2);
	DDX_Control(pDX, 2430, m_StaTip1);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1389, m_StaName1);
	DDX_Control(pDX, 2425, m_StaTime4);
	DDX_Control(pDX, 2424, m_StaTime3);
	DDX_Control(pDX, 2423, m_StaTime2);
	DDX_Control(pDX, 2422, m_StaTime1);
	DDX_Control(pDX, 2429, m_BtnView4);
	DDX_Control(pDX, 2428, m_BtnView3);
	DDX_Control(pDX, 2427, m_BtnView2);
	DDX_Control(pDX, 2426, m_BtnView1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTrusteeship, CMyDialog)
	ON_BN_CLICKED(2426, OnBtnView1)
	ON_BN_CLICKED(2427, OnBtnView2)
	ON_BN_CLICKED(2428, OnBtnView3)
	ON_BN_CLICKED(2429, OnBtnView4)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2438, OnImgEud1)
	ON_BN_CLICKED(2439, OnImgEud2)
	ON_BN_CLICKED(2440, OnImgEud3)
	ON_BN_CLICKED(2441, OnImgEud4)
END_MESSAGE_MAP()

LRESULT CDlgTrusteeship::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		this->Reset () ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgTrusteeship::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160165 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaName1.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaName2.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaName3.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaName4.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaName1.SetFontColor ( 0xC69608 ) ;
	m_StaName2.SetFontColor ( 0xC69608 ) ;
	m_StaName3.SetFontColor ( 0xC69608 ) ;
	m_StaName4.SetFontColor ( 0xC69608 ) ;
	m_ImgEud1.Init ( rect.left, rect.top, "PetVrBg", 2, -1, "NULL" ) ;
	m_ImgEud2.Init ( rect.left, rect.top, "PetVrBg", 2, -1, "NULL" ) ;
	m_ImgEud3.Init ( rect.left, rect.top, "PetVrBg", 2, -1, "NULL" ) ;
	m_ImgEud4.Init ( rect.left, rect.top, "PetVrBg", 2, -1, "NULL" ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip4.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetWindowText ( GameDataSetQuery()->GetStr ( 160166 ) ) ;
	m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 160166 ) ) ;
	m_StaTip3.SetWindowText ( GameDataSetQuery()->GetStr ( 160166 ) ) ;
	m_StaTip4.SetWindowText ( GameDataSetQuery()->GetStr ( 160166 ) ) ;
	m_StaScore1.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaScore2.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaScore3.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaScore4.Init ( rect.left, rect.top, 0, "", "PublicSashName", 0 ) ;
	m_StaScore1.SetFontColor ( 0xC69608 ) ;
	m_StaScore2.SetFontColor ( 0xC69608 ) ;
	m_StaScore3.SetFontColor ( 0xC69608 ) ;
	m_StaScore4.SetFontColor ( 0xC69608 ) ;
	m_StaTime1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime1.SetFontColor ( 0xC69608 ) ;
	m_StaTime2.SetFontColor ( 0xC69608 ) ;
	m_StaTime3.SetFontColor ( 0xC69608 ) ;
	m_StaTime4.SetFontColor ( 0xC69608 ) ;
	m_BtnView1.Init ( rect.left, rect.top, "EudViewBtn", 0, 0, "NULL", 0 ) ;
	m_BtnView2.Init ( rect.left, rect.top, "EudViewBtn", 0, 0, "NULL", 0 ) ;
	m_BtnView3.Init ( rect.left, rect.top, "EudViewBtn", 0, 0, "NULL", 0 ) ;
	m_BtnView4.Init ( rect.left, rect.top, "EudViewBtn", 0, 0, "NULL", 0 ) ;
	m_BtnModel1.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnModel2.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnModel3.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnModel4.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	this->Reset () ;
	m_strBg = "trusteeshipface" ;
	return TRUE;
}

BOOL CDlgTrusteeship::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	pShowAni->Show ( 1, m_Pnt.x + 512, m_Pnt.y, 0, 0 ) ;
	for ( int i = 0; i < 4; i++ )
	{
		m_pBtnModel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaScore[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaTime[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pImgEud[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnView[i]->IsWindowEnabled () )
			m_pBtnView[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaTip[i]->IsWindowEnabled () )
			m_pStaTip[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	this->ShowTime () ;
	this->ShowPets () ;
	return TRUE ;
}

void CDlgTrusteeship::Open(OBJID idNpc, int nType)
{
	g_objHero.OpenPackage ( idNpc, nType, -1, 0 ) ;
}

void CDlgTrusteeship::Refresh()
{
	if ( !m_bCreated )
		return ;
	if ( g_objHero.GetPackageType () != PACKAGE_TRUSTEESHIP )
		return ;
	int nAmount = g_objHero.GetPackageItemAmount () ;
	if ( nAmount < 0 || nAmount > 4 )
		return ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pItem )
			continue ;
		m_idItem[i] = pItem->GetID () ;
		m_idType[i] = pItem->GetTypeID () ;
		m_dwLimit[i] = pItem->GetAmountLimit () ;
		char szText[255] = "" ;
		strcpy ( szText, pItem->GetMonsterName () ) ;
		m_pStaName[i]->SetWindowText ( szText ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160167 ), pItem->GetData2B0 () ) ;
		m_pStaScore[i]->SetWindowText ( szText ) ;
		if ( TrusteeLeftSeconds ( pItem ) < 0 || TrusteeLeftSeconds ( pItem ) == 0 )
			m_pStaTime[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 160191 ) ) ;
		else
		{
			m_bTimed[i] = true ;
			m_pStaTime[i]->SetWindowText ( "" ) ;
		}
		m_pBtnView[i]->EnableWindow ( true ) ;
		m_pStaTip[i]->EnableWindow ( false ) ;
	}
}

void CDlgTrusteeship::Reset()
{
	for ( int i = 0; i < 4; i++ )
	{
		m_pStaName[i]->SetWindowText ( "" ) ;
		m_pStaScore[i]->SetWindowText ( "" ) ;
		m_pStaTime[i]->SetWindowText ( "" ) ;
		m_pStaTip[i]->EnableWindow ( true ) ;
		m_pBtnView[i]->EnableWindow ( false ) ;
		m_bTimed[i] = 0 ;
		m_idItem[i] = 0 ;
		m_idType[i] = 0 ;
		m_dwLimit[i] = 0 ;
		m_SimpleRole[i].Reset () ;
	}
	m_dwSelLimit = 0 ;
	m_idSelItem = 0 ;
}

void CDlgTrusteeship::ShowTime()
{
	for ( int i = 0; i < 4; i++ )
	{
		if ( !m_bTimed[i] )
			continue ;
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pItem )
			continue ;
		if ( TrusteeLeftSeconds ( pItem ) < 0 || TrusteeLeftSeconds ( pItem ) == 0 )
		{
			g_objHero.OpenPackage ( g_objHero.GetData1C60 (), PACKAGE_TRUSTEESHIP, -1, 0 ) ;
			m_bTimed[0] = 0 ;
			m_bTimed[1] = 0 ;
			m_bTimed[2] = 0 ;
			m_bTimed[3] = 0 ;
			continue ;
		}
		DWORD dwLeft = TrusteeLeftSeconds ( pItem ) < 0 ? 0 : TrusteeLeftSeconds ( pItem ) ;
		DWORD dwHour = dwLeft / 3600 ;
		DWORD dwRest = dwLeft % 3600 ;
		DWORD dwMinute = dwRest / 60 ;
		DWORD dwSecond = dwRest % 60 ;
		if ( dwHour <= 12 )
		{
			char szHour[256] = "" ;
			char szMinute[256] = "" ;
			sprintf ( szHour, GameDataSetQuery()->GetStr ( 160168 ), dwHour ) ;
			sprintf ( szMinute, GameDataSetQuery()->GetStr ( 160169 ), dwMinute ) ;
			strcat ( szHour, szMinute ) ;
			m_pStaTime[i]->SetWindowText ( szHour ) ;
		}
		if ( m_pStaTime[i]->IsMouseFocus () )
		{
			char szTip[255] = "" ;
			sprintf ( szTip, GameDataSetQuery()->GetStr ( 160170 ), dwHour, dwMinute, dwSecond ) ;
			CRect rc ;
			::GetWindowRect ( m_pStaTime[i]->m_hWnd, rc ) ;
			ScreenToClient ( rc ) ;
			ShowTipText ( szTip, m_Pnt.x + rc.left - 10, m_Pnt.y + rc.top + 8, 12, 0xFFFFFF, 0 ) ;
		}
	}
}

void CDlgTrusteeship::ShowPets()
{
	for ( int i = 0; i < 4; i++ )
	{
		if ( m_idType[i] == 0 )
			continue ;
		CRect rc ;
		::GetWindowRect ( m_pBtnModel[i]->m_hWnd, rc ) ;
		ScreenToClient ( rc ) ;
		CMyPos posScr ;
		posScr.x = m_Pnt.x + rc.left ;
		posScr.y = m_Pnt.y + rc.top ;
		m_SimpleRole[i].ShowPet ( m_idType[i] % 10000, posScr, 0, 0, 0, 1.0f ) ;
	}
}

void CDlgTrusteeship::OnImgEud(int nIndex)
{
	if ( g_bPickUp )
		::PostMessage ( CDlgTrusteeship::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x13, 0x8F ) ;
}

void CDlgTrusteeship::PutIn(OBJID idItem)
{
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( !pItem )
		return ;
	if ( pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 )
	{
		char szMsg[255] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160171 ) ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	int nMaxAmount = g_objHero.GetPackageMaxItemAmount () ;
	if ( g_objHero.GetPackageItemAmount () >= nMaxAmount )
	{
		char szMsg[255] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160172 ) ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	g_objHero.CheckInItem ( idItem ) ;
	g_objHero.OpenPackage ( g_objHero.GetData1C60 (), PACKAGE_TRUSTEESHIP, -1, 0 ) ;
}

void CDlgTrusteeship::OnBtnView(int nIndex)
{
	if ( m_idItem[nIndex] == 0 )
		return ;
	m_idSelItem = m_idItem[nIndex] ;
	m_dwSelLimit = m_dwLimit[nIndex] ;
	::PostMessage ( CDlgTrusteeship::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x164, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgTrusteeship::OnBtnView1()
{
	this->OnBtnView ( 0 ) ;
}

void CDlgTrusteeship::OnBtnView2()
{
	this->OnBtnView ( 1 ) ;
}

void CDlgTrusteeship::OnBtnView3()
{
	this->OnBtnView ( 2 ) ;
}

void CDlgTrusteeship::OnBtnView4()
{
	this->OnBtnView ( 3 ) ;
}

void CDlgTrusteeship::OnImgEud1()
{
	this->OnImgEud ( 0 ) ;
}

void CDlgTrusteeship::OnImgEud2()
{
	this->OnImgEud ( 1 ) ;
}

void CDlgTrusteeship::OnImgEud3()
{
	this->OnImgEud ( 2 ) ;
}

void CDlgTrusteeship::OnImgEud4()
{
	this->OnImgEud ( 3 ) ;
}

void CDlgTrusteeship::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgTrusteeship::OnBtnHelp()
{
}
