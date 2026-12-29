#include "stdafx.h"
#include "myshell.h"
#include "DlgHuanSheng.h"

#include "Hero.h"
#include "Item.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool IsItemHuanSheng ( CItem* pItem )
{
	return pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_ucData04 == 1 ;
}

static bool IsItemFree ( CItem* pItem )
{
	return pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_ucData04 == 2 ;
}

CDlgHuanSheng::CDlgHuanSheng(CWnd* pParent )
	: CMyDialog(CDlgHuanSheng::IDD, pParent)
{
	m_nPageAmount	= 0 ;
	m_nPage			= 0 ;
	m_dwData84D0	= 0 ;
	m_nTipX			= 0 ;
	m_nTipY			= 0 ;
	m_nTipWidth		= 0 ;
	m_dwTipColor	= 0xffffff ;
	memset ( m_nPreview, 0, sizeof ( m_nPreview ) ) ;
	m_setItem.clear () ;

	m_pStaNameTi[0] = &m_StaNameTi1 ;		m_pStaNameTi[1] = &m_StaNameTi2 ;		m_pStaNameTi[2] = &m_StaNameTi3 ;
	m_pStaNameTi[3] = &m_StaNameTi4 ;		m_pStaNameTi[4] = &m_StaNameTi5 ;
	m_pStaQualityTi[0] = &m_StaQualityTi1 ;	m_pStaQualityTi[1] = &m_StaQualityTi2 ;	m_pStaQualityTi[2] = &m_StaQualityTi3 ;
	m_pStaQualityTi[3] = &m_StaQualityTi4 ;	m_pStaQualityTi[4] = &m_StaQualityTi5 ;
	m_pStaRebornTimesTi[0] = &m_StaRebornTimesTi1 ;	m_pStaRebornTimesTi[1] = &m_StaRebornTimesTi2 ;	m_pStaRebornTimesTi[2] = &m_StaRebornTimesTi3 ;
	m_pStaRebornTimesTi[3] = &m_StaRebornTimesTi4 ;	m_pStaRebornTimesTi[4] = &m_StaRebornTimesTi5 ;
	m_pStaNameTx[0] = &m_StaNameTx1 ;		m_pStaNameTx[1] = &m_StaNameTx2 ;		m_pStaNameTx[2] = &m_StaNameTx3 ;
	m_pStaNameTx[3] = &m_StaNameTx4 ;		m_pStaNameTx[4] = &m_StaNameTx5 ;
	m_pStaQualityTx[0] = &m_StaQualityTx1 ;	m_pStaQualityTx[1] = &m_StaQualityTx2 ;	m_pStaQualityTx[2] = &m_StaQualityTx3 ;
	m_pStaQualityTx[3] = &m_StaQualityTx4 ;	m_pStaQualityTx[4] = &m_StaQualityTx5 ;
	m_pStaRebornTimesTx[0] = &m_StaRebornTimesTx1 ;	m_pStaRebornTimesTx[1] = &m_StaRebornTimesTx2 ;	m_pStaRebornTimesTx[2] = &m_StaRebornTimesTx3 ;
	m_pStaRebornTimesTx[3] = &m_StaRebornTimesTx4 ;	m_pStaRebornTimesTx[4] = &m_StaRebornTimesTx5 ;
	m_pStaScoreTi[0] = &m_StaScoreTi1 ;		m_pStaScoreTi[1] = &m_StaScoreTi2 ;		m_pStaScoreTi[2] = &m_StaScoreTi3 ;
	m_pStaScoreTi[3] = &m_StaScoreTi4 ;		m_pStaScoreTi[4] = &m_StaScoreTi5 ;
	m_pBtnReborn[0] = &m_BtnReborn1 ;		m_pBtnReborn[1] = &m_BtnReborn2 ;		m_pBtnReborn[2] = &m_BtnReborn3 ;
	m_pBtnReborn[3] = &m_BtnReborn4 ;		m_pBtnReborn[4] = &m_BtnReborn5 ;
	m_pImgHead[0] = &m_ImgHead1 ;			m_pImgHead[1] = &m_ImgHead2 ;			m_pImgHead[2] = &m_ImgHead3 ;
	m_pImgHead[3] = &m_ImgHead4 ;			m_pImgHead[4] = &m_ImgHead5 ;
	m_pImgBg[0] = &m_ImgBg1 ;				m_pImgBg[1] = &m_ImgBg2 ;				m_pImgBg[2] = &m_ImgBg3 ;
	m_pImgBg[3] = &m_ImgBg4 ;				m_pImgBg[4] = &m_ImgBg5 ;
	m_pStaReborned[0] = &m_StaReborned1 ;	m_pStaReborned[1] = &m_StaReborned2 ;	m_pStaReborned[2] = &m_StaReborned3 ;
	m_pStaReborned[3] = &m_StaReborned4 ;	m_pStaReborned[4] = &m_StaReborned5 ;
	m_pStaPlace[0] = &m_StaPlace1 ;			m_pStaPlace[1] = &m_StaPlace2 ;			m_pStaPlace[2] = &m_StaPlace3 ;
	m_pStaPlace[3] = &m_StaPlace4 ;			m_pStaPlace[4] = &m_StaPlace5 ;
	m_pStaPreview[0] = &m_StaPreview1 ;		m_pStaPreview[1] = &m_StaPreview2 ;		m_pStaPreview[2] = &m_StaPreview3 ;
	m_pStaPreview[3] = &m_StaPreview4 ;		m_pStaPreview[4] = &m_StaPreview5 ;
	m_pStaPreviewTi[0] = &m_StaPreviewTi1 ;	m_pStaPreviewTi[1] = &m_StaPreviewTi2 ;	m_pStaPreviewTi[2] = &m_StaPreviewTi3 ;
	m_pStaPreviewTi[3] = &m_StaPreviewTi4 ;	m_pStaPreviewTi[4] = &m_StaPreviewTi5 ;
	m_pStaLev[0] = &m_StaLev1 ;				m_pStaLev[1] = &m_StaLev2 ;				m_pStaLev[2] = &m_StaLev3 ;
	m_pStaLev[3] = &m_StaLev4 ;				m_pStaLev[4] = &m_StaLev5 ;
}


