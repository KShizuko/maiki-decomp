#include "stdafx.h"
#include "myshell.h"
#include "DlgTrusteeMorph.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static int TrusteeMorphLeftSeconds ()
{
	return ( int )( g_objHero.m_dwData62C0 - ( TimeGet () - g_objHero.m_dwData62BC ) / 1000 ) ;
}

CDlgTrusteeMorph::CDlgTrusteeMorph(CWnd* pParent )
	: CMyDialog(CDlgTrusteeMorph::IDD, pParent)
{
	m_idItem = 0 ;
	m_bClover = 0 ;
	m_bTrusteed = 0 ;
	m_dwLimit = 0 ;
	m_dwScore = 0 ;
	m_dwLuck = 0 ;
	m_dwData226C = 0 ;
	m_bWaitResult = 0 ;
	m_dwSelLimit = 0 ;
}


void CDlgTrusteeMorph::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2342, m_StaStonePlus);
	DDX_Control(pDX, 2340, m_StaClover);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2435, m_StaTrustee);
	DDX_Control(pDX, 2337, m_StaNeedScore);
	DDX_Control(pDX, 2336, m_StaMainScore);
	DDX_Control(pDX, 2339, m_StaStone);
	DDX_Control(pDX, 2436, m_StaMorphCount);
	DDX_Control(pDX, 2333, m_StaName);
	DDX_Control(pDX, 2341, m_StaBg);
	DDX_Control(pDX, 2338, m_StaUsedScore);
	DDX_Control(pDX, 1183, m_BtnMorph);
	DDX_Control(pDX, 1182, m_BtnClover);
	DDX_Control(pDX, 2347, m_BtnLocate);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1184, m_BtnRetake);
	DDX_Control(pDX, 1185, m_BtnContinue);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTrusteeMorph, CMyDialog)
	ON_BN_CLICKED(1184, OnBtnRetake)
	ON_BN_CLICKED(1185, OnBtnContinue)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1182, OnBtnClover)
	ON_BN_CLICKED(1183, OnBtnMorph)
END_MESSAGE_MAP()

BOOL CDlgTrusteeMorph::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160173 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_StaName.Init ( rect.left, rect.top, 3, "", "PublicSashName", 0 ) ;
	m_StaName.SetStaticPosType ( 0 ) ;
	m_StaTrustee.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTrustee.SetFontType ( 3 ) ;
	m_StaTrustee.SetFontName ( 1 ) ;
	m_StaMorphCount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMorphCount.SetFontType ( 3 ) ;
	m_StaMorphCount.SetFontName ( 1 ) ;
	m_StaMainScore.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMainScore.SetFontType ( 1 ) ;
	m_StaMainScore.SetFontColor ( 0xC69608 ) ;
	m_StaMainScore.SetFontName ( 1 ) ;
	m_StaNeedScore.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaNeedScore.SetFontType ( 1 ) ;
	m_StaNeedScore.SetFontColor ( 0xC69608 ) ;
	m_StaNeedScore.SetFontName ( 1 ) ;
	m_StaClover.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaClover.SetWindowText ( GameDataSetQuery()->GetStr ( 160192 ) ) ;
	m_StaClover.SetFontType ( 1 ) ;
	m_StaClover.SetFontColor ( 0xC69608 ) ;
	m_StaClover.SetFontName ( 1 ) ;
	m_BtnClover.Init ( rect.left, rect.top, "PublicBtnChecked", 0, 0, "SelectSashBg01", 0 ) ;
	m_BtnClover.SetBkOffset ( 3, 3 ) ;
	m_StaUsedScore.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaUsedScore.SetFontName ( 1 ) ;
	m_StaStone.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStone.SetFontName ( 1 ) ;
	m_StaStonePlus.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStonePlus.SetWindowText ( GameDataSetQuery()->GetStr ( 160180 ) ) ;
	m_StaStonePlus.SetFontType ( 1 ) ;
	m_StaStonePlus.SetFontColor ( 0xC69608 ) ;
	m_StaStonePlus.SetFontName ( 1 ) ;
	m_StaBg.Init ( rect.left, rect.top, 3, "", "PetVrBg", 0 ) ;
	m_StaBg.SetWindowText ( "" ) ;
	m_BtnLocate.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnMorph.Init ( rect.left, rect.top, "AuxSacrificeBtn", 0, 0, "NULL", 0 ) ;
	m_BtnRetake.Init ( rect.left, rect.top, "RetakeBtn", 0, 0, "NULL", 0 ) ;
	m_BtnContinue.Init ( rect.left, rect.top, "ContinueAuxBtn", 0, 0, "NULL", 0 ) ;
	this->Reset () ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgTrusteeMorph::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBg.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLocate.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTrustee.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMorphCount.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMainScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNeedScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaUsedScore.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaStone.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRetake.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnContinue.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnClover.IsWindowEnabled () )
		m_BtnClover.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaClover.IsWindowEnabled () )
		m_StaClover.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMorph.IsWindowEnabled () )
		m_BtnMorph.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaStonePlus.IsWindowEnabled () )
		m_StaStonePlus.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_idItem )
	{
		CItem* pItem = g_objHero.GetPackageItem ( m_idItem ) ;
		if ( pItem )
		{
			CRect rc ;
			::GetWindowRect ( m_BtnLocate.m_hWnd, rc ) ;
			ScreenToClient ( rc ) ;
			CMyPos posScr ;
			posScr.x = m_Pnt.x + rc.left ;
			posScr.y = m_Pnt.y + rc.top ;
			m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posScr, 0, 0, 0, 1.0f ) ;
		}
	}
	this->ShowTime () ;
	return TRUE ;
}

