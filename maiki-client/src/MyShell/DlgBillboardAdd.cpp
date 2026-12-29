#include "stdafx.h"
#include "MyShell.h"
#include "DlgBillboardAdd.h"

#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BBA_SENT		= 0x139 ;

CDlgBillboardAdd::CDlgBillboardAdd(CWnd* pParent )
	: CMyDialog(CDlgBillboardAdd::IDD, pParent)
{
	m_bEditFocus = false ;
	m_wBoardIndex = 0xffff ;
}


void CDlgBillboardAdd::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1477, m_BtnOk);
	DDX_Control(pDX, 1093, m_EdtAd);
	DDX_Control(pDX, 2302, m_StaCost);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2303, m_StaEditPos);
}

BEGIN_MESSAGE_MAP(CDlgBillboardAdd, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1477, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_WM_MOUSEMOVE()
	ON_EN_SETFOCUS(1093, OnSetfocusEdtAd)
END_MESSAGE_MAP()

LRESULT CDlgBillboardAdd::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (!wParam)
		{
			m_bEditFocus = false;
			CDlgBillboardAdd::ClearEdit();
		}
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if (wParam == 2)
		{
			CDlgBillboardAdd::OnBtnClose();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgBillboardAdd::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(160016));
	m_StaTitle.SetFontType(2);
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_EdtAd.Init(rect.left, rect.top, true);
	m_EdtAd.SetFontColor(0xc69608);
	m_EdtAd.LimitText(80);
	m_StaCost.Init(rect.left, rect.top);
	m_StaCost.SetWindowText(GameDataSetQuery()->GetStr(160018));
	m_StaCost.SetFontColor(0xc69608);
	m_StaCost.SetFontType(1);
	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "PublicCancel");
	m_StaEditPos.Init(rect.left, rect.top, 1, "PublicInfoBG02");
	m_StaEditPos.SetWindowText("");
	m_strBg = "PublicBG02" ;
	return TRUE;
}

BOOL CDlgBillboardAdd::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show(0, m_Pnt.x, m_Pnt.y);

		m_StaEditPos.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_EdtAd.Show(m_Pnt.x, m_Pnt.y);
		m_StaCost.Show(m_Pnt.x, m_Pnt.y);
		m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);

		CRect rect;
		m_EdtAd.GetWindowRect(rect);
		CDlgBillboardAdd::ScreenToClient(rect);
		if (!m_bEditFocus)
			CMyBitmap::ShowString(rect.left + m_Pnt.x, rect.top + m_Pnt.y + 55,
				0xffff, GameDataSetQuery()->GetStr(160017));
	}
	return TRUE;
}

void CDlgBillboardAdd::OnBtnOk()
{
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160047));
		return;
	}
	if (g_objHero.GetEmoney() < 25)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160019));
		return;
	}
	char szText[128] = "";
	m_EdtAd.GetWindowText(szText, 128);
	if (szText)
	{
		if (strlen(szText) == 0)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160020));
			return;
		}
		else if (strlen(szText) > 80)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160021));
			return;
		}
	}
	g_objHero.SendName1D(szText, m_wBoardIndex);
	CDlgBillboardAdd::GetParent()->PostMessage(WM_MY_MESSAGE, BBA_SENT, 0);
	this->EnableWindow(false);
}

void CDlgBillboardAdd::OnSetfocusEdtAd()
{
}

void CDlgBillboardAdd::ClearEdit()
{
	if (m_bCreated)
		m_EdtAd.SetWindowText("");
}

void CDlgBillboardAdd::OnBtnClose()
{
	CDlgBillboardAdd::EnableWindow(false);
}

void CDlgBillboardAdd::OnBtnCancel()
{
	CDlgBillboardAdd::EnableWindow(false);
}

void CDlgBillboardAdd::OnBtnHelp()
{
}

void CDlgBillboardAdd::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtAd.SetFont ( g_pGameFont ) ;
}

BOOL CDlgBillboardAdd::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN && m_bCreated && m_StaEditPos.IsMouseFocus () && !m_bEditFocus )
	{
		m_EdtAd.SetWindowText ( "" ) ;
		m_bEditFocus = true ;
		m_EdtAd.SetFocus () ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

BOOL CDlgBillboardAdd::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtAd )
		return true ;
	return false ;
}
