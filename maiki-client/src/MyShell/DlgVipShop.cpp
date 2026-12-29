#include "stdafx.h"
#include "myshell.h"
#include "DlgVipShop.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "Item.h"
#include "3DRoleData.h"
#include "MyGameDataImp.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

extern CMyShellDlg*	gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgVipShop::CDlgVipShop(CWnd* pParent )
	: CMyDialog(CDlgVipShop::IDD, pParent)
{
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		m_pStaDesc1[i] = NULL ;
		m_pImgItem1[i] = NULL ;
		m_idItem1[i] = 0 ;
		m_dwFly1[i] = 0 ;
		m_nState1[i] = VIPSHOP_STATE_BARRED ;
		m_pImgRim1[i] = NULL ;
		m_bAsked1[i] = false ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		m_pStaDesc2[i] = NULL ;
		m_pImgItem2[i] = NULL ;
		m_idItem2[i] = 0 ;
		m_dwFly2[i] = 0 ;
		m_nState2[i] = VIPSHOP_STATE_BARRED ;
		m_pImgRim2[i] = NULL ;
		m_bAsked2[i] = false ;
	}
	m_nState3 = VIPSHOP_STATE_BARRED ;
	m_idItem3 = 0 ;
	m_dwFly3 = 0 ;
	m_bAsked3 = false ;
	m_nFlyDelay = atoi ( GameDataSetQuery()->GetStr ( 127930 ) ) ;
	if ( m_nFlyDelay <= 0 )
		m_nFlyDelay = 600 ;
	m_nFlyTime = atoi ( GameDataSetQuery()->GetStr ( 127931 ) ) ;
	if ( m_nFlyTime <= 0 )
		m_nFlyTime = 500 ;
	m_nBagX = 800 ;
	m_nBagY = 600 ;
	m_nTipX = 0 ;
	m_nTipY = 0 ;
	m_nTipGroup = 0 ;
	m_nTipIndex = 0 ;
	m_nTipMode = 0 ;
	m_bShowTip = false ;
	m_nMoreDelay = 0 ;
}


void CDlgVipShop::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3280, m_ImgRim2_6);
	DDX_Control(pDX, 3279, m_ImgRim2_5);
	DDX_Control(pDX, 3278, m_ImgRim2_4);
	DDX_Control(pDX, 3277, m_ImgRim2_3);
	DDX_Control(pDX, 3276, m_ImgRim2_2);
	DDX_Control(pDX, 3275, m_ImgRim2_1);
	DDX_Control(pDX, 3274, m_ImgRim1_4);
	DDX_Control(pDX, 3273, m_ImgRim1_3);
	DDX_Control(pDX, 3272, m_ImgRim1_2);
	DDX_Control(pDX, 3271, m_ImgRim1_1);
	DDX_Control(pDX, 3281, m_ImgRim3);
	DDX_Control(pDX, 3255, m_StaTip);
	DDX_Control(pDX, 3269, m_StaSold2_6);
	DDX_Control(pDX, 3268, m_StaSold2_5);
	DDX_Control(pDX, 3267, m_StaSold2_4);
	DDX_Control(pDX, 3266, m_StaSold2_3);
	DDX_Control(pDX, 3265, m_StaSold2_2);
	DDX_Control(pDX, 3264, m_StaSold2_1);
	DDX_Control(pDX, 3263, m_StaSold1_4);
	DDX_Control(pDX, 3262, m_StaSold1_3);
	DDX_Control(pDX, 3261, m_StaSold1_2);
	DDX_Control(pDX, 3260, m_StaSold1_1);
	DDX_Control(pDX, 3270, m_StaSold3);
	DDX_Control(pDX, 3259, m_StaDesc3);
	DDX_Control(pDX, 3257, m_BtnHelp);
	DDX_Control(pDX, 3256, m_BtnClose);
	DDX_Control(pDX, 3258, m_ImgItem3);
	DDX_Control(pDX, 3254, m_StaDesc2_6);
	DDX_Control(pDX, 3253, m_StaDesc2_5);
	DDX_Control(pDX, 3252, m_StaDesc2_4);
	DDX_Control(pDX, 3251, m_StaDesc2_3);
	DDX_Control(pDX, 3250, m_StaDesc2_2);
	DDX_Control(pDX, 3249, m_StaDesc2_1);
	DDX_Control(pDX, 3239, m_StaDesc1_4);
	DDX_Control(pDX, 3238, m_StaDesc1_3);
	DDX_Control(pDX, 3237, m_StaDesc1_2);
	DDX_Control(pDX, 3236, m_StaDesc1_1);
	DDX_Control(pDX, 3248, m_ImgItem2_6);
	DDX_Control(pDX, 3247, m_ImgItem2_5);
	DDX_Control(pDX, 3246, m_ImgItem2_4);
	DDX_Control(pDX, 3245, m_ImgItem2_3);
	DDX_Control(pDX, 3244, m_ImgItem2_2);
	DDX_Control(pDX, 3243, m_ImgItem2_1);
	DDX_Control(pDX, 3235, m_ImgItem1_4);
	DDX_Control(pDX, 3234, m_ImgItem1_3);
	DDX_Control(pDX, 3233, m_ImgItem1_2);
	DDX_Control(pDX, 3232, m_ImgItem1_1);
	DDX_Control(pDX, 3242, m_BtnBuyAll3);
	DDX_Control(pDX, 3241, m_BtnBuyAll2);
	DDX_Control(pDX, 3240, m_BtnBuyAll1);
}


