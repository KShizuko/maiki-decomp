#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterScoreGrow.h"
#include "DlgMonsterScoreQuality.h"
#include "Hero.h"
#include "Msg2050.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	SCG_COLOR_TEXT		= 0xC69608 ;
const int	SCG_FONT_SIZE		= 14 ;

CDlgMonsterScoreGrow::CDlgMonsterScoreGrow(CWnd* pParent )
	: CMyDialog(CDlgMonsterScoreGrow::IDD, pParent)
{
}


void CDlgMonsterScoreGrow::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2144, m_BtnExit);
	DDX_Control(pDX, 2109, m_StaPDefScore);
	DDX_Control(pDX, 2108, m_StaTPDefScore);
	DDX_Control(pDX, 2103, m_StaMinPAtkScore);
	DDX_Control(pDX, 2102, m_StaTMinPAtkScore);
	DDX_Control(pDX, 2111, m_StaMinMAtkScore);
	DDX_Control(pDX, 2110, m_StaTMinMAtkScore);
	DDX_Control(pDX, 2105, m_StaMaxPAtkScore);
	DDX_Control(pDX, 2104, m_StaTMaxPAtkScore);
	DDX_Control(pDX, 2113, m_StaMaxMAtkScore);
	DDX_Control(pDX, 2112, m_StaTMaxMAtkScore);
	DDX_Control(pDX, 2115, m_StaMDefScore);
	DDX_Control(pDX, 2114, m_StaTMDefScore);
	DDX_Control(pDX, 2107, m_StaLifeScore);
	DDX_Control(pDX, 2106, m_StaTLifeScore);
	DDX_Control(pDX, 2096, m_StaRace);
	DDX_Control(pDX, 2095, m_StaTRace);
	DDX_Control(pDX, 2089, m_StaName);
	DDX_Control(pDX, 2062, m_StaTName);
	DDX_Control(pDX, 2093, m_StaLevel);
	DDX_Control(pDX, 2092, m_StaTLevel);
	DDX_Control(pDX, 2097, m_StaIdent);
	DDX_Control(pDX, 2094, m_StaTIdent);
	DDX_Control(pDX, 2064, m_StaTMinor);
	DDX_Control(pDX, 2063, m_StaTMain);
	DDX_Control(pDX, 2072, m_StaPDefGrow);
	DDX_Control(pDX, 2071, m_StaTPDefGrow);
	DDX_Control(pDX, 2066, m_StaMinPAtkGrow);
	DDX_Control(pDX, 2065, m_StaTMinPAtkGrow);
	DDX_Control(pDX, 2074, m_StaMinMAtkGrow);
	DDX_Control(pDX, 2073, m_StaTMinMAtkGrow);
	DDX_Control(pDX, 2076, m_StaMaxMAtkGrow);
	DDX_Control(pDX, 2075, m_StaTMaxMAtkGrow);
	DDX_Control(pDX, 2068, m_StaMaxPAtkGrow);
	DDX_Control(pDX, 2067, m_StaTMaxPAtkGrow);
	DDX_Control(pDX, 2078, m_StaMDefGrow);
	DDX_Control(pDX, 2077, m_StaTMDefGrow);
	DDX_Control(pDX, 2070, m_StaLifeGrow);
	DDX_Control(pDX, 2069, m_StaTLifeGrow);
	DDX_Control(pDX, 2101, m_StaTitle);
	DDX_Control(pDX, 1115, m_BtnPageR);
	DDX_Control(pDX, 1114, m_BtnPageL);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgMonsterScoreGrow, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnPageL)
	ON_BN_CLICKED(1115, OnBtnPageR)
	ON_BN_CLICKED(2144, OnBtnExit)
END_MESSAGE_MAP()

