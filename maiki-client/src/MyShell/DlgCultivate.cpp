#include "stdafx.h"
#include "MyShell.h"
#include "DlgCultivate.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCultivate::CDlgCultivate(CWnd* pParent )
	: CMyDialog(CDlgCultivate::IDD, pParent)
{
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgCultivate::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1143, m_BtnOk);
	DDX_Control(pDX, 1103, m_BtnHelp);
	DDX_Control(pDX, 1102, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgCultivate, CMyDialog)
	ON_BN_CLICKED(1102, OnBtnCancel)
	ON_BN_CLICKED(1143, OnBtnOk)
END_MESSAGE_MAP()

LRESULT CDlgCultivate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if (wParam == 2)
		{
			CDlgCultivate::OnBtnCancel();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCultivate::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgCultivate::IDD ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnOk.SetEffectType(2);
	m_BtnCancel.Init(rect.left, rect.top, "PublicCancel");
	m_BtnCancel.SetEffectType(2);
	m_BtnHelp.Init(rect.left, rect.top, "ExerciseHelp");
	m_BtnHelp.SetEffectType(2);

	m_strBg = "PublicInfoBG02" ;
	return TRUE;
}

void CDlgCultivate::OnBtnCancel()
{
	this->EnableWindow(false);
	::PostCmd(CMD_NORMAL + 214, 6);
}

void CDlgCultivate::OnBtnOk()
{
	g_objHero.RequestTable(1);
	this->EnableWindow(false);
	::PostCmd(CMD_NORMAL + 214, 5);
}

BOOL CDlgCultivate::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
		else
			return FALSE;

		m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);

		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		int nLineHeight = sizeFont.iHeight * 2;
		int nPosY = 20;
		char szText[256];
		for (int i = 0; i < 3; i++)
		{
			strcpy(szText, GameDataSetQuery()->GetStr(141123 + i));
			CMyBitmap::ShowString(m_Pnt.x + 7, m_Pnt.y + nPosY, 0xff8b00, szText, GameDataSetQuery()->GetStr(50000), 16);
			nPosY += nLineHeight;
		}
		sprintf(szText, GameDataSetQuery()->GetStr(141126), m_nTime / 60, m_nTime % 60);
		CMyBitmap::ShowString(m_Pnt.x + 7, m_Pnt.y + nPosY, 0xff8b00, szText, GameDataSetQuery()->GetStr(50000), 16);
	}
	return TRUE;
}

void CDlgCultivate::SetTime(int nSecond)
{
	m_nTime = nSecond;
	this->EnableWindow(true);
}