BEGIN_MESSAGE_MAP(CDlgVipShop, CMyDialog)
	ON_BN_CLICKED(3240, OnBtnBuyAll1)
	ON_BN_CLICKED(3241, OnBtnBuyAll2)
	ON_BN_CLICKED(3242, OnBtnBuyAll3)
	ON_BN_CLICKED(3256, OnBtnClose)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDlgVipShop::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_pStaDesc2[5] = &m_StaDesc2_6 ;
	m_pStaDesc2[4] = &m_StaDesc2_5 ;
	m_pStaDesc2[3] = &m_StaDesc2_4 ;
	m_pStaDesc2[2] = &m_StaDesc2_3 ;
	m_pStaDesc2[1] = &m_StaDesc2_2 ;
	m_pStaDesc2[0] = &m_StaDesc2_1 ;
	m_pStaDesc1[3] = &m_StaDesc1_4 ;
	m_pStaDesc1[2] = &m_StaDesc1_3 ;
	m_pStaDesc1[1] = &m_StaDesc1_2 ;
	m_pStaDesc1[0] = &m_StaDesc1_1 ;
	m_pImgItem2[5] = &m_ImgItem2_6 ;
	m_pImgItem2[4] = &m_ImgItem2_5 ;
	m_pImgItem2[3] = &m_ImgItem2_4 ;
	m_pImgItem2[2] = &m_ImgItem2_3 ;
	m_pImgItem2[1] = &m_ImgItem2_2 ;
	m_pImgItem2[0] = &m_ImgItem2_1 ;
	m_pImgItem1[3] = &m_ImgItem1_4 ;
	m_pImgItem1[2] = &m_ImgItem1_3 ;
	m_pImgItem1[1] = &m_ImgItem1_2 ;
	m_pImgItem1[0] = &m_ImgItem1_1 ;
	m_pStaSold2[5] = &m_StaSold2_6 ;
	m_pStaSold2[4] = &m_StaSold2_5 ;
	m_pStaSold2[3] = &m_StaSold2_4 ;
	m_pStaSold2[2] = &m_StaSold2_3 ;
	m_pStaSold2[1] = &m_StaSold2_2 ;
	m_pStaSold2[0] = &m_StaSold2_1 ;
	m_pStaSold1[3] = &m_StaSold1_4 ;
	m_pStaSold1[2] = &m_StaSold1_3 ;
	m_pStaSold1[1] = &m_StaSold1_2 ;
	m_pStaSold1[0] = &m_StaSold1_1 ;
	m_pImgRim2[5] = &m_ImgRim2_6 ;
	m_pImgRim2[4] = &m_ImgRim2_5 ;
	m_pImgRim2[3] = &m_ImgRim2_4 ;
	m_pImgRim2[2] = &m_ImgRim2_3 ;
	m_pImgRim2[1] = &m_ImgRim2_2 ;
	m_pImgRim2[0] = &m_ImgRim2_1 ;
	m_pImgRim1[3] = &m_ImgRim1_4 ;
	m_pImgRim1[2] = &m_ImgRim1_3 ;
	m_pImgRim1[1] = &m_ImgRim1_2 ;
	m_pImgRim1[0] = &m_ImgRim1_1 ;
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		m_pStaDesc1[i]->Init ( rect.left, rect.top, 1, "" ) ;
		m_pStaSold1[i]->Init ( rect.left, rect.top, 2 ) ;
		m_pStaSold1[i]->SetFontName ( 1 ) ;
		m_pStaSold1[i]->SetFontColor ( 0xFF00 ) ;
		m_pImgItem1[i]->Init ( rect.left, rect.top, NULL, 2 ) ;
		m_pImgRim1[i]->Init ( rect.left, rect.top, "VipShopArcRim", 2 ) ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		m_pStaDesc2[i]->Init ( rect.left, rect.top, 1, "" ) ;
		m_pStaSold2[i]->Init ( rect.left, rect.top, 2 ) ;
		m_pStaSold2[i]->SetFontName ( 1 ) ;
		m_pStaSold2[i]->SetFontColor ( 0xFF00 ) ;
		m_pImgItem2[i]->Init ( rect.left, rect.top, NULL, 2 ) ;
		m_pImgRim2[i]->Init ( rect.left, rect.top, "VipShopAcrossRim", 2 ) ;
	}
	m_StaDesc3.Init ( rect.left, rect.top, 1, "" ) ;
	m_StaSold3.Init ( rect.left, rect.top, 2 ) ;
	m_StaSold3.SetFontName ( 1 ) ;
	m_StaSold3.SetFontColor ( 0xFF00 ) ;
	m_ImgItem3.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_ImgRim3.Init ( rect.left, rect.top, "VipShopErectRim", 2 ) ;
	m_StaTip.Init ( rect.left, rect.top ) ;
	m_StaTip.SetWindowText ( "" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "VipShopHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "VipShopClose" ) ;
	m_BtnBuyAll3.Init ( rect.left, rect.top, "fullbuy", 0, 0, "NULL", 2 ) ;
	m_BtnBuyAll2.Init ( rect.left, rect.top, "fullbuy", 0, 0, "NULL", 2 ) ;
	m_BtnBuyAll1.Init ( rect.left, rect.top, "fullbuy", 0, 0, "NULL", 2 ) ;
	m_strBg = "VIPshop1" ;
	return TRUE;
}

