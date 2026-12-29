#include "stdafx.h"
#include "MyShell.h"
#include "DlgCost.h"

#include "GameMsg.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "Hero.h"
#include "Item.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

const int	CST_PRICE			= 0x5C ;
const int	CST_PRICELOW		= 0x19C ;

CDlgCost::CDlgCost(CWnd* pParent )
	: CMyDialog(CDlgCost::IDD, pParent)
{
	m_idItem = 0 ;
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgCost::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1292, m_ImgPoint);
	DDX_Control(pDX, 1290, m_ImgGold);
	DDX_Control(pDX, 2189, m_BtnOk);
	DDX_Control(pDX, 2190, m_BtnCancel);
	DDX_Control(pDX, 2193, m_StaText3);
	DDX_Control(pDX, 2192, m_StaText2);
	DDX_Control(pDX, 2191, m_StaText1);
	DDX_Control(pDX, 2186, m_StaTitle);
	DDX_Control(pDX, 2187, m_BtnHelp);
	DDX_Control(pDX, 1200, m_EdtPoint);
	DDX_Control(pDX, 2194, m_EdtGold);
	DDX_Control(pDX, 2188, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgCost, CMyDialog)
	ON_BN_CLICKED(2188, OnBtnClose)
	ON_BN_CLICKED(2190, OnBtnClose)
	ON_BN_CLICKED(2189, OnBtnOk)
	ON_EN_SETFOCUS(2194, OnSetfocusEdtGold)
	ON_EN_KILLFOCUS(2194, OnKillfocusEdtGold)
	ON_EN_KILLFOCUS(1200, OnKillfocusEdtPoint)
	ON_EN_SETFOCUS(1200, OnSetfocusEdtPoint)
	ON_EN_CHANGE(2194, OnChangeEdtGold)
	ON_EN_CHANGE(1200, OnChangeEdtPoint)
END_MESSAGE_MAP()

BOOL CDlgCost::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

LRESULT CDlgCost::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
		{
			m_EdtGold.SetFocus();
			m_bReset[0] = true;
			m_bReset[1] = false;
			m_btPriceType = 1;
			m_nSkipPoint = 0;
			m_nSkipGold = 0;
			m_EdtPoint.SetWindowText("0");
			m_EdtGold.SetWindowText("0");
			m_bPriceAsked = false;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCost::OnBtnClose()
{
	this->EnableWindow(false);
}

BOOL CDlgCost::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "PublicCancel");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(140705));

	m_ImgPoint.Init(rect.left, rect.top, "PublicBtnMoney04", 2);
	m_ImgGold.Init(rect.left, rect.top, "PublicBtnMoney01", 2);

	m_StaText1.Init(rect.left, rect.top, 3);
	m_StaText2.Init(rect.left, rect.top, 3);
	m_StaText3.Init(rect.left, rect.top, 3);
	m_StaText1.SetFontColor(0xffffaa00);
	m_StaText2.SetFontColor(0xffffaa00);
	m_StaText3.SetFontColor(0xffff0000);
	m_StaText1.SetFontType(2);
	m_StaText2.SetFontType(2);
	m_StaText3.SetFontType(2);
	m_StaText1.SetWindowText(GameDataSetQuery()->GetStr(140702));
	m_StaText2.SetWindowText(GameDataSetQuery()->GetStr(140703));
	m_StaText3.SetWindowText(GameDataSetQuery()->GetStr(140704));

	m_EdtPoint.Init(rect.left, rect.top);
	m_EdtPoint.SetLimitText(12);
	m_EdtPoint.SetEditBkID("PublicSashName");
	m_EdtPoint.SetNumber(true);
	m_EdtPoint.SetZeroFirst(false);
	m_EdtPoint.SetWindowText("0");
	m_EdtGold.Init(rect.left, rect.top);
	m_EdtGold.SetLimitText(13);
	m_EdtGold.SetEditBkID("PublicSashName");
	m_EdtGold.SetNumber(true);
	m_EdtGold.SetZeroFirst(false);
	m_EdtGold.SetWindowText("0");

	m_strBg = "PublicBG02" ;
	return TRUE;
}

BOOL CDlgCost::Show()
{
	CMyDialog::Show () ;
	if (!m_bShow)
		return FALSE;

	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show(0, m_Pnt.x, m_Pnt.y);

		m_BtnOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_ImgPoint.Show(m_Pnt.x, m_Pnt.y);
		m_ImgGold.Show(m_Pnt.x, m_Pnt.y);
		m_StaText1.Show(m_Pnt.x, m_Pnt.y);
		m_StaText2.Show(m_Pnt.x, m_Pnt.y);
		m_StaText3.Show(m_Pnt.x, m_Pnt.y);
		m_EdtPoint.Show(m_Pnt.x, m_Pnt.y);
		m_EdtGold.Show(m_Pnt.x, m_Pnt.y);

		CRect rect;
		int nEdit = this->TestMouse(&rect);
		if (nEdit > 0 && m_bReset[nEdit - 1] == 0)
		{
			CDlgCost::ScreenToClient(rect);
			int nPosX = rect.left + m_Pnt.x;
			int nPosY = rect.top + m_Pnt.y - 15;
			CMySize sizeFont;
			CMyBitmap::GetFontSize(sizeFont);
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			char szTip[256];
			sprintf(szTip, GameDataSetQuery()->GetStr(140701));
			if (pAni)
			{
				CMyBitmap* pBmp = pAni->GetFrame(0);
				if (pBmp)
				{
					int nHeight = pBmp->GetHeight();
					int nWidth = pBmp->GetWidth();
					CRect rcSrc(0, 0, nWidth, nHeight);
					pAni->ShowEx(0, nPosX - 2, nPosY - 2, &rcSrc, strlen(szTip) * sizeFont.iWidth + 4, sizeFont.iHeight + 4);
				}
			}
			CMyBitmap::ShowString(nPosX, nPosY, 0xffffffff, szTip);
		}

		if (m_objEffect.TestEffect("BoothPrice"))
		{
			CMyPos posWorld, posBg ;
			g_objGameMap.Screen2World ( m_ptEffect.x + m_Pnt.x, m_ptEffect.y + m_Pnt.y, posWorld.x, posWorld.y ) ;
			g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
			m_objEffect.Process () ;
			m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
		}
	}
	return TRUE;
}

