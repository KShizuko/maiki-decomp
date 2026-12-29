#include "stdafx.h"
#include "myshell.h"
#include "DlgItemLockTip.h"

#include "Hero.h"
#include "Item.h"
#include "Friend.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	ITEMLOCKTIP_ITEM	= 1 ;
const DWORD	ITEMLOCKTIP_UNLOCK	= 2 ;
const DWORD	ITEMLOCKTIP_PARTNER	= 4 ;

static void GetCtrlRect ( CWnd* pDlg, CWnd* pCtrl, CRect& rect )
{
	::GetWindowRect ( pCtrl->m_hWnd, rect ) ;
	pDlg->ScreenToClient ( rect ) ;
}

CDlgItemLockTip::CDlgItemLockTip(CWnd* pParent )
	: CMyDialog(CDlgItemLockTip::IDD, pParent)
{
	m_nUnlockPage	= 0 ;
	m_nPartnerPage	= 0 ;
	m_nItemPage		= 0 ;
	m_idUnlockItem	= 0 ;
	m_idBinder		= 0 ;
	m_idPartner		= 0 ;
	m_nHeight		= 545 ;
	m_nLeftUpX		= 0 ;
	m_nLeftUpY		= 0 ;
	m_nRightOffset	= 0 ;
	m_nFocusUnlock	= -1 ;
	m_nColItem[0]	= 0 ;
	m_nColItem[1]	= 0 ;
	m_nColUnlock[0]	= 0 ;
	m_nColUnlock[1]	= 0 ;
	m_nColUnlock[2]	= 0 ;
	m_nColPartner[0]	= 0 ;
	m_nColPartner[1]	= 0 ;
	m_nColPartner[2]	= 0 ;
	m_strPartnerName = "" ;
	m_pImgUnlock[0] = &m_ImgUnlock1 ;	m_pImgUnlock[1] = &m_ImgUnlock2 ;	m_pImgUnlock[2] = &m_ImgUnlock3 ;	m_pImgUnlock[3] = &m_ImgUnlock4 ;	m_pImgUnlock[4] = &m_ImgUnlock5 ;
	m_pImgUnlock[5] = &m_ImgUnlock6 ;	m_pImgUnlock[6] = &m_ImgUnlock7 ;	m_pImgUnlock[7] = &m_ImgUnlock8 ;	m_pImgUnlock[8] = &m_ImgUnlock9 ;	m_pImgUnlock[9] = &m_ImgUnlock10 ;
	m_pImgUnlockTick[0] = &m_ImgUnlockTick1 ;	m_pImgUnlockTick[1] = &m_ImgUnlockTick2 ;	m_pImgUnlockTick[2] = &m_ImgUnlockTick3 ;	m_pImgUnlockTick[3] = &m_ImgUnlockTick4 ;	m_pImgUnlockTick[4] = &m_ImgUnlockTick5 ;
	m_pImgUnlockTick[5] = &m_ImgUnlockTick6 ;	m_pImgUnlockTick[6] = &m_ImgUnlockTick7 ;	m_pImgUnlockTick[7] = &m_ImgUnlockTick8 ;	m_pImgUnlockTick[8] = &m_ImgUnlockTick9 ;	m_pImgUnlockTick[9] = &m_ImgUnlockTick10 ;
	m_pStaUnlockName[0] = &m_StaUnlockName1 ;	m_pStaUnlockName[1] = &m_StaUnlockName2 ;	m_pStaUnlockName[2] = &m_StaUnlockName3 ;	m_pStaUnlockName[3] = &m_StaUnlockName4 ;	m_pStaUnlockName[4] = &m_StaUnlockName5 ;
	m_pStaUnlockName[5] = &m_StaUnlockName6 ;	m_pStaUnlockName[6] = &m_StaUnlockName7 ;	m_pStaUnlockName[7] = &m_StaUnlockName8 ;	m_pStaUnlockName[8] = &m_StaUnlockName9 ;	m_pStaUnlockName[9] = &m_StaUnlockName10 ;
	m_pBtnUnlockRepeal[0] = &m_BtnUnlockRepeal1 ;	m_pBtnUnlockRepeal[1] = &m_BtnUnlockRepeal2 ;	m_pBtnUnlockRepeal[2] = &m_BtnUnlockRepeal3 ;	m_pBtnUnlockRepeal[3] = &m_BtnUnlockRepeal4 ;	m_pBtnUnlockRepeal[4] = &m_BtnUnlockRepeal5 ;
	m_pBtnUnlockRepeal[5] = &m_BtnUnlockRepeal6 ;	m_pBtnUnlockRepeal[6] = &m_BtnUnlockRepeal7 ;	m_pBtnUnlockRepeal[7] = &m_BtnUnlockRepeal8 ;	m_pBtnUnlockRepeal[8] = &m_BtnUnlockRepeal9 ;	m_pBtnUnlockRepeal[9] = &m_BtnUnlockRepeal10 ;
	m_pImgPartner[0] = &m_ImgPartner1 ;	m_pImgPartner[1] = &m_ImgPartner2 ;	m_pImgPartner[2] = &m_ImgPartner3 ;	m_pImgPartner[3] = &m_ImgPartner4 ;	m_pImgPartner[4] = &m_ImgPartner5 ;
	m_pImgPartner[5] = &m_ImgPartner6 ;	m_pImgPartner[6] = &m_ImgPartner7 ;	m_pImgPartner[7] = &m_ImgPartner8 ;	m_pImgPartner[8] = &m_ImgPartner9 ;	m_pImgPartner[9] = &m_ImgPartner10 ;
	m_pImgPartnerTick[0] = &m_ImgPartnerTick1 ;	m_pImgPartnerTick[1] = &m_ImgPartnerTick2 ;	m_pImgPartnerTick[2] = &m_ImgPartnerTick3 ;	m_pImgPartnerTick[3] = &m_ImgPartnerTick4 ;	m_pImgPartnerTick[4] = &m_ImgPartnerTick5 ;
	m_pImgPartnerTick[5] = &m_ImgPartnerTick6 ;	m_pImgPartnerTick[6] = &m_ImgPartnerTick7 ;	m_pImgPartnerTick[7] = &m_ImgPartnerTick8 ;	m_pImgPartnerTick[8] = &m_ImgPartnerTick9 ;	m_pImgPartnerTick[9] = &m_ImgPartnerTick10 ;
	m_pStaPartnerName[0] = &m_StaPartnerName1 ;	m_pStaPartnerName[1] = &m_StaPartnerName2 ;	m_pStaPartnerName[2] = &m_StaPartnerName3 ;	m_pStaPartnerName[3] = &m_StaPartnerName4 ;	m_pStaPartnerName[4] = &m_StaPartnerName5 ;
	m_pStaPartnerName[5] = &m_StaPartnerName6 ;	m_pStaPartnerName[6] = &m_StaPartnerName7 ;	m_pStaPartnerName[7] = &m_StaPartnerName8 ;	m_pStaPartnerName[8] = &m_StaPartnerName9 ;	m_pStaPartnerName[9] = &m_StaPartnerName10 ;
	m_pBtnPartnerRepeal[0] = &m_BtnPartnerRepeal1 ;	m_pBtnPartnerRepeal[1] = &m_BtnPartnerRepeal2 ;	m_pBtnPartnerRepeal[2] = &m_BtnPartnerRepeal3 ;	m_pBtnPartnerRepeal[3] = &m_BtnPartnerRepeal4 ;	m_pBtnPartnerRepeal[4] = &m_BtnPartnerRepeal5 ;
	m_pBtnPartnerRepeal[5] = &m_BtnPartnerRepeal6 ;	m_pBtnPartnerRepeal[6] = &m_BtnPartnerRepeal7 ;	m_pBtnPartnerRepeal[7] = &m_BtnPartnerRepeal8 ;	m_pBtnPartnerRepeal[8] = &m_BtnPartnerRepeal9 ;	m_pBtnPartnerRepeal[9] = &m_BtnPartnerRepeal10 ;
	m_pStaPartnerOffline[0] = &m_StaPartnerOffline1 ;	m_pStaPartnerOffline[1] = &m_StaPartnerOffline2 ;	m_pStaPartnerOffline[2] = &m_StaPartnerOffline3 ;	m_pStaPartnerOffline[3] = &m_StaPartnerOffline4 ;	m_pStaPartnerOffline[4] = &m_StaPartnerOffline5 ;
	m_pStaPartnerOffline[5] = &m_StaPartnerOffline6 ;	m_pStaPartnerOffline[6] = &m_StaPartnerOffline7 ;	m_pStaPartnerOffline[7] = &m_StaPartnerOffline8 ;	m_pStaPartnerOffline[8] = &m_StaPartnerOffline9 ;	m_pStaPartnerOffline[9] = &m_StaPartnerOffline10 ;
	m_pImgItem[0] = &m_ImgItem1 ;	m_pImgItem[1] = &m_ImgItem2 ;	m_pImgItem[2] = &m_ImgItem3 ;	m_pImgItem[3] = &m_ImgItem4 ;	m_pImgItem[4] = &m_ImgItem5 ;
	m_pImgItem[5] = &m_ImgItem6 ;	m_pImgItem[6] = &m_ImgItem7 ;	m_pImgItem[7] = &m_ImgItem8 ;	m_pImgItem[8] = &m_ImgItem9 ;	m_pImgItem[9] = &m_ImgItem10 ;
	m_pStaItemName[0] = &m_StaItemName1 ;	m_pStaItemName[1] = &m_StaItemName2 ;	m_pStaItemName[2] = &m_StaItemName3 ;	m_pStaItemName[3] = &m_StaItemName4 ;	m_pStaItemName[4] = &m_StaItemName5 ;
	m_pStaItemName[5] = &m_StaItemName6 ;	m_pStaItemName[6] = &m_StaItemName7 ;	m_pStaItemName[7] = &m_StaItemName8 ;	m_pStaItemName[8] = &m_StaItemName9 ;	m_pStaItemName[9] = &m_StaItemName10 ;
	m_pBtnLock[0] = &m_BtnLock1 ;	m_pBtnLock[1] = &m_BtnLock2 ;	m_pBtnLock[2] = &m_BtnLock3 ;	m_pBtnLock[3] = &m_BtnLock4 ;	m_pBtnLock[4] = &m_BtnLock5 ;
	m_pBtnLock[5] = &m_BtnLock6 ;	m_pBtnLock[6] = &m_BtnLock7 ;	m_pBtnLock[7] = &m_BtnLock8 ;	m_pBtnLock[8] = &m_BtnLock9 ;	m_pBtnLock[9] = &m_BtnLock10 ;
}


