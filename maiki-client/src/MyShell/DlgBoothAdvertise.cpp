#include "stdafx.h"
#include "myshell.h"
#include "DlgBoothAdvertise.h"
#include "MyShellDlg.h"
#include "Hero.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BAD_ON_MONEY_SHORT	= 0x211 ;

CDlgBoothAdvertise::CDlgBoothAdvertise(CWnd* pParent )
	: CMyDialog(CDlgBoothAdvertise::IDD, pParent)
{
}


void CDlgBoothAdvertise::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2303, m_StaResult);
	DDX_Control(pDX, 2507, m_BtnResultOk);
	DDX_Control(pDX, 2302, m_StaText);
	DDX_Control(pDX, 2502, m_EdtHours);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgBoothAdvertise, CMyDialog)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnClose)
	ON_BN_CLICKED(2507, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgBoothAdvertise::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_EdtHours.Init(rect.left, rect.top, false, "szsrk", 0, 0xFFFFFF);
	::SendMessage(m_EdtHours.m_hWnd, EM_LIMITTEXT, 3, 0);
	m_EdtHours.SetNumber(true, false);
	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "PublicCancel");

	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontName(1);
	char szText[1024] = "";
	strcpy(szText, GameDataSetQuery()->GetStr(127254));
	CMyShellApp::StringChange(szText, 0);
	m_StaText.SetWindowText(szText);
	m_StaText.SetFontColor(0xC69608);
	m_StaText.SetFontSize(7, 14);
	m_StaText.SetLineHeight(22);

	m_StaResult.Init(rect.left, rect.top, 2);
	m_StaResult.SetFontName(1);
	m_StaResult.SetFontColor(0xC69608);
	m_StaResult.SetFontSize(7, 14);
	m_StaResult.SetLineHeight(22);
	m_BtnResultOk.Init(rect.left, rect.top, "PublicConfirm");
	m_strBg = "tsk" ;
	return TRUE;
}

BOOL CDlgBoothAdvertise::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		if ( m_nMode == 0 )
		{
			char szHours[128] = "" ;
			m_EdtHours.GetWindowText ( szHours, 128 ) ;
			if ( atol ( szHours ) > 30 )
			{
				sprintf ( szHours, "%u", 30 ) ;
				m_EdtHours.SetWindowText ( szHours ) ;
			}
			m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_EdtHours.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else if ( m_nMode == 1 )
		{
			m_StaResult.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnResultOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

void CDlgBoothAdvertise::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtHours.SetFont ( g_pGameFont ) ;
}

void CDlgBoothAdvertise::SetMode(int nMode, int nHours)
{
	m_nMode = nMode ;
	m_StaText.EnableWindow ( false ) ;
	m_EdtHours.EnableWindow ( false ) ;
	m_BtnOk.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_StaResult.EnableWindow ( false ) ;
	m_BtnResultOk.EnableWindow ( false ) ;
	if ( m_nMode == 0 )
	{
		m_StaText.EnableWindow ( true ) ;
		m_EdtHours.EnableWindow ( true ) ;
		m_BtnOk.EnableWindow ( true ) ;
		m_BtnCancel.EnableWindow ( true ) ;
		m_EdtHours.SetWindowText ( "1" ) ;
	}
	else if ( m_nMode == 1 )
	{
		m_StaResult.EnableWindow ( true ) ;
		m_BtnResultOk.EnableWindow ( true ) ;
		char szMsg[1024] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127259 ), nHours ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		m_StaResult.SetWindowText ( szMsg ) ;
	}
}

void CDlgBoothAdvertise::OnBtnOk()
{
	if ( m_EdtHours.GetWindowTextLength () <= 0 )
		return ;
	char szHours[64] = "" ;
	m_EdtHours.GetWindowText ( szHours, 64 ) ;
	int nHours = atoi ( szHours ) ;
	if ( ( DWORD )( nHours * 100000 ) > g_objHero.GetMoney () )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, BAD_ON_MONEY_SHORT, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	g_objHero.SendAction267F ( nHours ) ;
	this->EnableWindow ( false ) ;
}

void CDlgBoothAdvertise::OnBtnClose()
{
	this->EnableWindow(false);
}