void CDlgCost::SetItemID(OBJID idItem)
{
	m_idItem = idItem;
	this->EnableWindow(true);
}

void CDlgCost::OnBtnOk()
{
	char szText[100];
	m_EdtPoint.GetWindowText(szText, 100);
	RemoveChar(szText, ',');
	__int64 i64Price = _atoi64(szText);
	if (i64Price > 0)
		m_btPriceType = 0;
	else
	{
		m_EdtGold.GetWindowText(szText, 100);
		RemoveChar(szText, ',');
		i64Price = _atoi64(szText);
		m_btPriceType = 1;
	}
	if (!m_bPriceAsked)
	{
		m_bPriceAsked = true;
		int nValue = (int)i64Price;
		if (m_btPriceType)
			nValue = (int)RoleDataQueryEx()->GetItemPrice4((unsigned __int64)(__int64)(int)i64Price);
		CItem* pItem = g_objHero.GetItem(m_idItem, true);
		if (pItem)
		{
			int nWorth = pItem->GetPriceValue();
			if (nWorth >= 1000 && nWorth > nValue * 5)
			{
				CDlgCost::GetParent()->PostMessage(WM_MY_MESSAGE, CST_PRICELOW, 0);
				return;
			}
		}
	}
	if (i64Price > 2000000000)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(120165));
		return;
	}
	CDlgCost::GetParent()->PostMessage(WM_MY_MESSAGE, CST_PRICE, (LPARAM)i64Price);
	this->EnableWindow(false);
}

BOOL CDlgCost::IsPointPrice()
{
	return m_btPriceType == 0;
}

void CDlgCost::OnSetfocusEdtGold()
{
	this->ResetEdit(&m_EdtPoint, &m_bReset[0]);
}

void CDlgCost::OnKillfocusEdtGold()
{
	m_bReset[0] = false;
}

void CDlgCost::OnSetfocusEdtPoint()
{
	this->ResetEdit(&m_EdtGold, &m_bReset[1]);
}

void CDlgCost::OnKillfocusEdtPoint()
{
	m_bReset[1] = false;
}

void CDlgCost::ResetEdit(CMyEdit* pEdit, BOOL* pbReset)
{
	if (*pbReset == 0)
	{
		*pbReset = 1;
		pEdit->SetWindowText("0");
		if (m_objEffect.TestEffect("BoothPrice"))
			m_objEffect.Clear();
		m_objEffect.Add("BoothPrice", 0, 0, 0, 0);
		CRect rect;
		pEdit->GetWindowRect(rect);
		CDlgCost::ScreenToClient(rect);
		m_ptEffect.x = rect.left;
		m_ptEffect.y = rect.top;
	}
}

int CDlgCost::TestMouse(CRect* pRect)
{
	CPoint pt;
	::GetCursorPos(&pt);
	CRect rect;
	m_EdtGold.GetWindowRect(rect);
	rect.right = rect.left + m_EdtGold.GetWidth();
	rect.bottom = rect.top + m_EdtGold.GetHeight();
	if (rect.PtInRect(pt))
	{
		*pRect = rect;
		return 1;
	}
	m_EdtPoint.GetWindowRect(rect);
	rect.right = rect.left + m_EdtPoint.GetWidth();
	rect.bottom = rect.top + m_EdtPoint.GetHeight();
	if (rect.PtInRect(pt))
	{
		*pRect = rect;
		return 2;
	}
	return 0;
}

void CDlgCost::FormatEdit(CMyEdit* pEdit, int* pnSkip)
{
	char szText[256];
	int nLimit = pEdit->GetLimitText();
	pEdit->GetWindowText(szText, nLimit);
	if (pEdit->GetWindowTextLength() > 0)
	{
		if (szText[0] == '0' && strlen(szText) > 1)
		{
			pEdit->SetWindowText(szText + 1);
			return;
		}
		(*pnSkip)++;
		if (*pnSkip % 2 == 0)
			return;
		RemoveChar(szText, ',');
		int nAmount = atoi(szText);
		if (nAmount <= 100)
			pEdit->SetFontColor(0xffffffff);
		else if (nAmount <= 1000)
			pEdit->SetFontColor(0xff00f0ff);
		else if (nAmount <= 10000)
			pEdit->SetFontColor(0xffffcc00);
		else
			pEdit->SetFontColor(0xffff2626);
		InsertComma(szText);
		pEdit->SetWindowText(szText);
		pEdit->SetSel(nLimit, nLimit);
	}
}

void CDlgCost::OnChangeEdtGold()
{
	this->FormatEdit(&m_EdtGold, &m_nSkipGold);
}

void CDlgCost::OnChangeEdtPoint()
{
	this->FormatEdit(&m_EdtPoint, &m_nSkipPoint);
}

void CDlgCost::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtPoint.SetFont ( g_pGameFont ) ;
		m_EdtGold.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgCost::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtGold || CWnd::GetFocus () == &m_EdtPoint ) )
		return true ;
	return false ;
}
