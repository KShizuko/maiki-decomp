#include "stdafx.h"
#include "MyShell.h"
#include "DlgTyroHelpGuide.h"

#include "Hero.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"
extern CMyShellDlg* gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTyroHelpGuide::CDlgTyroHelpGuide(CWnd* pParent )
	: CDialog(CDlgTyroHelpGuide::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_idHelp = 0 ;
	m_dwData70 = 0 ;
	m_pGuideInfo = NULL ;
}


void CDlgTyroHelpGuide::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2301, m_BtnClose);
	DDX_Control(pDX, 2300, m_StaText);
}


BEGIN_MESSAGE_MAP(CDlgTyroHelpGuide, CDialog)
	ON_WM_MOVE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(2301, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgTyroHelpGuide::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( !wParam )
			m_pGuideInfo = NULL ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgTyroHelpGuide::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

HBRUSH CDlgTyroHelpGuide::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

void CDlgTyroHelpGuide::OnBtnClose()
{
	CDlgTyroHelpGuide::EnableWindow ( false ) ;
}

BOOL CDlgTyroHelpGuide::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgTyroHelpGuide::IDD ) ;

	CRect rect ;
	CDlgTyroHelpGuide::GetWindowRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_StaText.Init ( rect.left, rect.top, 3 ) ;
	return TRUE;
}

void CDlgTyroHelpGuide::Show()
{
	if ( !m_bShow )
		return ;
	if ( m_pGuideInfo == NULL )
		return ;
	MonsterGuidePos* pPos = RoleDataQuery()->GetMonsterGuidePos ( m_pGuideInfo, g_objGameMap.GetID () ) ;
	if ( pPos == NULL )
		return ;
	int nAmount = g_objPlayerSet.GetPlayerAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex ( i ) ;
		if ( pPlayer->IsMonster () && pPlayer->GetMonsterTypeId () == ( OBJID )m_pGuideInfo->idMonster )
		{
			gpDlgShell->m_DlgMain.m_TyroHelpMgr.HideTyroHelp ( m_idHelp ) ;
			CDlgTyroHelpGuide::EnableWindow ( false ) ;
			return ;
		}
	}
	int nHeroX, nHeroY ;
	g_objHero.GetPos ( nHeroX, nHeroY ) ;
	int nDistX = abs ( pPos->nX - nHeroX ) ;
	if ( nDistX < 10 && abs ( pPos->nY - nHeroY ) < 10 )
	{
		gpDlgShell->m_DlgMain.m_TyroHelpMgr.HideTyroHelp ( m_idHelp ) ;
		if ( pPos->nZ != 0 )
		{
			CDlgTyroHelpGuide::EnableWindow ( false ) ;
			return ;
		}
	}
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( "ani/Control.ANI", "HelpSM" ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	IAni* ArrowAni = GameDataSetQuery()->GetDataAni ( "ani/Control.ANI", "Helparrowhead" ) ;
	if ( ArrowAni == NULL )
		return ;
	if ( nDistX > 10 || abs ( pPos->nY - nHeroY ) > 10 )
	{
		int nFrame = CGameMap::GetDirection ( pPos->nX, pPos->nY, nHeroX, nHeroY ) - 1 ;
		if ( nFrame < 0 )
			nFrame = 7 ;
		CMyBitmap* pBmp = ArrowAni->GetFrame ( nFrame ) ;
		if ( pBmp )
			pBmp->Show ( m_Pnt.x + 30, m_Pnt.y + 35 ) ;
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgTyroHelpGuide::SetGuide(OBJID idHelp, OBJID idGuide)
{
	m_pGuideInfo = RoleDataQuery()->GetMonsterGuideInfo ( idGuide ) ;
	if ( m_pGuideInfo )
	{
		m_idHelp = idHelp ;
		m_StaText.SetWindowText ( m_pGuideInfo->strText.c_str () ) ;
		CDlgTyroHelpGuide::EnableWindow ( true ) ;
	}
}
