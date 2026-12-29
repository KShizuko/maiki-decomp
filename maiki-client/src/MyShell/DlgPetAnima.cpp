#include "stdafx.h"
#include "myshell.h"
#include "DlgPetAnima.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

struct PetAnimaGreater
{
	bool operator () ( const PetAnimaInfo& a, const PetAnimaInfo& b ) const
	{
		return a.nData > b.nData ;
	}
};

CDlgPetAnima::CDlgPetAnima(CWnd* pParent )
	: CMyDialog(CDlgPetAnima::IDD, pParent)
{
	m_idChosen	= 0 ;
	m_nMode		= 0 ;
	m_nPage		= 0 ;
	strcpy ( m_szNameBg, "PetAnima_Namesash" ) ;
	strcpy ( m_szSign, "PetAnimasign" ) ;
	strcpy ( m_szBtnOK, "PetAnimatrue" ) ;
	strcpy ( m_szBtnClose, "PetAnima_gb1" ) ;
	strcpy ( m_szSigned, "PetAnimasubscriber" ) ;
	strcpy ( m_szRelieve, "PetReli" ) ;
	strcpy ( m_szRelieved, "PetTrerel" ) ;
	for ( int nPass = 0; nPass < PETANIMA_PAGE_AMOUNT; nPass++ )
	{
		m_pStaName[0]	= &m_StaName1 ;
		m_pStaName[1]	= &m_StaName2 ;
		m_pStaName[2]	= &m_StaName3 ;
		m_pStaName[3]	= &m_StaName4 ;
		m_pStaName[4]	= &m_StaName5 ;
		m_pStaName[5]	= &m_StaName6 ;
		m_pStaName[6]	= &m_StaName7 ;
		m_pStaName[7]	= &m_StaName8 ;
		m_pStaStar[0]	= &m_StaStar1 ;
		m_pStaStar[1]	= &m_StaStar2 ;
		m_pStaStar[2]	= &m_StaStar3 ;
		m_pStaStar[3]	= &m_StaStar4 ;
		m_pStaStar[4]	= &m_StaStar5 ;
		m_pStaStar[5]	= &m_StaStar6 ;
		m_pStaStar[6]	= &m_StaStar7 ;
		m_pStaStar[7]	= &m_StaStar8 ;
		m_pBtnSign[0]	= &m_BtnSign1 ;
		m_pBtnSign[1]	= &m_BtnSign2 ;
		m_pBtnSign[2]	= &m_BtnSign3 ;
		m_pBtnSign[3]	= &m_BtnSign4 ;
		m_pBtnSign[4]	= &m_BtnSign5 ;
		m_pBtnSign[5]	= &m_BtnSign6 ;
		m_pBtnSign[6]	= &m_BtnSign7 ;
		m_pBtnSign[7]	= &m_BtnSign8 ;
		m_pImgHead[0]	= &m_ImgHead1 ;
		m_pImgHead[1]	= &m_ImgHead2 ;
		m_pImgHead[2]	= &m_ImgHead3 ;
		m_pImgHead[3]	= &m_ImgHead4 ;
		m_pImgHead[4]	= &m_ImgHead5 ;
		m_pImgHead[5]	= &m_ImgHead6 ;
		m_pImgHead[6]	= &m_ImgHead7 ;
		m_pImgHead[7]	= &m_ImgHead8 ;
		m_pBtnRelease[0]	= &m_BtnRelease1 ;
		m_pBtnRelease[1]	= &m_BtnRelease2 ;
		m_pBtnRelease[2]	= &m_BtnRelease3 ;
		m_pBtnRelease[3]	= &m_BtnRelease4 ;
		m_pBtnRelease[4]	= &m_BtnRelease5 ;
		m_pBtnRelease[5]	= &m_BtnRelease6 ;
		m_pBtnRelease[6]	= &m_BtnRelease7 ;
		m_pBtnRelease[7]	= &m_BtnRelease8 ;
		m_pBtnReSign[0]	= &m_BtnReSign1 ;
		m_pBtnReSign[1]	= &m_BtnReSign2 ;
		m_pBtnReSign[2]	= &m_BtnReSign3 ;
		m_pBtnReSign[3]	= &m_BtnReSign4 ;
		m_pBtnReSign[4]	= &m_BtnReSign5 ;
		m_pBtnReSign[5]	= &m_BtnReSign6 ;
		m_pBtnReSign[6]	= &m_BtnReSign7 ;
		m_pBtnReSign[7]	= &m_BtnReSign8 ;
	}
}