void CDlgHuanSheng::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3337, m_ImgRank5);
	DDX_Control(pDX, 3336, m_ImgRank4);
	DDX_Control(pDX, 3335, m_ImgRank3);
	DDX_Control(pDX, 3334, m_ImgRank2);
	DDX_Control(pDX, 3333, m_ImgRank1);
	DDX_Control(pDX, 3332, m_StaPreviewTi5);
	DDX_Control(pDX, 3331, m_StaPreviewTi4);
	DDX_Control(pDX, 3330, m_StaPreviewTi3);
	DDX_Control(pDX, 3329, m_StaPreviewTi2);
	DDX_Control(pDX, 3328, m_StaPreviewTi1);
	DDX_Control(pDX, 3317, m_StaPreview5);
	DDX_Control(pDX, 3316, m_StaPreview4);
	DDX_Control(pDX, 3315, m_StaPreview3);
	DDX_Control(pDX, 3314, m_StaPreview2);
	DDX_Control(pDX, 3313, m_StaPreview1);
	DDX_Control(pDX, 3312, m_StaPlace5);
	DDX_Control(pDX, 3311, m_StaPlace4);
	DDX_Control(pDX, 3310, m_StaPlace3);
	DDX_Control(pDX, 3309, m_StaPlace2);
	DDX_Control(pDX, 3308, m_StaPlace1);
	DDX_Control(pDX, 3322, m_StaLev5);
	DDX_Control(pDX, 3321, m_StaLev4);
	DDX_Control(pDX, 3320, m_StaLev3);
	DDX_Control(pDX, 3319, m_StaLev2);
	DDX_Control(pDX, 3318, m_StaLev1);
	DDX_Control(pDX, 3327, m_StaReborned5);
	DDX_Control(pDX, 3326, m_StaReborned4);
	DDX_Control(pDX, 3325, m_StaReborned3);
	DDX_Control(pDX, 3324, m_StaReborned2);
	DDX_Control(pDX, 3323, m_StaReborned1);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2577, m_StaTip);
	DDX_Control(pDX, 3302, m_StaRebornTimesTx5);
	DDX_Control(pDX, 3293, m_StaRebornTimesTx4);
	DDX_Control(pDX, 3284, m_StaRebornTimesTx3);
	DDX_Control(pDX, 3278, m_StaRebornTimesTx2);
	DDX_Control(pDX, 3273, m_StaRebornTimesTx1);
	DDX_Control(pDX, 3301, m_StaRebornTimesTi5);
	DDX_Control(pDX, 3292, m_StaRebornTimesTi4);
	DDX_Control(pDX, 3283, m_StaRebornTimesTi3);
	DDX_Control(pDX, 3277, m_StaRebornTimesTi2);
	DDX_Control(pDX, 3272, m_StaRebornTimesTi1);
	DDX_Control(pDX, 3300, m_StaScoreTi5);
	DDX_Control(pDX, 3291, m_StaScoreTi4);
	DDX_Control(pDX, 3282, m_StaScoreTi3);
	DDX_Control(pDX, 3276, m_StaScoreTi2);
	DDX_Control(pDX, 3274, m_StaScoreTi1);
	DDX_Control(pDX, 3303, m_StaQualityTx5);
	DDX_Control(pDX, 3294, m_StaQualityTx4);
	DDX_Control(pDX, 3285, m_StaQualityTx3);
	DDX_Control(pDX, 3279, m_StaQualityTx2);
	DDX_Control(pDX, 3271, m_StaQualityTx1);
	DDX_Control(pDX, 3304, m_StaQualityTi5);
	DDX_Control(pDX, 3295, m_StaQualityTi4);
	DDX_Control(pDX, 3286, m_StaQualityTi3);
	DDX_Control(pDX, 3267, m_StaQualityTi2);
	DDX_Control(pDX, 3266, m_StaQualityTi1);
	DDX_Control(pDX, 2332, m_StaPageNum);
	DDX_Control(pDX, 3305, m_StaNameTx5);
	DDX_Control(pDX, 3296, m_StaNameTx4);
	DDX_Control(pDX, 3287, m_StaNameTx3);
	DDX_Control(pDX, 3268, m_StaNameTx2);
	DDX_Control(pDX, 3265, m_StaNameTx1);
	DDX_Control(pDX, 3306, m_StaNameTi5);
	DDX_Control(pDX, 3297, m_StaNameTi4);
	DDX_Control(pDX, 3288, m_StaNameTi3);
	DDX_Control(pDX, 3269, m_StaNameTi2);
	DDX_Control(pDX, 3264, m_StaNameTi1);
	DDX_Control(pDX, 1186, m_ImgHead5);
	DDX_Control(pDX, 1185, m_ImgHead4);
	DDX_Control(pDX, 1184, m_ImgHead3);
	DDX_Control(pDX, 1183, m_ImgHead2);
	DDX_Control(pDX, 1182, m_ImgHead1);
	DDX_Control(pDX, 3307, m_ImgBg5);
	DDX_Control(pDX, 3298, m_ImgBg4);
	DDX_Control(pDX, 3289, m_ImgBg3);
	DDX_Control(pDX, 3280, m_ImgBg2);
	DDX_Control(pDX, 3263, m_ImgBg1);
	DDX_Control(pDX, 2487, m_BtnUp);
	DDX_Control(pDX, 2488, m_BtnDown);
	DDX_Control(pDX, 3299, m_BtnReborn5);
	DDX_Control(pDX, 3290, m_BtnReborn4);
	DDX_Control(pDX, 3281, m_BtnReborn3);
	DDX_Control(pDX, 3275, m_BtnReborn2);
	DDX_Control(pDX, 3270, m_BtnReborn1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgHuanSheng, CMyDialog)
	ON_BN_CLICKED(2488, OnBtnDown)
	ON_BN_CLICKED(2487, OnBtnUp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

BOOL CDlgHuanSheng::Show()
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

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDown.CWnd::IsWindowEnabled () )
			m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnUp.CWnd::IsWindowEnabled () )
			m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;

		for ( int i = 0; i < HUANSHENG_ROWS; i++ )
		{
			m_pImgBg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaQualityTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaRebornTimesTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnReborn[i]->CWnd::IsWindowEnabled () )
				m_pBtnReborn[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaNameTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaReborned[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaLev[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaPlace[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaPreviewTi[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaPreview[i]->CWnd::IsWindowEnabled () )
			{
				CRect rect ;
				::GetWindowRect ( m_pStaPreview[i]->m_hWnd, rect ) ;
				ScreenToClient ( rect ) ;
				CPoint pos ;
				pos.x = m_Pnt.x + rect.left ;
				pos.y = m_Pnt.y + rect.top ;
				int nValue = m_nPreview[i] ;
				char szNum[256] = { 0 } ;
				sprintf ( szNum, "%d", nValue ) ;
				this->ShowBigNum ( &pos, szNum ) ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "counsellor-sign4", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
					pAni->Show ( 0, pos.x + 3, pos.y + 3 ) ;
				pos.x += 10 ;
				memset ( szNum, 0, sizeof ( szNum ) ) ;
				strcpy ( szNum, "10" ) ;
				this->ShowBigNum ( &pos, szNum ) ;
				pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
					GameDataSetQuery()->GetStr ( 161384 ), EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
					pAni->Show ( 0, pos.x + 3, pos.y + 3 ) ;
				pos.x += 10 ;
				sprintf ( szNum, "%d", nValue + 10 ) ;
				this->ShowBigNum ( &pos, szNum ) ;
			}
		}
		::ShowTipText ( GameDataSetQuery()->GetStr ( 161348 ), m_nTipX, m_nTipY, m_nTipWidth, m_dwTipColor, 0 ) ;
	}
	return true ;
}

void CDlgHuanSheng::ShowBigNum( CPoint* pPos, const char* pszNum )
{
	if ( pszNum == NULL || strlen ( pszNum ) == 0 )
		return ;
	for ( UINT i = 0; i < strlen ( pszNum ); i++ )
	{
		char szAni[128] = { 0 } ;
		sprintf ( szAni, "counsellor-bignum%d", pszNum[i] - '0' ) ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szAni, EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, pPos->x, pPos->y ) ;
		pPos->x += 12 ;
	}
}