LRESULT CDlgTrusteeMorph::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		this->ClearWait () ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgTrusteeMorph::Reset()
{
	m_StaName.SetWindowText ( "" ) ;
	m_StaTrustee.SetWindowText ( "" ) ;
	m_StaMorphCount.SetWindowText ( "" ) ;
	m_StaMainScore.SetWindowText ( "" ) ;
	m_StaNeedScore.SetWindowText ( "" ) ;
	m_StaUsedScore.SetWindowText ( "" ) ;
	m_StaStone.SetWindowText ( "" ) ;
	m_BtnClover.EnableWindow ( false ) ;
	m_StaClover.EnableWindow ( false ) ;
	m_BtnMorph.EnableWindow ( false ) ;
	m_StaStonePlus.EnableWindow ( false ) ;
	m_bTrusteed = 0 ;
	m_bClover = 0 ;
	m_idItem = 0 ;
}

void CDlgTrusteeMorph::OnBtnRetake()
{
	::PostMessage ( CDlgTrusteeMorph::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x160, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgTrusteeMorph::OnBtnContinue()
{
	::PostMessage ( CDlgTrusteeMorph::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x163, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgTrusteeMorph::OnBtnClover()
{
	m_bClover = ( m_bClover == 0 ) ;
	if ( m_bClover )
	{
		m_BtnClover.SetCurFrame ( 1 ) ;
		m_StaStonePlus.EnableWindow ( true ) ;
	}
	else
	{
		m_BtnClover.SetCurFrame ( 0 ) ;
		m_StaStonePlus.EnableWindow ( false ) ;
	}
}

void CDlgTrusteeMorph::Refresh()
{
	if ( !m_bCreated )
		return ;
	this->Reset () ;
	OBJID idItem = g_objHero.m_info62A0.idItem ;
	CItem* pItem = g_objHero.GetPackageItem ( idItem ) ;
	if ( !pItem )
		return ;
	m_idItem = idItem ;
	char szText[255] = "" ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	if ( g_objHero.m_info62A0.dwData14 == 0 )
	{
		m_StaTrustee.SetWindowText ( GameDataSetQuery()->GetStr ( 160174 ) ) ;
		m_StaTrustee.SetFontColor ( 0xFFFFFF ) ;
		char szCount[255] = "" ;
		sprintf ( szCount, GameDataSetQuery()->GetStr ( 160175 ), 5 - ( g_objHero.m_info62A0.usData10 & 0xFFFF ) ) ;
		m_StaMorphCount.SetWindowText ( szCount ) ;
		m_StaMorphCount.SetFontColor ( 0xFFFFFF ) ;
	}
	else
	{
		m_StaTrustee.SetWindowText ( GameDataSetQuery()->GetStr ( 160186 ) ) ;
		m_StaTrustee.SetFontColor ( 0xFF0000 ) ;
		m_StaMorphCount.SetFontColor ( 0xFF0000 ) ;
		m_bTrusteed = 1 ;
	}
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160176 ), g_objHero.m_info62A0.dwData04 ) ;
	m_StaMainScore.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160177 ), g_objHero.m_info62A0.dwData08 ) ;
	m_StaNeedScore.SetWindowText ( szText ) ;
	if ( g_objHero.m_info62A0.dwData08 > 800 )
	{
		m_StaUsedScore.SetWindowText ( GameDataSetQuery()->GetStr ( 160188 ) ) ;
		m_StaUsedScore.SetFontColor ( 0xFF0000 ) ;
		m_StaUsedScore.SetFontType ( 3 ) ;
		m_StaStone.SetWindowText ( GameDataSetQuery()->GetStr ( 160189 ) ) ;
		m_StaStone.SetFontColor ( 0xFF0000 ) ;
		m_StaStone.SetFontType ( 3 ) ;
	}
	else if ( g_objHero.m_info62A0.usData10 >= 5 )
	{
		m_StaUsedScore.SetWindowText ( GameDataSetQuery()->GetStr ( 160184 ) ) ;
		m_StaUsedScore.SetFontColor ( 0xFF0000 ) ;
		m_StaUsedScore.SetFontType ( 3 ) ;
		m_StaStone.SetWindowText ( GameDataSetQuery()->GetStr ( 160185 ) ) ;
		m_StaStone.SetFontColor ( 0xFF0000 ) ;
		m_StaStone.SetFontType ( 3 ) ;
	}
	else
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160178 ), g_objHero.m_info62A0.dwType ) ;
		m_StaUsedScore.SetWindowText ( szText ) ;
		m_StaUsedScore.SetFontColor ( 0xC69608 ) ;
		m_StaUsedScore.SetFontType ( 1 ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160179 ), g_objHero.m_info62A0.dwData18 ) ;
		m_StaStone.SetWindowText ( szText ) ;
		m_StaStone.SetFontColor ( 0xC69608 ) ;
		m_StaStone.SetFontType ( 1 ) ;
		if ( g_objHero.m_info62A0.dwData14 == 0 )
		{
			m_StaClover.EnableWindow ( true ) ;
			m_BtnClover.EnableWindow ( true ) ;
			m_BtnMorph.EnableWindow ( true ) ;
		}
	}
	m_dwLimit = pItem->GetAmountLimit () ;
	m_dwScore = pItem->GetData2B0 () ;
	m_dwLuck = pItem->GetTypeLuck () ;
	m_dwData226C = pItem->GetData274 () ;
}