void CDlgPetAnima::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3061, m_BtnPageR);
	DDX_Control(pDX, 3060, m_BtnPageL);
	DDX_Control(pDX, 2533, m_BtnReSign8);
	DDX_Control(pDX, 2532, m_BtnReSign7);
	DDX_Control(pDX, 2531, m_BtnReSign6);
	DDX_Control(pDX, 2530, m_BtnReSign5);
	DDX_Control(pDX, 2529, m_BtnReSign4);
	DDX_Control(pDX, 2528, m_BtnReSign3);
	DDX_Control(pDX, 2527, m_BtnReSign2);
	DDX_Control(pDX, 2526, m_BtnReSign1);
	DDX_Control(pDX, 2525, m_BtnRelease8);
	DDX_Control(pDX, 2524, m_BtnRelease7);
	DDX_Control(pDX, 2523, m_BtnRelease6);
	DDX_Control(pDX, 2522, m_BtnRelease5);
	DDX_Control(pDX, 2521, m_BtnRelease4);
	DDX_Control(pDX, 2520, m_BtnRelease3);
	DDX_Control(pDX, 2519, m_BtnRelease2);
	DDX_Control(pDX, 2503, m_BtnRelease1);
	DDX_Control(pDX, 2347, m_BtnBgPos);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1181, m_BtnClose2);
	DDX_Control(pDX, 2511, m_StaStar8);
	DDX_Control(pDX, 2510, m_StaStar7);
	DDX_Control(pDX, 2509, m_StaStar6);
	DDX_Control(pDX, 2508, m_StaStar5);
	DDX_Control(pDX, 2507, m_StaStar4);
	DDX_Control(pDX, 2506, m_StaStar3);
	DDX_Control(pDX, 2505, m_StaStar2);
	DDX_Control(pDX, 2504, m_StaStar1);
	DDX_Control(pDX, 2495, m_StaName8);
	DDX_Control(pDX, 2494, m_StaName7);
	DDX_Control(pDX, 2493, m_StaName6);
	DDX_Control(pDX, 2492, m_StaName5);
	DDX_Control(pDX, 2491, m_StaName4);
	DDX_Control(pDX, 2335, m_StaName3);
	DDX_Control(pDX, 2334, m_StaName2);
	DDX_Control(pDX, 2488, m_StaName1);
	DDX_Control(pDX, 2502, m_ImgHead8);
	DDX_Control(pDX, 2501, m_ImgHead7);
	DDX_Control(pDX, 2500, m_ImgHead6);
	DDX_Control(pDX, 2499, m_ImgHead5);
	DDX_Control(pDX, 2498, m_ImgHead4);
	DDX_Control(pDX, 2497, m_ImgHead3);
	DDX_Control(pDX, 2489, m_ImgHead1);
	DDX_Control(pDX, 2496, m_ImgHead2);
	DDX_Control(pDX, 2490, m_BtnSign1);
	DDX_Control(pDX, 2234, m_BtnOK);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2518, m_BtnSign8);
	DDX_Control(pDX, 2517, m_BtnSign7);
	DDX_Control(pDX, 2516, m_BtnSign6);
	DDX_Control(pDX, 2515, m_BtnSign5);
	DDX_Control(pDX, 2514, m_BtnSign4);
	DDX_Control(pDX, 2513, m_BtnSign3);
	DDX_Control(pDX, 2512, m_BtnSign2);
}


