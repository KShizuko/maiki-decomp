#include "stdafx.h"
#include "myshell.h"
#include "DlgMipmap.h"

#include "3DGameMap.h"
#include "Hero.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MIP_ON_BIGMAP_OPEN	= 0x8E ;
const int	MIP_MSG_AUTOPATH	= 0x14B ;
const int	MIP_MSG_CORPSWAR	= 0x25A ;
const int	MIP_MSG_CORPSWAR_END	= 0x25B ;
const int	MIP_MSG_ALC			= 0x247 ;
const int	MIP_MSG_EXEPEOPLE	= 0x2C1 ;
const int	MIP_MSG_EXECARRY	= 0x2C2 ;

CDlgMipmap::CDlgMipmap(CWnd* pParent )
	: CMyDialog(CDlgMipmap::IDD, pParent)
{
	m_MapID = ID_NONE ;
	m_iMipmapmode = 0;
	m_nPathMode = 0 ;
}


void CDlgMipmap::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3072, m_StaTime);
	DDX_Control(pDX, 1624, m_BtnExePeople);
	DDX_Control(pDX, 1623, m_BtnExeCarryMaster);
	DDX_Control(pDX, 3027, m_StaCastle);
	DDX_Control(pDX, 2533, m_BtnAlc);
	DDX_Control(pDX, 1183, m_BtnAutoPath);
	DDX_Control(pDX, IDC_BTN_VIEWCHG, m_BtnViewchg);
	DDX_Control(pDX, IDC_BTN_BIGOUT, m_BtnBigout);
	DDX_Control(pDX, IDC_STA_POSY, m_StaPosy);
	DDX_Control(pDX, IDC_STA_POSX, m_StaPosx);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
}

BEGIN_MESSAGE_MAP(CDlgMipmap, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_VIEWCHG, OnBtnViewchg)
	ON_BN_CLICKED(IDC_BTN_BIGOUT, OnBtnBigout)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(1183, OnBtnAutoPath)
	ON_BN_CLICKED(2533, OnBtnAlc)
	ON_BN_CLICKED(1623, OnBtnExeCarryMaster)
	ON_BN_CLICKED(1624, OnBtnExePeople)
END_MESSAGE_MAP()

LRESULT CDlgMipmap::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
		m_StaTime.SetWindowText ( NULL ) ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMipmap::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMipmap::GetDlgRect ( rect ) ;
	m_nSlideFrom = 3 ;

	m_BtnViewchg.Init ( rect.left, rect.top, "MapzoomOut" ) ;
	m_BtnBigout.Init( rect.left, rect.top, "Mapzoomin" ) ;
	m_BtnAlc.Init ( rect.left, rect.top, "alc_thing", 0, 0, "NULL", 2 ) ;

	m_StaName.Init( rect.left, rect.top, 3 ) ;
	m_StaName.SetStaticPosType(1);
	m_StaCastle.Init ( rect.left, rect.top, 3 ) ;
	m_StaCastle.SetStaticPosType ( 1 ) ;
	m_StaPosx.Init( rect.left, rect.top, 3 ) ;
	m_StaPosx.SetStaticPosType(1);
	m_StaPosy.Init( rect.left, rect.top, 3 ) ;
	m_StaPosy.SetStaticPosType(1);
	m_BtnAutoPath.Init ( rect.left, rect.top, "path_auto", 0, 0, "NULL", 2 ) ;

	m_BtnViewchg.SetTipShow ((char*)GameDataSetQuery()->GetStr(10739));
	m_BtnAlc.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 180001 ) ) ;
	m_BtnAlc.EnableWindow ( false ) ;
	m_BtnExePeople.Init ( rect.left, rect.top, "", 0, 0, "NULL", 2 ) ;
	m_BtnExePeople.EnableWindow ( false ) ;
	m_BtnExeCarryMaster.Init ( rect.left, rect.top, "", 0, 0, "NULL", 2 ) ;
	m_BtnExeCarryMaster.EnableWindow ( false ) ;
	m_StaTime.Init ( rect.left, rect.top, 3 ) ;
	m_StaTime.SetFontColor ( 0xFFFFFF ) ;
	m_StaTime.SetFontName ( 0 ) ;
	m_StaTime.SetFontSize ( 6, 12 ) ;
	m_StaTime.SetWindowText ( "" ) ;
	if ( strtol ( GameDataSetQuery()->GetStr ( 161602 ), NULL, 10 ) == 0 )
		m_StaTime.SetStaticPosType ( 0 ) ;
	else
		m_StaTime.SetStaticPosType ( 2 ) ;
	m_strBg = "MiniMap" ;

	return TRUE;
}