void CDlgItemLockTip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3336, m_StaLockTitle);
	DDX_Control(pDX, 2640, m_StaPageNum);
	DDX_Control(pDX, 2312, m_StaItemName10);
	DDX_Control(pDX, 2311, m_StaItemName9);
	DDX_Control(pDX, 2310, m_StaItemName8);
	DDX_Control(pDX, 2309, m_StaItemName7);
	DDX_Control(pDX, 2308, m_StaItemName6);
	DDX_Control(pDX, 2307, m_StaItemName5);
	DDX_Control(pDX, 2306, m_StaItemName4);
	DDX_Control(pDX, 2305, m_StaItemName3);
	DDX_Control(pDX, 2304, m_StaItemName2);
	DDX_Control(pDX, 2303, m_StaItemName1);
	DDX_Control(pDX, 2498, m_ImgItem10);
	DDX_Control(pDX, 2497, m_ImgItem9);
	DDX_Control(pDX, 2496, m_ImgItem8);
	DDX_Control(pDX, 2495, m_ImgItem7);
	DDX_Control(pDX, 2494, m_ImgItem6);
	DDX_Control(pDX, 2493, m_ImgItem5);
	DDX_Control(pDX, 2492, m_ImgItem4);
	DDX_Control(pDX, 2491, m_ImgItem3);
	DDX_Control(pDX, 2490, m_ImgItem2);
	DDX_Control(pDX, 2489, m_ImgItem1);
	DDX_Control(pDX, 2487, m_BtnPrev);
	DDX_Control(pDX, 2488, m_BtnNext);
	DDX_Control(pDX, 3374, m_BtnLockAll);
	DDX_Control(pDX, 3384, m_BtnLock10);
	DDX_Control(pDX, 3383, m_BtnLock9);
	DDX_Control(pDX, 3382, m_BtnLock8);
	DDX_Control(pDX, 3381, m_BtnLock7);
	DDX_Control(pDX, 3380, m_BtnLock6);
	DDX_Control(pDX, 3379, m_BtnLock5);
	DDX_Control(pDX, 3378, m_BtnLock4);
	DDX_Control(pDX, 3377, m_BtnLock3);
	DDX_Control(pDX, 3376, m_BtnLock2);
	DDX_Control(pDX, 3375, m_BtnLock1);
	DDX_Control(pDX, 3372, m_StaPartnerOffline9);
	DDX_Control(pDX, 3371, m_StaPartnerOffline8);
	DDX_Control(pDX, 3370, m_StaPartnerOffline7);
	DDX_Control(pDX, 3369, m_StaPartnerOffline6);
	DDX_Control(pDX, 3368, m_StaPartnerOffline5);
	DDX_Control(pDX, 3367, m_StaPartnerOffline4);
	DDX_Control(pDX, 3364, m_StaPartnerOffline3);
	DDX_Control(pDX, 3363, m_StaPartnerOffline2);
	DDX_Control(pDX, 3373, m_StaPartnerOffline10);
	DDX_Control(pDX, 3362, m_StaPartnerOffline1);
	DDX_Control(pDX, 3360, m_StaPartnerName10);
	DDX_Control(pDX, 3359, m_StaPartnerName9);
	DDX_Control(pDX, 3358, m_StaPartnerName8);
	DDX_Control(pDX, 3357, m_StaPartnerName7);
	DDX_Control(pDX, 3356, m_StaPartnerName6);
	DDX_Control(pDX, 3355, m_StaPartnerName5);
	DDX_Control(pDX, 3354, m_StaPartnerName4);
	DDX_Control(pDX, 3353, m_StaPartnerName3);
	DDX_Control(pDX, 3352, m_StaPartnerName2);
	DDX_Control(pDX, 3351, m_StaPartnerName1);
	DDX_Control(pDX, 3349, m_StaUnlockName9);
	DDX_Control(pDX, 3348, m_StaUnlockName8);
	DDX_Control(pDX, 3347, m_StaUnlockName7);
	DDX_Control(pDX, 3346, m_StaUnlockName6);
	DDX_Control(pDX, 3345, m_StaUnlockName5);
	DDX_Control(pDX, 3344, m_StaUnlockName4);
	DDX_Control(pDX, 3343, m_StaUnlockName3);
	DDX_Control(pDX, 3342, m_StaUnlockName2);
	DDX_Control(pDX, 3350, m_StaUnlockName10);
	DDX_Control(pDX, 3340, m_StaUnlockName1);
	DDX_Control(pDX, 3341, m_StaUnlockPageNum);
	DDX_Control(pDX, 3361, m_StaPartnerPageNum);
	DDX_Control(pDX, 2274, m_ImgPartner10);
	DDX_Control(pDX, 2264, m_ImgPartner9);
	DDX_Control(pDX, 2263, m_ImgPartner8);
	DDX_Control(pDX, 2262, m_ImgPartner7);
	DDX_Control(pDX, 2261, m_ImgPartner6);
	DDX_Control(pDX, 2260, m_ImgPartner5);
	DDX_Control(pDX, 2259, m_ImgPartner4);
	DDX_Control(pDX, 2258, m_ImgPartner3);
	DDX_Control(pDX, 2257, m_ImgPartner2);
	DDX_Control(pDX, 2256, m_ImgPartner1);
	DDX_Control(pDX, 2296, m_BtnPartnerRepeal10);
	DDX_Control(pDX, 2295, m_BtnPartnerRepeal9);
	DDX_Control(pDX, 2294, m_BtnPartnerRepeal8);
	DDX_Control(pDX, 2293, m_BtnPartnerRepeal7);
	DDX_Control(pDX, 2292, m_BtnPartnerRepeal6);
	DDX_Control(pDX, 2291, m_BtnPartnerRepeal5);
	DDX_Control(pDX, 2290, m_BtnPartnerRepeal4);
	DDX_Control(pDX, 2289, m_BtnPartnerRepeal3);
	DDX_Control(pDX, 2288, m_BtnPartnerRepeal2);
	DDX_Control(pDX, 2287, m_BtnPartnerRepeal1);
	DDX_Control(pDX, 2253, m_BtnUnlockRepeal9);
	DDX_Control(pDX, 2252, m_BtnUnlockRepeal8);
	DDX_Control(pDX, 2251, m_BtnUnlockRepeal7);
	DDX_Control(pDX, 2250, m_BtnUnlockRepeal6);
	DDX_Control(pDX, 2249, m_BtnUnlockRepeal5);
	DDX_Control(pDX, 2248, m_BtnUnlockRepeal4);
	DDX_Control(pDX, 2238, m_BtnUnlockRepeal3);
	DDX_Control(pDX, 2237, m_BtnUnlockRepeal2);
	DDX_Control(pDX, 2254, m_BtnUnlockRepeal10);
	DDX_Control(pDX, 2236, m_BtnUnlockRepeal1);
	DDX_Control(pDX, 2284, m_BtnUnlockPrev);
	DDX_Control(pDX, 2285, m_BtnUnlockNext);
	DDX_Control(pDX, 2286, m_ImgPartnerTick10);
	DDX_Control(pDX, 2283, m_ImgPartnerTick9);
	DDX_Control(pDX, 2282, m_ImgPartnerTick8);
	DDX_Control(pDX, 2281, m_ImgPartnerTick7);
	DDX_Control(pDX, 2280, m_ImgPartnerTick6);
	DDX_Control(pDX, 2279, m_ImgPartnerTick5);
	DDX_Control(pDX, 2278, m_ImgPartnerTick4);
	DDX_Control(pDX, 2277, m_ImgPartnerTick3);
	DDX_Control(pDX, 2276, m_ImgPartnerTick2);
	DDX_Control(pDX, 2275, m_ImgPartnerTick1);
	DDX_Control(pDX, 2272, m_ImgUnlockTick9);
	DDX_Control(pDX, 2271, m_ImgUnlockTick8);
	DDX_Control(pDX, 2270, m_ImgUnlockTick7);
	DDX_Control(pDX, 2269, m_ImgUnlockTick6);
	DDX_Control(pDX, 2268, m_ImgUnlockTick5);
	DDX_Control(pDX, 2267, m_ImgUnlockTick4);
	DDX_Control(pDX, 2266, m_ImgUnlockTick3);
	DDX_Control(pDX, 2265, m_ImgUnlockTick2);
	DDX_Control(pDX, 2273, m_ImgUnlockTick10);
	DDX_Control(pDX, 2255, m_ImgUnlockTick1);
	DDX_Control(pDX, 2297, m_BtnPartnerPrev);
	DDX_Control(pDX, 2298, m_BtnPartnerNext);
	DDX_Control(pDX, 2246, m_ImgUnlock9);
	DDX_Control(pDX, 2245, m_ImgUnlock8);
	DDX_Control(pDX, 2244, m_ImgUnlock7);
	DDX_Control(pDX, 2243, m_ImgUnlock6);
	DDX_Control(pDX, 2242, m_ImgUnlock5);
	DDX_Control(pDX, 2241, m_ImgUnlock4);
	DDX_Control(pDX, 2240, m_ImgUnlock3);
	DDX_Control(pDX, 2239, m_ImgUnlock2);
	DDX_Control(pDX, 2247, m_ImgUnlock10);
	DDX_Control(pDX, 2235, m_ImgUnlock1);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 3334, m_StaUnlockTitle);
	DDX_Control(pDX, 3335, m_StaPartnerTitle);
	DDX_Control(pDX, 2234, m_BtnOk);
}