BEGIN_MESSAGE_MAP(CDlgPetAnima, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnOK)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1181, OnBtnClose)
	ON_BN_CLICKED(3060, OnBtnPageL)
	ON_BN_CLICKED(3061, OnBtnPageR)
END_MESSAGE_MAP()

LRESULT CDlgPetAnima::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
	{
		m_nMode = 0 ;
		m_nPage = 0 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgPetAnima::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaName1.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName2.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName3.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName4.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName5.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName6.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName7.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaName8.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar1.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar2.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar3.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar4.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar5.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar6.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar7.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_StaStar8.Init ( rect.left, rect.top, 0, "", m_szNameBg, 0 ) ;
	m_BtnSign1.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign2.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign3.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign4.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign5.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign6.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign7.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_BtnSign8.Init ( rect.left, rect.top, m_szSign, 0, 0, "NULL", 0 ) ;
	m_ImgHead1.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead2.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead3.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead4.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead5.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead6.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead7.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead8.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_BtnRelease1.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease2.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease3.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease4.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease5.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease6.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease7.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnRelease8.Init ( rect.left, rect.top, m_szRelieve, 0, 0, "NULL", 0 ) ;
	m_BtnReSign1.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign2.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign3.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign4.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign5.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign6.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign7.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnReSign8.Init ( rect.left, rect.top, "PetAnimasigns", 0, 0, "NULL", 0 ) ;
	m_BtnOK.Init ( rect.left, rect.top, m_szBtnOK, 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, m_szBtnClose, 0, 0, "NULL", 0 ) ;
	m_BtnClose2.Init ( rect.left, rect.top, "PetAnimaClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PetAnimaHelp", 0, 0, "NULL", 0 ) ;
	m_BtnBgPos.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "CoatPageL", 0, 0, "NULL", 0 ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "CoatPageR", 0, 0, "NULL", 0 ) ;
	return TRUE;
}

BOOL CDlgPetAnima::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	char szBg[256] = "" ;
	if ( m_nMode == 0 )
		strcpy ( szBg, "PetAnimaSignOpt" ) ;
	else if ( m_nMode == 1 )
		strcpy ( szBg, GameDataSetQuery()->GetStr ( 160313 ) ) ;
	m_strBg = szBg ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		szBg,
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	CRect rcBg ;
	::GetWindowRect ( m_BtnBgPos.m_hWnd, rcBg ) ;
	this->ScreenToClient ( rcBg ) ;
	rcBg.left	+= m_Pnt.x ;
	rcBg.top	+= m_Pnt.y ;
	pShowAni->Show ( 0, rcBg.left, rcBg.top ) ;
	pShowAni->Show ( 1, rcBg.left + 512, rcBg.top ) ;
	pShowAni->Show ( 2, rcBg.left, rcBg.top + 512 ) ;
	pShowAni->Show ( 3, rcBg.left + 512, rcBg.top + 512 ) ;
	for ( int i = 0; i < PETANIMA_PAGE_AMOUNT; i++ )
	{
		if ( m_pStaName[i]->IsWindowEnabled () )
			m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaStar[i]->IsWindowEnabled () )
			m_pStaStar[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnSign[i]->IsWindowEnabled () )
			m_pBtnSign[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgHead[i]->IsWindowEnabled () )
			m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnRelease[i]->IsWindowEnabled () )
			m_pBtnRelease[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnReSign[i]->IsWindowEnabled () )
			m_pBtnReSign[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnOK.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageL.IsWindowEnabled () )
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageR.IsWindowEnabled () )
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rcBtn ;
	if ( m_BtnPageL.IsWindowEnabled () && m_BtnPageL.IsMouseFocus () )
	{
		::GetWindowRect ( m_BtnPageL.m_hWnd, rcBtn ) ;
		this->ScreenToClient ( rcBtn ) ;
		char szTip[256] = "" ;
		strcpy ( szTip, GameDataSetQuery()->GetStr ( 127219 ) ) ;
		::ShowTipText ( szTip, rcBtn.left + m_Pnt.x, rcBtn.top + m_Pnt.y, 3, 0xFFFFFF, 0 ) ;
	}
	if ( m_BtnPageR.IsWindowEnabled () && m_BtnPageR.IsMouseFocus () )
	{
		::GetWindowRect ( m_BtnPageR.m_hWnd, rcBtn ) ;
		this->ScreenToClient ( rcBtn ) ;
		char szTip[256] = "" ;
		strcpy ( szTip, GameDataSetQuery()->GetStr ( 127218 ) ) ;
		::ShowTipText ( szTip, rcBtn.left + m_Pnt.x, rcBtn.top + m_Pnt.y, 3, 0xFFFFFF, 0 ) ;
	}
	return true ;
}