BOOL CDlgVipShop::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "VIPshop1", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "VIPshop2", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 512, m_Pnt.y ) ;
	CRect rcWnd ;
	::GetWindowRect ( m_StaTip.m_hWnd, rcWnd ) ;
	CDlgVipShop::ScreenToClient ( rcWnd ) ;
	::ShowColorText ( m_Pnt.x + rcWnd.left, m_Pnt.y + rcWnd.top, GameDataSetQuery()->GetStr ( 127919 ), NULL, 0, 0 ) ;
	::ShowColorText ( m_Pnt.x + rcWnd.left, m_Pnt.y + rcWnd.top + 14, GameDataSetQuery()->GetStr ( 127920 ), NULL, 0, 0 ) ;

	CMyButton* pBtnBuyAll[3] = { &m_BtnBuyAll3, &m_BtnBuyAll2, &m_BtnBuyAll1 } ;
	int i ;
	for ( i = 0; i < 3; i++ )
	{
		if ( pBtnBuyAll[i]->IsWindowEnabled () )
			pBtnBuyAll[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		else
		{
			pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "fullbuyash", EXIGENCE_IMMEDIATE ) ;
			if ( pAni != NULL )
			{
				::GetWindowRect ( pBtnBuyAll[i]->m_hWnd, rcWnd ) ;
				CDlgVipShop::ScreenToClient ( rcWnd ) ;
				pAni->Show ( 0, m_Pnt.x + rcWnd.left, m_Pnt.y + rcWnd.top ) ;
			}
		}
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		if ( m_pImgRim1[i]->IsMouseFocus () )
			m_pImgRim1[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_nState1[i] != VIPSHOP_STATE_SOLD )
		{
			if ( m_pStaDesc1[i]->IsWindowEnabled () )
				m_pStaDesc1[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pImgItem1[i]->SetCurFrame ( m_pImgItem1[i]->IsWindowEnabled () ? 0 : 1 ) ;
			m_pImgItem1[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
		{
			m_pImgItem1[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaSold1[i]->IsWindowEnabled () )
				m_pStaSold1[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		if ( m_pImgRim2[i]->IsMouseFocus () )
			m_pImgRim2[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_nState2[i] != VIPSHOP_STATE_SOLD )
		{
			if ( m_pStaDesc2[i]->IsWindowEnabled () )
				m_pStaDesc2[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pImgItem2[i]->SetCurFrame ( m_pImgItem2[i]->IsWindowEnabled () ? 0 : 1 ) ;
			m_pImgItem2[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
		{
			m_pImgItem2[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaSold2[i]->IsWindowEnabled () )
				m_pStaSold2[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	if ( m_ImgRim3.IsMouseFocus () )
		m_ImgRim3.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nState3 != VIPSHOP_STATE_SOLD )
	{
		if ( m_StaDesc3.IsWindowEnabled () )
			m_StaDesc3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgItem3.SetCurFrame ( m_ImgItem3.IsWindowEnabled () ? 0 : 1 ) ;
		m_ImgItem3.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	else
	{
		m_ImgItem3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaSold3.IsWindowEnabled () )
			m_StaSold3.Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	int nFly = 0 ;
	CMyPos posBg ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		if ( m_dwFly1[i] > 0 )
		{
			int nTime = ::TimeGet () - m_dwFly1[i] ;
			if ( nTime > m_nFlyDelay && nTime <= m_nFlyTime + m_nFlyDelay )
			{
				if ( !m_objEffect1[i].TestEffect ( "delaytrail" ) )
					m_objEffect1[i].Add ( "delaytrail", false, 0, 0, false ) ;
				m_pImgItem1[i]->DelImageEffect ( "", 0 ) ;
				CPoint pnt = this->ShowFly ( m_idItem1[i], m_stFly1[i], nTime - m_nFlyDelay ) ;
				FeatureHubQuery ()->GetBgPos ( &posBg, pnt.x, pnt.y ) ;
				m_objEffect1[i].Show ( posBg.x, posBg.y, NULL ) ;
			}
			else if ( nTime > m_nFlyTime + m_nFlyDelay )
			{
				m_objEffect1[i].Clear () ;
				if ( !m_objEffect1[i].TestEffect ( "particleblast" ) )
					m_objEffect1[i].Add ( "particleblast", false, 0, 0, false ) ;
				m_dwFly1[i] = 0 ;
			}
			nFly++ ;
		}
		else if ( m_objEffect1[i].TestEffect ( "particleblast" ) )
		{
			FeatureHubQuery ()->GetBgPos ( &posBg, m_nBagX, m_nBagY ) ;
			m_objEffect1[i].Show ( posBg.x, posBg.y, NULL ) ;
		}
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		if ( m_dwFly2[i] > 0 )
		{
			int nTime = ::TimeGet () - m_dwFly2[i] ;
			if ( nTime > m_nFlyDelay && nTime <= m_nFlyTime + m_nFlyDelay )
			{
				if ( !m_objEffect2[i].TestEffect ( "delaytrail" ) )
					m_objEffect2[i].Add ( "delaytrail", false, 0, 0, false ) ;
				m_pImgItem2[i]->DelImageEffect ( "", 0 ) ;
				CPoint pnt = this->ShowFly ( m_idItem2[i], m_stFly2[i], nTime - m_nFlyDelay ) ;
				FeatureHubQuery ()->GetBgPos ( &posBg, pnt.x, pnt.y ) ;
				m_objEffect2[i].Show ( posBg.x, posBg.y, NULL ) ;
			}
			else if ( nTime > m_nFlyTime + m_nFlyDelay )
			{
				m_objEffect2[i].Clear () ;
				if ( !m_objEffect2[i].TestEffect ( "particleblast" ) )
					m_objEffect2[i].Add ( "particleblast", false, 0, 0, false ) ;
				m_dwFly2[i] = 0 ;
			}
			nFly++ ;
		}
		else if ( m_objEffect2[i].TestEffect ( "particleblast" ) )
		{
			FeatureHubQuery ()->GetBgPos ( &posBg, m_nBagX, m_nBagY ) ;
			m_objEffect2[i].Show ( posBg.x, posBg.y, NULL ) ;
		}
	}
	if ( m_dwFly3 > 0 )
	{
		int nTime = ::TimeGet () - m_dwFly3 ;
		if ( nTime > m_nFlyDelay && nTime <= m_nFlyTime + m_nFlyDelay )
		{
			if ( !m_objEffect3.TestEffect ( "delaytrail" ) )
				m_objEffect3.Add ( "delaytrail", false, 0, 0, false ) ;
			m_ImgItem3.DelImageEffect ( "", 0 ) ;
			CPoint pnt = this->ShowFly ( m_idItem3, m_stFly3, nTime - m_nFlyDelay ) ;
			FeatureHubQuery ()->GetBgPos ( &posBg, pnt.x, pnt.y ) ;
			m_objEffect3.Show ( posBg.x, posBg.y, NULL ) ;
		}
		else if ( nTime > m_nFlyTime + m_nFlyDelay )
		{
			m_objEffect3.Clear () ;
			if ( !m_objEffect3.TestEffect ( "particleblast" ) )
				m_objEffect3.Add ( "particleblast", false, 0, 0, false ) ;
			m_dwFly3 = 0 ;
		}
		nFly++ ;
	}
	else if ( m_objEffect3.TestEffect ( "particleblast" ) )
	{
		FeatureHubQuery ()->GetBgPos ( &posBg, m_nBagX, m_nBagY ) ;
		m_objEffect3.Show ( posBg.x, posBg.y, NULL ) ;
	}
	if ( nFly == 0 )
		m_nMoreDelay = 0 ;
	if ( m_bShowTip )
		this->ShowTip ( m_nTipX, m_nTipY, m_nTipGroup, m_nTipIndex, m_nTipMode ) ;
	return true ;
}

LRESULT CDlgVipShop::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		this->InitGoods () ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgVipShop::PreTranslateMessage(MSG* pMsg)
{
	int i ;
	if ( pMsg->message == WM_LBUTTONUP )
	{
		for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
			if ( m_nState1[i] != VIPSHOP_STATE_SOLD && m_pImgItem1[i] != NULL && m_pImgRim1[i]->IsMouseFocus () )
				this->Buy ( 1, i ) ;
		for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
			if ( m_nState2[i] != VIPSHOP_STATE_SOLD && m_pImgItem2[i] != NULL && m_pImgRim2[i]->IsMouseFocus () )
				this->Buy ( 2, i ) ;
		if ( m_ImgRim3.IsMouseFocus () && m_nState3 != VIPSHOP_STATE_SOLD )
			this->Buy ( 3, 0 ) ;
	}
	else if ( pMsg->message == WM_MOUSEMOVE )
	{
		CRect rcItem ;
		m_nTipX = 0 ;
		m_nTipY = 0 ;
		m_nTipGroup = 0 ;
		m_nTipIndex = 0 ;
		m_nTipMode = 0 ;
		m_bShowTip = false ;
		for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
			if ( m_pImgItem1[i] != NULL && m_nState1[i] != VIPSHOP_STATE_SOLD && m_pImgItem1[i]->IsMouseFocus () )
			{
				::GetWindowRect ( m_pImgItem1[i]->m_hWnd, rcItem ) ;
				CDlgVipShop::ScreenToClient ( rcItem ) ;
				m_nTipX = m_Pnt.x + rcItem.right ;
				m_nTipY = m_Pnt.y + rcItem.top ;
				m_nTipGroup = 1 ;
				m_nTipIndex = i ;
				m_nTipMode = 0 ;
				m_bShowTip = true ;
				break ;
			}
		for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
			if ( m_pImgItem2[i] != NULL && m_nState2[i] != VIPSHOP_STATE_SOLD && m_pImgItem2[i]->IsMouseFocus () )
			{
				::GetWindowRect ( m_pImgItem2[i]->m_hWnd, rcItem ) ;
				CDlgVipShop::ScreenToClient ( rcItem ) ;
				m_nTipX = m_Pnt.x + rcItem.right ;
				m_nTipY = m_Pnt.y + rcItem.top ;
				m_nTipGroup = 2 ;
				m_nTipIndex = i ;
				m_nTipMode = 0 ;
				m_bShowTip = true ;
				break ;
			}
		if ( m_nState3 != VIPSHOP_STATE_SOLD && m_ImgItem3.IsMouseFocus () )
		{
			::GetWindowRect ( m_ImgItem3.m_hWnd, rcItem ) ;
			CDlgVipShop::ScreenToClient ( rcItem ) ;
			m_nTipX = m_Pnt.x + rcItem.right ;
			m_nTipY = m_Pnt.y + rcItem.top ;
			m_nTipGroup = 3 ;
			m_nTipIndex = i ;
			m_nTipMode = 0 ;
			m_bShowTip = true ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgVipShop::InitGoods()
{
	m_idItem3 = VIPSHOP_ITEM_EXP ;
	m_idItem1[0] = VIPSHOP_ITEM_STAR6 ;
	m_idItem1[1] = VIPSHOP_ITEM_STAR6 ;
	m_idItem1[2] = VIPSHOP_ITEM_STAR12 ;
	m_idItem1[3] = VIPSHOP_ITEM_STAR19 ;
	m_idItem2[0] = VIPSHOP_ITEM_STAR6 ;
	m_idItem2[1] = VIPSHOP_ITEM_STAR6 ;
	m_idItem2[2] = VIPSHOP_ITEM_STAR6 ;
	m_idItem2[3] = VIPSHOP_ITEM_STAR6 ;
	m_idItem2[4] = VIPSHOP_ITEM_STAR12 ;
	m_idItem2[5] = VIPSHOP_ITEM_STAR19 ;
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		m_dwFly1[i] = 0 ;
		m_pStaDesc1[i]->SetPictureID ( "" ) ;
		m_pStaSold1[i]->SetWindowText ( "" ) ;
		m_pImgItem1[i]->InsertImage ( this->GetItemAni ( m_idItem1[i] ), 0, 0, false, 0xFF ) ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		m_dwFly2[i] = 0 ;
		m_pStaDesc2[i]->SetPictureID ( "" ) ;
		m_pStaSold2[i]->SetWindowText ( "" ) ;
		m_pImgItem2[i]->InsertImage ( this->GetItemAni ( m_idItem2[i] ), 0, 0, false, 0xFF ) ;
	}
	m_StaDesc3.SetWindowText ( "" ) ;
	m_ImgItem3.InsertImage ( this->GetItemAni ( m_idItem3 ), 0, 0, false, 0xFF ) ;
	m_nMoreDelay = 0 ;
	m_setBuy.clear () ;
	this->RefreshState () ;
}

void CDlgVipShop::RefreshState()
{
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		m_nState1[i] = VIPSHOP_STATE_SOLD ;
		m_bAsked1[i] = false ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		m_nState2[i] = VIPSHOP_STATE_SOLD ;
		m_bAsked2[i] = false ;
	}
	m_nState3 = VIPSHOP_STATE_SOLD ;
	m_bAsked3 = false ;
	int nRest = 1 - FeatureHubQuery ()->GetDigit ( 0 ) ;
	if ( nRest > 0 )
		m_nState1[2] = VipShopState ( this->IsAble ( 1, 2 ) ) ;
	nRest = 1 - FeatureHubQuery ()->GetDigit ( 1 ) ;
	if ( nRest > 0 )
		m_nState1[3] = VipShopState ( this->IsAble ( 1, 3 ) ) ;
	nRest = 2 - FeatureHubQuery ()->GetDigit ( 2 ) ;
	if ( nRest > 0 && nRest <= 2 && nRest >= 1 )
	{
		for ( i = 0; i < nRest; i++ )
			m_nState1[1 - i] = VipShopState ( this->IsAble ( 1, 1 - i ) ) ;
	}
	nRest = 1 - FeatureHubQuery ()->GetDigit ( 4 ) ;
	if ( nRest > 0 )
		m_nState2[4] = VipShopState ( this->IsAble ( 2, 4 ) ) ;
	nRest = 1 - FeatureHubQuery ()->GetDigit ( 5 ) ;
	if ( nRest > 0 )
		m_nState2[5] = VipShopState ( this->IsAble ( 2, 5 ) ) ;
	nRest = 4 - FeatureHubQuery ()->GetDigit ( 6 ) ;
	if ( nRest > 0 && nRest <= 4 && nRest >= 1 )
	{
		for ( i = 0; i < nRest; i++ )
			m_nState2[3 - i] = VipShopState ( this->IsAble ( 2, 3 - i ) ) ;
	}
	nRest = 1 - FeatureHubQuery ()->GetDigit ( 7 ) ;
	if ( nRest > 0 )
		m_nState3 = VipShopState ( this->IsAble ( 3, 0 ) ) ;
	this->RefreshGoods () ;
}

void CDlgVipShop::RefreshGoods()
{
	int i ;
	int nCount = 0 ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		char szText[256] = "" ;
		if ( m_nState1[i] == VIPSHOP_STATE_SOLD )
		{
			m_pStaDesc1[i]->SetPictureID ( "" ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 127911 ) ) ;
			CMyShellApp::StringChange ( szText, 0 ) ;
			m_pStaSold1[i]->SetWindowText ( szText ) ;
			m_pImgItem1[i]->InsertImage ( "alreadysale", 0, 0, false, 0xFF ) ;
			m_pImgItem1[i]->EnableWindow ( false ) ;
		}
		else
		{
			m_pStaDesc1[i]->SetPictureID ( this->GetDescAni ( m_idItem1[i] ) ) ;
			m_pStaSold1[i]->SetWindowText ( "" ) ;
			m_pImgItem1[i]->InsertImage ( this->GetItemAni ( m_idItem1[i] ), 0, 0, false, 0xFF ) ;
			m_pImgItem1[i]->EnableWindow ( m_nState1[i] == VIPSHOP_STATE_OPEN ) ;
			nCount++ ;
		}
	}
	m_BtnBuyAll1.EnableWindow ( nCount > 0 ) ;
	nCount = 0 ;
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		char szText[256] = "" ;
		if ( m_nState2[i] == VIPSHOP_STATE_SOLD )
		{
			m_pStaDesc2[i]->SetPictureID ( "" ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 127911 ) ) ;
			CMyShellApp::StringChange ( szText, 0 ) ;
			m_pStaSold2[i]->SetWindowText ( szText ) ;
			m_pImgItem2[i]->InsertImage ( "alreadysale", 0, 0, false, 0xFF ) ;
			m_pImgItem2[i]->EnableWindow ( false ) ;
		}
		else
		{
			m_pStaDesc2[i]->SetPictureID ( this->GetDescAni ( m_idItem2[i] ) ) ;
			m_pStaSold2[i]->SetWindowText ( "" ) ;
			m_pImgItem2[i]->InsertImage ( this->GetItemAni ( m_idItem2[i] ), 0, 0, false, 0xFF ) ;
			m_pImgItem2[i]->EnableWindow ( m_nState2[i] == VIPSHOP_STATE_OPEN ) ;
			nCount++ ;
		}
	}
	m_BtnBuyAll2.EnableWindow ( nCount > 0 ) ;
	char szText[256] = "" ;
	nCount = 0 ;
	if ( m_nState3 == VIPSHOP_STATE_SOLD )
	{
		m_StaDesc3.SetPictureID ( "" ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 127911 ) ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaSold3.SetWindowText ( szText ) ;
		m_ImgItem3.InsertImage ( "alreadysale", 0, 0, false, 0xFF ) ;
		m_ImgItem3.EnableWindow ( false ) ;
	}
	else
	{
		m_StaDesc3.SetPictureID ( this->GetDescAni ( m_idItem3 ) ) ;
		m_StaSold3.SetWindowText ( "" ) ;
		m_ImgItem3.InsertImage ( this->GetItemAni ( m_idItem3 ), 0, 0, false, 0xFF ) ;
		m_ImgItem3.EnableWindow ( m_nState3 == VIPSHOP_STATE_OPEN ) ;
		nCount++ ;
	}
	m_BtnBuyAll3.EnableWindow ( nCount > 0 ) ;
}

char* CDlgVipShop::GetItemAni(OBJID idItem)
{
	static char s_szItem[256] ;
	memset ( s_szItem, 0, sizeof ( s_szItem ) ) ;
	sprintf ( s_szItem, "Item%u", idItem ) ;
	return s_szItem ;
}

char* CDlgVipShop::GetDescAni(OBJID idItem)
{
	static char s_szDesc[256] ;
	memset ( s_szDesc, 0, sizeof ( s_szDesc ) ) ;
	switch ( idItem )
	{
	case VIPSHOP_ITEM_STAR12:	strcpy ( s_szDesc, "pet12star" ) ;	break ;
	case VIPSHOP_ITEM_EXP:		strcpy ( s_szDesc, "VipShopEXP" ) ;	break ;
	case VIPSHOP_ITEM_STAR6:	strcpy ( s_szDesc, "pet6star" ) ;	break ;
	case VIPSHOP_ITEM_STAR19:	strcpy ( s_szDesc, "pet19star" ) ;	break ;
	}
	return s_szDesc ;
}

char* CDlgVipShop::GetBuyEffect(OBJID idItem)
{
	static char s_szEffect[256] ;
	memset ( s_szEffect, 0, sizeof ( s_szEffect ) ) ;
	switch ( idItem )
	{
	case VIPSHOP_ITEM_STAR12:	strcpy ( s_szEffect, "12starXO" ) ;		break ;
	case VIPSHOP_ITEM_EXP:		strcpy ( s_szEffect, "experience" ) ;	break ;
	case VIPSHOP_ITEM_STAR6:	strcpy ( s_szEffect, "6starXO" ) ;		break ;
	case VIPSHOP_ITEM_STAR19:	strcpy ( s_szEffect, "19starXO" ) ;		break ;
	}
	return s_szEffect ;
}

void CDlgVipShop::MakeFly(int nX0, int nY0, int nX1, int nY1, DWORD dwTime, VIPSHOP_FLY* pFly)
{
	VipShopSetFly ( *pFly, nX0, nY0, nX1, nY1, dwTime ) ;
}

CPoint CDlgVipShop::ShowFly(OBJID idItem, VIPSHOP_FLY stFly, DWORD dwTime)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( "ani/ItemMinIcon.Ani", this->GetItemAni ( idItem ), EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return CPoint ( 0, 0 ) ;
	CPoint pnt = VipShopFlyPoint ( stFly, dwTime, m_nBagX, m_nBagY ) ;
	pAni->Show ( 0, pnt.x, pnt.y ) ;
	return pnt ;
}

BOOL CDlgVipShop::IsAble(int nGroup, int nIndex)
{
	int nVip = g_objHero.GetData6298 ()->GetData () ;
	switch ( nGroup )
	{
	case 1:
		if ( !g_objHero.GetData11D8 () )
			return false ;
		break ;
	case 2:
		if ( nIndex == 2 || nIndex == 3 )
		{
			if ( nVip <= 3 )
				return false ;
		}
		else if ( nVip <= 0 )
			return false ;
		break ;
	case 3:
		if ( nVip <= 0 )
			return false ;
		break ;
	}
	return g_objHero.GetLev () >= this->GetNeedLev ( nGroup, nIndex ) ;
}

BOOL CDlgVipShop::CheckBuy(int nGroup, int nIndex, bool bMsg)
{
	if ( gpDlgShell == NULL )
		return false ;
	if ( bMsg && g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < 1 )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 127914 ) ;
		return false ;
	}
	char szMsg[256] = "" ;
	int nVip = g_objHero.GetData6298 ()->GetData () ;
	OBJID idItem = 0 ;
	switch ( nGroup )
	{
	case 1:	idItem = m_idItem1[nIndex] ;	break ;
	case 2:	idItem = m_idItem2[nIndex] ;	break ;
	case 3:	idItem = m_idItem3 ;			break ;
	}
	ItemTypeInfo infoType ;
	CItem::s_ItemData.GetItemTypeInfo ( idItem, infoType ) ;
	DWORD dwLev = VipShopItemLev ( idItem ) ;
	if ( g_objHero.GetLev () < dwLev )
	{
		if ( bMsg )
		{
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127924 ), dwLev, infoType.szName.GetString () ) ;
			gpDlgShell->m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0, 0 ) ;
		}
		return false ;
	}
	switch ( nGroup )
	{
	case 1:
		if ( !g_objHero.GetData11D8 () )
		{
			if ( bMsg )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127916 ), infoType.szName.GetString () ) ;
				gpDlgShell->m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0, 0 ) ;
			}
			return false ;
		}
		break ;
	case 2:
		if ( nIndex == 2 || nIndex == 3 )
		{
			if ( nVip <= 3 )
			{
				if ( bMsg )
				{
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127918 ), infoType.szName.GetString () ) ;
					gpDlgShell->m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0, 0 ) ;
				}
				return false ;
			}
		}
		else if ( nVip <= 0 )
		{
			if ( bMsg )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127917 ), infoType.szName.GetString () ) ;
				gpDlgShell->m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0, 0 ) ;
			}
			return false ;
		}
		break ;
	case 3:
		if ( nVip <= 0 )
		{
			if ( bMsg )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127917 ), infoType.szName.GetString () ) ;
				gpDlgShell->m_DlgConfirm.SetConfirmDlg ( CONFIRM_TYPE_TEXT, szMsg, 0, 0 ) ;
			}
			return false ;
		}
		break ;
	}
	if ( !g_objHero.TestEmoney ( infoType.dwData188, false ) )
	{
		if ( bMsg )
			::PostCmd ( ::CMD_NORMAL + 197, 127915 ) ;
		return false ;
	}
	return true ;
}

