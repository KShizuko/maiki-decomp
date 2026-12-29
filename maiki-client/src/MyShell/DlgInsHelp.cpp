#include "stdafx.h"
#include "myshell.h"
#include "DlgInsHelp.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int _PAGE_LINE = 9;

CDlgInsHelp::CDlgInsHelp(CWnd* pParent )
	: CMyDialog(CDlgInsHelp::IDD, pParent)
{
	m_bFlash = false ;
	m_bTipShow = false ;
	m_nCurTipIndex = 0 ;
}


void CDlgInsHelp::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_INSHELP_BTN_HELP, m_InsHelpBtnHelp);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_INSHELP_BTN_TIP, m_InsHelpBtnTip);
	DDX_Control(pDX, IDC_INSHELP_BTN_PAGEUP, m_InsHelpBtnPageUp);
	DDX_Control(pDX, IDC_INSHELP_BTN_PAGEDOWN, m_InsHelpBtnPageDown);
	DDX_Control(pDX, IDC_INSHELP_BTN_MORE, m_InsHelpBtnMore);
	DDX_Control(pDX, IDC_INSHELP_BTN_CLOSES, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgInsHelp, CMyDialog)
	ON_BN_CLICKED(IDC_INSHELP_BTN_CLOSES, OnInshelpBtnCloses)
	ON_BN_CLICKED(IDC_INSHELP_BTN_MORE, OnInshelpBtnMore)
	ON_BN_CLICKED(IDC_INSHELP_BTN_TIP, OnInshelpBtnTip)
	ON_BN_CLICKED(IDC_INSHELP_BTN_PAGEUP, OnInshelpBtnPageup)
	ON_BN_CLICKED(IDC_INSHELP_BTN_PAGEDOWN, OnInshelpBtnPagedown)
	ON_BN_CLICKED(IDC_INSHELP_BTN_HELP, OnInshelpBtnHelp)
END_MESSAGE_MAP()

BOOL CDlgInsHelp::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgInsHelp::GetDlgRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_InsHelpBtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_InsHelpBtnMore.Init ( rect.left, rect.top, "HelpMore" ) ;
	m_InsHelpBtnTip.Init ( rect.left, rect.top, "HelpTip" ) ;
	m_InsHelpBtnPageUp.Init ( rect.left, rect.top, "HelpU" ) ;
	m_InsHelpBtnPageDown.Init ( rect.left, rect.top, "HelpD" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;

	m_strBg = "HelpBG" ;

	return TRUE;
}

BOOL CDlgInsHelp::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
			ShowAni->Show( 1, m_Pnt.x + 22 , m_Pnt.y + 50 );
		}
		else
			return false ;

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_InsHelpBtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_InsHelpBtnMore.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_InsHelpBtnTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_InsHelpBtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_InsHelpBtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_bTipShow )
		{
			int nAmount = g_objHero.GetTipsAmount ( ) ;
			nAmount = nAmount - m_nCurTipIndex ;
			if (nAmount > _PAGE_LINE)
				nAmount = _PAGE_LINE;

			int nLine =0;
			for ( int i = m_nCurTipIndex; i < m_nCurTipIndex+nAmount; i++ )
			{
				char strTip[_MAX_WORDSSIZE]="";
				strcpy(strTip, g_objHero.GetTipsByLine( i ));
				if (strcmp(strTip,"$") == 0)
				{
					if (i-m_nCurTipIndex!=0)
						nLine++;
					continue;
				}
				CMyBitmap::ShowString ( m_Pnt.x + 27,
										m_Pnt.y + 55 + nLine * 18,
										0xffffff,
										g_objHero.GetTipsByLine(  i ) ) ;
				nLine++;
			}
		}
		else
		{
			int nLine = 0;
			for(int n=m_nCurTipIndex;n<g_objHero.GetFlyHelpAmount();n++)
			{
				int nAmount = g_objHero.GetHelpTipAmount (n) ;
				for ( int i = 0; i < nAmount; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + 27,
											m_Pnt.y + 55 + nLine * 18,
											0xffffff,
											g_objHero.GetHelpTipLineByIndex (n, i ) ) ;
					nLine++;
					if (nLine >= _PAGE_LINE)
						return true;
				}
				nLine++;
				if (nLine >= _PAGE_LINE)
					break;
			}
		}
	}
	return true ;
}