void CDlgPetAnima::Reset()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < PETANIMA_PAGE_AMOUNT; i++ )
	{
		m_pBtnRelease[i]->EnableWindow ( false ) ;
		m_pStaName[i]->EnableWindow ( false ) ;
		m_pStaStar[i]->EnableWindow ( false ) ;
		m_pBtnSign[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pBtnReSign[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->RemoveImage () ;
		m_pImgHead[i]->DelImageEffect ( "", 0 ) ;
	}
	m_setInfo.clear () ;
	m_idChosen = 0 ;
}

void CDlgPetAnima::Refresh()
{
	if ( !m_bCreated )
		return ;
	this->Reset () ;
	for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
		if ( pPet == NULL )
			continue ;
		CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
		if ( pItem == NULL )
			continue ;
		PetAnimaInfo info ;
		info.idItem = pPet->GetItemID () ;
		if ( pItem->QueryEudemonInfo () )
			info.nData = pItem->QueryEudemonInfo ()->m_dwData2B0 ;
		else
			info.nData = 0 ;
		if ( m_nMode == 0
			|| ( m_nMode == 1 && pItem->QueryEudemonInfo () && ( (BYTE)pItem->QueryEudemonInfo ()->m_usData2E4[7] & 8 ) ) )
			m_setInfo.push_back ( info ) ;
	}
	std::sort ( m_setInfo.begin (), m_setInfo.end (), PetAnimaGreater () ) ;
	for ( int n = m_nPage * PETANIMA_PAGE_AMOUNT; ; n++ )
	{
		if ( m_setInfo.empty () || ( size_t )n >= m_setInfo.size () )
			break ;
		if ( n >= m_nPage * PETANIMA_PAGE_AMOUNT + PETANIMA_PAGE_AMOUNT )
			break ;
		CItem* pItem = g_objHero.GetItem ( m_setInfo[n].idItem, true ) ;
		if ( pItem == NULL )
			continue ;
		int nSlot = n - m_nPage * PETANIMA_PAGE_AMOUNT ;
		char szText[64] = "" ;
		strcpy ( szText, pItem->GetMonsterName () ) ;
		m_pStaName[nSlot]->SetWindowText ( szText ) ;
		m_pStaName[nSlot]->EnableWindow ( true ) ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		strcpy ( szText, pItem->GetRankName () ) ;
		m_pStaStar[nSlot]->SetWindowText ( szText ) ;
		m_pStaStar[nSlot]->EnableWindow ( true ) ;
		m_pImgHead[nSlot]->InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), true, 0xFF ) ;
		m_pImgHead[nSlot]->EnableWindow ( true ) ;
		if ( m_nMode == 0 )
		{
			if ( pItem->QueryEudemonInfo () && ( (BYTE)pItem->QueryEudemonInfo ()->m_usData2E4[7] & 8 ) )
			{
				m_pBtnSign[nSlot]->ChangeImage ( m_szSigned ) ;
				if ( pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_dwData2C != 0 )
				{
					m_pBtnRelease[nSlot]->ChangeImage ( m_szRelieved ) ;
					m_pBtnRelease[nSlot]->EnableWindow ( true ) ;
					m_pBtnReSign[nSlot]->EnableWindow ( true ) ;
					m_pBtnSign[nSlot]->EnableWindow ( true ) ;
					continue ;
				}
			}
			else
				m_pBtnSign[nSlot]->ChangeImage ( m_szSign ) ;
			m_pBtnSign[nSlot]->EnableWindow ( true ) ;
		}
		else if ( m_nMode == 1 )
		{
			if ( pItem->QueryEudemonInfo () && ( (BYTE)pItem->QueryEudemonInfo ()->m_usData2E4[7] & 8 ) )
			{
				m_pBtnSign[nSlot]->ChangeImage ( m_szSigned ) ;
				if ( pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_dwData2C != 0 )
					m_pBtnRelease[nSlot]->ChangeImage ( m_szRelieved ) ;
				else
					m_pBtnRelease[nSlot]->ChangeImage ( m_szRelieve ) ;
			}
			m_pBtnSign[nSlot]->EnableWindow ( true ) ;
			m_pBtnRelease[nSlot]->EnableWindow ( true ) ;
		}
	}
	m_BtnPageL.EnableWindow ( true ) ;
	m_BtnPageR.EnableWindow ( true ) ;
	if ( m_nPage == 0 )
		m_BtnPageL.EnableWindow ( false ) ;
	if ( m_nPage == ( g_objHero.GetPetRoleAmount ( 0 ) - 1 ) / PETANIMA_PAGE_AMOUNT )
		m_BtnPageR.EnableWindow ( false ) ;
}