LRESULT CDlgHuanSheng::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_nPageAmount = 0 ;
		m_nPage = 0 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgHuanSheng::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(161347));
	m_StaTip.Init(rect.left, rect.top, 2);
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_StaPageNum.Init(rect.left, rect.top);
	m_BtnDown.Init(rect.left, rect.top, "PublicBtnPageR");
	m_BtnUp.Init(rect.left, rect.top, "PublicBtnPageL");

	m_nTipX = strtol(GameDataSetQuery()->GetStr(161380), NULL, 10);
	m_nTipY = strtol(GameDataSetQuery()->GetStr(161381), NULL, 10);
	m_nTipWidth = strtol(GameDataSetQuery()->GetStr(161382), NULL, 10);
	m_dwTipColor = strtol(GameDataSetQuery()->GetStr(161383), NULL, 16);

	for ( int i = 0; i < HUANSHENG_ROWS; i++ )
	{
		m_pImgBg[i]->Init(rect.left, rect.top, "PetGrayBG1", 2, -1, "NULL");
		m_pImgHead[i]->Init(rect.left, rect.top, "", 9, -1, "NULL");
		m_pStaNameTi[i]->Init(rect.left, rect.top);
		m_pStaNameTi[i]->SetFontColor(0);
		m_pStaNameTi[i]->SetWindowText(GameDataSetQuery()->GetStr(161351));
		m_pStaQualityTi[i]->Init(rect.left, rect.top);
		m_pStaQualityTi[i]->SetFontColor(0);
		m_pStaQualityTi[i]->SetWindowText(GameDataSetQuery()->GetStr(161352));
		m_pStaRebornTimesTi[i]->Init(rect.left, rect.top);
		m_pStaRebornTimesTi[i]->SetFontColor(0);
		m_pStaRebornTimesTi[i]->SetWindowText(GameDataSetQuery()->GetStr(161353));
		m_pStaNameTx[i]->Init(rect.left, rect.top);
		m_pStaNameTx[i]->SetFontColor(0xffffff);
		m_pStaQualityTx[i]->Init(rect.left, rect.top);
		m_pStaQualityTx[i]->SetFontColor(0xff0030ff);
		m_pStaRebornTimesTx[i]->Init(rect.left, rect.top);
		m_pStaRebornTimesTx[i]->SetFontColor(0xff0030ff);
		m_pStaScoreTi[i]->Init(rect.left, rect.top);
		m_pStaScoreTi[i]->SetFontColor(0);
		m_pStaScoreTi[i]->SetWindowText(GameDataSetQuery()->GetStr(161365));
		m_pBtnReborn[i]->Init(rect.left, rect.top, "HuanShengBtn", 0, 0, "NULL", 2);
		m_pStaReborned[i]->Init(rect.left, rect.top, 1);
		m_pStaPreview[i]->Init(rect.left, rect.top);
		m_pStaPreviewTi[i]->Init(rect.left, rect.top, 1);
		m_pStaLev[i]->Init(rect.left, rect.top);
		m_pStaLev[i]->SetFontName(1);
		m_pStaLev[i]->SetFontColor(0xff0030ff);
		m_pStaPlace[i]->Init(rect.left, rect.top);
		m_pStaPlace[i]->SetFontName(1);
		m_pStaPlace[i]->SetFontColor(0xff0030ff);
	}

	m_strBg = "counsellor-Dialog1";
	return TRUE;
}

