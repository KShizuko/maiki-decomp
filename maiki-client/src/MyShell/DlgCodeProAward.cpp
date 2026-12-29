#include "stdafx.h"
#include "myshell.h"
#include "DlgCodeProAward.h"
#include "Hero.h"
#include "GameMsg.h"
#include "3DRoleData.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCodeProAward::CDlgCodeProAward(CWnd* pParent )
	: CMyDialog(CDlgCodeProAward::IDD, pParent)
{
	m_nState = 0 ;
	m_dwData17E0 = 0 ;
	memset ( m_szBtnRegister, 0, sizeof ( m_szBtnRegister ) ) ;
	memset ( m_szBtnClaim, 0, sizeof ( m_szBtnClaim ) ) ;
}


void CDlgCodeProAward::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2509, m_BtnRefresh);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2502, m_StaPwdTip);
	DDX_Control(pDX, 2503, m_StaPwdInfo);
	DDX_Control(pDX, 2504, m_StaPhoneTip);
	DDX_Control(pDX, 2505, m_StaPhoneInfo);
	DDX_Control(pDX, 2507, m_ImgPhonePrize);
	DDX_Control(pDX, 2506, m_ImgPwdPrize);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2508, m_BtnApply);
	DDX_Control(pDX, 1182, m_BtnApply2);
}


BEGIN_MESSAGE_MAP(CDlgCodeProAward, CMyDialog)
	ON_BN_CLICKED(1182, OnBtnApply2)
	ON_BN_CLICKED(2508, OnBtnApply)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2509, OnBtnRefresh)
END_MESSAGE_MAP()

void CDlgCodeProAward::OnBtnApply2()
{
}

void CDlgCodeProAward::OnBtnApply()
{
	if ( m_nState == 1 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 486, 0 ) ;
		return ;
	}
	if ( m_nState == 2 )
	{
		int nLimit = g_objHero.GetPackageLimit ( PACKAGE_BAG ) ;
		if ( g_objHero.GetItemAmount ( PACKAGE_BAG ) >= nLimit )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160518 ), 0x7D5, 0xFF0000, 0, false, false ) ;
			return ;
		}
		g_objHero.SendAction267C () ;
		g_objHero.m_ucData63E8 = 1 ;
	}
}

void CDlgCodeProAward::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCodeProAward::OnBtnHelp()
{
}

void CDlgCodeProAward::OnBtnRefresh()
{
	if ( g_objHero.m_dwData638C == 1 )
	{
		::PostCmd ( CMD_NORMAL + 197, 160664 ) ;
		g_objHero.SendAction267D () ;
	}
}

BOOL CDlgCodeProAward::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PetClose");
	m_BtnHelp.Init(rect.left, rect.top, "PetHelp");

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(160502));
	m_StaTitle.SetFontType(2);
	m_StaPwdTip.Init(rect.left, rect.top, 3);
	m_StaPwdTip.SetWindowText(GameDataSetQuery()->GetStr(160503));
	m_StaPwdInfo.Init(rect.left, rect.top, 2);
	m_StaPwdInfo.SetFontType(2);
	m_StaPwdInfo.SetFontColor(0xC69608);
	m_StaPwdInfo.SetFontSize(7, 14);
	m_StaPhoneTip.Init(rect.left, rect.top, 3);
	m_StaPhoneTip.SetWindowText(GameDataSetQuery()->GetStr(160504));
	m_StaPhoneInfo.Init(rect.left, rect.top, 2);
	m_StaPhoneInfo.SetFontType(2);
	m_StaPhoneInfo.SetFontColor(0xC69608);
	m_StaPhoneInfo.SetFontSize(7, 14);

	m_ImgPwdPrize.Init(rect.left, rect.top, NULL, 1, 1, "GoodsBG");
	m_ImgPhonePrize.Init(rect.left, rect.top, NULL, 1, 2, "GoodsBG");

	memset(m_szBtnRegister, 0, sizeof(m_szBtnRegister));
	memset(m_szBtnClaim, 0, sizeof(m_szBtnClaim));
	strcpy(m_szBtnRegister, GameDataSetQuery()->GetStr(160500));
	strcpy(m_szBtnClaim, GameDataSetQuery()->GetStr(160501));

	m_BtnApply2.Init(rect.left, rect.top, m_szBtnRegister);
	m_BtnApply.Init(rect.left, rect.top, m_szBtnRegister);
	m_BtnRefresh.Init(rect.left, rect.top, "Claimprize");
	this->Reset () ;

	m_strBg = "CodproawardBG";
	return TRUE;
}