void CDlgVipShop::OnBtnBuyAll1()
{
	int nCount = 0 ;
	DWORD dwEmoney = 0 ;
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		if ( m_nState1[i] == VIPSHOP_STATE_OPEN && this->CheckBuy ( 1, i, false ) )
		{
			nCount++ ;
			ItemTypeInfo infoType ;
			CItem::s_ItemData.GetItemTypeInfo ( m_idItem1[i], infoType ) ;
			dwEmoney += infoType.dwData188 ;
		}
	}
	if ( nCount == 0 )
	{
		if ( !g_objHero.GetData11D8 () )
			::PostCmd ( ::CMD_NORMAL + 197, 127925 ) ;
		else if ( g_objHero.GetLev () < this->GetMinLev ( 1 ) )
			::PostCmd ( ::CMD_NORMAL + 197, 127927 ) ;
		else
			::PostCmd ( ::CMD_NORMAL + 197, 127921 ) ;
		return ;
	}
	if ( !g_objHero.TestEmoney ( dwEmoney, false ) )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 127915 ) ;
		return ;
	}
	if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < nCount )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 127914 ) ;
		return ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT1; i++ )
	{
		if ( m_nState1[i] != VIPSHOP_STATE_OPEN )
			continue ;
		int nKind = this->GetBuyKind ( 1, i ) ;
		if ( nKind == -1 || m_bAsked1[i] || !this->CheckBuy ( 1, i, false ) )
			continue ;
		ItemTypeInfo infoType ;
		CItem::s_ItemData.GetItemTypeInfo ( m_idItem1[i], infoType ) ;
		if ( this->AddBuy ( 1, i ) )
		{
			m_bAsked1[i] = true ;
			FeatureHubQuery ()->BuyVipItem ( m_idItem1[i], infoType.dwData188, nKind ) ;
		}
	}
}

