#include "stdafx.h"
#include "MyShell.h"
#include "DlgConverge.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	CVG_MODIFY			= 0xDF ;

CDlgConverge::CDlgConverge(CWnd* pParent )
	: CMyDialog(CDlgConverge::IDD, pParent)
{
}


void CDlgConverge::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2274, m_StaText1);
	DDX_Control(pDX, 2275, m_StaText2);
	DDX_Control(pDX, 2276, m_StaText3);
	DDX_Control(pDX, 2277, m_StaText4);
	DDX_Control(pDX, 2273, m_BtnModify);
	DDX_Control(pDX, 2272, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
}

BEGIN_MESSAGE_MAP(CDlgConverge, CMyDialog)
	ON_BN_CLICKED(2272, OnBtnOk)
	ON_BN_CLICKED(2273, OnBtnModify)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgConverge::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if (wParam == 2)
		{
			CDlgConverge::OnBtnOk();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgConverge::OnBtnOk()
{
	this->EnableWindow(false);
}

void CDlgConverge::OnBtnModify()
{
	CDlgConverge::GetParent()->PostMessage(WM_MY_MESSAGE, CVG_MODIFY, 2);
	this->EnableWindow(false);
}

void CDlgConverge::OnBtnHelp()
{
}

BOOL CDlgConverge::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnOk.SetEffectType(2);
	m_BtnModify.Init(rect.left, rect.top, "ChangBtn");
	m_BtnModify.SetEffectType(2);
	m_BtnHelp.Init(rect.left, rect.top, "ExerciseHelp");
	m_BtnHelp.SetEffectType(2);

	m_StaText1.Init(rect.left, rect.top, 3);
	m_StaText1.SetFontType(1);
	m_StaText1.SetWindowText(NULL);
	m_StaText2.Init(rect.left, rect.top, 3);
	m_StaText2.SetFontType(1);
	m_StaText2.SetWindowText(NULL);
	m_StaText3.Init(rect.left, rect.top, 3);
	m_StaText3.SetFontType(1);
	m_StaText3.SetWindowText(NULL);
	m_StaText4.Init(rect.left, rect.top, 3);
	m_StaText4.SetFontType(1);
	m_StaText4.SetWindowText(NULL);

	m_pStaText[0] = &m_StaText1;
	m_pStaText[1] = &m_StaText2;
	m_pStaText[2] = &m_StaText3;
	m_pStaText[3] = &m_StaText4;

	m_strBg = "Petdialog" ;
	return TRUE;
}

BOOL CDlgConverge::Show()
{
	CMyDialog::Show () ;
	if (!m_bShow)
		return TRUE;

	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
			ShowAni->Show(1, m_Pnt.x + 256, m_Pnt.y);
		}

		m_BtnModify.Show(m_Pnt.x, m_Pnt.y);
		m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);

		char szFont[32] = "";
		strcpy(szFont, GameDataSetQuery()->GetStr(50000));
		for (int i = 0; i < 4; i++)
		{
			CRect rect;
			::GetWindowRect(m_pStaText[i]->m_hWnd, rect);
			CDlgConverge::ScreenToClient(rect);
			char szText[256];
			strcpy(szText, GameDataSetQuery()->GetStr(141254 + i));
			CMyBitmap::ShowString(m_Pnt.x + rect.left, m_Pnt.y + rect.top, 0xc69608, szText, szFont, 14);
		}
	}
	return TRUE;
}
