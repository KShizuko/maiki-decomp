#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterScoreQuality.h"
#include "Hero.h"
#include "Msg2050.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMonsterScoreQuality::CDlgMonsterScoreQuality(CWnd* pParent )
	: CMyDialog(CDlgMonsterScoreQuality::IDD, pParent)
{
	m_nIndex = 0 ;
	m_idItem = 0 ;
	m_nSource = 0 ;
}


void CDlgMonsterScoreQuality::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2103, m_StaRefineScore);
	DDX_Control(pDX, 2372, m_StaTRefineScore);
	DDX_Control(pDX, 2104, m_StaRefine);
	DDX_Control(pDX, 2076, m_StaTRefine);
	DDX_Control(pDX, 2075, m_StaAffinity);
	DDX_Control(pDX, 2102, m_StaAffinityScore);
	DDX_Control(pDX, 2101, m_StaTAffinityScore);
	DDX_Control(pDX, 2074, m_StaTAffinity);
	DDX_Control(pDX, 2145, m_BtnExit);
	DDX_Control(pDX, 2095, m_StaTRace);
	DDX_Control(pDX, 2077, m_StaTotal);
	DDX_Control(pDX, 2069, m_StaTTotal);
	DDX_Control(pDX, 2100, m_StaTalentScore);
	DDX_Control(pDX, 2068, m_StaTTalent);
	DDX_Control(pDX, 2087, m_StaRebirthScore);
	DDX_Control(pDX, 2065, m_StaTRebirth);
	DDX_Control(pDX, 2085, m_StaRareScore);
	DDX_Control(pDX, 2063, m_StaTRare);
	DDX_Control(pDX, 2070, m_StaTQuality);
	DDX_Control(pDX, 2062, m_StaTName);
	DDX_Control(pDX, 2086, m_StaLuckScore);
	DDX_Control(pDX, 2064, m_StaTLuck);
	DDX_Control(pDX, 2092, m_StaTLevel);
	DDX_Control(pDX, 2094, m_StaTIdent);
	DDX_Control(pDX, 2088, m_StaGrowScore);
	DDX_Control(pDX, 2066, m_StaTGrow);
	DDX_Control(pDX, 2099, m_StaBaseScore);
	DDX_Control(pDX, 2067, m_StaTBase);
	DDX_Control(pDX, 2098, m_BtnDetail2);
	DDX_Control(pDX, 2090, m_BtnDetail1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2096, m_StaRace);
	DDX_Control(pDX, 2371, m_StaTTalentScore);
	DDX_Control(pDX, 2073, m_StaRebirth);
	DDX_Control(pDX, 2081, m_StaTRebirthScore);
	DDX_Control(pDX, 2071, m_StaRare);
	DDX_Control(pDX, 2079, m_StaTRareScore);
	DDX_Control(pDX, 2078, m_StaQuality);
	DDX_Control(pDX, 2089, m_StaName);
	DDX_Control(pDX, 2072, m_StaLuck);
	DDX_Control(pDX, 2080, m_StaTLuckScore);
	DDX_Control(pDX, 2093, m_StaLevel);
	DDX_Control(pDX, 2097, m_StaIdent);
	DDX_Control(pDX, 2083, m_StaTBaseScore);
	DDX_Control(pDX, 2082, m_StaTGrowScore);
	DDX_Control(pDX, 2091, m_StaTitle);
}

BEGIN_MESSAGE_MAP(CDlgMonsterScoreQuality, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2090, OnBtnDetail1)
	ON_BN_CLICKED(2098, OnBtnDetail2)
	ON_BN_CLICKED(2145, OnBtnExit)
END_MESSAGE_MAP()

void CDlgMonsterScoreQuality::OnBtnClose()
{
	CDlgMonsterScoreQuality::HidePages () ;
	CDlgMonsterScoreQuality::EnableWindow ( false ) ;
}

void CDlgMonsterScoreQuality::OnBtnHelp()
{
}

void CDlgMonsterScoreQuality::OnBtnDetail1()
{
	CDlgMonsterScoreQuality::EnableWindow ( false ) ;
	m_DlgScoreGrow.EnableWindow ( true ) ;
	m_DlgScoreGrow.ResetMonster () ;
	m_DlgScoreGrow.SetMonster ( m_idItem, m_nSource, m_nIndex ) ;
}

void CDlgMonsterScoreQuality::OnBtnDetail2()
{
	CDlgMonsterScoreQuality::EnableWindow ( false ) ;
	m_DlgScoreBase.EnableWindow ( true ) ;
	m_DlgScoreBase.ResetMonster () ;
	m_DlgScoreBase.SetMonster ( m_idItem, m_nSource, m_nIndex ) ;
}