void CDlgVipShop::OnBtnBuyAll2()
{
	int nCount = 0 ;
	DWORD dwEmoney = 0 ;
	int i ;
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		if ( m_nState2[i] == VIPSHOP_STATE_OPEN && this->CheckBuy ( 2, i, false ) )
		{
			nCount++ ;
			ItemTypeInfo infoType ;
			CItem::s_ItemData.GetItemTypeInfo ( m_idItem2[i], infoType ) ;
			dwEmoney += infoType.dwData188 ;
		}
	}
	if ( nCount == 0 )
	{
		if ( ( int )g_objHero.GetData6298 ()->GetData () < this->GetMinVip ( 2 ) )
			::PostCmd ( ::CMD_NORMAL + 197, 127926 ) ;
		else if ( g_objHero.GetLev () < this->GetMinLev ( 2 ) )
			::PostCmd ( ::CMD_NORMAL + 197, 127927 ) ;
		else
			::PostCmd ( ::CMD_NORMAL + 197, 127921 ) ;
		return ;
	}
	if ( !g_objHero.TestEmoney ( dwEmoney, false ) )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 127915 ) ;
		return ;
	}
	if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < nCount )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 127914 ) ;
		return ;
	}
	for ( i = 0; i < VIPSHOP_AMOUNT2; i++ )
	{
		if ( m_nState2[i] != VIPSHOP_STATE_OPEN )
			continue ;
		int nKind = this->GetBuyKind ( 2, i ) ;
		if ( nKind == -1 || m_bAsked2[i] || !this->CheckBuy ( 2, i, false ) )
			continue ;
		ItemTypeInfo infoType ;
		CItem::s_ItemData.GetItemTypeInfo ( m_idItem2[i], infoType ) ;
		if ( this->AddBuy ( 2, i ) )
		{
			m_bAsked2[i] = true ;
			FeatureHubQuery ()->BuyVipItem ( m_idItem2[i], infoType.dwData188, nKind ) ;
		}
	}
}

