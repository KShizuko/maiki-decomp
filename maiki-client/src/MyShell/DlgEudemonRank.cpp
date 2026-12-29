#include "stdafx.h"
#include "myshell.h"
#include "DlgEudemonRank.h"

#include <mbstring.h>
#include "Hero.h"
#include "RecordMap.h"
#include "MyShellDlg.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

extern CMyShellDlg* gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	EUDRANK_COLUMNS			= 5 ;
const int	EUDRANK_ROWS			= 11 ;
const int	EUDRANK_COL_OWNER		= 2 ;
const DWORD	EUDRANK_COLOR_NORMAL	= 0xC69608 ;
const DWORD	EUDRANK_COLOR_SELF		= 0xFB4202 ;
const DWORD	EUDRANK_COLOR_DOWN		= 0x51FF26 ;

CDlgEudemonRank::CDlgEudemonRank(CWnd* pParent )
	: CMyDialog(CDlgEudemonRank::IDD, pParent)
{
	m_dwRefreshInterval = 0 ;
	m_dwRefreshTime = 0 ;
	m_nPage = 0 ;
	m_nRank = 0 ;
	m_nPageAmount = 0 ;
	m_idEudemon = 0 ;
	m_nType = 0 ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
	m_pStaCell[0][0] = &m_StaRank0 ;
	m_pStaCell[0][1] = &m_StaRank1 ;
	m_pStaCell[0][2] = &m_StaRank2 ;
	m_pStaCell[0][3] = &m_StaRank3 ;
	m_pStaCell[0][4] = &m_StaRank4 ;
	m_pStaCell[0][5] = &m_StaRank5 ;
	m_pStaCell[0][6] = &m_StaRank6 ;
	m_pStaCell[0][7] = &m_StaRank7 ;
	m_pStaCell[0][8] = &m_StaRank8 ;
	m_pStaCell[0][9] = &m_StaRank9 ;
	m_pStaCell[0][10] = &m_StaRank10 ;
	m_pStaCell[1][0] = &m_StaEudemon0 ;
	m_pStaCell[1][1] = &m_StaEudemon1 ;
	m_pStaCell[1][2] = &m_StaEudemon2 ;
	m_pStaCell[1][3] = &m_StaEudemon3 ;
	m_pStaCell[1][4] = &m_StaEudemon4 ;
	m_pStaCell[1][5] = &m_StaEudemon5 ;
	m_pStaCell[1][6] = &m_StaEudemon6 ;
	m_pStaCell[1][7] = &m_StaEudemon7 ;
	m_pStaCell[1][8] = &m_StaEudemon8 ;
	m_pStaCell[1][9] = &m_StaEudemon9 ;
	m_pStaCell[1][10] = &m_StaEudemon10 ;
	m_pStaCell[2][0] = &m_StaOwner0 ;
	m_pStaCell[2][1] = &m_StaOwner1 ;
	m_pStaCell[2][2] = &m_StaOwner2 ;
	m_pStaCell[2][3] = &m_StaOwner3 ;
	m_pStaCell[2][4] = &m_StaOwner4 ;
	m_pStaCell[2][5] = &m_StaOwner5 ;
	m_pStaCell[2][6] = &m_StaOwner6 ;
	m_pStaCell[2][7] = &m_StaOwner7 ;
	m_pStaCell[2][8] = &m_StaOwner8 ;
	m_pStaCell[2][9] = &m_StaOwner9 ;
	m_pStaCell[2][10] = &m_StaOwner10 ;
	m_pStaCell[3][0] = &m_StaStar0 ;
	m_pStaCell[3][1] = &m_StaStar1 ;
	m_pStaCell[3][2] = &m_StaStar2 ;
	m_pStaCell[3][3] = &m_StaStar3 ;
	m_pStaCell[3][4] = &m_StaStar4 ;
	m_pStaCell[3][5] = &m_StaStar5 ;
	m_pStaCell[3][6] = &m_StaStar6 ;
	m_pStaCell[3][7] = &m_StaStar7 ;
	m_pStaCell[3][8] = &m_StaStar8 ;
	m_pStaCell[3][9] = &m_StaStar9 ;
	m_pStaCell[3][10] = &m_StaStar10 ;
	m_pStaCell[4][0] = &m_StaAttr0 ;
	m_pStaCell[4][1] = &m_StaAttr1 ;
	m_pStaCell[4][2] = &m_StaAttr2 ;
	m_pStaCell[4][3] = &m_StaAttr3 ;
	m_pStaCell[4][4] = &m_StaAttr4 ;
	m_pStaCell[4][5] = &m_StaAttr5 ;
	m_pStaCell[4][6] = &m_StaAttr6 ;
	m_pStaCell[4][7] = &m_StaAttr7 ;
	m_pStaCell[4][8] = &m_StaAttr8 ;
	m_pStaCell[4][9] = &m_StaAttr9 ;
	m_pStaCell[4][10] = &m_StaAttr10 ;
}