void CDlgMonsterScoreGrow::OnBtnClose()
{
	CDlgMonsterScoreGrow::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x277, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgMonsterScoreGrow::OnBtnHelp()
{
}

void CDlgMonsterScoreGrow::OnBtnPageL()
{
	CDlgMonsterScoreGrow::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x276, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgMonsterScoreGrow::OnBtnPageR()
{
	CDlgMonsterScoreGrow::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x275, 0 ) ;
	EnableWindow ( false ) ;
}

LRESULT CDlgMonsterScoreGrow::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgMonsterScoreGrow::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterScoreGrow::OnBtnExit()
{
	CDlgMonsterScoreGrow::OnBtnClose () ;
}

BOOL CDlgMonsterScoreGrow::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterScoreGrow::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnExit.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140130 ) ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_StaTPDefScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTPDefScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaPDefScore.Init ( rect.left, rect.top ) ;
	m_StaMinPAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMinPAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinPAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMinMAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMinMAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinMAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMaxPAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMaxPAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxPAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMaxMAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMaxMAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxMAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMDefScore.Init ( rect.left, rect.top ) ;
	m_StaTMDefScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMDefScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaLifeScore.Init ( rect.left, rect.top ) ;
	m_StaTLifeScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaTRace.Init ( rect.left, rect.top, 3 ) ;
	m_StaTRace.SetWindowText ( GameDataSetQuery()->GetStr ( 140106 ) ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaTName.Init ( rect.left, rect.top, 3 ) ;
	m_StaTName.SetWindowText ( GameDataSetQuery()->GetStr ( 140108 ) ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 140103 ) ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaTIdent.Init ( rect.left, rect.top, 3 ) ;
	m_StaTIdent.SetWindowText ( GameDataSetQuery()->GetStr ( 140101 ) ) ;
	m_StaTMinor.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinor.SetWindowText ( GameDataSetQuery()->GetStr ( 140131 ) ) ;
	m_StaTMain.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMain.SetWindowText ( GameDataSetQuery()->GetStr ( 140134 ) ) ;
	m_StaPDefGrow.Init ( rect.left, rect.top ) ;
	m_StaTPDefGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTPDefGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140136 ) ) ;
	m_StaMinMAtkGrow.Init ( rect.left, rect.top ) ;
	m_StaTMinMAtkGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinMAtkGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140137 ) ) ;
	m_StaMaxMAtkGrow.Init ( rect.left, rect.top ) ;
	m_StaTMaxMAtkGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxMAtkGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140138 ) ) ;
	m_StaMaxPAtkGrow.Init ( rect.left, rect.top ) ;
	m_StaTMaxPAtkGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxPAtkGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140133 ) ) ;
	m_StaMinPAtkGrow.Init ( rect.left, rect.top ) ;
	m_StaTMinPAtkGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinPAtkGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140132 ) ) ;
	m_StaMDefGrow.Init ( rect.left, rect.top ) ;
	m_StaTMDefGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMDefGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140139 ) ) ;
	m_StaLifeGrow.Init ( rect.left, rect.top ) ;
	m_StaTLifeGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140135 ) ) ;
	CDlgMonsterScoreGrow::ResetMonster () ;
	m_strBg = "PetBG" ;
	return TRUE;
}

