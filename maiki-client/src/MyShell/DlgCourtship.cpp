#include "stdafx.h"
#include "MyShell.h"
#include "DlgCourtship.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	CRT_ANSWER			= 0x114 ;
const int	CRT_CLOSED			= 0xFC ;

CDlgCourtship::CDlgCourtship(CWnd* pParent )
	: CMyDialog(CDlgCourtship::IDD, pParent)
{
	memset(m_szName, 0, sizeof(m_szName));
}


void CDlgCourtship::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2333, m_BtnThanks);
	DDX_Control(pDX, 2334, m_BtnKissBack);
	DDX_Control(pDX, 2332, m_BtnContact);
	DDX_Control(pDX, 2299, m_StaText);
}

BEGIN_MESSAGE_MAP(CDlgCourtship, CMyDialog)
	ON_BN_CLICKED(2332, OnBtnContact)
	ON_BN_CLICKED(2333, OnBtnThanks)
	ON_BN_CLICKED(2334, OnBtnKissBack)
END_MESSAGE_MAP()

LRESULT CDlgCourtship::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (!wParam)
			m_StaText.SetWindowText("");
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCourtship::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontColor(0xffff00);
	m_StaText.SetFontSize(8, 16);
	m_StaText.SetFontName(0);
	m_StaText.SetWindowText("");

	m_BtnContact.Init(rect.left, rect.top, "contact");
	m_BtnThanks.Init(rect.left, rect.top, "thanks");
	m_BtnKissBack.Init(rect.left, rect.top, "kissback");

	return TRUE;
}

BOOL CDlgCourtship::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		char szBg[64] = "receiveflowerBG" ;
		char szFlower[64] = "" ;
		sprintf ( szFlower, "%s", g_objHero.m_szData533C ) ;
		int nOffX = 0 ;
		int nOffY = 0 ;
		if ( g_objHero.GetData600C () == 1 )
		{
			if ( strncmp ( szFlower, "99", 2 ) == 0 )
			{
				if ( strncmp ( szFlower + 2, "9", 1 ) == 0 )
				{
					strcpy ( szBg, "sendflower999R" ) ;
					nOffX = -56 ;
					nOffY = -17 ;
				}
				else
				{
					strcpy ( szBg, "sendflower99R" ) ;
					nOffX = -22 ;
					nOffY = 0 ;
				}
			}
		}
		else if ( g_objHero.GetData600C () == 2 )
		{
			if ( strncmp ( szFlower, "99", 2 ) == 0 )
			{
				if ( strncmp ( szFlower + 2, "9", 1 ) == 0 )
				{
					strcpy ( szBg, "sendflower999W" ) ;
					nOffX = -43 ;
					nOffY = -17 ;
				}
				else
				{
					strcpy ( szBg, "sendflower99W" ) ;
					nOffX = -30 ;
					nOffY = -5 ;
				}
			}
		}
		m_strBg = szBg ;
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			szBg,
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show(0, nOffX + m_Pnt.x, nOffY + m_Pnt.y);
		else
			return FALSE;

		m_StaText.Show(m_Pnt.x, m_Pnt.y);
		m_BtnContact.Show(m_Pnt.x, m_Pnt.y);
		m_BtnThanks.Show(m_Pnt.x, m_Pnt.y);
		m_BtnKissBack.Show(m_Pnt.x, m_Pnt.y);
	}
	return TRUE;
}

void CDlgCourtship::OnBtnContact()
{
	m_setText.clear();
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_ANSWER, 0);
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_CLOSED, 0);
	this->EnableWindow(false);
}

void CDlgCourtship::OnBtnThanks()
{
	m_setText.clear();
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_ANSWER, 1);
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_CLOSED, 0);
	this->EnableWindow(false);
}

void CDlgCourtship::OnBtnKissBack()
{
	m_setText.clear();
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_ANSWER, 2);
	CDlgCourtship::GetParent()->PostMessage(WM_MY_MESSAGE, CRT_CLOSED, 0);
	this->EnableWindow(false);
}

void CDlgCourtship::SetInfo(const char* pszName, int nType, const char* pszWord)
{
	if (pszName)
	{
		memset(m_szName, 0, sizeof(m_szName));
		strcpy(m_szName, pszName);
		char szMsg[255] = "";
		char szText[255] = "";
		if (nType == 0)
			sprintf(szMsg, GameDataSetQuery()->GetStr(141900), m_szName);
		else
		{
			char szWord[64] = "";
			if (pszWord)
			{
				strcpy(szWord, pszWord);
				sprintf(szMsg, GameDataSetQuery()->GetStr(160055), m_szName, szWord);
			}
		}
		this->EnableWindow(true);
		sprintf(szText, "   %s", szMsg);
		m_StaText.SetWindowText(szText);
	}
}