BOOL CDlgPetAnima::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_LBUTTONDBLCLK )
	{
		for ( int n = m_nPage * PETANIMA_PAGE_AMOUNT; ; n++ )
		{
			if ( m_setInfo.empty () || ( size_t )n >= m_setInfo.size () )
				break ;
			if ( n >= m_nPage * PETANIMA_PAGE_AMOUNT + PETANIMA_PAGE_AMOUNT )
				break ;
			OBJID idItem = m_setInfo[n].idItem ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( pItem == NULL )
				continue ;
			int nSlot = n - m_nPage * PETANIMA_PAGE_AMOUNT ;
			if ( m_pImgHead[nSlot]->IsMouseFocus () )
			{
				if ( m_nMode == 0 )
				{
					CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
					if ( pInfo == NULL || !( (BYTE)pInfo->m_usData2E4[7] & 8 ) )
					{
						m_idChosen = idItem ;
						this->Select ( nSlot ) ;
						if ( pMsg->message == WM_LBUTTONDBLCLK )
							::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x16E, 0 ) ;
					}
					else if ( pInfo->m_dwData2C != 0 )
					{
						m_idChosen = idItem ;
						this->Select ( nSlot ) ;
						if ( pMsg->message == WM_LBUTTONDBLCLK )
							::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x16E, 0 ) ;
					}
				}
				else if ( m_nMode == 1 )
				{
					m_idChosen = idItem ;
					this->Select ( nSlot ) ;
					if ( pMsg->message == WM_LBUTTONDBLCLK )
					{
						CWnd* pParent = CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) ;
						::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, 0x193, m_idChosen ) ;
					}
				}
			}
			else if ( m_pBtnSign[nSlot]->IsMouseFocus () )
			{
				if ( m_nMode != 0 )
					continue ;
				CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
				if ( pInfo && ( (BYTE)pInfo->m_usData2E4[7] & 8 ) )
					continue ;
				m_idChosen = idItem ;
				this->Select ( nSlot ) ;
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x16E, 0 ) ;
			}
			else if ( m_pBtnRelease[nSlot]->IsMouseFocus () )
			{
				if ( m_nMode != 1 )
					continue ;
				CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
				if ( pInfo && pInfo->m_dwData2C != 0 )
					continue ;
				m_idChosen = idItem ;
				this->Select ( nSlot ) ;
				CWnd* pParent = CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) ;
				::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, 0x193, m_idChosen ) ;
			}
			else if ( m_pBtnReSign[nSlot]->IsMouseFocus () )
			{
				if ( m_nMode != 0 )
					continue ;
				CItem::EudemonInfo* pInfo = pItem->QueryEudemonInfo () ;
				if ( pInfo == NULL || !( (BYTE)pInfo->m_usData2E4[7] & 8 ) || pInfo->m_dwData2C == 0 )
					continue ;
				m_idChosen = idItem ;
				this->Select ( nSlot ) ;
				CWnd* pParent = CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) ;
				::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, 0x267, pItem->GetID () ) ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgPetAnima::Select( int nIndex )
{
	if ( nIndex >= PETANIMA_PAGE_AMOUNT )
		return ;
	for ( int i = 0; i < PETANIMA_PAGE_AMOUNT; i++ )
		m_pImgHead[i]->DelImageEffect ( "", 0 ) ;
	m_pImgHead[nIndex]->AddImageEffect ( "Eud_GC_Select", 0, 0 ) ;
}