BOOL CDlgMonsterScoreQuality::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterScoreQuality::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnExit.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140107 ) ) ;
	m_BtnDetail1.Init ( rect.left, rect.top, "PetDetail" ) ;
	m_BtnDetail2.Init ( rect.left, rect.top, "PetDetail" ) ;
	m_StaTTalent.Init ( rect.left, rect.top, 3 ) ;
	m_StaTTalentScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTalentScore.Init ( rect.left, rect.top ) ;
	m_StaTTalent.SetWindowText ( GameDataSetQuery()->GetStr ( 140114 ) ) ;
	m_StaTTalentScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTRebirth.Init ( rect.left, rect.top, 3 ) ;
	m_StaRebirth.Init ( rect.left, rect.top ) ;
	m_StaTRebirthScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaRebirthScore.Init ( rect.left, rect.top ) ;
	m_StaTRebirth.SetWindowText ( GameDataSetQuery()->GetStr ( 140111 ) ) ;
	m_StaTRebirthScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTAffinity.Init ( rect.left, rect.top, 3 ) ;
	m_StaAffinity.Init ( rect.left, rect.top ) ;
	m_StaTAffinityScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaAffinityScore.Init ( rect.left, rect.top ) ;
	m_StaTAffinity.SetWindowText ( GameDataSetQuery()->GetStr ( 140119 ) ) ;
	m_StaTAffinityScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTRare.Init ( rect.left, rect.top, 3 ) ;
	m_StaRare.Init ( rect.left, rect.top ) ;
	m_StaTRareScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaRareScore.Init ( rect.left, rect.top ) ;
	m_StaTRare.SetWindowText ( GameDataSetQuery()->GetStr ( 140109 ) ) ;
	m_StaTRareScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTLuck.Init ( rect.left, rect.top, 3 ) ;
	m_StaLuck.Init ( rect.left, rect.top ) ;
	m_StaTLuckScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaLuckScore.Init ( rect.left, rect.top ) ;
	m_StaTLuck.SetWindowText ( GameDataSetQuery()->GetStr ( 140110 ) ) ;
	m_StaTLuckScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTGrowScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaGrowScore.Init ( rect.left, rect.top ) ;
	m_StaTGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 140112 ) ) ;
	m_StaTGrowScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTBase.Init ( rect.left, rect.top, 3 ) ;
	m_StaTBaseScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaBaseScore.Init ( rect.left, rect.top ) ;
	m_StaTBase.SetWindowText ( GameDataSetQuery()->GetStr ( 140113 ) ) ;
	m_StaTBaseScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaTName.SetWindowText ( GameDataSetQuery()->GetStr ( 140108 ) ) ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 140103 ) ) ;
	m_StaTIdent.Init ( rect.left, rect.top, 3 ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaTIdent.SetWindowText ( GameDataSetQuery()->GetStr ( 140101 ) ) ;
	m_StaTRace.Init ( rect.left, rect.top, 3 ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaTRace.SetWindowText ( GameDataSetQuery()->GetStr ( 140106 ) ) ;
	m_StaTQuality.Init ( rect.left, rect.top, 3 ) ;
	m_StaQuality.Init ( rect.left, rect.top ) ;
	m_StaTQuality.SetWindowText ( GameDataSetQuery()->GetStr ( 140117 ) ) ;
	m_StaTTotal.Init ( rect.left, rect.top, 3 ) ;
	m_StaTotal.Init ( rect.left, rect.top ) ;
	m_StaTTotal.SetWindowText ( GameDataSetQuery()->GetStr ( 140116 ) ) ;
	m_StaTRefine.Init ( rect.left, rect.top, 3 ) ;
	m_StaRefine.Init ( rect.left, rect.top ) ;
	m_StaTRefine.SetWindowText ( GameDataSetQuery()->GetStr ( 127770 ) ) ;
	m_StaTRefineScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaRefineScore.Init ( rect.left, rect.top ) ;
	m_StaTRefineScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_DlgScoreBase.Register ( CDlgMonsterScoreBase::IDD, CDlgMonsterScoreQuality::GetParent (), 0, 0 ) ;
	m_DlgScoreBase.ShowWindow ( SW_SHOW ) ;
	m_DlgScoreBase.EnableWindow ( false ) ;
	m_DlgScoreGrow.Register ( CDlgMonsterScoreGrow::IDD, CDlgMonsterScoreQuality::GetParent (), 2, 0 ) ;
	m_DlgScoreGrow.ShowWindow ( SW_SHOW ) ;
	m_DlgScoreGrow.EnableWindow ( false ) ;
	m_DlgScoreBase.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgScoreGrow.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	CDlgMonsterScoreQuality::ResetMonster () ;
	m_strBg = "PetBG" ;
	return TRUE;
}

LRESULT CDlgMonsterScoreQuality::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			m_DlgScoreBase.EnableWindow ( false ) ;
			m_DlgScoreGrow.EnableWindow ( false ) ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgMonsterScoreQuality::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterScoreQuality::OnBtnExit()
{
	CDlgMonsterScoreQuality::OnBtnClose () ;
}

void CDlgMonsterScoreQuality::ResetMonster()
{
	m_StaTalentScore.SetWindowText ( "" ) ;
	m_StaRebirth.SetWindowText ( "" ) ;
	m_StaRebirthScore.SetWindowText ( "" ) ;
	m_StaRare.SetWindowText ( "" ) ;
	m_StaRareScore.SetWindowText ( "" ) ;
	m_StaLuck.SetWindowText ( "" ) ;
	m_StaLuckScore.SetWindowText ( "" ) ;
	m_StaGrowScore.SetWindowText ( "" ) ;
	m_StaBaseScore.SetWindowText ( "" ) ;
	m_StaName.SetWindowText ( "" ) ;
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaIdent.SetWindowText ( "" ) ;
	m_StaRace.SetWindowText ( "" ) ;
	m_StaQuality.SetWindowText ( "" ) ;
	m_StaTotal.SetWindowText ( "" ) ;
	m_StaAffinity.SetWindowText ( "" ) ;
	m_StaAffinityScore.SetWindowText ( "" ) ;
}

BOOL CDlgMonsterScoreQuality::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDetail2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDetail1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTTalent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTTalentScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTalentScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRebirth.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRebirth.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRebirthScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRebirthScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAffinity.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAffinityScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAffinityScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAffinity.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRare.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRare.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRareScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRareScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLuck.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLuck.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLuckScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLuckScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTGrow.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTGrowScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGrowScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTBase.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTBaseScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBaseScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRefine.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRefine.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRefineScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRefineScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTQuality.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaQuality.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTTotal.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTotal.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgMonsterScoreQuality::SetMonster(OBJID idItem, int nSource, int nIndex)
{
	if ( !m_bCreated )
		return ;
	CDlgMonsterScoreQuality::ResetMonster () ;
	m_nIndex = nIndex ;
	m_idItem = idItem ;
	m_nSource = nSource ;
	DWORD* pScore = g_objHero.GetMsg2050Data ( 0 ) ;
	if ( nSource == 3 )
		pScore = g_objHero.GetMsg2050Data ( idItem ) ;
	CItem* pItem = NULL ;
	if ( idItem != 0 )
		pItem = g_objHero.GetItemBySource ( idItem, nSource ) ;
	if ( pItem == NULL )
	{
		pItem = g_objHero.GetListItem ( nIndex, nSource ) ;
		if ( pItem == NULL )
			return ;
	}
	if ( pScore == NULL )
		return ;
	char szText[256] ;
	m_StaTalentScore.SetWindowText ( "0" ) ;
	_itoa ( pItem->GetData274 (), szText, 10 ) ;
	m_StaRebirth.SetWindowText ( szText ) ;
	_itoa ( pScore[18], szText, 10 ) ;
	m_StaRebirthScore.SetWindowText ( szText ) ;
	m_StaRare.SetWindowText ( "" ) ;
	_itoa ( pScore[16], szText, 10 ) ;
	m_StaRareScore.SetWindowText ( szText ) ;
	_itoa ( pItem->GetTypeLuck (), szText, 10 ) ;
	m_StaLuck.SetWindowText ( szText ) ;
	_itoa ( pScore[15], szText, 10 ) ;
	m_StaLuckScore.SetWindowText ( szText ) ;
	m_StaAffinity.SetWindowText ( GameDataSetQuery()->GetStr ( 140119 + pItem->GetGem1 () ) ) ;
	_itoa ( pScore[14], szText, 10 ) ;
	m_StaAffinityScore.SetWindowText ( szText ) ;
	int nGrowScore = pScore[13] + pScore[11] + pScore[9] + pScore[7] + pScore[5] + pScore[3] + pScore[1] ;
	_itoa ( nGrowScore, szText, 10 ) ;
	m_StaGrowScore.SetWindowText ( szText ) ;
	int nBaseScore = pScore[12] + pScore[10] + pScore[8] + pScore[6] + pScore[4] + pScore[2] + pScore[0] ;
	_itoa ( nBaseScore, szText, 10 ) ;
	m_StaBaseScore.SetWindowText ( szText ) ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	m_StaRace.SetWindowText ( pItem->GetName () ) ;
	char szLevel[255] = "" ;
	_itoa ( pItem->GetAmountLimit (), szLevel, 10 ) ;
	m_StaLevel.SetWindowText ( szLevel ) ;
	DWORD dwIdent = pItem->GetData2AC () ;
	sprintf ( szLevel, "%d", dwIdent ) ;
	if ( dwIdent == 0 )
		sprintf ( szLevel, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
	m_StaIdent.SetWindowText ( szLevel ) ;
	_itoa ( pItem->GetData0B4 (), szLevel, 10 ) ;
	m_StaRefine.SetWindowText ( szLevel ) ;
	_itoa ( pScore[19], szLevel, 10 ) ;
	m_StaRefineScore.SetWindowText ( szLevel ) ;
	m_StaQuality.SetWindowText ( pItem->GetRankName () ) ;
	_itoa ( pScore[19] + pScore[16] + pScore[15] + nBaseScore + nGrowScore + pScore[18] + pScore[14], szText, 10 ) ;
	m_StaTotal.SetWindowText ( szText ) ;
}

void CDlgMonsterScoreQuality::HidePages()
{
	m_DlgScoreBase.EnableWindow ( false ) ;
	m_DlgScoreGrow.EnableWindow ( false ) ;
}