BEGIN_MESSAGE_MAP(CDlgItemLockTip, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2298, OnBtnPartnerNext)
	ON_BN_CLICKED(2297, OnBtnPartnerPrev)
	ON_BN_CLICKED(2285, OnBtnUnlockNext)
	ON_BN_CLICKED(2284, OnBtnUnlockPrev)
	ON_BN_CLICKED(3374, OnBtnLockAll)
	ON_BN_CLICKED(2488, OnBtnNext)
	ON_BN_CLICKED(2487, OnBtnPrev)
END_MESSAGE_MAP()

BOOL CDlgItemLockTip::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) &&
		 FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		IAni* pLeftUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftup", EXIGENCE_IMMEDIATE ) ;
		IAni* pBg = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-interfaceBG", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightup", EXIGENCE_IMMEDIATE ) ;
		IAni* pLeftDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftdown", EXIGENCE_IMMEDIATE ) ;
		IAni* pMiddleDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-middledown", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightdown", EXIGENCE_IMMEDIATE ) ;
		if ( !pLeftUp || !pBg || !pRightUp || !pLeftDown || !pMiddleDown || !pRightDown )
			return false ;
		pLeftUp->Show ( 0, m_Pnt.x - 50, m_Pnt.y ) ;
		pBg->Show ( 0, m_Pnt.x + 206, m_Pnt.y ) ;
		pRightUp->Show ( 0, m_Pnt.x + 404, m_Pnt.y ) ;
		pLeftDown->Show ( 0, m_Pnt.x - 50, m_Pnt.y + 512 ) ;
		pMiddleDown->Show ( 0, m_Pnt.x + 206, m_Pnt.y + 512 ) ;
		pRightDown->Show ( 0, m_Pnt.x + 404, m_Pnt.y + 512 ) ;
	}
	else if ( ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) ) ||
			  ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) ) ||
			  ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) ) )
	{
		IAni* pLeftUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftup", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightup", EXIGENCE_IMMEDIATE ) ;
		IAni* pLeftDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftdown", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightdown", EXIGENCE_IMMEDIATE ) ;
		if ( !pLeftUp || !pRightUp || !pLeftDown || !pRightDown )
			return false ;
		pLeftUp->Show ( 0, m_Pnt.x - 50, m_Pnt.y ) ;
		pRightUp->Show ( 0, m_Pnt.x + 206, m_Pnt.y ) ;
		pLeftDown->Show ( 0, m_Pnt.x - 50, m_Pnt.y + 512 ) ;
		pRightDown->Show ( 0, m_Pnt.x + 206, m_Pnt.y + 512 ) ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) || FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) ||
			  FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		IAni* pLeftUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftup1", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightup1", EXIGENCE_IMMEDIATE ) ;
		IAni* pLeftDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftdown1", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightdown1", EXIGENCE_IMMEDIATE ) ;
		IAni* pBg = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-interfaceBG", EXIGENCE_IMMEDIATE ) ;
		IAni* pMiddleDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-middledown", EXIGENCE_IMMEDIATE ) ;
		if ( !pLeftUp || !pRightUp || !pLeftDown || !pRightDown || !pBg || !pMiddleDown )
			return false ;
		pBg->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		pLeftUp->Show ( 0, m_Pnt.x - m_nLeftUpX, m_Pnt.y - m_nLeftUpY ) ;
		pRightUp->Show ( 0, m_Pnt.x - m_nRightUpX - m_nRightOffset + 256, m_Pnt.y - m_nRightUpY ) ;
		pLeftDown->Show ( 0, m_Pnt.x - m_nLeftDownX, m_Pnt.y - m_nLeftDownY + 512 ) ;
		pRightDown->Show ( 0, m_Pnt.x - m_nRightDownX - m_nRightOffset + 256, m_Pnt.y - m_nRightDownY + 512 ) ;
	}

	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaUnlockTitle.CWnd::IsWindowEnabled () )
		m_StaUnlockTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaPartnerTitle.CWnd::IsWindowEnabled () )
		m_StaPartnerTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaLockTitle.CWnd::IsWindowEnabled () )
		m_StaLockTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		if ( m_pImgUnlockTick[i]->CWnd::IsWindowEnabled () )
			m_pImgUnlockTick[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgPartnerTick[i]->CWnd::IsWindowEnabled () )
			m_pImgPartnerTick[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgUnlock[i]->CWnd::IsWindowEnabled () )
			m_pImgUnlock[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgPartner[i]->CWnd::IsWindowEnabled () )
			m_pImgPartner[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaUnlockName[i]->CWnd::IsWindowEnabled () )
			m_pStaUnlockName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaPartnerName[i]->CWnd::IsWindowEnabled () )
			m_pStaPartnerName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnUnlockRepeal[i]->CWnd::IsWindowEnabled () )
			m_pBtnUnlockRepeal[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnPartnerRepeal[i]->CWnd::IsWindowEnabled () )
			m_pBtnPartnerRepeal[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaPartnerOffline[i]->CWnd::IsWindowEnabled () )
			m_pStaPartnerOffline[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaItemName[i]->CWnd::IsWindowEnabled () )
			m_pStaItemName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgItem[i]->CWnd::IsWindowEnabled () )
			m_pImgItem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnLock[i]->CWnd::IsWindowEnabled () )
			m_pBtnLock[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_BtnPrev.CWnd::IsWindowEnabled () )
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnNext.CWnd::IsWindowEnabled () )
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnLockAll.CWnd::IsWindowEnabled () )
		m_BtnLockAll.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaPageNum.CWnd::IsWindowEnabled () )
		m_StaPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaUnlockPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPartnerPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnUnlockPrev.CWnd::IsWindowEnabled () )
		m_BtnUnlockPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnUnlockNext.CWnd::IsWindowEnabled () )
		m_BtnUnlockNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPartnerPrev.CWnd::IsWindowEnabled () )
		m_BtnPartnerPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPartnerNext.CWnd::IsWindowEnabled () )
		m_BtnPartnerNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_DlgEnmState.m_bShow )
		m_DlgEnmState.Show () ;
	if ( !m_BtnOk.CWnd::IsWindowEnabled () && m_BtnOk.IsMouseFocus () )
	{
		CRect rect ;
		::GetWindowRect ( m_BtnOk.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		int nWidth = strlen ( GameDataSetQuery()->GetStr ( 161434 ) ) / 2 + 1 ;
		::ShowTipText ( GameDataSetQuery()->GetStr ( 161434 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, nWidth, 0xffffff, 0 ) ;
	}
	return true ;
}

BOOL CDlgItemLockTip::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(161433));
	m_StaTip.Init(rect.left, rect.top, 3);
	m_StaTip.SetStaticPosType(0);
	m_StaTip.SetFontName(1);
	m_StaTip.SetWindowText(GameDataSetQuery()->GetStr(161434));
	DWORD dwColor = strtoul(GameDataSetQuery()->GetStr(161527), NULL, 16);
	if ( dwColor == 0 )
		dwColor = 0xff00 ;
	char szText[256] = { 0 } ;
	m_StaUnlockTitle.Init(rect.left, rect.top, 2);
	m_StaUnlockTitle.SetFontSize(6, 12);
	strcpy(szText, GameDataSetQuery()->GetStr(161525));
	CMyShellApp::StringChange(szText, 0);
	m_StaUnlockTitle.SetFontName(1);
	m_StaUnlockTitle.SetWindowText(szText);
	m_StaUnlockTitle.SetFontColor(dwColor);
	m_StaPartnerTitle.Init(rect.left, rect.top, 2);
	m_StaPartnerTitle.SetFontSize(6, 12);
	m_StaPartnerTitle.SetFontName(1);
	memset(szText, 0, sizeof(szText));
	strcpy(szText, GameDataSetQuery()->GetStr(161526));
	CMyShellApp::StringChange(szText, 0);
	m_StaPartnerTitle.SetWindowText(szText);
	m_StaPartnerTitle.SetFontColor(dwColor);
	m_StaLockTitle.Init(rect.left, rect.top, 2);
	m_StaLockTitle.SetFontSize(6, 12);
	m_StaLockTitle.SetFontName(1);
	memset(szText, 0, sizeof(szText));
	strcpy(szText, GameDataSetQuery()->GetStr(161524));
	CMyShellApp::StringChange(szText, 0);
	m_StaLockTitle.SetWindowText(szText);
	m_StaLockTitle.SetFontColor(dwColor);

	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		m_pImgUnlockTick[i]->Init(rect.left, rect.top, (char*)GameDataSetQuery()->GetStr(161449), BG_IMAGE, -1,
			(char*)GameDataSetQuery()->GetStr(161450));
		m_pImgUnlock[i]->Init(rect.left, rect.top, "", ITEM25_IMAGE, -1, "locklock-goods");
		m_pImgUnlock[i]->SetBkOffset(4, 0);
		m_pImgUnlock[i]->SetItemPos(0xdb);
		m_pImgUnlock[i]->SetImgZoom(true);
		m_pImgUnlock[i]->SetMiniSize(0x20);
		m_pStaUnlockName[i]->Init(rect.left, rect.top, 3);
		m_pStaUnlockName[i]->SetStaticPosType(0);
		m_pBtnUnlockRepeal[i]->Init(rect.left, rect.top, "locklock-repeal");
		m_pImgPartnerTick[i]->Init(rect.left, rect.top, (char*)GameDataSetQuery()->GetStr(161449), BG_IMAGE, -1,
			(char*)GameDataSetQuery()->GetStr(161450));
		m_pImgPartner[i]->Init(rect.left, rect.top, NULL, FACE_IMAGE, -1, "locklock-head");
		m_pImgPartner[i]->SetImgZoom(true);
		m_pImgPartner[i]->SetMiniSize(0x20);
		m_pStaPartnerName[i]->Init(rect.left, rect.top, 3);
		m_pStaPartnerName[i]->SetStaticPosType(0);
		m_pBtnPartnerRepeal[i]->Init(rect.left, rect.top, "locklock-repeal");
		m_pStaPartnerOffline[i]->Init(rect.left, rect.top, 2);
		m_pStaPartnerOffline[i]->SetFontSize(6, 12);
		m_pImgItem[i]->Init(rect.left, rect.top, "", ITEM26_IMAGE, -1, "locklock-goods");
		m_pImgItem[i]->SetBkOffset(3, 0);
		m_pImgItem[i]->SetItemPos(0xdd);
		m_pImgItem[i]->SetImgZoom(true);
		m_pImgItem[i]->SetMiniSize(0x20);
		m_pBtnLock[i]->Init(rect.left, rect.top, "locklock-lock");
		m_pStaItemName[i]->Init(rect.left, rect.top);
	}
	m_StaPageNum.Init(rect.left, rect.top, 3);
	m_BtnNext.Init(rect.left, rect.top, "PublicBtnPageR");
	m_BtnPrev.Init(rect.left, rect.top, "PublicBtnPageL");
	m_BtnLockAll.Init(rect.left, rect.top, "locklock-lockall1");
	m_StaUnlockPageNum.Init(rect.left, rect.top, 3);
	m_StaPartnerPageNum.Init(rect.left, rect.top, 3);
	m_BtnPartnerNext.Init(rect.left, rect.top, "PublicBtnPageR");
	m_BtnPartnerPrev.Init(rect.left, rect.top, "PublicBtnPageL");
	m_BtnUnlockNext.Init(rect.left, rect.top, "PublicBtnPageR");
	m_BtnUnlockPrev.Init(rect.left, rect.top, "PublicBtnPageL");

	m_DlgEnmState.Register ( IDD_DIALOG_ENMSTATE, CWnd::FromHandle ( ::GetParent ( m_hWnd ) ), 2, 0 ) ;
	CRect rcEnm ;
	m_DlgEnmState.GetDlgRect ( rcEnm ) ;
	m_DlgEnmState.SetDlgPos ( rcEnm.left - rcEnm.right + rect.left - 100, rect.top, rcEnm.Width (), rcEnm.Height () ) ;
	m_DlgEnmState.ShowWindow ( SW_SHOW ) ;
	m_DlgEnmState.EnableWindow ( false ) ;

	m_nPanelWidth = strtol(GameDataSetQuery()->GetStr(161496), NULL, 10);
	if ( m_nPanelWidth == 0 )
		m_nPanelWidth = 210 ;
	m_nPanelX = strtol(GameDataSetQuery()->GetStr(161497), NULL, 10);
	if ( m_nPanelX == 0 )
		m_nPanelX = 20 ;
	m_nLeftUpX = strtol(GameDataSetQuery()->GetStr(161498), NULL, 10);
	if ( m_nLeftUpX == 0 )
		m_nLeftUpX = 20 ;
	m_nLeftUpY = strtol(GameDataSetQuery()->GetStr(161499), NULL, 10);
	if ( m_nLeftUpY == 0 )
		m_nLeftUpY = 20 ;
	m_nRightUpX = strtol(GameDataSetQuery()->GetStr(161500), NULL, 10);
	if ( m_nRightUpX == 0 )
		m_nRightUpX = 20 ;
	m_nRightUpY = strtol(GameDataSetQuery()->GetStr(161501), NULL, 10);
	if ( m_nRightUpY == 0 )
		m_nRightUpY = 20 ;
	m_nRightOffset = strtol(GameDataSetQuery()->GetStr(161502), NULL, 10);
	if ( m_nRightOffset == 0 )
		m_nRightOffset = 55 ;
	m_nLeftDownX = strtol(GameDataSetQuery()->GetStr(161503), NULL, 10);
	if ( m_nLeftDownX == 0 )
		m_nLeftDownX = 20 ;
	m_nLeftDownY = strtol(GameDataSetQuery()->GetStr(161504), NULL, 10);
	if ( m_nLeftDownY == 0 )
		m_nLeftDownY = 5 ;
	m_nRightDownX = strtol(GameDataSetQuery()->GetStr(161505), NULL, 10);
	if ( m_nRightDownX == 0 )
		m_nRightDownX = 20 ;
	m_nRightDownY = strtol(GameDataSetQuery()->GetStr(161506), NULL, 10);
	if ( m_nRightDownY == 0 )
		m_nRightDownY = 20 ;
	m_nColItem[0] = strtol(GameDataSetQuery()->GetStr(161507), NULL, 10);
	if ( m_nColItem[0] == 0 )
		m_nColItem[0] = 45 ;
	m_nColItem[1] = strtol(GameDataSetQuery()->GetStr(161508), NULL, 10);
	if ( m_nColItem[1] == 0 )
		m_nColItem[1] = 115 ;
	m_nColUnlock[0] = strtol(GameDataSetQuery()->GetStr(161509), NULL, 10);
	if ( m_nColUnlock[0] == 0 )
		m_nColUnlock[0] = 30 ;
	m_nColUnlock[1] = strtol(GameDataSetQuery()->GetStr(161510), NULL, 10);
	if ( m_nColUnlock[1] == 0 )
		m_nColUnlock[1] = 45 ;
	m_nColUnlock[2] = strtol(GameDataSetQuery()->GetStr(161511), NULL, 10);
	if ( m_nColUnlock[2] == 0 )
		m_nColUnlock[2] = 115 ;
	m_nColPartner[0] = strtol(GameDataSetQuery()->GetStr(161512), NULL, 10);
	if ( m_nColPartner[0] == 0 )
		m_nColPartner[0] = 30 ;
	m_nColPartner[1] = strtol(GameDataSetQuery()->GetStr(161513), NULL, 10);
	if ( m_nColPartner[1] == 0 )
		m_nColPartner[1] = 45 ;
	m_nColPartner[2] = strtol(GameDataSetQuery()->GetStr(161514), NULL, 10);
	if ( m_nColPartner[2] == 0 )
		m_nColPartner[2] = 115 ;
	m_nColItem[2] = strtol(GameDataSetQuery()->GetStr(161515), NULL, 10);
	if ( m_nColItem[2] == 0 )
		m_nColItem[2] = 115 ;
	m_nColItem[3] = strtol(GameDataSetQuery()->GetStr(161516), NULL, 10);
	if ( m_nColItem[3] == 0 )
		m_nColItem[3] = 115 ;
	m_nColItem[4] = strtol(GameDataSetQuery()->GetStr(161517), NULL, 10);
	if ( m_nColItem[4] == 0 )
		m_nColItem[4] = 115 ;
	m_nColUnlock[3] = strtol(GameDataSetQuery()->GetStr(161518), NULL, 10);
	if ( m_nColUnlock[3] == 0 )
		m_nColUnlock[3] = 115 ;
	m_nColUnlock[4] = strtol(GameDataSetQuery()->GetStr(161519), NULL, 10);
	if ( m_nColUnlock[4] == 0 )
		m_nColUnlock[4] = 115 ;
	m_nColUnlock[5] = strtol(GameDataSetQuery()->GetStr(161520), NULL, 10);
	if ( m_nColUnlock[5] == 0 )
		m_nColUnlock[5] = 115 ;
	m_nColPartner[3] = strtol(GameDataSetQuery()->GetStr(161521), NULL, 10);
	if ( m_nColPartner[3] == 0 )
		m_nColPartner[3] = 115 ;
	m_nColPartner[4] = strtol(GameDataSetQuery()->GetStr(161522), NULL, 10);
	if ( m_nColPartner[4] == 0 )
		m_nColPartner[4] = 115 ;
	m_nColPartner[5] = strtol(GameDataSetQuery()->GetStr(161523), NULL, 10);
	if ( m_nColPartner[5] == 0 )
		m_nColPartner[5] = 115 ;
	m_nColItem[5] = strtol(GameDataSetQuery()->GetStr(161528), NULL, 10);
	if ( m_nColItem[5] == 0 )
		m_nColItem[5] = 115 ;
	m_nColUnlock[6] = strtol(GameDataSetQuery()->GetStr(161529), NULL, 10);
	if ( m_nColUnlock[6] == 0 )
		m_nColUnlock[6] = 115 ;
	m_nColPartner[6] = strtol(GameDataSetQuery()->GetStr(161530), NULL, 10);
	if ( m_nColPartner[6] == 0 )
		m_nColPartner[6] = 115 ;

	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm_gray");
	m_strBg = "locklock-interfaceBG";
	return TRUE;
}