void CDlgEudemonRank::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3134, m_BtnSecret);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2475, m_StaStar9);
	DDX_Control(pDX, 2474, m_StaStar8);
	DDX_Control(pDX, 2473, m_StaStar7);
	DDX_Control(pDX, 2472, m_StaStar6);
	DDX_Control(pDX, 2471, m_StaStar5);
	DDX_Control(pDX, 2470, m_StaStar4);
	DDX_Control(pDX, 2469, m_StaStar3);
	DDX_Control(pDX, 2468, m_StaStar2);
	DDX_Control(pDX, 2476, m_StaStar10);
	DDX_Control(pDX, 2467, m_StaStar1);
	DDX_Control(pDX, 2441, m_StaStarHead);
	DDX_Control(pDX, 1468, m_StaRank9);
	DDX_Control(pDX, 1467, m_StaRank8);
	DDX_Control(pDX, 1466, m_StaRank7);
	DDX_Control(pDX, 1465, m_StaRank6);
	DDX_Control(pDX, 1464, m_StaRank5);
	DDX_Control(pDX, 1463, m_StaRank4);
	DDX_Control(pDX, 1462, m_StaRank3);
	DDX_Control(pDX, 1461, m_StaRank2);
	DDX_Control(pDX, 2370, m_StaRank10);
	DDX_Control(pDX, 2361, m_StaRank1);
	DDX_Control(pDX, 2337, m_StaRankHead);
	DDX_Control(pDX, 2464, m_StaOwner9);
	DDX_Control(pDX, 2463, m_StaOwner8);
	DDX_Control(pDX, 2462, m_StaOwner7);
	DDX_Control(pDX, 2461, m_StaOwner6);
	DDX_Control(pDX, 2460, m_StaOwner5);
	DDX_Control(pDX, 2459, m_StaOwner4);
	DDX_Control(pDX, 2458, m_StaOwner3);
	DDX_Control(pDX, 2457, m_StaOwner2);
	DDX_Control(pDX, 2465, m_StaOwner10);
	DDX_Control(pDX, 2456, m_StaOwner1);
	DDX_Control(pDX, 2440, m_StaOwnerHead);
	DDX_Control(pDX, 2466, m_StaStar0);
	DDX_Control(pDX, 2360, m_StaRank0);
	DDX_Control(pDX, 2455, m_StaOwner0);
	DDX_Control(pDX, 2443, m_StaEudemon0);
	DDX_Control(pDX, 2446, m_StaAttr0);
	DDX_Control(pDX, 2453, m_StaEudemon9);
	DDX_Control(pDX, 2452, m_StaEudemon8);
	DDX_Control(pDX, 2451, m_StaEudemon7);
	DDX_Control(pDX, 2450, m_StaEudemon6);
	DDX_Control(pDX, 2449, m_StaEudemon5);
	DDX_Control(pDX, 2448, m_StaEudemon4);
	DDX_Control(pDX, 2447, m_StaEudemon3);
	DDX_Control(pDX, 2445, m_StaEudemon2);
	DDX_Control(pDX, 2454, m_StaEudemon10);
	DDX_Control(pDX, 2444, m_StaEudemon1);
	DDX_Control(pDX, 2439, m_StaEudemonHead);
	DDX_Control(pDX, 2485, m_StaAttr9);
	DDX_Control(pDX, 2484, m_StaAttr8);
	DDX_Control(pDX, 2483, m_StaAttr7);
	DDX_Control(pDX, 2482, m_StaAttr6);
	DDX_Control(pDX, 2481, m_StaAttr5);
	DDX_Control(pDX, 2480, m_StaAttr4);
	DDX_Control(pDX, 2478, m_StaAttr2);
	DDX_Control(pDX, 2479, m_StaAttr3);
	DDX_Control(pDX, 2486, m_StaAttr10);
	DDX_Control(pDX, 2477, m_StaAttr1);
	DDX_Control(pDX, 2442, m_StaAttrHead);
	DDX_Control(pDX, 2487, m_BtnPageL);
	DDX_Control(pDX, 2488, m_BtnPageR);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEudemonRank, CMyDialog)
	ON_BN_CLICKED(2488, OnBtnPageR)
	ON_BN_CLICKED(2487, OnBtnPageL)
	ON_BN_CLICKED(2234, OnBtnClose)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(3134, OnBtnSecret)