void CDlgHuanSheng::ClearRows()
{
	if ( !m_bCreated )
		return ;
	m_BtnUp.EnableWindow ( false ) ;
	m_BtnDown.EnableWindow ( false ) ;
	m_StaPageNum.SetWindowText ( NULL ) ;
	for ( int i = 0; i < HUANSHENG_ROWS; i++ )
	{
		m_pImgHead[i]->RemoveImage () ;
		m_pStaPreviewTi[i]->RemoveImage () ;
		m_pStaReborned[i]->RemoveImage () ;
		m_pImgBg[i]->RemoveImage () ;
		m_pImgBg[i]->InsertImage ( "PetGrayBG1", 0, 0, 0, 0xff ) ;
		m_pStaNameTx[i]->SetWindowText ( NULL ) ;
		m_pStaQualityTx[i]->SetWindowText ( NULL ) ;
		m_pStaRebornTimesTx[i]->SetWindowText ( NULL ) ;
		m_pStaReborned[i]->SetWindowText ( NULL ) ;
		m_pStaPreview[i]->SetWindowText ( NULL ) ;
		m_pStaLev[i]->SetWindowText ( NULL ) ;
		m_pStaPlace[i]->SetWindowText ( NULL ) ;
		m_pStaPreview[i]->EnableWindow ( false ) ;
		m_pStaScoreTi[i]->EnableWindow ( false ) ;
		m_pBtnReborn[i]->EnableWindow ( false ) ;
	}
	memset ( m_nPreview, 0, sizeof ( m_nPreview ) ) ;
}