void CDlgItemLockTip::ClearAll()
{
	this->ClearUnlock () ;
	this->ClearPartner () ;
	this->ClearItem () ;
}

void CDlgItemLockTip::ClearUnlock()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		m_pImgUnlock[i]->RemoveImage () ;
		m_pImgUnlock[i]->EnableWindow ( false ) ;
		m_pStaUnlockName[i]->SetWindowText ( NULL ) ;
		m_pStaUnlockName[i]->EnableWindow ( false ) ;
		m_pBtnUnlockRepeal[i]->EnableWindow ( false ) ;
		m_pImgUnlockTick[i]->EnableWindow ( false ) ;
	}
	m_StaUnlockPageNum.SetWindowText ( NULL ) ;
	m_BtnUnlockPrev.EnableWindow ( false ) ;
	m_BtnUnlockNext.EnableWindow ( false ) ;
	m_StaUnlockTitle.EnableWindow ( false ) ;
}

void CDlgItemLockTip::ClearPartner()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		m_pImgPartner[i]->RemoveImage () ;
		m_pImgPartner[i]->EnableWindow ( false ) ;
		m_pStaPartnerName[i]->SetWindowText ( NULL ) ;
		m_pStaPartnerName[i]->EnableWindow ( false ) ;
		m_pBtnPartnerRepeal[i]->EnableWindow ( false ) ;
		m_pImgPartnerTick[i]->EnableWindow ( false ) ;
		m_pStaPartnerOffline[i]->SetWindowText ( NULL ) ;
		m_pStaPartnerOffline[i]->EnableWindow ( true ) ;
	}
	m_StaPartnerPageNum.SetWindowText ( NULL ) ;
	m_BtnPartnerNext.EnableWindow ( false ) ;
	m_BtnPartnerPrev.EnableWindow ( false ) ;
	m_StaPartnerTitle.EnableWindow ( false ) ;
}