void CDlgPetAnima::OnBtnOK()
{
	if ( m_idChosen == 0 )
		return ;
	if ( m_nMode == 0 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x16E, 0 ) ;
	else if ( m_nMode == 1 )
	{
		CWnd* pParent = CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) ;
		::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, 0x193, m_idChosen ) ;
	}
}

void CDlgPetAnima::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgPetAnima::OnBtnHelp()
{
}

void CDlgPetAnima::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		this->Refresh () ;
	}
}

void CDlgPetAnima::OnBtnPageR()
{
	if ( m_nPage < ( g_objHero.GetPetRoleAmount ( 0 ) - 1 ) / PETANIMA_PAGE_AMOUNT )
	{
		m_nPage++ ;
		this->Refresh () ;
	}
}

CDlgCounsellorTutor::CDlgCounsellorTutor(CWnd* pParent )
	: CMyDialog(CDlgCounsellorTutor::IDD, pParent)
{
	m_nPage = 0 ;
	m_nLines = 0 ;
	m_pChkTopic[0]	= &m_Chk3171 ;
	m_pChkTopic[1]	= &m_Chk3172 ;
	m_pChkTopic[2]	= &m_Chk3173 ;
	m_pChkTopic[3]	= &m_Chk3174 ;
	m_pChkTopic[4]	= &m_Chk3176 ;
	m_pChkTopic[5]	= &m_Chk3175 ;
	m_pChkTopic[6]	= &m_Chk3177 ;
	m_pChkTopic[7]	= &m_Chk3178 ;
	m_pChkTopic[8]	= &m_Chk3182 ;
	m_pChkTopic[9]	= &m_Chk3183 ;
	m_pChkTopic[10]	= &m_Chk3184 ;
	m_nType = 1 ;
}


void CDlgCounsellorTutor::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 2522, m_BtnPageR);
	DDX_Control(pDX, 2521, m_BtnPageL);
	DDX_Control(pDX, 3181, m_ImgFrame);
	DDX_Control(pDX, 3180, m_Slider);
	DDX_Control(pDX, 2234, m_BtnOK);
	DDX_Control(pDX, 3179, m_List);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 3175, m_Chk3175);
	DDX_Control(pDX, 3173, m_Chk3173);
	DDX_Control(pDX, 3174, m_Chk3174);
	DDX_Control(pDX, 3176, m_Chk3176);
	DDX_Control(pDX, 3172, m_Chk3172);
	DDX_Control(pDX, 3178, m_Chk3178);
	DDX_Control(pDX, 3171, m_Chk3171);
	DDX_Control(pDX, 3177, m_Chk3177);
	DDX_Control(pDX, 3182, m_Chk3182);
	DDX_Control(pDX, 3183, m_Chk3183);
	DDX_Control(pDX, 3184, m_Chk3184);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCounsellorTutor, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnClose)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(3182, OnChk3182)
	ON_BN_CLICKED(3177, OnChk3177)
	ON_BN_CLICKED(3171, OnChk3171)
	ON_BN_CLICKED(3178, OnChk3178)
	ON_BN_CLICKED(3172, OnChk3172)
	ON_BN_CLICKED(3176, OnChk3176)
	ON_BN_CLICKED(3174, OnChk3174)
	ON_BN_CLICKED(3173, OnChk3173)
	ON_BN_CLICKED(3175, OnChk3175)
	ON_BN_CLICKED(3183, OnChk3183)
	ON_BN_CLICKED(3184, OnChk3184)
	ON_BN_CLICKED(2522, OnBtnPageR)
	ON_BN_CLICKED(2521, OnBtnPageL)