void CDlgVipShop::OnBtnBuyAll3()
{
	int nKind = this->GetBuyKind ( 3, 0 ) ;
	if ( nKind == -1 || m_bAsked3 )
		return ;
	if ( !this->CheckBuy ( 3, 0, false ) )
	{
		if ( ( int )g_objHero.GetData6298 ()->GetData () < this->GetMinVip ( 3 ) )
			::PostCmd ( ::CMD_NORMAL + 197, 127926 ) ;
		else if ( g_objHero.GetLev () < this->GetMinLev ( 3 ) )
			::PostCmd ( ::CMD_NORMAL + 197, 127927 ) ;
		else
			::PostCmd ( ::CMD_NORMAL + 197, 127921 ) ;
		return ;
	}
	ItemTypeInfo infoType ;
	CItem::s_ItemData.GetItemTypeInfo ( m_idItem3, infoType ) ;
	if ( !g_objHero.TestEmoney ( infoType.dwData188, false ) )
		::PostCmd ( ::CMD_NORMAL + 197, 127915 ) ;
	else if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < 1 )
		::PostCmd ( ::CMD_NORMAL + 197, 127914 ) ;
	else if ( this->AddBuy ( 3, 0 ) )
	{
		m_bAsked3 = true ;
		FeatureHubQuery ()->BuyVipItem ( m_idItem3, infoType.dwData188, nKind ) ;
	}
}

