#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothMoney.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include "Nobility.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BTM_TYPE_NOBILITY	= 205 ;

CDlgBoothMoney::CDlgBoothMoney(CWnd* pParent )
	: CMyDialog(CDlgBoothMoney::IDD, pParent)
{
	m_nChange = 0 ;
}


void CDlgBoothMoney::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2291, m_StaText4);
	DDX_Control(pDX, 2290, m_StaText3);
	DDX_Control(pDX, 2289, m_StaText2);
	DDX_Control(pDX, 2288, m_StaText1);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2293, m_StaGold);
	DDX_Control(pDX, 1292, m_ImgGold);
	DDX_Control(pDX, 1290, m_ImgEmoney);
	DDX_Control(pDX, 2299, m_BtnHelp);
	DDX_Control(pDX, 2286, m_EdtEmoney);
	DDX_Control(pDX, 2295, m_BtnClose);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgBoothMoney, CMyDialog)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(2295, OnBtnClose)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_EN_CHANGE(2286, OnChangeEdtEmoney)
END_MESSAGE_MAP()

LRESULT CDlgBoothMoney::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
			m_EdtEmoney.SetFocus();
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if (wParam == 2)
		{
			this->EnableWindow(false);
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgBoothMoney::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(141790));
	m_StaText1.Init(rect.left, rect.top, 3);
	m_StaText2.Init(rect.left, rect.top, 3);
	m_StaText3.Init(rect.left, rect.top, 3);
	m_StaText4.Init(rect.left, rect.top, 3);
	m_StaText1.SetFontType(1);
	m_StaText2.SetFontType(1);
	m_StaText3.SetFontType(1);
	m_StaText4.SetFontType(1);
	m_StaText1.SetStaticPosType(0);
	m_StaText2.SetStaticPosType(0);
	m_StaText3.SetStaticPosType(0);
	m_StaText4.SetStaticPosType(0);
	m_ImgEmoney.Init(rect.left, rect.top, "PublicBtnMoney04", 2);
	m_ImgGold.Init(rect.left, rect.top, "PublicBtnMoney01", 2);
	m_EdtEmoney.Init(rect.left, rect.top);
	m_EdtEmoney.LimitText(12);
	m_EdtEmoney.SetEditBkID("PublicSashName");
	m_EdtEmoney.SetNumber(true);
	m_EdtEmoney.SetZeroFirst(false);
	m_EdtEmoney.SetWindowText("0");
	m_BtnCancel.Init(rect.left, rect.top, "PublicClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_StaGold.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaGold.SetStaticPosType(0);
	m_StaText1.SetWindowText(GameDataSetQuery()->GetStr(141791));
	m_StaText2.SetWindowText(GameDataSetQuery()->GetStr(141792));
	m_StaText3.SetWindowText(GameDataSetQuery()->GetStr(141793));
	m_StaText4.SetWindowText(GameDataSetQuery()->GetStr(141794));
	m_strBg = "BankBG" ;
	return TRUE;
}

BOOL CDlgBoothMoney::Show()
{
	CMyDialog::Show () ;
	if (!m_bShow)
		return FALSE;

	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
		ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
	else
		return FALSE;

	m_StaText1.Show(m_Pnt.x, m_Pnt.y);
	m_StaText2.Show(m_Pnt.x, m_Pnt.y);
	m_StaText3.Show(m_Pnt.x, m_Pnt.y);
	m_StaText4.Show(m_Pnt.x, m_Pnt.y);
	m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
	m_StaGold.Show(m_Pnt.x, m_Pnt.y);
	m_ImgGold.Show(m_Pnt.x, m_Pnt.y);
	m_ImgEmoney.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
	m_EdtEmoney.Show(m_Pnt.x, m_Pnt.y);
	m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
	m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
	return TRUE;
}

void CDlgBoothMoney::ResetMoney(int nType)
{
	this->EnableWindow(true);
	m_EdtEmoney.SetWindowText("0");
	m_StaGold.SetWindowText("0");
	m_nType = nType;
}

void CDlgBoothMoney::OnBtnOk()
{
	char szText[255] = "";
	m_EdtEmoney.GetWindowText(szText, 12);
	RemoveChar(szText, ',');
	DWORD dwEmoney = atoi(szText);
	if (dwEmoney > 0)
	{
		if (g_objHero.GetEmoney() < dwEmoney)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(141799));
			return;
		}
		if (m_nType == BTM_TYPE_NOBILITY)
			g_objHero.QueryNobility()->SendMsg1032Act08(dwEmoney, 1);
		else
			g_objHero.SendAction25EF(0, dwEmoney, 1);
		this->EnableWindow(false);
	}
}

void CDlgBoothMoney::OnChangeEdtEmoney()
{
	char szText[255] = "";
	m_EdtEmoney.GetWindowText(szText, 12);
	if (m_EdtEmoney.GetWindowTextLength() <= 0)
	{
		m_StaGold.SetWindowText("0");
		return;
	}
	m_nChange++;
	if (m_nChange % 2 == 0)
		return;
	RemoveChar(szText, ',');
	__int64 i64Emoney = __min(_atoi64(szText), (__int64)g_objHero.GetEmoney());
	i64Emoney = __min(i64Emoney, 0x7fffffff);
	char szGold[255] = "";
	_ui64toa(i64Emoney * 73000, szGold, 10);
	InsertComma(szGold);
	m_StaGold.SetWindowText(szGold);
	_ui64toa(i64Emoney, szText, 10);
	InsertComma(szText);
	m_EdtEmoney.SetWindowText(szText);
	m_EdtEmoney.SendMessage(EM_SETSEL, 12, 12);
	m_EdtEmoney.SendMessage(EM_SCROLLCARET, 0, 0);
}

void CDlgBoothMoney::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgBoothMoney::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgBoothMoney::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtEmoney.SetFont ( g_pGameFont ) ;
}

BOOL CDlgBoothMoney::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtEmoney )
		return true ;
	return false ;
}