END_MESSAGE_MAP()

BOOL CDlgCounsellorTutor::Show()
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
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOK.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rcList ;
	::GetWindowRect ( m_List.m_hWnd, rcList ) ;
	this->ScreenToClient ( rcList ) ;
	this->ShowLines ( m_Pnt.x + rcList.left, m_Pnt.y + rcList.top ) ;
	if ( m_BtnPageR.IsWindowEnabled () )
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageL.IsWindowEnabled () )
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < COUNSELLORTUTOR_TOPIC_AMOUNT; i++ )
		m_pChkTopic[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgCounsellorTutor::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	char szName[COUNSELLORTUTOR_TOPIC_AMOUNT][256] =
	{
		"counsellor-addexperience",
		"counsellor-jump",
		"counsellor-chubattle",
		"counsellor-zhongbattle",
		"counsellor-gaobattle",
		"counsellor-dehurt",
		"counsellor-addattack",
		"counsellor-addmain",
		"counsellor-redemption",
		"addnumen",
		"addend",
	} ;
	for ( int i = 0; i < COUNSELLORTUTOR_TOPIC_AMOUNT; i++ )
		m_pChkTopic[i]->Init ( rect.left, rect.top, szName[i], 2, "NULL" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnOK.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_Slider.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_List.Init ( rect.left, rect.top, NULL, 2, 0, 1, &m_Slider, 1 ) ;
	m_List.SetListLine ( 1 ) ;
	m_List.SetParentCob ( this ) ;
	m_Slider.SetParentWnd ( &m_List ) ;
	m_Slider.SetOffset ( -5, 0 ) ;
	m_Slider.SetThumbSize ( 16 ) ;
	m_Slider.EnableWindow ( false ) ;
	m_ImgFrame.Init ( rect.left, rect.top, "counsellor-frame", 2, -1, "NULL" ) ;
	m_ImgFrame.EnableWindow ( false ) ;
	m_StaPage.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR", 0, 0, "NULL", 0 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL", 0, 0, "NULL", 0 ) ;
	m_nLines = strtol ( GameDataSetQuery()->GetStr ( 161281 ), NULL, 10 ) ;
	if ( m_nLines == 0 )
		m_nLines = 15 ;
	m_strBg = "EudBattleLev" ;
	return TRUE;
}

void CDlgCounsellorTutor::SetTopic( int nType )
{
	this->ResetTopic ( nType ) ;
	m_nType = nType ;
	VECTOR_MYGAMEDATA_STRING setLine ;
	if ( !MyGameDataImpQuery()->GetEudConsultantTutorial ( nType, setLine ) )
		return ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161258 ) ) ;
	int nAmount = ( int )setLine.size () ;
	int nPages = ( nAmount % m_nLines != 0 ) ? nAmount / m_nLines + 1 : nAmount / m_nLines ;
	if ( m_nPage + 1 > 1 )
		m_BtnPageL.EnableWindow ( true ) ;
	if ( m_nPage + 1 < nPages )
		m_BtnPageR.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[128] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
		m_StaPage.SetWindowText ( szPage ) ;
	}
}