BOOL CDlgMipmap::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if ( m_MapID != g_objGameMap.GetIDDoc() )
		{
			m_StaName.SetWindowText( g_objGameMap.GetMapName() ) ;
			m_StaCastle.SetWindowText ( NULL ) ;
			m_MapID = g_objGameMap.GetIDDoc() ;
		}

		CMyPos pos ;
		pos.x = m_Pnt.x + 52;
		pos.y = m_Pnt.y + 41;
		g_objGameMap.m_objRadar.Show( pos, g_objGameMap.GetIDDoc(), m_iMipmapmode ) ;

		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show(0,m_Pnt.x, m_Pnt.y);
			ShowAni->Show( 1, m_Pnt.x + 27, m_Pnt.y + 41) ;
		}

		char szPos[256] = "";
		CMyPos posHeroAt;
		g_objHero.GetPos(posHeroAt);

		sprintf( szPos, "%d", posHeroAt.x);
		m_StaPosx.SetWindowText(szPos);

		sprintf( szPos, "%d", posHeroAt.y);
		m_StaPosy.SetWindowText(szPos);

		m_StaName.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaCastle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPosx.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaPosy.Show( m_Pnt.x, m_Pnt.y ) ;

		m_BtnViewchg.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBigout.Show( m_Pnt.x, m_Pnt.y ) ;

		if ( ( g_objGameMap.GetType () & 0x80 ) && m_nPathMode != 1 )
		{
			m_BtnAutoPath.ChangeImage ( "CorpsW_jtz" ) ;
			m_nPathMode = 1 ;
		}
		else if ( !( g_objGameMap.GetType () & 0x80 ) && m_nPathMode != 0 )
		{
			m_BtnAutoPath.ChangeImage ( "path_auto" ) ;
			m_nPathMode = 0 ;
			::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_CORPSWAR_END, 0 ) ;
		}
		m_BtnAutoPath.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAlc.IsWindowEnabled () )
			m_BtnAlc.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( FeatureHubQuery ()->GetData39C () )
		{
			m_BtnExeCarryMaster.EnableWindow ( true ) ;
			m_BtnExePeople.EnableWindow ( true ) ;
		}
		else
		{
			m_BtnExeCarryMaster.EnableWindow ( false ) ;
			m_BtnExePeople.EnableWindow ( false ) ;
		}
		if ( m_BtnExeCarryMaster.IsWindowEnabled () )
			m_BtnExeCarryMaster.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnExePeople.IsWindowEnabled () )
			m_BtnExePeople.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTime.IsWindowEnabled () )
			m_StaTime.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgMipmap::OnBtnViewchg()
{
	if (m_iMipmapmode == 0  )
	{
		m_iMipmapmode = 1;
	}
	else if (m_iMipmapmode == 1)
	{
		m_iMipmapmode = 2;
	}
	else if (m_iMipmapmode == 2)
	{
		m_iMipmapmode = 0;
	}
}

void CDlgMipmap::OnBtnBigout()
{
	CDlgMipmap::GetParent()->PostMessage(WM_MY_MESSAGE,MIP_ON_BIGMAP_OPEN);
}

void CDlgMipmap::OnLButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgMipmap::GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgMipmap::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgMipmap::GetParent()->PostMessage( WM_LBUTTONDBLCLK, nFlags, lParam ) ;
	CMyDialog::OnLButtonDblClk(nFlags, point);
}

void CDlgMipmap::OnRButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgMipmap::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, lParam ) ;
	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgMipmap::OnRButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgMipmap::GetParent()->PostMessage( WM_RBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnRButtonUp(nFlags, point);
}

void CDlgMipmap::OnLButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgMipmap::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnLButtonUp(nFlags, point);
}

void CDlgMipmap::OpenBigmap()
{
	CDlgMipmap::OnBtnBigout();
}

void CDlgMipmap::OnBtnAutoPath()
{
	if ( m_nPathMode == 0 )
		::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_AUTOPATH, 0 ) ;
	else if ( m_nPathMode == 1 )
		::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_CORPSWAR, 0 ) ;
}

void CDlgMipmap::OnBtnAlc()
{
	::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_ALC, 0 ) ;
}

void CDlgMipmap::EnableAlcBtn(bool bEnable)
{
	m_BtnAlc.EnableWindow ( bEnable ) ;
}

void CDlgMipmap::SetAlcMode(bool bThing)
{
	if ( bThing )
	{
		m_BtnAlc.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 180001 ) ) ;
		m_BtnAlc.ChangeImage ( "alc_thing" ) ;
	}
	else
	{
		m_BtnAlc.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 180000 ) ) ;
		m_BtnAlc.ChangeImage ( "alc_pet" ) ;
	}
}

void CDlgMipmap::SetCastleText(const char* pszText)
{
	m_StaCastle.SetWindowText ( pszText ) ;
}

void CDlgMipmap::OnBtnExeCarryMaster()
{
	if ( FeatureHubQuery ()->GetData394 () > 0 )
		::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_EXECARRY, 0 ) ;
	else
		FeatureHubQuery ()->SendNameF3 () ;
}

void CDlgMipmap::OnBtnExePeople()
{
	::PostMessage ( CDlgMipmap::GetParent ()->m_hWnd, WM_MY_MESSAGE, MIP_MSG_EXEPEOPLE, 0 ) ;
	FeatureHubQuery ()->SendNameF2 ( 1 ) ;
}