void CDlgItemLockTip::ClearItem()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		m_pStaItemName[i]->SetWindowText ( NULL ) ;
		m_pImgItem[i]->EnableWindow ( false ) ;
		m_pBtnLock[i]->EnableWindow ( false ) ;
	}
	m_BtnPrev.EnableWindow ( false ) ;
	m_BtnNext.EnableWindow ( false ) ;
	m_BtnLockAll.EnableWindow ( false ) ;
	m_StaPageNum.SetWindowText ( NULL ) ;
	m_StaLockTitle.EnableWindow ( false ) ;
}

void CDlgItemLockTip::Refresh()
{
	this->ClearAll () ;
	this->Layout () ;
	this->UpdateOk () ;
}

void CDlgItemLockTip::PlaceOk( int nWidth )
{
	CRect rect ;
	GetCtrlRect ( this, &m_BtnOk, rect ) ;
	m_BtnOk.MoveWindow ( ( nWidth - 50 ) / 2, rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
}

void CDlgItemLockTip::Layout()
{
	int nWidth ;
	if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) &&
		 FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		nWidth = m_nPanelWidth * 3 + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_ITEM, m_nPanelX ) ;
		this->PlacePanel ( ITEMLOCKTIP_UNLOCK, m_nPanelX + m_nPanelWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_PARTNER, m_nPanelX + m_nPanelWidth * 2 ) ;
		this->RefreshItem () ;
		this->RefreshUnlock () ;
		this->RefreshPartner () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) )
	{
		nWidth = m_nPanelWidth * 2 + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_ITEM, m_nPanelX ) ;
		this->PlacePanel ( ITEMLOCKTIP_UNLOCK, m_nPanelX + m_nPanelWidth ) ;
		this->RefreshItem () ;
		this->RefreshUnlock () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		nWidth = m_nPanelWidth * 2 + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_ITEM, m_nPanelX ) ;
		this->PlacePanel ( ITEMLOCKTIP_PARTNER, m_nPanelX + m_nPanelWidth ) ;
		this->RefreshItem () ;
		this->RefreshPartner () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) && FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		nWidth = m_nPanelWidth * 2 + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_UNLOCK, m_nPanelX ) ;
		this->PlacePanel ( ITEMLOCKTIP_PARTNER, m_nPanelX + m_nPanelWidth ) ;
		this->RefreshUnlock () ;
		this->RefreshPartner () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_ITEM ) )
	{
		nWidth = m_nPanelWidth + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_ITEM, m_nPanelX ) ;
		this->RefreshItem () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) )
	{
		nWidth = m_nPanelWidth + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_UNLOCK, m_nPanelX ) ;
		this->RefreshUnlock () ;
	}
	else if ( FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		nWidth = m_nPanelWidth + 5 ;
		this->MoveWindow ( ( _SCR_WIDTH - nWidth ) / 2, ( _SCR_HEIGHT - m_nHeight ) / 2, nWidth, m_nHeight, false ) ;
		this->PlaceOk ( nWidth ) ;
		this->PlacePanel ( ITEMLOCKTIP_PARTNER, m_nPanelX ) ;
		this->RefreshPartner () ;
	}
}