BOOL CDlgCodeProAward::Show()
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

		if ( m_BtnRefresh.IsWindowEnabled () )
			m_BtnRefresh.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPwdTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPwdInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnApply.IsWindowEnabled () )
			m_BtnApply.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgPwdPrize.IsWindowEnabled () )
			m_ImgPwdPrize.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_nState == 2 || m_nState == 1 )
		{
			IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( 0xCB201, 0 ) ;
			CRect rcPrize ;
			::GetWindowRect ( m_ImgPwdPrize.m_hWnd, rcPrize ) ;
			CDlgCodeProAward::ScreenToClient ( rcPrize ) ;
			if ( pIcon )
			{
				CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
				if ( pBmp )
					pBmp->ShowEx ( m_Pnt.x + rcPrize.left, m_Pnt.y + rcPrize.top, NULL,
						rcPrize.right - rcPrize.left, rcPrize.bottom - rcPrize.top, 0, 0, 0 ) ;
			}
		}
	}
	return true ;
}

void CDlgCodeProAward::Reset ()
{
	if ( !m_bCreated )
		return ;
	m_StaPwdInfo.SetWindowText ( "" ) ;
	m_ImgPwdPrize.RemoveImage () ;
	m_ImgPwdPrize.EnableWindow ( false ) ;
	m_ImgPwdPrize.SetItemPos ( 163 ) ;
	m_BtnApply.EnableWindow ( false ) ;
	m_nState = 0 ;
	m_BtnRefresh.EnableWindow ( false ) ;
}

void CDlgCodeProAward::Refresh ()
{
	this->Reset () ;
	std::string strText ;
	if ( g_objHero.m_dwData638C == 1 )
	{
		strText = GameDataSetQuery()->GetStr ( 160505 ) ;
		CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
		m_StaPwdInfo.SetWindowText ( strText.c_str () ) ;
		m_BtnApply.ChangeImage ( m_szBtnRegister ) ;
		m_BtnApply.EnableWindow ( true ) ;
		m_nState = 1 ;
		m_ImgPwdPrize.InsertImage ( NULL, 0, 0xCB201, true, 0xFF ) ;
		m_ImgPwdPrize.EnableWindow ( true ) ;
		m_BtnRefresh.EnableWindow ( true ) ;
	}
	else if ( g_objHero.m_dwData638C == 2 )
	{
		strText = GameDataSetQuery()->GetStr ( 160506 ) ;
		CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
		m_StaPwdInfo.SetWindowText ( strText.c_str () ) ;
		m_BtnApply.ChangeImage ( m_szBtnClaim ) ;
		m_BtnApply.EnableWindow ( true ) ;
		m_nState = 2 ;
		m_ImgPwdPrize.InsertImage ( NULL, 0, 0xCB201, true, 0xFF ) ;
		m_ImgPwdPrize.EnableWindow ( true ) ;
	}
	else if ( g_objHero.m_dwData638C == 3 )
	{
		strText = GameDataSetQuery()->GetStr ( 160507 ) ;
		CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
		m_StaPwdInfo.SetWindowText ( strText.c_str () ) ;
	}
}

LRESULT CDlgCodeProAward::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 12:
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 12, 0 ) ;
			break ;
		case 13:
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 13, lParam ) ;
			break ;
		case 15:
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 11, 163 ) ;
			break ;
		}
	}
	else if ( message == WM_ENABLE && wParam == 0 )
	{
		::PostCmd ( CMD_NORMAL + 823, 0 ) ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 488, 0 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}
