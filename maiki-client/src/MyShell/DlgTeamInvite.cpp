#include "stdafx.h"
#include "myshell.h"
#include "DlgTeamInvite.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TMI_TEAMINVITE_ACCEPT	= 0x2E ;
const int	TMI_DLG_TEAMINVITE		= 0x58 ;

CDlgTeamInvite::CDlgTeamInvite(CWnd* pParent )
	: CMyDialog(CDlgTeamInvite::IDD, pParent)
{
}


void CDlgTeamInvite::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1464, m_StaTeamXp);
	DDX_Control(pDX, 1461, m_StaProfession);
	DDX_Control(pDX, 1477, m_StaInviter);
	DDX_Control(pDX, 1476, m_StaInviteText);
	DDX_Control(pDX, 1390, m_StaLevel);
	DDX_Control(pDX, 1463, m_StaTime);
	DDX_Control(pDX, 1969, m_GridXp);
	DDX_Control(pDX, 1260, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnRefuse);
	DDX_Control(pDX, 1970, m_BtnAgree);
}


BEGIN_MESSAGE_MAP(CDlgTeamInvite, CMyDialog)
	ON_BN_CLICKED(1970, OnBtnAgree)
	ON_BN_CLICKED(1258, OnBtnRefuse)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1260, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgTeamInvite::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			this->SetInviteInfo () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTeamInvite::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61160 ) ) ;
	m_StaTeamXp.Init(rect.left, rect.top, 3);
	m_StaTeamXp.SetStaticPosType(0);
	m_StaProfession.Init(rect.left, rect.top, 3);
	m_StaInviter.Init(rect.left, rect.top, 3);
	m_StaInviteText.Init(rect.left, rect.top, 3);
	m_StaInviteText.SetStaticPosType(0);
	m_StaLevel.Init(rect.left, rect.top, 3);
	m_StaTime.Init(rect.left, rect.top, 3);
	m_StaTime.SetStaticPosType(0);
	m_GridXp.Init(rect.left, rect.top, 1, 1, TMI_DLG_TEAMINVITE);

	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnRefuse.Init(rect.left, rect.top, "PublicRefuse");
	m_BtnAgree.Init(rect.left, rect.top, "PublicAgree");
	m_strBg = "PublicBG02" ;
	return TRUE;
}

void CDlgTeamInvite::SetInviteInfo()
{
	const char* pszInviter = g_objHero.m_szTeamInviter ;
	if ( pszInviter )
	{
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61161 ), g_objHero.m_szTeamInviter ) ;
		m_StaInviteText.SetWindowText ( szText ) ;
		m_StaInviter.SetWindowText ( g_objHero.m_szTeamInviter ) ;
		m_StaProfession.SetWindowText ( g_objHero.m_szTeamInviterProfession ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61122 ), g_objHero.m_dwData17E8 ) ;
		m_StaLevel.SetWindowText ( szText ) ;
		DWORD dwTime = g_objHero.m_dwData17F4 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61163 ), dwTime / 3600, dwTime % 3600 / 60, dwTime % 60 ) ;
		m_StaTime.SetWindowText ( szText ) ;
		m_GridXp.InsertIcon ( 1, 1, g_objHero.m_dwData17EC, 0, ICON_TYPE_SKILL, false ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61122 ), g_objHero.m_ucData17F0 ) ;
		m_StaTeamXp.SetWindowText ( szText ) ;
	}
}

void CDlgTeamInvite::OnBtnAgree()
{
	CDlgTeamInvite::GetParent()->PostMessage(WM_MY_MESSAGE, TMI_TEAMINVITE_ACCEPT);
	this->EnableWindow(false);
}

void CDlgTeamInvite::OnBtnRefuse()
{
	this->EnableWindow(false);
}

void CDlgTeamInvite::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgTeamInvite::OnBtnHelp()
{
}

BOOL CDlgTeamInvite::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if (pShowAni==NULL)
			return false;
		else
		{
			pShowAni->Show(0,m_Pnt.x, m_Pnt.y);

			m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
			m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
			m_StaProfession.Show(m_Pnt.x, m_Pnt.y);
			m_StaInviter.Show(m_Pnt.x, m_Pnt.y);
			m_StaInviteText.Show(m_Pnt.x, m_Pnt.y);
			m_StaInviteText.Show(m_Pnt.x, m_Pnt.y);
			m_StaLevel.Show(m_Pnt.x, m_Pnt.y);
			m_StaTime.Show(m_Pnt.x, m_Pnt.y);
			m_StaTime.Show(m_Pnt.x, m_Pnt.y);

			m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
			m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
			m_BtnRefuse.Show(m_Pnt.x, m_Pnt.y);
			m_BtnAgree.Show(m_Pnt.x, m_Pnt.y);
		}
	}
	return true;
}
