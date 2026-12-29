#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterScore.h"
#include "Hero.h"
#include "Pet.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SCR_ON_ICON_DROP	= 0x13 ;
const int	SCR_DLG_SCORE		= 0x5E ;
const int	SCR_SCORE_ASK		= 0x14A ;
const DWORD	SCR_SCORE_MONEY		= 38000 ;

CDlgMonsterScore::CDlgMonsterScore(CWnd* pParent )
	: CMyDialog(CDlgMonsterScore::IDD, pParent)
{
	m_bInsert = false ;
	m_nSource = 0 ;
	m_idType = 0 ;
	m_idMonster = 0 ;
	m_idLast = 0 ;
	m_nIndex = -1 ;
}


void CDlgMonsterScore::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2058, m_StaRace);
	DDX_Control(pDX, 2064, m_StaTRace);
	DDX_Control(pDX, 2056, m_StaRebirth);
	DDX_Control(pDX, 2062, m_StaTRebirth);
	DDX_Control(pDX, 2054, m_StaQuality);
	DDX_Control(pDX, 2060, m_StaTQuality);
	DDX_Control(pDX, 2057, m_StaLuck);
	DDX_Control(pDX, 2063, m_StaTLuck);
	DDX_Control(pDX, 2088, m_StaLevel);
	DDX_Control(pDX, 2061, m_StaTLevel);
	DDX_Control(pDX, 2087, m_StaIdent);
	DDX_Control(pDX, 2086, m_StaTIdent);
	DDX_Control(pDX, 2083, m_StaTitle);
	DDX_Control(pDX, 2370, m_StaName);
	DDX_Control(pDX, 2085, m_ImgMonster);
	DDX_Control(pDX, 2089, m_BtnOk);
	DDX_Control(pDX, 2090, m_BtnCancel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgMonsterScore, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2089, OnBtnOk)
	ON_BN_CLICKED(2090, OnBtnCancel)
	ON_BN_CLICKED(2085, OnImgMonster)
END_MESSAGE_MAP()

void CDlgMonsterScore::OnBtnClose()
{
	CDlgMonsterScore::EnableWindow ( false ) ;
}

void CDlgMonsterScore::OnBtnHelp()
{
}

void CDlgMonsterScore::OnBtnCancel()
{
	CDlgMonsterScore::OnBtnClose () ;
}

LRESULT CDlgMonsterScore::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			CDlgMonsterScore::ArrangeTop () ;
			CDlgMonsterScore::ResetScore () ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgMonsterScore::OnBtnClose () ;
			return true ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterScore::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterScore::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140011 ) ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaTIdent.Init ( rect.left, rect.top, 3 ) ;
	m_StaQuality.Init ( rect.left, rect.top ) ;
	m_StaTQuality.Init ( rect.left, rect.top, 3 ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaRebirth.Init ( rect.left, rect.top ) ;
	m_StaTRebirth.Init ( rect.left, rect.top, 3 ) ;
	m_StaLuck.Init ( rect.left, rect.top ) ;
	m_StaTLuck.Init ( rect.left, rect.top, 3 ) ;
	m_StaRace.Init ( rect.left, rect.top ) ;
	m_StaTRace.Init ( rect.left, rect.top, 3 ) ;
	m_ImgMonster.Init ( rect.left, rect.top, "PetVrBg", 2, -1 ) ;
	CRect rcMonster ;
	m_ImgMonster.GetWindowRect ( rcMonster ) ;
	m_nOffsetX = rcMonster.left - rect.left ;
	m_nOffsetY = rcMonster.top - rect.top ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140100 ) ) ;
	m_StaTIdent.SetWindowText ( GameDataSetQuery()->GetStr ( 140101 ) ) ;
	m_StaTQuality.SetWindowText ( GameDataSetQuery()->GetStr ( 140102 ) ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 140103 ) ) ;
	m_StaTRebirth.SetWindowText ( GameDataSetQuery()->GetStr ( 140104 ) ) ;
	m_StaTLuck.SetWindowText ( GameDataSetQuery()->GetStr ( 140105 ) ) ;
	m_StaTRace.SetWindowText ( GameDataSetQuery()->GetStr ( 140106 ) ) ;
	CDlgMonsterScore::ResetScore () ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgMonsterScore::ResetScore()
{
	m_bInsert = false ;
	m_StaRace.SetWindowText ( "" ) ;
	m_StaRebirth.SetWindowText ( "" ) ;
	m_StaQuality.SetWindowText ( "" ) ;
	m_StaLuck.SetWindowText ( "" ) ;
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaIdent.SetWindowText ( "" ) ;
	m_StaName.SetWindowText ( "" ) ;
	m_idType = 0 ;
	m_idMonster = 0 ;
	m_idLast = 0 ;
	m_nIndex = -1 ;
}