void CDlgTrusteeMorph::ShowTime()
{
	if ( !m_bTrusteed )
		return ;
	if ( TrusteeMorphLeftSeconds () < 0 || TrusteeMorphLeftSeconds () == 0 )
		return ;
	DWORD dwLeft = TrusteeMorphLeftSeconds () < 0 ? 0 : TrusteeMorphLeftSeconds () ;
	DWORD dwHour = dwLeft / 3600 ;
	DWORD dwRest = dwLeft % 3600 ;
	DWORD dwMinute = dwRest / 60 ;
	DWORD dwSecond = dwRest % 60 ;
	if ( dwHour <= 12 )
	{
		char szHour[256] = "" ;
		char szMinute[256] = "" ;
		sprintf ( szHour, GameDataSetQuery()->GetStr ( 160187 ), dwHour ) ;
		sprintf ( szMinute, GameDataSetQuery()->GetStr ( 160169 ), dwMinute ) ;
		strcat ( szHour, szMinute ) ;
		m_StaMorphCount.SetWindowText ( szHour ) ;
	}
	if ( m_StaMorphCount.IsMouseFocus () )
	{
		char szTip[255] = "" ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 160170 ), dwHour, dwMinute, dwSecond ) ;
		CRect rc ;
		::GetWindowRect ( m_StaMorphCount.m_hWnd, rc ) ;
		ScreenToClient ( rc ) ;
		ShowTipText ( szTip, m_Pnt.x + rc.left - 10, m_Pnt.y + rc.top + 8, 12, 0xFFFFFF, 0 ) ;
	}
}

void CDlgTrusteeMorph::OnBtnMorph()
{
	DWORD dwCost = m_bClover ? g_objHero.m_info62A0.dwData18 + 9 : g_objHero.m_info62A0.dwData18 ;
	if ( dwCost > g_objHero.GetEmoney () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160190 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	m_bWaitResult = 1 ;
	g_objHero.SendEudPackageAction4 ( m_idItem, m_bClover != 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgTrusteeMorph::ClearWait()
{
	m_bWaitResult = 0 ;
}

void CDlgTrusteeMorph::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgTrusteeMorph::OnBtnHelp()
{
}
