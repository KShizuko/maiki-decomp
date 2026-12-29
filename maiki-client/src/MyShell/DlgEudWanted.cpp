#include "stdafx.h"
#include "myshell.h"
#include "DlgEudWanted.h"
#include "Hero.h"
#include "3DRoleDataEx.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudWanted::CDlgEudWanted(CWnd* pParent )
	: CMyDialog(CDlgEudWanted::IDD, pParent)
{
}


void CDlgEudWanted::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2414, m_BtnAuctionDepot);
	DDX_Control(pDX, 2412, m_BtnSellEud);
	DDX_Control(pDX, 2413, m_BtnMyWanted);
	DDX_Control(pDX, 2411, m_BtnSendWanted);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEudWanted, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2411, OnBtnSendWanted)
	ON_BN_CLICKED(2413, OnBtnMyWanted)
	ON_BN_CLICKED(2412, OnBtnSellEud)
	ON_BN_CLICKED(2414, OnBtnAuctionDepot)
END_MESSAGE_MAP()

void CDlgEudWanted::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgEudWanted::OnBtnHelp()
{
}

void CDlgEudWanted::OnBtnSendWanted()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 338, 0 ) ;
}

void CDlgEudWanted::OnBtnMyWanted()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 339, 0 ) ;
}

void CDlgEudWanted::OnBtnSellEud()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 340, 0 ) ;
}

void CDlgEudWanted::OnBtnAuctionDepot()
{
	DWORD idVip = RoleDataQueryEx()->GetVip ( 9 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 0 ) ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 362, 0 ) ;
	}
}

LRESULT CDlgEudWanted::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudWanted::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_nSlideFrom = 1 ;
	m_BtnClose.Init(rect.left, rect.top, "stoneshopclosebtn");
	m_BtnHelp.Init(rect.left, rect.top, "stoneshophelpbtn");
	m_BtnSendWanted.Init(rect.left, rect.top, "sendwantedmsgbtn");
	m_BtnSellEud.Init(rect.left, rect.top, "sellmyeudbtn");
	m_BtnMyWanted.Init(rect.left, rect.top, "mywantedmsgbtn");
	m_BtnAuctionDepot.Init(rect.left, rect.top, "myAuctionDepot");

	m_strBg = "eudwantedBG";
	return TRUE;
}

BOOL CDlgEudWanted::Show()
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

	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSendWanted.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSellEud.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnMyWanted.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAuctionDepot.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}