BOOL CDlgMonsterScore::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRebirth.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTRebirth.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaQuality.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTQuality.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLuck.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLuck.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTIdent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_bInsert )
	{
		CMyPos posMonster = { m_nOffsetX + m_Pnt.x, m_nOffsetY + m_Pnt.y } ;
		m_3dMonster.ShowPet ( m_idType % 10000, posMonster ) ;
	}
	return true ;
}

void CDlgMonsterScore::InsertMonster(OBJID idItem, int nSource, int nIndex)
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
	m_bInsert = true ;
	m_nSource = nSource ;
	m_nIndex = nIndex ;
	m_idMonster = idItem ;
	m_idType = pItem->GetTypeID () ;
	char szText[256] ;
	m_StaRace.SetWindowText ( pItem->GetName () ) ;
	_itoa ( pItem->GetData274 (), szText, 10 ) ;
	m_StaRebirth.SetWindowText ( szText ) ;
	m_StaQuality.SetWindowText ( pItem->GetRankName () ) ;
	_itoa ( pItem->GetTypeLuck (), szText, 10 ) ;
	m_StaLuck.SetWindowText ( szText ) ;
	_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
	m_StaLevel.SetWindowText ( szText ) ;
	DWORD dwIdent = pItem->GetData2AC () ;
	sprintf ( szText, "%d", dwIdent ) ;
	if ( dwIdent == 0 )
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
	m_StaIdent.SetWindowText ( szText ) ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
}

void CDlgMonsterScore::OpenScore(BOOL bFree)
{
	m_bFree = bFree ;
	EnableWindow ( true ) ;
}

void CDlgMonsterScore::OnBtnOk()
{
	if ( !m_bInsert )
		return ;
	m_idLast = m_idMonster ;
	if ( m_nSource == 0 )
	{
		g_objHero.SendAction261A ( m_idMonster, m_bFree, 1 ) ;
		CDlgMonsterScore::OnBtnClose () ;
		return ;
	}
	if ( m_nSource != 1 && m_nSource != 4 && m_nSource != 5 )
		return ;
	int nAmount = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
		if ( pItem->IsSpellEudScore () )
		{
			CDlgMonsterScore::GetParent ()->PostMessage ( WM_MY_MESSAGE, SCR_SCORE_ASK, 2 ) ;
			CDlgMonsterScore::OnBtnClose () ;
			return ;
		}
	}
	if ( g_objHero.GetMoney () >= SCR_SCORE_MONEY )
		CDlgMonsterScore::GetParent ()->PostMessage ( WM_MY_MESSAGE, SCR_SCORE_ASK, 0 ) ;
	else
		::PostCmd(CMD_NORMAL + 197, 0x1F29E);
	CDlgMonsterScore::OnBtnClose () ;
}

void CDlgMonsterScore::OnImgMonster()
{
	if ( g_bPickUp )
		CDlgMonsterScore::GetParent ()->PostMessage ( WM_MY_MESSAGE, SCR_ON_ICON_DROP, SCR_DLG_SCORE ) ;
}