void CDlgItemLockTip::PlacePanel( int nMark, int x )
{
	CRect rect ;
	if ( nMark == ITEMLOCKTIP_ITEM )
	{
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			GetCtrlRect ( this, m_pImgItem[i], rect ) ;
			m_pImgItem[i]->MoveImage ( x, rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pStaItemName[i], rect ) ;
			m_pStaItemName[i]->MoveWindow ( x + m_nColItem[0], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pBtnLock[i], rect ) ;
			m_pBtnLock[i]->MoveWindow ( x + m_nColItem[1], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		}
		GetCtrlRect ( this, &m_StaPageNum, rect ) ;
		m_StaPageNum.MoveWindow ( x + m_nColItem[2], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnPrev, rect ) ;
		m_BtnPrev.MoveWindow ( x + m_nColItem[3], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnNext, rect ) ;
		m_BtnNext.MoveWindow ( x + m_nColItem[4], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_StaLockTitle, rect ) ;
		m_StaLockTitle.MoveWindow ( x + m_nColItem[5], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
	}
	else if ( nMark == ITEMLOCKTIP_UNLOCK )
	{
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			GetCtrlRect ( this, m_pImgUnlockTick[i], rect ) ;
			m_pImgUnlockTick[i]->MoveImage ( x, rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pImgUnlock[i], rect ) ;
			m_pImgUnlock[i]->MoveImage ( x + m_nColUnlock[0], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pStaUnlockName[i], rect ) ;
			m_pStaUnlockName[i]->MoveWindow ( x + m_nColUnlock[1], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pBtnUnlockRepeal[i], rect ) ;
			m_pBtnUnlockRepeal[i]->MoveWindow ( x + m_nColUnlock[2], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		}
		GetCtrlRect ( this, &m_StaUnlockPageNum, rect ) ;
		m_StaUnlockPageNum.MoveWindow ( x + m_nColUnlock[3], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnUnlockPrev, rect ) ;
		m_BtnUnlockPrev.MoveWindow ( x + m_nColUnlock[4], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnUnlockNext, rect ) ;
		m_BtnUnlockNext.MoveWindow ( x + m_nColUnlock[5], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_StaUnlockTitle, rect ) ;
		m_StaUnlockTitle.MoveWindow ( x + m_nColUnlock[6], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
	}
	else if ( nMark == ITEMLOCKTIP_PARTNER )
	{
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			GetCtrlRect ( this, m_pImgPartnerTick[i], rect ) ;
			m_pImgPartnerTick[i]->MoveImage ( x, rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pStaPartnerOffline[i], rect ) ;
			m_pStaPartnerOffline[i]->MoveWindow ( x + m_nColPartner[0], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pImgPartner[i], rect ) ;
			m_pImgPartner[i]->MoveImage ( x + m_nColPartner[0], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pStaPartnerName[i], rect ) ;
			m_pStaPartnerName[i]->MoveWindow ( x + m_nColPartner[1], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
			GetCtrlRect ( this, m_pBtnPartnerRepeal[i], rect ) ;
			m_pBtnPartnerRepeal[i]->MoveWindow ( x + m_nColPartner[2], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		}
		GetCtrlRect ( this, &m_StaPartnerPageNum, rect ) ;
		m_StaPartnerPageNum.MoveWindow ( x + m_nColPartner[3], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnPartnerNext, rect ) ;
		m_BtnPartnerNext.MoveWindow ( x + m_nColPartner[5], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_BtnPartnerPrev, rect ) ;
		m_BtnPartnerPrev.MoveWindow ( x + m_nColPartner[4], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
		GetCtrlRect ( this, &m_StaPartnerTitle, rect ) ;
		m_StaPartnerTitle.MoveWindow ( x + m_nColPartner[6], rect.top, rect.right - rect.left, rect.bottom - rect.top, false ) ;
	}
}

void CDlgItemLockTip::RefreshItem()
{
	this->ClearItem () ;
	m_StaLockTitle.EnableWindow ( true ) ;
	int nAmount = FeatureHubQuery ()->GetEntry2F8Amount () ;
	int nStart = m_nItemPage * ITEMLOCKTIP_ROWS ;
	int nEnd ;
	if ( nAmount - nStart > ITEMLOCKTIP_ROWS )
		nEnd = nStart + ITEMLOCKTIP_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nStart; i < nEnd; i++ )
	{
		OBJID idItem = FeatureHubQuery ()->GetEntry2F8ByIndex ( i ) ;
		CItem* pItem = g_objHero.GetItem ( idItem, false ) ;
		if ( pItem && pItem->IsRecommendEquipment () )
		{
			int nRow = i % ITEMLOCKTIP_ROWS ;
			m_pImgItem[nRow]->InsertImage ( NULL, idItem, pItem->GetTypeID (), true, 0xff ) ;
			m_pStaItemName[nRow]->SetWindowText ( pItem->GetName () ) ;
			m_pImgItem[nRow]->EnableWindow ( true ) ;
			m_pStaItemName[nRow]->EnableWindow ( true ) ;
			m_pBtnLock[nRow]->EnableWindow ( true ) ;
		}
	}
	if ( nAmount > 0 && !m_BtnLockAll.CWnd::IsWindowEnabled () )
		m_BtnLockAll.EnableWindow ( true ) ;
	if ( m_nItemPage > 0 )
		m_BtnPrev.EnableWindow ( true ) ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nItemPage + 1 < nPages )
		m_BtnNext.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[256] = { 0 } ;
		sprintf ( szPage, "%d/%d", m_nItemPage + 1, nPages ) ;
		m_StaPageNum.SetWindowText ( szPage ) ;
	}
}

void CDlgItemLockTip::RefreshPartner()
{
	this->ClearPartner () ;
	m_StaPartnerTitle.EnableWindow ( true ) ;
	int nAmount = FeatureHubQuery ()->GetEntry254Amount () ;
	int nStart = m_nPartnerPage * ITEMLOCKTIP_ROWS ;
	int nEnd ;
	if ( nAmount - nStart > ITEMLOCKTIP_ROWS )
		nEnd = nStart + ITEMLOCKTIP_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nStart; i < nEnd; i++ )
	{
		CFriend* pFriend = FeatureHubQuery ()->GetEntry254ByIndex ( i ) ;
		if ( pFriend == NULL )
			continue ;
		int nRow = i % ITEMLOCKTIP_ROWS ;
		m_pStaPartnerName[nRow]->SetWindowText ( pFriend->GetName () ) ;
		m_pStaPartnerName[nRow]->EnableWindow ( true ) ;
		if ( pFriend->IsOnline () )
			m_pImgPartner[nRow]->InsertImage ( NULL, pFriend->GetFace (), pFriend->GetLook (), true, 0xff ) ;
		if ( !pFriend->IsOnline () )
		{
			char szText[256] = { 0 } ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 161451 ) ) ;
			CMyShellApp::StringChange ( szText, 0 ) ;
			m_pStaPartnerOffline[nRow]->SetWindowText ( szText ) ;
			m_pStaPartnerOffline[nRow]->EnableWindow ( true ) ;
		}
		m_pImgPartner[nRow]->EnableWindow ( true ) ;
		m_pBtnPartnerRepeal[nRow]->EnableWindow ( true ) ;
		if ( FeatureHubQuery ()->GetMapValue ( 1, pFriend->GetID () ) )
			m_pImgPartnerTick[nRow]->InsertImage ( (char*)GameDataSetQuery()->GetStr ( 161449 ), 0, 0, false, 0xff ) ;
		else
			m_pImgPartnerTick[nRow]->RemoveImage () ;
		m_pImgPartnerTick[nRow]->EnableWindow ( true ) ;
	}
	if ( m_nPartnerPage > 0 )
		m_BtnPartnerPrev.EnableWindow ( true ) ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nPartnerPage + 1 < nPages )
		m_BtnPartnerNext.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[256] = { 0 } ;
		sprintf ( szPage, "%d/%d", m_nPartnerPage + 1, nPages ) ;
		m_StaPartnerPageNum.SetWindowText ( szPage ) ;
	}
	this->UpdateOk () ;
}

