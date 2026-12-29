#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterScoreBase.h"
#include "DlgMonsterScoreQuality.h"
#include "Hero.h"
#include "Msg2050.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMonsterScoreBase::CDlgMonsterScoreBase(CWnd* pParent )
	: CMyDialog(CDlgMonsterScoreBase::IDD, pParent)
{
}


void CDlgMonsterScoreBase::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2143, m_BtnExit);
	DDX_Control(pDX, 2128, m_StaPDefScore);
	DDX_Control(pDX, 2127, m_StaTPDefScore);
	DDX_Control(pDX, 2120, m_StaMinPAtkScore);
	DDX_Control(pDX, 2119, m_StaTMinPAtkScore);
	DDX_Control(pDX, 2132, m_StaMinMAtkScore);
	DDX_Control(pDX, 2131, m_StaTMinMAtkScore);
	DDX_Control(pDX, 2124, m_StaMaxPAtkScore);
	DDX_Control(pDX, 2123, m_StaTMaxPAtkScore);
	DDX_Control(pDX, 2136, m_StaMaxMAtkScore);
	DDX_Control(pDX, 2135, m_StaTMaxMAtkScore);
	DDX_Control(pDX, 2139, m_StaTMDefScore);
	DDX_Control(pDX, 2140, m_StaMDefScore);
	DDX_Control(pDX, 2116, m_StaLifeScore);
	DDX_Control(pDX, 2115, m_StaTLifeScore);
	DDX_Control(pDX, 2111, m_StaRace);
	DDX_Control(pDX, 2110, m_StaTRace);
	DDX_Control(pDX, 2126, m_StaPDef);
	DDX_Control(pDX, 2125, m_StaTPDef);
	DDX_Control(pDX, 2105, m_StaName);
	DDX_Control(pDX, 2104, m_StaTName);
	DDX_Control(pDX, 2118, m_StaMinPAtk);
	DDX_Control(pDX, 2117, m_StaTMinPAtk);
	DDX_Control(pDX, 2130, m_StaMinMAtk);
	DDX_Control(pDX, 2129, m_StaTMinMAtk);
	DDX_Control(pDX, 2122, m_StaMaxPAtk);
	DDX_Control(pDX, 2121, m_StaTMaxPAtk);
	DDX_Control(pDX, 2134, m_StaMaxMAtk);
	DDX_Control(pDX, 2133, m_StaTMaxMAtk);
	DDX_Control(pDX, 2138, m_StaMDef);
	DDX_Control(pDX, 2137, m_StaTMDef);
	DDX_Control(pDX, 2114, m_StaLife);
	DDX_Control(pDX, 2113, m_StaTLife);
	DDX_Control(pDX, 2109, m_StaLevel);
	DDX_Control(pDX, 2108, m_StaTLevel);
	DDX_Control(pDX, 2107, m_StaIdent);
	DDX_Control(pDX, 2106, m_StaTIdent);
	DDX_Control(pDX, 2112, m_StaTBase);
	DDX_Control(pDX, 2103, m_StaTitle);
	DDX_Control(pDX, 2142, m_BtnPageR);
	DDX_Control(pDX, 2141, m_BtnPageL);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgMonsterScoreBase, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2141, OnBtnPageL)
	ON_BN_CLICKED(2142, OnBtnPageR)
	ON_BN_CLICKED(2143, OnBtnExit)
END_MESSAGE_MAP()

void CDlgMonsterScoreBase::OnBtnClose()
{
	CDlgMonsterScoreBase::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x277, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgMonsterScoreBase::OnBtnHelp()
{
}

void CDlgMonsterScoreBase::OnBtnPageL()
{
	CDlgMonsterScoreBase::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x274, 0 ) ;
	CDlgMonsterScoreBase::EnableWindow ( false ) ;
}

void CDlgMonsterScoreBase::OnBtnPageR()
{
	CDlgMonsterScoreBase::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x276, 0 ) ;
	CDlgMonsterScoreBase::EnableWindow ( false ) ;
}

LRESULT CDlgMonsterScoreBase::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgMonsterScoreBase::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMonsterScoreBase::OnBtnExit()
{
	CDlgMonsterScoreBase::OnBtnClose () ;
}