BOOL CDlgMonsterScoreGrow::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rc ;
	m_StaTMain.GetWindowRect ( rc ) ;
	CDlgMonsterScoreGrow::ScreenToClient ( rc ) ;
	char szFont[32] = "" ;
	strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nShowY = m_Pnt.y + rc.top ;
	CMyBitmap::ShowString ( rc.left + m_Pnt.x, rc.top + m_Pnt.y, SCG_COLOR_TEXT, GameDataSetQuery()->GetStr ( 140131 ), szFont, SCG_FONT_SIZE ) ;
	int nLine = sizeFont.iHeight * 2 ;
	nShowY += nLine + 5 ;
	int nShowX = rc.left + m_Pnt.x ;
	char szNum[12] ;
	int i ;
	for ( i = 0; i < 7; i++ )
	{
		if ( m_bMainAttr[i] )
		{
			CMyBitmap::ShowString ( nShowX, nShowY, SCG_COLOR_TEXT, m_szRowName[i], szFont, SCG_FONT_SIZE ) ;
			CMyBitmap::ShowString ( nShowX + 0xAA, nShowY, SCG_COLOR_TEXT, GameDataSetQuery()->GetStr ( 140115 ), szFont, SCG_FONT_SIZE ) ;
			sprintf ( szNum, "%0.3f", m_fGrowRate[i] ) ;
			CMyBitmap::ShowString ( nShowX + 0x6E, nShowY, 0xffffffff, szNum ) ;
			sprintf ( szNum, "%d", m_dwScore[i] ) ;
			CMyBitmap::ShowString ( nShowX + 0xE6, nShowY, 0xffffffff, szNum ) ;
			nShowY += nLine ;
		}
	}
	nShowY += nLine + 8 ;
	CMyBitmap::ShowString ( rc.left + m_Pnt.x, nShowY, SCG_COLOR_TEXT, GameDataSetQuery()->GetStr ( 140134 ), szFont, SCG_FONT_SIZE ) ;
	nShowY += nLine + 5 ;
	for ( i = 0; i < 7; i++ )
	{
		if ( !m_bMainAttr[i] )
		{
			CMyBitmap::ShowString ( nShowX, nShowY, SCG_COLOR_TEXT, m_szRowName[i], szFont, SCG_FONT_SIZE ) ;
			CMyBitmap::ShowString ( nShowX + 0xAA, nShowY, SCG_COLOR_TEXT, GameDataSetQuery()->GetStr ( 140115 ), szFont, SCG_FONT_SIZE ) ;
			sprintf ( szNum, "%0.3f", m_fGrowRate[i] ) ;
			CMyBitmap::ShowString ( nShowX + 0x6E, nShowY, 0xffffffff, szNum ) ;
			sprintf ( szNum, "%d", m_dwScore[i] ) ;
			CMyBitmap::ShowString ( nShowX + 0xE6, nShowY, 0xffffffff, szNum ) ;
			nShowY += nLine ;
		}
	}
	BOOL bTip = false ;
	char szTip[256] = { 0 } ;
	CRect rcBtn ;
	if ( m_BtnPageL.IsMouseFocus () )
	{
		bTip = true ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 140107 ) ) ;
		m_BtnPageL.GetWindowRect ( rcBtn ) ;
	}
	if ( m_BtnPageR.IsMouseFocus () )
	{
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 140148 ) ) ;
		m_BtnPageR.GetWindowRect ( rcBtn ) ;
	}
	else if ( !bTip )
		return true ;
	CDlgMonsterScoreGrow::ScreenToClient ( rcBtn ) ;
	int nTipY = rcBtn.top + m_Pnt.y ;
	int nTipX = rcBtn.right + m_Pnt.x ;
	CMySize sizeTip ;
	CMyBitmap::GetFontSize ( sizeTip ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
		if ( pFrame != NULL )
		{
			CRect rcSrc ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
			pAni->ShowEx ( 0, nTipX - 2, nTipY - 2, rcSrc, strlen ( szTip ) * sizeTip.iWidth + 4, sizeTip.iHeight + 4 ) ;
		}
	}
	CMyBitmap::ShowString ( nTipX, nTipY, 0xffffffff, szTip ) ;
	return true ;
}