END_MESSAGE_MAP()

LRESULT CDlgEudemonRank::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
	{
		this->Reset () ;
		::PostMessage ( CDlgEudemonRank::GetParent ()->m_hWnd, WM_MY_MESSAGE, 225, wParam ) ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgEudemonRank::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL", 0, 0, "NULL", 0 ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR", 0, 0, "NULL", 0 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_StaRankHead.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRankHead.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRankHead.SetWindowText ( GameDataSetQuery()->GetStr ( 160218 ) ) ;
	m_StaEudemonHead.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEudemonHead.SetWindowText ( GameDataSetQuery()->GetStr ( 160219 ) ) ;
	m_StaEudemonHead.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwnerHead.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaOwnerHead.SetWindowText ( GameDataSetQuery()->GetStr ( 160220 ) ) ;
	m_StaOwnerHead.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStarHead.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStarHead.SetWindowText ( GameDataSetQuery()->GetStr ( 160221 ) ) ;
	m_StaStarHead.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttrHead.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAttrHead.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank0.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank0.SetFontColor ( EUDRANK_COLOR_SELF ) ;
	m_StaEudemon0.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon0.SetFontColor ( EUDRANK_COLOR_SELF ) ;
	m_StaOwner0.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner0.SetFontColor ( EUDRANK_COLOR_SELF ) ;
	m_StaStar0.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar0.SetFontColor ( EUDRANK_COLOR_SELF ) ;
	m_StaAttr0.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr0.SetFontColor ( EUDRANK_COLOR_SELF ) ;
	m_StaRank1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank1.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank2.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank3.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank4.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank5.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank6.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank6.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank7.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank7.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank8.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank8.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank9.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank9.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaRank10.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaRank10.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon1.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon2.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon3.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon4.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon5.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon6.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon6.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon7.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon7.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon8.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon8.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon9.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon9.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaEudemon10.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;	m_StaEudemon10.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner1.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner2.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner3.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner4.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner5.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner6.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner6.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner7.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner7.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner8.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner8.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner9.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner9.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaOwner10.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaOwner10.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar1.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar2.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar3.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar4.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaStar5.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaStar6.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;		m_StaStar6.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStar7.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;		m_StaStar7.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStar8.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;		m_StaStar8.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStar9.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;		m_StaStar9.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStar10.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;		m_StaStar10.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAttr1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr1.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr2.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr3.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr4.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr5.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr6.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr6.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr7.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr7.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr8.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr8.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr9.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr9.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_StaAttr10.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;		m_StaAttr10.SetFontColor ( EUDRANK_COLOR_NORMAL ) ;
	m_dwRefreshInterval = strtol ( GameDataSetQuery()->GetStr ( 160223 ), NULL, 10 ) ;
	m_BtnSecret.Init ( rect.left, rect.top, "Tutorial", 0, 0, "NULL", 0 ) ;
	m_strBg = "eud_query" ;
	return TRUE;
}