BOOL CDlgMonsterScoreBase::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterScoreBase::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnExit.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140148 ) ) ;
	m_StaTBase.Init ( rect.left, rect.top, 3 ) ;
	m_StaTBase.SetWindowText ( GameDataSetQuery()->GetStr ( 140140 ) ) ;
	m_StaPDefScore.Init ( rect.left, rect.top ) ;
	m_StaTPDefScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTPDefScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMinPAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMinPAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinPAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMaxPAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMaxPAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxPAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMinMAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMinMAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinMAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMaxMAtkScore.Init ( rect.left, rect.top ) ;
	m_StaTMaxMAtkScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxMAtkScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaTMDefScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMDefScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaMDefScore.Init ( rect.left, rect.top ) ;
	m_StaLifeScore.Init ( rect.left, rect.top ) ;
	m_StaTLifeScore.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeScore.SetWindowText ( GameDataSetQuery()->GetStr ( 140115 ) ) ;
	m_StaPDef.Init ( rect.left, rect.top ) ;
	m_StaTPDef.Init ( rect.left, rect.top, 3 ) ;
	m_StaTPDef.SetWindowText ( GameDataSetQuery()->GetStr ( 140144 ) ) ;
	m_StaMinPAtk.Init ( rect.left, rect.top ) ;
	m_StaTMinPAtk.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinPAtk.SetWindowText ( GameDataSetQuery()->GetStr ( 140142 ) ) ;
	m_StaMinMAtk.Init ( rect.left, rect.top ) ;
	m_StaTMinMAtk.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMinMAtk.SetWindowText ( GameDataSetQuery()->GetStr ( 140145 ) ) ;
	m_StaMaxPAtk.Init ( rect.left, rect.top ) ;
	m_StaTMaxPAtk.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxPAtk.SetWindowText ( GameDataSetQuery()->GetStr ( 140143 ) ) ;
	m_StaMaxMAtk.Init ( rect.left, rect.top ) ;
	m_StaTMaxMAtk.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMaxMAtk.SetWindowText ( GameDataSetQuery()->GetStr ( 140146 ) ) ;
	m_StaMDef.Init ( rect.left, rect.top ) ;
	m_StaTMDef.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMDef.SetWindowText ( GameDataSetQuery()->GetStr ( 140147 ) ) ;
	m_StaLife.Init ( rect.left, rect.top ) ;
	m_StaTLife.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLife.SetWindowText ( GameDataSetQuery()->GetStr ( 140141 ) ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 140103 ) ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaTRace.Init ( rect.left, rect.top, 3 ) ;
	m_StaTRace.SetWindowText ( GameDataSetQuery()->GetStr ( 140106 ) ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaTName.Init ( rect.left, rect.top, 3 ) ;
	m_StaTName.SetWindowText ( GameDataSetQuery()->GetStr ( 140108 ) ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaTIdent.Init ( rect.left, rect.top, 3 ) ;
	m_StaTIdent.SetWindowText ( GameDataSetQuery()->GetStr ( 140101 ) ) ;
	CDlgMonsterScoreBase::ResetMonster () ;
	m_strBg = "PetBG" ;
	return TRUE;
}

BOOL CDlgMonsterScoreBase::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaPDefScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTPDefScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMinPAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMinPAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMinMAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMinMAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMaxPAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMaxPAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMaxMAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMaxMAtkScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMDefScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMDefScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLifeScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLifeScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTPDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMinPAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMinPAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMinMAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMinMAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMaxPAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMaxPAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMaxMAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMaxMAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLife.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLife.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTBase.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
	BOOL bTip = false ;
	char szTip[256] = { 0 } ;
	CRect rcBtn ;
	if ( m_BtnPageL.IsMouseFocus () )
	{
		bTip = true ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 140130 ) ) ;
		m_BtnPageL.GetWindowRect ( rcBtn ) ;
	}
	if ( m_BtnPageR.IsMouseFocus () )
	{
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 140107 ) ) ;
		m_BtnPageR.GetWindowRect ( rcBtn ) ;
	}
	else if ( !bTip )
		return true ;
	CDlgMonsterScoreBase::ScreenToClient ( rcBtn ) ;
	int nShowX = rcBtn.right + m_Pnt.x ;
	int nShowY = rcBtn.top + m_Pnt.y ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
		if ( pFrame != NULL )
		{
			CRect rcSrc ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
			pAni->ShowEx ( 0, nShowX - 2, nShowY - 2, rcSrc, strlen ( szTip ) * sizeFont.iWidth + 4, sizeFont.iHeight + 4 ) ;
		}
	}
	CMyBitmap::ShowString ( nShowX, nShowY, 0xffffffff, szTip ) ;
	return true ;
}

void CDlgMonsterScoreBase::SetMonster(OBJID idItem, int nSource, int nIndex)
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
	char szText[255] = { 0 } ;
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
	if ( pScore == NULL )
		return ;
	_itoa ( pScore[6], szText, 10 ) ;
	m_StaPDefScore.SetWindowText ( szText ) ;
	_itoa ( pScore[2], szText, 10 ) ;
	m_StaMinPAtkScore.SetWindowText ( szText ) ;
	_itoa ( pScore[8], szText, 10 ) ;
	m_StaMinMAtkScore.SetWindowText ( szText ) ;
	_itoa ( pScore[4], szText, 10 ) ;
	m_StaMaxPAtkScore.SetWindowText ( szText ) ;
	_itoa ( pScore[10], szText, 10 ) ;
	m_StaMaxMAtkScore.SetWindowText ( szText ) ;
	_itoa ( pScore[12], szText, 10 ) ;
	m_StaMDefScore.SetWindowText ( szText ) ;
	_itoa ( pScore[0], szText, 10 ) ;
	m_StaLifeScore.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C0 () / 100 % 100 ) ;
	m_StaPDef.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2B8 () / 100 % 100 ) ;
	m_StaMinPAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2B8 () % 100 ) ;
	m_StaMaxPAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2BC () / 100 % 100 ) ;
	m_StaMinMAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2BC () % 100 ) ;
	m_StaMaxMAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C0 () % 100 ) ;
	m_StaMDef.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C4 () ) ;
	m_StaLife.SetWindowText ( szText ) ;
}

void CDlgMonsterScoreBase::ResetMonster()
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
	m_StaPDef.SetWindowText ( "" ) ;
	m_StaName.SetWindowText ( "" ) ;
	m_StaMinPAtk.SetWindowText ( "" ) ;
	m_StaMinMAtk.SetWindowText ( "" ) ;
	m_StaMaxPAtk.SetWindowText ( "" ) ;
	m_StaMaxMAtk.SetWindowText ( "" ) ;
	m_StaMDef.SetWindowText ( "" ) ;
	m_StaLife.SetWindowText ( "" ) ;
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaIdent.SetWindowText ( "" ) ;
}