void CDlgVipShop::OnBuyOk()
{
	if ( m_setBuy.size () == 0 )
		return ;
	m_nMoreDelay += 100 ;
	int nGroup = m_setBuy[0].nGroup ;
	int nIndex = m_setBuy[0].nIndex ;
	m_setBuy.pop_front () ;
	CRect rcItem ;
	switch ( nGroup )
	{
	case 1:
		::GetWindowRect ( m_pImgItem1[nIndex]->m_hWnd, rcItem ) ;
		CDlgVipShop::ScreenToClient ( rcItem ) ;
		::OffsetRect ( rcItem, m_Pnt.x, m_Pnt.y ) ;
		this->MakeFly ( rcItem.left, rcItem.top, 800, 600, m_nFlyTime, &m_stFly1[nIndex] ) ;
		m_dwFly1[nIndex] = ::TimeGet () + m_nMoreDelay ;
		m_pImgItem1[nIndex]->AddImageEffect ( this->GetBuyEffect ( m_idItem1[nIndex] ), false, true ) ;
		break ;
	case 2:
		::GetWindowRect ( m_pImgItem2[nIndex]->m_hWnd, rcItem ) ;
		CDlgVipShop::ScreenToClient ( rcItem ) ;
		::OffsetRect ( rcItem, m_Pnt.x, m_Pnt.y ) ;
		this->MakeFly ( rcItem.left, rcItem.top, m_nBagX, m_nBagY, m_nFlyTime, &m_stFly2[nIndex] ) ;
		m_dwFly2[nIndex] = ::TimeGet () + m_nMoreDelay ;
		m_pImgItem2[nIndex]->AddImageEffect ( this->GetBuyEffect ( m_idItem2[nIndex] ), false, true ) ;
		break ;
	case 3:
		::GetWindowRect ( m_ImgItem3.m_hWnd, rcItem ) ;
		CDlgVipShop::ScreenToClient ( rcItem ) ;
		::OffsetRect ( rcItem, m_Pnt.x, m_Pnt.y ) ;
		this->MakeFly ( rcItem.left, rcItem.top, m_nBagX, m_nBagY, m_nFlyTime, &m_stFly3 ) ;
		m_dwFly3 = ::TimeGet () + m_nMoreDelay ;
		m_ImgItem3.AddImageEffect ( this->GetBuyEffect ( m_idItem3 ), false, true ) ;
		break ;
	}
	this->SetSold ( nGroup, nIndex ) ;
}

void CDlgVipShop::Buy(int nGroup, int nIndex)
{
	int nKind = this->GetBuyKind ( nGroup, nIndex ) ;
	if ( nKind == -1 || !this->CheckBuy ( nGroup, nIndex, true ) )
		return ;
	OBJID idItem = 0 ;
	switch ( nGroup )
	{
	case 1:
		if ( m_bAsked1[nIndex] )
			return ;
		idItem = m_idItem1[nIndex] ;
		break ;
	case 2:
		if ( m_bAsked2[nIndex] )
			return ;
		idItem = m_idItem2[nIndex] ;
		break ;
	case 3:
		if ( m_bAsked3 )
			return ;
		idItem = m_idItem3 ;
		break ;
	}
	ItemTypeInfo infoType ;
	CItem::s_ItemData.GetItemTypeInfo ( idItem, infoType ) ;
	if ( !g_objHero.TestEmoney ( infoType.dwData188, false ) )
		::PostCmd ( ::CMD_NORMAL + 197, 127915 ) ;
	else if ( this->AddBuy ( nGroup, nIndex ) )
	{
		switch ( nGroup )
		{
		case 1:	m_bAsked1[nIndex] = true ;	break ;
		case 2:	m_bAsked2[nIndex] = true ;	break ;
		case 3:	m_bAsked3 = true ;			break ;
		}
		FeatureHubQuery ()->BuyVipItem ( idItem, infoType.dwData188, nKind ) ;
	}
}

