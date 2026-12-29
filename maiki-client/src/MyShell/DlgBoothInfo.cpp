#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothInfo.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BTI_BUY			= 0xF2 ;
const int	BTI_DROP		= 0xF4 ;
const int	BTI_INVEST		= 0xFA ;

CDlgBoothInfo::CDlgBoothInfo(CWnd* pParent )
	: CMyDialog(CDlgBoothInfo::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgBoothInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2287, m_StaText5);
	DDX_Control(pDX, 2286, m_StaText4);
	DDX_Control(pDX, 2285, m_StaText3);
	DDX_Control(pDX, 2284, m_StaText2);
	DDX_Control(pDX, 2283, m_StaText1);
	DDX_Control(pDX, 1527, m_BtnUserInvest);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1528, m_BtnFactionInvest);
	DDX_Control(pDX, 1526, m_BtnDrop);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1529, m_BtnBuy);
}

BEGIN_MESSAGE_MAP(CDlgBoothInfo, CMyDialog)
	ON_BN_CLICKED(1529, OnBtnBuy)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1526, OnBtnDrop)
	ON_BN_CLICKED(1528, OnBtnFactionInvest)
	ON_BN_CLICKED(1527, OnBtnUserInvest)
END_MESSAGE_MAP()

LRESULT CDlgBoothInfo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if (wParam == 2)
		{
			CDlgBoothInfo::OnBtnClose();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgBoothInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(141759));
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
	m_StaText1.SetStaticPosType(0);
	m_StaText2.SetStaticPosType(0);
	m_StaText3.SetStaticPosType(0);
	m_StaText4.SetStaticPosType(0);
	m_StaText5.SetStaticPosType(0);
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnUserInvest.Init(rect.left, rect.top, "UserInvest");
	m_BtnFactionInvest.Init(rect.left, rect.top, "FactionInvest");
	m_BtnDrop.Init(rect.left, rect.top, "DropAsset");
	m_BtnBuy.Init(rect.left, rect.top, "BoothBuy");
	m_BtnBuy.SetImageOffset(0, -21);
	m_StaText4.SetWindowText(GameDataSetQuery()->GetStr(141756));
	m_StaText5.SetWindowText(GameDataSetQuery()->GetStr(141757));
	m_strBg = "BankBG" ;
	return TRUE;
}

BOOL CDlgBoothInfo::Show()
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

	m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
	m_StaText1.Show(m_Pnt.x, m_Pnt.y);
	m_StaText2.Show(m_Pnt.x, m_Pnt.y);
	m_StaText3.Show(m_Pnt.x, m_Pnt.y);
	m_StaText4.Show(m_Pnt.x, m_Pnt.y);
	m_StaText5.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
	m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnDrop.IsWindowEnabled())
		m_BtnDrop.Show(m_Pnt.x, m_Pnt.y);
	m_BtnFactionInvest.Show(m_Pnt.x, m_Pnt.y);
	m_BtnUserInvest.Show(m_Pnt.x, m_Pnt.y);
	m_BtnBuy.Show(m_Pnt.x, m_Pnt.y);
	return TRUE;
}

void CDlgBoothInfo::UpdateInfo()
{
	for (int i = 0; i < 4; i++)
		m_pBtnShown[i] = NULL;
	this->EnableWindow(true);
	char szMsg[255] = "";
	switch (g_objHero.m_wData5310)
	{
	case 0:
	case 1:
	case 4:
		sprintf(szMsg, GameDataSetQuery()->GetStr(141753), g_objHero.m_str52E8.c_str());
		m_StaText1.SetWindowText(szMsg);
		break;
	case 2:
	case 3:
		sprintf(szMsg, GameDataSetQuery()->GetStr(141752), g_objHero.m_str52E8.c_str());
		m_StaText1.SetWindowText(szMsg);
		break;
	default:
		break;
	}
	char szText[255] = "";
	_ui64toa(((unsigned __int64)g_objHero.m_dwData530C << 32) | g_objHero.m_dwData5308, szMsg, 10);
	InsertComma(szMsg);
	sprintf(szText, GameDataSetQuery()->GetStr(141754), szMsg);
	m_StaText2.SetWindowText(szText);
	_ui64toa(((unsigned __int64)g_objHero.m_dwData5304 << 32) | g_objHero.m_dwData5300, szMsg, 10);
	InsertComma(szMsg);
	sprintf(szText, GameDataSetQuery()->GetStr(141755), szMsg);
	m_StaText3.SetWindowText(szText);
	if (m_BtnDrop.IsWindowEnabled())
		m_BtnDrop.Show(m_Pnt.x, m_Pnt.y);
	m_BtnFactionInvest.Show(m_Pnt.x, m_Pnt.y);
	m_BtnUserInvest.Show(m_Pnt.x, m_Pnt.y);
	m_BtnBuy.Show(m_Pnt.x, m_Pnt.y);
	if (g_objHero.m_dwData5314 != 0)
	{
		m_pBtnShown[0] = &m_BtnDrop;
		m_pBtnShown[1] = &m_BtnUserInvest;
		m_pBtnShown[2] = &m_BtnFactionInvest;
		m_pBtnShown[3] = &m_BtnBuy;
		m_BtnDrop.EnableWindow(true);
		this->LayoutButtons(4);
	}
	else
	{
		m_pBtnShown[0] = &m_BtnUserInvest;
		m_pBtnShown[1] = &m_BtnFactionInvest;
		m_pBtnShown[2] = &m_BtnBuy;
		m_BtnDrop.EnableWindow(false);
		this->LayoutButtons(3);
	}
}

void CDlgBoothInfo::LayoutButtons(int nAmount)
{
	CRect rect;
	CMyDialog::GetDlgRect(rect);
	int nX = BoothInfoFirstX(rect.left, rect.right, nAmount);
	for (int i = 0; i < 4; i++)
	{
		if (m_pBtnShown[i] == NULL || !m_pBtnShown[i]->IsWindowEnabled())
			continue;
		CRect rcBtn;
		::GetWindowRect(m_pBtnShown[i]->m_hWnd, rcBtn);
		this->ScreenToClient(rcBtn);
		m_pBtnShown[i]->MoveWindow(nX, rcBtn.top, rcBtn.right - rcBtn.left, rcBtn.bottom - rcBtn.top, false);
		nX = BoothInfoNextX(nX, rcBtn.right - rcBtn.left, nAmount, i);
	}
}

void CDlgBoothInfo::OnBtnBuy()
{
	CDlgBoothInfo::GetParent()->PostMessage(WM_MY_MESSAGE, BTI_BUY, 0);
	this->EnableWindow(false);
}

void CDlgBoothInfo::OnBtnDrop()
{
	if (!g_objHero.m_dwData5314)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(141805));
		return;
	}
	CDlgBoothInfo::GetParent()->PostMessage(WM_MY_MESSAGE, BTI_DROP, 0);
	this->EnableWindow(false);
}

void CDlgBoothInfo::OnBtnFactionInvest()
{
	CDlgBoothInfo::GetParent()->PostMessage(WM_MY_MESSAGE, BTI_INVEST, 1);
	this->EnableWindow(false);
}

void CDlgBoothInfo::OnBtnUserInvest()
{
	CDlgBoothInfo::GetParent()->PostMessage(WM_MY_MESSAGE, BTI_INVEST, 2);
	this->EnableWindow(false);
}

void CDlgBoothInfo::OnBtnClose()
{
	this->EnableWindow(false);
}