void CDlgItemLockTip::RefreshUnlock()
{
	if ( !FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) )
		return ;
	this->ClearUnlock () ;
	m_StaUnlockTitle.EnableWindow ( true ) ;
	int nAmount = FeatureHubQuery ()->GetEntry2C4Amount () ;
	int nStart = m_nUnlockPage * ITEMLOCKTIP_ROWS ;
	int nEnd ;
	if ( nAmount - nStart > ITEMLOCKTIP_ROWS )
		nEnd = nStart + ITEMLOCKTIP_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nStart; i < nEnd; i++ )
	{
		CItem* pItem = FeatureHubQuery ()->GetItem2C4 ( i ) ;
		if ( pItem == NULL )
			continue ;
		int nRow = i % ITEMLOCKTIP_ROWS ;
		m_pStaUnlockName[nRow]->SetWindowText ( pItem->GetName () ) ;
		m_pStaUnlockName[nRow]->EnableWindow ( true ) ;
		m_pImgUnlock[nRow]->InsertImage ( NULL, i, pItem->GetTypeID (), true, 0xff ) ;
		m_pImgUnlock[nRow]->EnableWindow ( true ) ;
		m_pBtnUnlockRepeal[nRow]->EnableWindow ( true ) ;
		m_pImgUnlockTick[nRow]->EnableWindow ( true ) ;
		if ( FeatureHubQuery ()->GetMapValue ( 0, pItem->GetID () ) )
			m_pImgUnlockTick[nRow]->InsertImage ( (char*)GameDataSetQuery()->GetStr ( 161449 ), 0, 0, false, 0xff ) ;
		else
			m_pImgUnlockTick[nRow]->RemoveImage () ;
	}
	if ( m_nUnlockPage > 0 )
		m_BtnUnlockPrev.EnableWindow ( true ) ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nUnlockPage + 1 < nPages )
		m_BtnUnlockNext.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[256] = { 0 } ;
		sprintf ( szPage, "%d/%d", m_nUnlockPage + 1, nPages ) ;
		m_StaUnlockPageNum.SetWindowText ( szPage ) ;
	}
	this->UpdateOk () ;
}