void CDlgHuanSheng::Refresh()
{
	this->ClearRows () ;
	m_setItem = *FeatureHubQuery ()->GetItemList1A8 () ;
	if ( m_setItem.size () != 0 )
	{
		int nAmount = m_setItem.size () ;
		if ( nAmount % HUANSHENG_ROWS == 0 )
			m_nPageAmount = nAmount / HUANSHENG_ROWS ;
		else
			m_nPageAmount = nAmount / HUANSHENG_ROWS + 1 ;
		int nStart = m_nPage * HUANSHENG_ROWS ;
		if ( nAmount - nStart > HUANSHENG_ROWS )
			nAmount = nStart + HUANSHENG_ROWS ;
		for ( int i = nStart; i < nAmount; i++ )
		{
			CItem* pItem = m_setItem[i] ;
			int nRow = i % HUANSHENG_ROWS ;
			if ( !pItem )
				continue ;
			m_pImgBg[nRow]->RemoveImage () ;
			m_pImgBg[nRow]->InsertImage ( "PetGoldBG1", 0, 0, 0, 0xff ) ;
			m_pImgHead[nRow]->InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), pItem->IsMonsterDie () ? 0 : 1, 0xff ) ;
			char szText[256] = { 0 } ;
			m_pStaQualityTx[nRow]->SetWindowText ( pItem->GetRankName () ) ;
			OBJID idType = pItem->GetTypeID () ;
			IRoleDataEx* pRoleData = RoleDataQueryEx () ;
			DWORD dwData14 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
			int nMerge = pRoleData->GetMergeInfo ( idType ) + dwData14 ;
			sprintf ( szText, "%d/%d", pItem->GetData274 (), nMerge ) ;
			m_pStaRebornTimesTx[nRow]->SetWindowText ( szText ) ;
			m_pStaNameTx[nRow]->SetWindowText ( pItem->GetMonsterName () ) ;
			if ( IsItemHuanSheng ( pItem ) )
			{
				m_pStaPreviewTi[nRow]->SetPictureID ( "HuanShengEffectInfo" ) ;
				m_nPreview[nRow] = pItem->GetData2B0 () ;
				m_pStaPreview[nRow]->EnableWindow ( true ) ;
			}
			sprintf ( szText, "%d", pItem->GetAmountLimit () ) ;
			m_pStaLev[nRow]->SetWindowText ( szText ) ;
			if ( !IsItemHuanSheng ( pItem ) && IsItemFree ( pItem ) )
				m_pStaReborned[nRow]->SetPictureID ( "PetFreeInfo" ) ;
			if ( IsItemHuanSheng ( pItem ) )
				m_pBtnReborn[nRow]->EnableWindow ( true ) ;
			OBJID idOwner = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData00 : 0 ;
			if ( g_objHero.GetID () == idOwner )
				m_pStaPlace[nRow]->SetWindowText ( GameDataSetQuery()->GetStr ( 127418 ) ) ;
			else
			{
				strcpy ( szText, MyGameDataImpQuery ()->GetDepotNpcName ( idOwner ) ) ;
				m_pStaPlace[nRow]->SetWindowText ( szText ) ;
			}
		}
	}
	m_BtnUp.EnableWindow ( m_nPage + 1 > 1 ) ;
	m_BtnDown.EnableWindow ( m_nPage + 1 < m_nPageAmount ) ;
	if ( m_nPageAmount < m_nPage + 1 )
		m_nPageAmount = m_nPage + 1 ;
	char szPage[256] = { 0 } ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageAmount ) ;
	m_StaPageNum.SetWindowText ( szPage ) ;
}

BOOL CDlgHuanSheng::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0; i < HUANSHENG_ROWS; i++ )
		{
			if ( m_pBtnReborn[i] && m_pBtnReborn[i]->IsMouseFocus () )
			{
				int nIndex = m_nPage * HUANSHENG_ROWS + i ;
				if ( nIndex >= 0 && ( UINT )nIndex < m_setItem.size () )
				{
					CItem* pItem = m_setItem[nIndex] ;
					if ( pItem )
					{
						if ( !pItem->IsMonsterDie () && pItem->GetWarGhostExp () > 0 )
							::PostCmd ( CMD_NORMAL + 635, pItem->GetID () ) ;
						else
							::PostCmd ( CMD_NORMAL + 197, 143462 ) ;
						break ;
					}
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgHuanSheng::OnBtnDown()
{
	if ( m_nPage + 1 < m_nPageAmount )
	{
		m_nPage = m_nPage + 1 ;
		this->Refresh () ;
	}
}

void CDlgHuanSheng::OnBtnUp()
{
	if ( m_nPage > 0 )
	{
		m_nPage = m_nPage - 1 ;
		this->Refresh () ;
	}
}

void CDlgHuanSheng::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgHuanSheng::OnBtnHelp()
{
}