void CDlgCounsellorTutor::ResetTopic( int nType )
{
	if ( !m_bCreated )
		return ;
	m_BtnPageR.EnableWindow ( false ) ;
	m_BtnPageL.EnableWindow ( false ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	::SendMessage ( m_List.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	m_List.UpdateSlider () ;
	this->CheckTopic ( nType - 1 ) ;
}

void CDlgCounsellorTutor::CheckTopic( int nIndex )
{
	if ( nIndex < 0 || nIndex >= COUNSELLORTUTOR_TOPIC_AMOUNT )
		return ;
	for ( int i = 0; i < COUNSELLORTUTOR_TOPIC_AMOUNT; i++ )
		m_pChkTopic[i]->SetCheckValue ( 0 ) ;
	m_pChkTopic[nIndex]->SetCheckValue ( 1 ) ;
}

void CDlgCounsellorTutor::OnChk3177()	{ m_nType = 7 ; m_nPage = 0 ; this->SetTopic ( 7 ) ; }
void CDlgCounsellorTutor::OnChk3171()	{ m_nType = 1 ; m_nPage = 0 ; this->SetTopic ( 1 ) ; }
void CDlgCounsellorTutor::OnChk3178()	{ m_nType = 8 ; m_nPage = 0 ; this->SetTopic ( 8 ) ; }
void CDlgCounsellorTutor::OnChk3172()	{ m_nType = 2 ; m_nPage = 0 ; this->SetTopic ( 2 ) ; }
void CDlgCounsellorTutor::OnChk3176()	{ m_nType = 5 ; this->SetTopic ( 5 ) ; }
void CDlgCounsellorTutor::OnChk3174()	{ m_nType = 4 ; m_nPage = 0 ; this->SetTopic ( 4 ) ; }
void CDlgCounsellorTutor::OnChk3173()	{ m_nType = 3 ; m_nPage = 0 ; this->SetTopic ( 3 ) ; }
void CDlgCounsellorTutor::OnChk3175()	{ m_nType = 6 ; m_nPage = 0 ; this->SetTopic ( 6 ) ; }
void CDlgCounsellorTutor::OnChk3182()	{ m_nType = 9 ; m_nPage = 0 ; this->SetTopic ( 9 ) ; }
void CDlgCounsellorTutor::OnChk3183()	{ m_nType = 10 ; m_nPage = 0 ; this->SetTopic ( 10 ) ; }
void CDlgCounsellorTutor::OnChk3184()	{ m_nType = 11 ; m_nPage = 0 ; this->SetTopic ( 11 ) ; }

void CDlgCounsellorTutor::OnBtnPageR()
{
	VECTOR_MYGAMEDATA_STRING setLine ;
	if ( !MyGameDataImpQuery()->GetEudConsultantTutorial ( m_nType, setLine ) )
		return ;
	int nAmount = ( int )setLine.size () ;
	int nPages = ( nAmount % m_nLines != 0 ) ? nAmount / m_nLines + 1 : nAmount / m_nLines ;
	if ( m_nPage + 1 < nPages )
	{
		m_nPage = m_nPage + 1 ;
		this->SetTopic ( m_nType ) ;
	}
}

void CDlgCounsellorTutor::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		this->SetTopic ( m_nType ) ;
	}
}

void CDlgCounsellorTutor::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgCounsellorTutor::OnBtnHelp()
{
}

LRESULT CDlgCounsellorTutor::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam != 0 )
		m_nPage = 0 ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCounsellorTutor::ShowLines( int x, int y )
{
	VECTOR_MYGAMEDATA_STRING setLine ;
	if ( !MyGameDataImpQuery()->GetEudConsultantTutorial ( m_nType, setLine ) )
		return ;
	int nStep = atoi ( GameDataSetQuery()->GetStr ( 127481 ) ) ;
	int nSize = atoi ( GameDataSetQuery()->GetStr ( 127604 ) ) ;
	int nAmount = ( int )setLine.size () ;
	int nBegin = m_nPage * m_nLines ;
	int nEnd = nAmount ;
	if ( nAmount - nBegin > m_nLines )
		nEnd = m_nLines + nBegin ;
	nStep = nSize + nStep ;
	for ( int i = nBegin; i < nEnd; i++ )
	{
		char szLine[256] = "" ;
		strncpy ( szLine, setLine[i].c_str (), setLine[i].length () ) ;
		::ShowColorText ( x, y, szLine, GameDataSetQuery()->GetStr ( 127603 ), nSize, 0 ) ;
		y += nStep ;
	}
}