void CDlgVipShop::ShowTip(int nX, int nY, int nGroup, int nIndex, int nMode)
{
	int nMaxLen = 18 ;
	int nPosX = nX ;
	BOOL bEnglish = false ;
	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
		bEnglish = true ;
	OBJID idItem = 0 ;
	int nNeedVip = 0 ;
	bool bBless = false ;
	switch ( nGroup )
	{
	case 1:
		nNeedVip = 0 ;
		bBless = true ;
		idItem = m_idItem1[nIndex] ;
		break ;
	case 2:
		idItem = m_idItem2[nIndex] ;
		nNeedVip = ( nIndex == 2 || nIndex == 3 ) ? 4 : 1 ;
		bBless = false ;
		break ;
	case 3:
		idItem = m_idItem3 ;
		nNeedVip = 1 ;
		bBless = false ;
		break ;
	default:
		return ;
	}
	if ( idItem == 0 )
		return ;
	if ( bEnglish )
	{
		int nMax = 0 ;
		int nLen ;
		if ( nNeedVip == 1 )
		{
			nLen = strlen ( GameDataSetQuery()->GetStr ( 127912 ) ) ;
			if ( nLen > nMax )
				nMax = nLen ;
		}
		else if ( nNeedVip == 4 )
		{
			nLen = strlen ( GameDataSetQuery()->GetStr ( 127913 ) ) ;
			if ( nLen > nMax )
				nMax = nLen ;
		}
		if ( bBless )
		{
			nLen = strlen ( GameDataSetQuery()->GetStr ( 127928 ) ) ;
			if ( nLen > nMax )
				nMax = nLen ;
		}
		nLen = strlen ( GameDataSetQuery()->GetStr ( 127929 ) ) ;
		if ( nLen > nMax )
			nMax = nLen ;
		nLen = strlen ( GameDataSetQuery()->GetStr ( 141103 ) ) ;
		if ( nLen > nMax )
			nMax = nLen ;
		nLen = strlen ( GameDataSetQuery()->GetStr ( 10095 ) ) ;
		if ( nLen > nMax )
			nMax = nLen ;
		nMaxLen = nMax + 2 ;
	}
	ItemTypeInfo infoType ;
	CItem::s_ItemData.GetItemTypeInfo ( idItem, infoType ) ;
	if ( bEnglish )
		::ReplaceString ( infoType.szDesc, '~', ' ' ) ;
	std::string strDesc = infoType.szDesc ;
	int nLine = gpDlgShell->ShowMaskInfo ( strDesc.c_str (), nX, nY, nMaxLen, false, 0xFFFF00 ) ;
	int nWidth = VipShopTipWidth ( nMaxLen, bEnglish ) ;
	int nHeight = VipShopTipHeight ( nLine ) ;
	if ( nMode == 0 )
	{
		nPosX = nX ;
		if ( nX + nWidth > CMyBitmap::GetScreenWidth () )
			nPosX = CMyBitmap::GetScreenWidth () - nWidth ;
	}
	else if ( nMode == 1 )
	{
		nPosX = nX - nWidth ;
		if ( nPosX < 0 )
			nPosX = 0 ;
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rcSrc ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nPosX, nY, rcSrc, nWidth, nHeight, 0, 0 ) ;
		}
	}
	int nPosY = nY + 5 ;
	pAni = RoleDataQuery()->GetItemMinIcon ( idItem, EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, nPosX + 5, nPosY ) ;
	nPosX += 84 ;
	char szText[256] = "" ;
	DWORD dwColor = 0xFFFFFF ;
	if ( nNeedVip > 0 )
	{
		int nVip = g_objHero.GetData6298 ()->GetData () ;
		if ( nNeedVip == 1 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127912 ) ) ;
			dwColor = nVip >= 1 ? 0xFF00 : 0xFF0000 ;
		}
		else if ( nNeedVip == 4 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127913 ) ) ;
			dwColor = nVip >= 4 ? 0xFF00 : 0xFF0000 ;
		}
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, 0, 0, 0 ) ;
		nPosY += 17 ;
	}
	if ( bBless )
	{
		dwColor = g_objHero.GetData11D8 () ? 0xFF00 : 0xFF0000 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127928 ) ) ;
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, 0, 0, 0 ) ;
		nPosY += 17 ;
	}
	DWORD dwNeedLev = this->GetNeedLev ( nGroup, nIndex ) ;
	dwColor = g_objHero.GetLev () >= dwNeedLev ? 0xFF00 : 0xFF0000 ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127929 ), dwNeedLev ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, 0, 0, 0 ) ;
	nPosY += 17 ;
	CMyBitmap::ShowString ( nPosX, nPosY, 0xFFFFFF, infoType.szName.GetString (), 0, 0, 0 ) ;
	nPosY += 17 ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 141103 ), infoType.dwData188 ) ;
	if ( g_objHero.TestEmoney ( infoType.dwData188, false ) )
		CMyBitmap::ShowString ( nPosX, nPosY, 0xFFFFFF, szText, 0, 0, 0 ) ;
	else
		CMyBitmap::ShowString ( nPosX, nPosY, 0xFF0000, szText, 0, 0, 0 ) ;
	nPosY += 17 ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 10095 ) ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, 0xFFFF00, szText, 0, 0, 0 ) ;
	nPosY += 17 ;
	gpDlgShell->ShowMaskInfo ( strDesc.c_str (), nPosX, nPosY, nMaxLen, true, 0xFFFF00 ) ;
}

void CDlgVipShop::SetBagPos(BOOL bBagShow)
{
	int nRead ;
	if ( bBagShow )
		nRead = sscanf ( GameDataSetQuery()->GetStr ( 127922 ), "%d %d", &m_nBagX, &m_nBagY ) ;
	else
		nRead = sscanf ( GameDataSetQuery()->GetStr ( 127923 ), "%d %d", &m_nBagX, &m_nBagY ) ;
	if ( nRead != 2 )
	{
		m_nBagX = 800 ;
		m_nBagY = 600 ;
	}
}

DWORD CDlgVipShop::GetNeedLev(int nGroup, int nIndex)
{
	switch ( nGroup )
	{
	case 1:	return VipShopNeedLev ( nGroup, m_idItem1[nIndex] ) ;
	case 2:	return VipShopNeedLev ( nGroup, m_idItem2[nIndex] ) ;
	case 3:	return VipShopNeedLev ( nGroup, m_idItem3 ) ;
	}
	return 0 ;
}

DWORD CDlgVipShop::GetMinLev(int nGroup)
{
	return VipShopMinLev ( nGroup, m_nState1, m_nState2 ) ;
}

int CDlgVipShop::GetMinVip(int nGroup)
{
	return VipShopMinVip ( nGroup, m_nState2 ) ;
}

void CDlgVipShop::SetSold(int nGroup, int nIndex)
{
	switch ( nGroup )
	{
	case 1:	m_nState1[nIndex] = VIPSHOP_STATE_SOLD ;	break ;
	case 2:	m_nState2[nIndex] = VIPSHOP_STATE_SOLD ;	break ;
	case 3:	m_nState3 = VIPSHOP_STATE_SOLD ;			break ;
	}
	this->RefreshGoods () ;
}

bool CDlgVipShop::AddBuy(int nGroup, int nIndex)
{
	int nSize = m_setBuy.size () ;
	for ( int i = 0; i < nSize; i++ )
	{
		VIPSHOP_BUY stBuy = m_setBuy[i] ;
		if ( stBuy.nGroup == nGroup && stBuy.nIndex == nIndex )
			return false ;
	}
	VIPSHOP_BUY stBuy ;
	stBuy.nGroup = nGroup ;
	stBuy.nIndex = nIndex ;
	m_setBuy.push_back ( stBuy ) ;
	return true ;
}

void CDlgVipShop::OnBuyFail()
{
	const VIPSHOP_BUY* pBuy = m_setBuy.size () ? &m_setBuy[0] : NULL ;
	int nGroup = pBuy->nGroup ;
	int nIndex = pBuy->nIndex ;
	switch ( nGroup )
	{
	case 1:	m_bAsked1[nIndex] = false ;	break ;
	case 2:	m_bAsked2[nIndex] = false ;	break ;
	case 3:	m_bAsked3 = false ;			break ;
	}
	m_setBuy.pop_front () ;
}

int CDlgVipShop::GetBuyKind(int nGroup, int nIndex)
{
	return VipShopBuyKind ( nGroup, nIndex ) ;
}

void CDlgVipShop::OnTimer(UINT_PTR nIDEvent)
{
	CMyDialog::OnTimer(nIDEvent);
}

void CDlgVipShop::OnBtnClose()
{
	EnableWindow ( false ) ;
}