BOOL CDlgEudemonRank::Show()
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
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageL.IsWindowEnabled () )
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageR.IsWindowEnabled () )
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRankHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaEudemonHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaOwnerHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaStarHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAttrHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	int nOwnerRow = -1 ;
	int i ;
	for ( i = 0; i < EUDRANK_ROWS; i++ )
	{
		RECT rc ;
		::GetWindowRect ( m_pStaCell[EUDRANK_COL_OWNER][i]->m_hWnd, &rc ) ;
		if ( ::PtInRect ( &rc, pt ) )
		{
			CString str ;
			m_pStaCell[EUDRANK_COL_OWNER][i]->GetWindowText ( str ) ;
			if ( m_pStaCell[EUDRANK_COL_OWNER][i]->GetWindowTextLength () )
			{
				if ( _mbscmp ( ( const unsigned char* )( LPCSTR )str, ( const unsigned char* )g_objHero.GetName () ) != 0 )
					nOwnerRow = i ;
			}
			break ;
		}
	}
	for ( i = 0; i < EUDRANK_ROWS; i++ )
	{
		m_pStaCell[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaCell[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaCell[2][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaCell[3][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaCell[4][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( nOwnerRow != -1 )
	{
		RECT rc ;
		::GetWindowRect ( m_pStaCell[EUDRANK_COL_OWNER][nOwnerRow]->m_hWnd, &rc ) ;
		POINT ptCell = { rc.left, rc.top } ;
		::ScreenToClient ( CDlgEudemonRank::GetParent ()->GetSafeHwnd (), &ptCell ) ;
		CMyBitmap::ShowLine ( ptCell.x, ptCell.y + 12, m_pStaCell[EUDRANK_COL_OWNER][nOwnerRow]->GetWindowTextLength () * 12 / 2 + ptCell.x - 2, ptCell.y + 12, 0xFFFFFB00 ) ;
		CMyBitmap::ShowLine ( ptCell.x, ptCell.y + 13, m_pStaCell[EUDRANK_COL_OWNER][nOwnerRow]->GetWindowTextLength () * 12 / 2 + ptCell.x - 2, ptCell.y + 13, 0xFFFFFB00 ) ;
	}
	m_BtnSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgEudemonRank::ClearCells()
{
	m_StaAttrHead.SetWindowText ( "" ) ;
	for ( int i = 0; i < EUDRANK_ROWS; i++ )
	{
		m_pStaCell[0][i]->SetWindowText ( "" ) ;
		m_pStaCell[1][i]->SetWindowText ( "" ) ;
		m_pStaCell[2][i]->SetWindowText ( "" ) ;
		m_pStaCell[3][i]->SetWindowText ( "" ) ;
		m_pStaCell[4][i]->SetWindowText ( "" ) ;
	}
	m_BtnPageL.EnableWindow ( TRUE ) ;
	m_BtnPageR.EnableWindow ( TRUE ) ;
}

void CDlgEudemonRank::Refresh()
{
	this->ClearCells () ;
	m_dwRefreshTime = ::TimeGet () ;
	char szText[256] = "" ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	sprintf ( szText, pDataSet->GetStr ( 160217 ), m_szName ) ;
	m_StaTitle.SetWindowText ( szText ) ;
	m_StaAttrHead.SetWindowText ( m_strAttr.c_str () ) ;
	IRecordMap* pRecordMap = g_objHero.QueryRecordMap () ;
	if ( !pRecordMap )
		return ;
	int nAmount = pRecordMap->GetRecordAmount ( m_nPage + 1 ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		if ( i < 0 || i >= EUDRANK_ROWS )
			return ;
		RecordMapInfo* pInfo = pRecordMap->GetRecord ( m_nPage + 1, i ) ;
		if ( !pInfo )
			continue ;
		DWORD dwColor = EUDRANK_COLOR_NORMAL ;
		if ( m_nRank == ( int )pInfo->dwData0 )
			dwColor = EUDRANK_COLOR_SELF ;
		else if ( ( int )pInfo->dwData0 < 0 )
			dwColor = EUDRANK_COLOR_DOWN ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		_itoa ( abs ( ( int )pInfo->dwData0 ), szText, 10 ) ;
		m_pStaCell[0][i]->SetWindowText ( szText ) ;
		m_pStaCell[0][i]->SetFontColor ( dwColor ) ;
		m_pStaCell[1][i]->SetWindowText ( pInfo->strName4.c_str () ) ;
		m_pStaCell[1][i]->SetFontColor ( dwColor ) ;
		m_pStaCell[2][i]->SetWindowText ( pInfo->strName14.c_str () ) ;
		m_pStaCell[2][i]->SetFontColor ( dwColor ) ;
		if ( pInfo->dwData24 == -1 )
		{
			memset ( szText, 0, sizeof ( szText ) ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160224 ) ) ;
		}
		else
		{
			memset ( szText, 0, sizeof ( szText ) ) ;
			_itoa ( ( int )pInfo->dwData24, szText, 10 ) ;
		}
		m_pStaCell[3][i]->SetWindowText ( szText ) ;
		m_pStaCell[3][i]->SetFontColor ( dwColor ) ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		if ( m_nType == 16 )
			sprintf ( szText, "%0.2f", ( double )( int )pInfo->dwData28 * ( double )0.01f ) ;
		else if ( m_nType == 10 || m_nType == 11 || m_nType == 14 || m_nType == 12 || m_nType == 13 || m_nType == 15 )
			sprintf ( szText, "%0.3f", ( double )( int )pInfo->dwData28 * ( double )0.001f ) ;
		else
			sprintf ( szText, "%d", pInfo->dwData28 ) ;
		m_pStaCell[4][i]->SetWindowText ( szText ) ;
		m_pStaCell[4][i]->SetFontColor ( dwColor ) ;
	}
}

void CDlgEudemonRank::SetRankInfo(int nRank, int nType, const char* pszName, const char* pszAttr)
{
	m_nRank = nRank ;
	m_nType = nType ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
	if ( pszName )
		strncpy ( m_szName, pszName, 127 ) ;
	if ( strlen ( pszAttr ) != 0 )
		m_strAttr = pszAttr ;
	else
		m_strAttr = pszName ;
	if ( nRank > 100 )
		m_nPage = 9 ;
	else
		m_nPage = nRank / 10 + ( nRank % 10 != 0 ) - 1 ;
}

void CDlgEudemonRank::OnBtnPageR()
{
	int nPage = m_nPage ;
	if ( m_nPage == 0 )
		m_nPage = m_nPageAmount - 1 ;
	else
		m_nPage = nPage - 1 ;
	IRecordMap* pRecordMap = g_objHero.QueryRecordMap () ;
	if ( !pRecordMap )
		return ;
	if ( !pRecordMap->HasRecordSet ( m_nPage + 1 ) && ::TimeGet () - m_dwRefreshTime < m_dwRefreshInterval )
	{
		m_nPage = nPage ;
		return ;
	}
	if ( !pRecordMap->HasRecordSet ( m_nPage + 1 ) )
	{
		if ( m_idEudemon > 0 )
			g_objHero.SendAction266B ( m_idEudemon, ( USHORT )m_nType, m_nPage + 1 ) ;
		return ;
	}
	this->Refresh () ;
}

void CDlgEudemonRank::OnBtnPageL()
{
	int nPage = m_nPage ;
	m_nPage = ( nPage + 1 != m_nPageAmount ) ? nPage + 1 : 0 ;
	IRecordMap* pRecordMap = g_objHero.QueryRecordMap () ;
	if ( !pRecordMap )
		return ;
	if ( !pRecordMap->HasRecordSet ( m_nPage + 1 ) && ::TimeGet () - m_dwRefreshTime < m_dwRefreshInterval )
	{
		m_nPage = nPage ;
		return ;
	}
	if ( !pRecordMap->HasRecordSet ( m_nPage + 1 ) )
	{
		if ( m_idEudemon > 0 )
			g_objHero.SendAction266B ( m_idEudemon, ( USHORT )m_nType, m_nPage + 1 ) ;
		return ;
	}
	this->Refresh () ;
}

void CDlgEudemonRank::Reset()
{
	m_nPage = 0 ;
	m_nPageAmount = 0 ;
	g_objHero.QueryRecordMap ()->Clear () ;
}

BOOL CDlgEudemonRank::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < EUDRANK_ROWS; i++ )
		{
			RECT rc ;
			::GetWindowRect ( m_pStaCell[EUDRANK_COL_OWNER][i]->m_hWnd, &rc ) ;
			if ( ::PtInRect ( &rc, pt ) )
			{
				if ( m_pStaCell[EUDRANK_COL_OWNER][i]->GetWindowTextLength () )
				{
					CString str ;
					m_pStaCell[EUDRANK_COL_OWNER][i]->GetWindowText ( str ) ;
					gpDlgShell->m_DlgMain.m_DlgTalk.SetTalkName ( str.GetBuffer ( 0 ), S_CLICK ) ;
				}
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudemonRank::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEudemonRank::OnBtnHelp()
{
}

void CDlgEudemonRank::OnBtnSecret()
{
	::PostMessage ( CDlgEudemonRank::GetParent ()->m_hWnd, WM_MY_MESSAGE, 652, 0x10001 ) ;
}