BOOL CDlgItemLockTip::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			CRect rect ;
			int nIndex = m_nUnlockPage * ITEMLOCKTIP_ROWS + i ;
			::GetWindowRect ( m_pBtnUnlockRepeal[i]->m_hWnd, rect ) ;
			if ( m_pBtnUnlockRepeal[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				CItem* pItem = FeatureHubQuery ()->GetItem2C4 ( nIndex ) ;
				if ( pItem )
				{
					OBJID idBinder = this->GetBinderID () ;
					if ( idBinder )
					{
						m_idUnlockItem = pItem->GetID () ;
						m_idBinder = idBinder ;
						::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 682, 0 ) ;
					}
					else
						::PostCmd ( CMD_NORMAL + 197, 161440 ) ;
				}
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			nIndex = m_nPartnerPage * ITEMLOCKTIP_ROWS + i ;
			::GetWindowRect ( m_pBtnPartnerRepeal[i]->m_hWnd, rect ) ;
			if ( m_pBtnPartnerRepeal[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				CFriend* pFriend = FeatureHubQuery ()->GetEntry254ByIndex ( nIndex ) ;
				if ( pFriend )
				{
					OBJID idFriend = pFriend->GetID () ;
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 680, idFriend ) ;
					m_strPartnerName = pFriend->GetName () ;
				}
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			::GetWindowRect ( m_pBtnLock[i]->m_hWnd, rect ) ;
			if ( m_pBtnLock[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				OBJID idItem = FeatureHubQuery ()->GetEntry2F8ByIndex ( m_nItemPage * ITEMLOCKTIP_ROWS + i ) ;
				CItem* pItem = g_objHero.GetItem ( idItem, false ) ;
				if ( pItem && pItem->IsRecommendEquipment () )
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 709, pItem->GetID () ) ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONUP )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			CRect rect ;
			int nIndex = m_nUnlockPage * ITEMLOCKTIP_ROWS + i ;
			::GetWindowRect ( m_pImgUnlockTick[i]->m_hWnd, rect ) ;
			if ( m_pImgUnlockTick[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				CItem* pItem = FeatureHubQuery ()->GetItem2C4 ( nIndex ) ;
				if ( pItem )
				{
					BOOL bTick = !FeatureHubQuery ()->GetMapValue ( 0, pItem->GetID () ) ;
					FeatureHubQuery ()->SetMapValue ( 0, pItem->GetID (), bTick ) ;
					if ( bTick )
						m_pImgUnlockTick[i]->InsertImage ( (char*)GameDataSetQuery()->GetStr ( 161449 ), 0, 0, false, 0xff ) ;
					else
						m_pImgUnlockTick[i]->RemoveImage () ;
					this->UpdateOk () ;
				}
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			nIndex = m_nPartnerPage * ITEMLOCKTIP_ROWS + i ;
			::GetWindowRect ( m_pImgPartnerTick[i]->m_hWnd, rect ) ;
			if ( m_pImgPartnerTick[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				CFriend* pFriend = FeatureHubQuery ()->GetEntry254ByIndex ( nIndex ) ;
				if ( pFriend )
				{
					BOOL bTick = !FeatureHubQuery ()->GetMapValue ( 1, pFriend->GetID () ) ;
					FeatureHubQuery ()->SetMapValue ( 1, pFriend->GetID (), bTick ) ;
					if ( bTick )
						m_pImgPartnerTick[i]->InsertImage ( (char*)GameDataSetQuery()->GetStr ( 161449 ), 0, 0, false, 0xff ) ;
					else
						m_pImgPartnerTick[i]->RemoveImage () ;
					this->UpdateOk () ;
				}
				return CMyDialog::PreTranslateMessage(pMsg);
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONDBLCLK )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pStaPartnerName[i]->m_hWnd, rect ) ;
			if ( m_pStaPartnerName[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				CFriend* pFriend = FeatureHubQuery ()->GetEntry254ByIndex ( m_nPartnerPage * ITEMLOCKTIP_ROWS + i ) ;
				if ( pFriend )
				{
					if ( pFriend->IsOnline () )
					{
						m_idPartner = pFriend->GetID () ;
						g_objHero.QueryFriend ( pFriend->GetID (), 1 ) ;
					}
					else
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161438 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				}
				return CMyDialog::PreTranslateMessage(pMsg);
			}
		}
	}
	else if ( pMsg->message == WM_MOUSEMOVE )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pImgUnlock[i]->m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				int nIndex = m_nUnlockPage * ITEMLOCKTIP_ROWS + i ;
				if ( FeatureHubQuery ()->GetItem2C4 ( nIndex ) )
					m_nFocusUnlock = nIndex ;
				break ;
			}
			m_nFocusUnlock = -1 ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgItemLockTip::ShowPartnerState()
{
	CFriend* pFriend = g_objHero.GetFriend ( m_idPartner, 1 ) ;
	if ( pFriend )
	{
		m_DlgEnmState.EnableWindow ( true ) ;
		m_DlgEnmState.SetEnemyState ( pFriend->GetName (), 3 ) ;
	}
}

LRESULT CDlgItemLockTip::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_idPartner = 0 ;
			m_nPartnerPage = 0 ;
			m_nUnlockPage = 0 ;
			m_nItemPage = 0 ;
			m_nFocusUnlock = -1 ;
			FeatureHubQuery ()->ClearMaps () ;
			FeatureHubQuery ()->UpdateEntry2C4 () ;
			FeatureHubQuery ()->UpdateEntry254 () ;
		}
		else
		{
			FeatureHubQuery ()->ClearEntry2C4 () ;
			FeatureHubQuery ()->ClearEntry2F8 () ;
			FeatureHubQuery ()->ClearData308 () ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 0x0C:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0C, 0 ) ;
			break ;
		case 0x0D:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0D, lParam ) ;
			break ;
		case 0x0F:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0B, 0xDC ) ;
			break ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgItemLockTip::OnBtnPartnerNext()
{
	int nAmount = FeatureHubQuery ()->GetEntry254Amount () ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nPartnerPage + 1 < nPages )
	{
		m_nPartnerPage = m_nPartnerPage + 1 ;
		this->RefreshPartner () ;
	}
}

void CDlgItemLockTip::OnBtnPartnerPrev()
{
	if ( m_nPartnerPage > 0 )
	{
		m_nPartnerPage = m_nPartnerPage - 1 ;
		this->RefreshPartner () ;
	}
}

void CDlgItemLockTip::OnBtnUnlockNext()
{
	int nAmount = FeatureHubQuery ()->GetEntry2C4Amount () ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nUnlockPage + 1 < nPages )
	{
		m_nUnlockPage = m_nUnlockPage + 1 ;
		this->RefreshUnlock () ;
	}
}

void CDlgItemLockTip::OnBtnUnlockPrev()
{
	if ( m_nUnlockPage > 0 )
	{
		m_nUnlockPage = m_nUnlockPage - 1 ;
		this->RefreshUnlock () ;
	}
}

void CDlgItemLockTip::UpdateOk()
{
	if ( !FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_UNLOCK ) && !FeatureHubQuery ()->TestData308 ( ITEMLOCKTIP_PARTNER ) )
	{
		m_BtnOk.ChangeImage ( "PublicConfirm" ) ;
		if ( !m_BtnOk.CWnd::IsWindowEnabled () )
			m_BtnOk.EnableWindow ( true ) ;
		return ;
	}
	if ( FeatureHubQuery ()->IsMapAllSet () )
	{
		m_BtnOk.ChangeImage ( "PublicConfirm" ) ;
		m_BtnOk.EnableWindow ( true ) ;
	}
	else
	{
		m_BtnOk.ChangeImage ( (char*)GameDataSetQuery()->GetStr ( 161439 ) ) ;
		m_BtnOk.EnableWindow ( false ) ;
	}
}

OBJID CDlgItemLockTip::GetBinderID()
{
	for ( int i = 0; i < g_objHero.GetItemAmount ( PACKAGE_BAG ); i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
		if ( pItem && pItem->IsEquipBinder () )
			return pItem->GetID () ;
	}
	return 0 ;
}

void CDlgItemLockTip::GetUnlockData( DWORD* pidItem, DWORD* pidBinder )
{
	*pidItem = m_idUnlockItem ;
	if ( m_idBinder )
		*pidBinder = m_idBinder ;
	*pidBinder = this->GetBinderID () ;
}

void CDlgItemLockTip::OnBtnNext()
{
	int nAmount = FeatureHubQuery ()->GetEntry2F8Amount () ;
	int nPages ;
	if ( nAmount % ITEMLOCKTIP_ROWS == 0 )
		nPages = nAmount / ITEMLOCKTIP_ROWS ;
	else
		nPages = nAmount / ITEMLOCKTIP_ROWS + 1 ;
	if ( m_nItemPage + 1 < nPages )
	{
		m_nItemPage = m_nItemPage + 1 ;
		this->RefreshItem () ;
	}
}

void CDlgItemLockTip::OnBtnPrev()
{
	if ( m_nItemPage > 0 )
	{
		m_nItemPage = m_nItemPage - 1 ;
		this->RefreshItem () ;
	}
}

OBJID CDlgItemLockTip::GetFocusItemID()
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	for ( int i = 0; i < ITEMLOCKTIP_ROWS; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_pImgItem[i]->m_hWnd, rect ) ;
		if ( m_pImgItem[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			return m_pImgItem[i]->GetImageRealID () ;
	}
	return 0 ;
}

void CDlgItemLockTip::OnBtnLockAll()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 710, 0 ) ;
}

void CDlgItemLockTip::OnBtnOk()
{
	this->EnableWindow(false);
}