LRESULT CDlgInsHelp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if (wParam)
		{
			const char* pszSound = g_objFontScale.GetString ( this, CDlgInsHelp::IDD, "SoundOpen" ) ;
			if ( pszSound && pszSound[0] != 0 )
				RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61132 ) ) ;
			CDlgInsHelp::ResetAcitvedHelp();
		}
		else
		{
			g_objHero.ActivedHelpTips(m_nActivedHelpAmount);
			g_objHero.ResetFlyHelp();
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgInsHelp::OnInshelpBtnCloses();
			return true ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgInsHelp::OnInshelpBtnCloses()
{
	const char* pszSound = g_objFontScale.GetString ( this, CDlgInsHelp::IDD, "SoundClose" ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	m_bTipShow = false ;
	m_nCurTipIndex = 0 ;
	CDlgInsHelp::EnableWindow(false);
}

void CDlgInsHelp::OnInshelpBtnMore()
{
	char szUrl[256] = "" ;
	strcpy ( szUrl, GameDataSetQuery()->GetStr ( 10367 ) ) ;
	if ( szUrl[0] != 0 )
		::ShellExecute(m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW );
}


void CDlgInsHelp::OnInshelpBtnTip()
{
	if (m_bTipShow)
	{
		{
			m_bTipShow = false;
		}
	}
	else
	{
		g_objHero.SetTips();
		{
			m_bTipShow = true;
		}
	}
	m_nCurTipIndex = 0;
	m_InsHelpBtnTip.ChangeImage("HelpTip");
}

void CDlgInsHelp::OnInshelpBtnPageup()
{
	if (m_bTipShow)
	{
		if ( m_nCurTipIndex >0 )
			m_nCurTipIndex-=_PAGE_LINE ;
	}
	else
	{
		if ( m_nCurTipIndex > 0 )
			m_nCurTipIndex-- ;
	}
}

void CDlgInsHelp::OnInshelpBtnPagedown()
{
	if (m_bTipShow)
	{
		if ( m_nCurTipIndex < g_objHero.GetTipsAmount () - _PAGE_LINE )
			m_nCurTipIndex+=_PAGE_LINE ;
	}
	else
	{
		if ( m_nCurTipIndex + GetCurPageHelpAmount()< g_objHero.GetFlyHelpAmount ())
		{
			m_nCurTipIndex++ ;
			if (m_nActivedHelpAmount <= g_objHero.GetFlyHelpAmount())
			{
				m_nActivedHelpAmount++;
				g_objHero.ResetFlyHelpIndex(m_nActivedHelpAmount+1);
			}
		}
	}
}

void CDlgInsHelp::ResetAcitvedHelp()
{
	m_nActivedHelpAmount=GetCurPageHelpAmount();
	g_objHero.ResetFlyHelpIndex(m_nActivedHelpAmount+1);
	m_nCurTipIndex = 0;
	if (g_objHero.GetFlyHelpAmount() == 0)
	{
		m_InsHelpBtnTip.ChangeImage("HelpTip");
		g_objHero.SetTips();
		m_bTipShow = true;
	}
	else
	{
		m_InsHelpBtnTip.ChangeImage("HelpTip");
		m_bTipShow = false;
		m_nCurTipIndex = 0;
	}
}

int CDlgInsHelp::GetCurPageHelpAmount()
{
	int nLine = 0;
	int n;
	for(n=m_nCurTipIndex;n<g_objHero.GetFlyHelpAmount();n++)
	{
		int nAmount = g_objHero.GetHelpTipAmount (n) ;
		for ( int i = 0; i < nAmount; i++ )
		{
			nLine++;
			if (nLine >= _PAGE_LINE)
			{
				return n;
			}
		}
		nLine++;
		if (nLine >= _PAGE_LINE)
		{
			return n;
		}
	}
	return n;
}

void CDlgInsHelp::OnInshelpBtnHelp()
{
}
