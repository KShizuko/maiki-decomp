#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothPurchase.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BTP_BUY			= 0xF8 ;

CDlgBoothPurchase::CDlgBoothPurchase(CWnd* pParent )
	: CMyDialog(CDlgBoothPurchase::IDD, pParent)
{
}


void CDlgBoothPurchase::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2288, m_StaText6);
	DDX_Control(pDX, 2287, m_StaText5);
	DDX_Control(pDX, 2286, m_StaText4);
	DDX_Control(pDX, 2285, m_StaText3);
	DDX_Control(pDX, 2284, m_StaText2);
	DDX_Control(pDX, 2283, m_StaText1);
	DDX_Control(pDX, 2296, m_BtnUserBuy);
	DDX_Control(pDX, 2299, m_BtnHelp);
	DDX_Control(pDX, 2191, m_BtnFactionBuy);
	DDX_Control(pDX, 2295, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgBoothPurchase, CMyDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2191, OnBtnFactionBuy)
	ON_BN_CLICKED(2296, OnBtnUserBuy)
	ON_BN_CLICKED(2295, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgBoothPurchase::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND)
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

HBRUSH CDlgBoothPurchase::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}

void CDlgBoothPurchase::OnMove(int x, int y)
{
	CMyDialog::OnMove(x, y);

	m_Pnt.x = x;
	m_Pnt.y = y;
}

BOOL CDlgBoothPurchase::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgBoothPurchase::IDD ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(141760));
	m_StaText6.Init(rect.left, rect.top, 3);
	m_StaText5.Init(rect.left, rect.top, 3);
	m_StaText4.Init(rect.left, rect.top, 3);
	m_StaText3.Init(rect.left, rect.top, 3);
	m_StaText2.Init(rect.left, rect.top, 3);
	m_StaText1.Init(rect.left, rect.top, 3);
	m_StaText1.SetFontType(1);
	m_StaText2.SetFontType(1);
	m_StaText3.SetFontType(1);
	m_StaText4.SetFontType(1);
	m_StaText5.SetFontType(1);
	m_StaText6.SetFontType(1);
	m_StaText1.SetStaticPosType(0);
	m_StaText2.SetStaticPosType(0);
	m_StaText3.SetStaticPosType(0);
	m_StaText4.SetStaticPosType(0);
	m_StaText5.SetStaticPosType(0);
	m_StaText6.SetStaticPosType(0);
	m_BtnUserBuy.Init(rect.left, rect.top, "UserBoothBuy");
	m_BtnFactionBuy.Init(rect.left, rect.top, "FactionBoothBuy");
	m_BtnCancel.Init(rect.left, rect.top, "PublicClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_StaText2.SetWindowText(GameDataSetQuery()->GetStr(141762));
	m_StaText4.SetWindowText(GameDataSetQuery()->GetStr(141764));
	m_StaText5.SetWindowText(GameDataSetQuery()->GetStr(141765));
	m_StaText6.SetWindowText(GameDataSetQuery()->GetStr(141766));
	m_strBg = "BankBG" ;
	return TRUE;
}

BOOL CDlgBoothPurchase::Show()
{
	if (!m_bShow)
		return FALSE;

	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
		ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
	else
		return FALSE;

	m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
	m_StaText6.Show(m_Pnt.x, m_Pnt.y);
	m_StaText5.Show(m_Pnt.x, m_Pnt.y);
	m_StaText4.Show(m_Pnt.x, m_Pnt.y);
	m_StaText3.Show(m_Pnt.x, m_Pnt.y);
	m_StaText2.Show(m_Pnt.x, m_Pnt.y);
	m_StaText1.Show(m_Pnt.x, m_Pnt.y);
	m_BtnUserBuy.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
	m_BtnFactionBuy.Show(m_Pnt.x, m_Pnt.y);
	m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
	return TRUE;
}

void CDlgBoothPurchase::UpdateInfo()
{
	this->EnableWindow(true);
	char szMsg[255] = "";
	sprintf(szMsg, GameDataSetQuery()->GetStr(141761), g_objHero.m_str52E8.c_str());
	m_StaText1.SetWindowText(szMsg);
	char szGold[255] = "";
	_ui64toa(((unsigned __int64)g_objHero.m_dwData5304 << 32) | g_objHero.m_dwData5300, szGold, 10);
	InsertComma(szGold);
	sprintf(szMsg, GameDataSetQuery()->GetStr(141763), szGold);
	m_StaText3.SetWindowText(szMsg);
}

void CDlgBoothPurchase::OnBtnFactionBuy()
{
	if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(141797));
		return;
	}
	CDlgBoothPurchase::GetParent()->PostMessage(WM_MY_MESSAGE, BTP_BUY, 1);
	this->EnableWindow(false);
}

void CDlgBoothPurchase::OnBtnUserBuy()
{
	CDlgBoothPurchase::GetParent()->PostMessage(WM_MY_MESSAGE, BTP_BUY, 2);
	this->EnableWindow(false);
}

void CDlgBoothPurchase::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgBoothPurchase::OnBtnClose()
{
	this->EnableWindow(false);
}