void CDlgMonsterScoreGrow::SetMonster(OBJID idItem, int nSource, int nIndex)
{
	if ( !m_bCreated )
		return ;
	CItem* pItem = NULL ;
	if ( idItem != 0 )
		pItem = g_objHero.GetItemBySource ( idItem, nSource ) ;
	if ( pItem == NULL )
	{
		pItem = g_objHero.GetListItem ( nIndex, nSource ) ;
		if ( pItem == NULL )
			return ;
	}
	char szText[256] ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	m_StaRace.SetWindowText ( pItem->GetName () ) ;
	_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
	m_StaLevel.SetWindowText ( szText ) ;
	DWORD dwIdent = pItem->GetData2AC () ;
	sprintf ( szText, "%d", dwIdent ) ;
	if ( dwIdent == 0 )
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
	m_StaIdent.SetWindowText ( szText ) ;
	DWORD* pScore = g_objHero.GetMsg2050Data ( 0 ) ;
	if ( nSource == 3 )
		pScore = g_objHero.GetMsg2050Data ( idItem ) ;
	memset ( m_bMainAttr, 0, sizeof ( m_bMainAttr ) ) ;
	if ( pScore != NULL )
	{
		m_bMainAttr[0] = pScore[20] & 1 ;
		m_bMainAttr[2] = pScore[20] & 2 ;
		m_bMainAttr[1] = m_bMainAttr[2] ;
		m_bMainAttr[4] = pScore[20] & 8 ;
		m_bMainAttr[3] = m_bMainAttr[4] ;
		m_bMainAttr[5] = pScore[20] & 4 ;
		m_bMainAttr[6] = pScore[20] & 0x10 ;
		m_fGrowRate[0] = (int)pItem->GetData2D6 ( 4 ) * 0.01f ;
		m_fGrowRate[1] = (int)pItem->GetData2D6 ( 0 ) * 0.001f ;
		m_fGrowRate[2] = (int)pItem->GetData2D6 ( 1 ) * 0.001f ;
		m_fGrowRate[3] = (int)pItem->GetData2D6 ( 2 ) * 0.001f ;
		m_fGrowRate[4] = (int)pItem->GetData2D6 ( 3 ) * 0.001f ;
		m_fGrowRate[5] = (int)pItem->GetData2D6 ( 5 ) * 0.001f ;
		m_fGrowRate[6] = (int)pItem->GetData2D6 ( 6 ) * 0.001f ;
		m_dwScore[0] = pScore[1] ;
		m_dwScore[1] = pScore[3] ;
		m_dwScore[2] = pScore[5] ;
		m_dwScore[3] = pScore[9] ;
		m_dwScore[4] = pScore[11] ;
		m_dwScore[5] = pScore[7] ;
		m_dwScore[6] = pScore[13] ;
	}
	sprintf ( m_szRowName[0], "%s", GameDataSetQuery()->GetStr ( 140135 ) ) ;
	sprintf ( m_szRowName[1], "%s", GameDataSetQuery()->GetStr ( 140132 ) ) ;
	sprintf ( m_szRowName[2], "%s", GameDataSetQuery()->GetStr ( 140133 ) ) ;
	sprintf ( m_szRowName[3], "%s", GameDataSetQuery()->GetStr ( 140137 ) ) ;
	sprintf ( m_szRowName[4], "%s", GameDataSetQuery()->GetStr ( 140138 ) ) ;
	sprintf ( m_szRowName[5], "%s", GameDataSetQuery()->GetStr ( 140136 ) ) ;
	sprintf ( m_szRowName[6], "%s", GameDataSetQuery()->GetStr ( 140139 ) ) ;
}

void CDlgMonsterScoreGrow::ResetMonster()
{
	if ( !m_bCreated )
		return ;
	m_StaPDefScore.SetWindowText ( "" ) ;
	m_StaMinPAtkScore.SetWindowText ( "" ) ;
	m_StaMinMAtkScore.SetWindowText ( "" ) ;
	m_StaMaxPAtkScore.SetWindowText ( "" ) ;
	m_StaMaxMAtkScore.SetWindowText ( "" ) ;
	m_StaMDefScore.SetWindowText ( "" ) ;
	m_StaLifeScore.SetWindowText ( "" ) ;
	m_StaRace.SetWindowText ( "" ) ;
	m_StaName.SetWindowText ( "" ) ;
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaIdent.SetWindowText ( "" ) ;
	m_StaPDefGrow.SetWindowText ( "" ) ;
	m_StaMinPAtkGrow.SetWindowText ( "" ) ;
	m_StaMinMAtkGrow.SetWindowText ( "" ) ;
	m_StaMaxMAtkGrow.SetWindowText ( "" ) ;
	m_StaMaxPAtkGrow.SetWindowText ( "" ) ;
	m_StaMDefGrow.SetWindowText ( "" ) ;
	m_StaLifeGrow.SetWindowText ( "" ) ;
}
