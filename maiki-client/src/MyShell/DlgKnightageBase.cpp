#include "stdafx.h"
#include "myshell.h"
#include "DlgKnightageBase.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "MyGameDataImp.h"
#include "MyShellDlg.h"
#include "DlgFamilyWar.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	KNB_ON_ENDOW			= 0x11D ;
const int	KNB_ON_RECRUIT			= 0x118 ;
const int	KNB_ON_EXIT				= 0x119 ;
const int	KNB_ON_DAREOUT			= 0x177 ;
const int	KNB_ON_TUTORIAL			= 0x28C ;
const int	KNB_TUTORIAL_ARG		= 0x50001 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

CDlgKnightageBase::CDlgKnightageBase(CWnd* pParent )
	: CMyDialog(CDlgKnightageBase::IDD, pParent)
{
}


void CDlgKnightageBase::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3134, m_BtnTutorial);
	DDX_Control(pDX, 2239, m_Sta2239);
	DDX_Control(pDX, 1966, m_Sta1966);
	DDX_Control(pDX, 2433, m_Img2433);
	DDX_Control(pDX, 1961, m_Sta1961);
	DDX_Control(pDX, 2430, m_Img2430);
	DDX_Control(pDX, 1960, m_Sta1960);
	DDX_Control(pDX, 1949, m_Sta1949);
	DDX_Control(pDX, 2468, m_Sta2468);
	DDX_Control(pDX, 2466, m_Sta2466);
	DDX_Control(pDX, 2467, m_Sta2467);
	DDX_Control(pDX, 1799, m_BtnDareOut);
	DDX_Control(pDX, 1637, m_BtnJoin);
	DDX_Control(pDX, 1947, m_Sta1947);
	DDX_Control(pDX, 1946, m_Sta1946);
	DDX_Control(pDX, 1945, m_Sta1945);
	DDX_Control(pDX, 1944, m_Sta1944);
	DDX_Control(pDX, 1943, m_Sta1943);
	DDX_Control(pDX, 1942, m_Sta1942);
	DDX_Control(pDX, 1941, m_Sta1941);
	DDX_Control(pDX, 1940, m_Sta1940);
	DDX_Control(pDX, 1939, m_Sta1939);
	DDX_Control(pDX, 1938, m_Sta1938);
	DDX_Control(pDX, 1937, m_Sta1937);
	DDX_Control(pDX, 1936, m_Sta1936);
	DDX_Control(pDX, 1935, m_Sta1935);
	DDX_Control(pDX, 1934, m_Sta1934);
	DDX_Control(pDX, 1798, m_BtnEndow);
}


BEGIN_MESSAGE_MAP(CDlgKnightageBase, CMyDialog)
	ON_BN_CLICKED(1798, OnBtnEndow)
	ON_BN_CLICKED(1637, OnBtnJoin)
	ON_BN_CLICKED(1799, OnBtnDareOut)
	ON_BN_CLICKED(3134, OnBtnTutorial)
END_MESSAGE_MAP()

void CDlgKnightageBase::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		if (m_Sta1946.IsWindowEnabled())
			m_Sta1946.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1944.IsWindowEnabled())
			m_Sta1944.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1942.IsWindowEnabled())
			m_Sta1942.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1940.IsWindowEnabled())
			m_Sta1940.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1938.IsWindowEnabled())
			m_Sta1938.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1936.IsWindowEnabled())
			m_Sta1936.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1934.IsWindowEnabled())
			m_Sta1934.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1947.IsWindowEnabled())
			m_Sta1947.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1945.IsWindowEnabled())
			m_Sta1945.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1943.IsWindowEnabled())
			m_Sta1943.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1941.IsWindowEnabled())
			m_Sta1941.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1939.IsWindowEnabled())
			m_Sta1939.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1937.IsWindowEnabled())
			m_Sta1937.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1935.IsWindowEnabled())
			m_Sta1935.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnEndow.IsWindowEnabled())
			m_BtnEndow.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnJoin.IsWindowEnabled())
			m_BtnJoin.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta2466.IsWindowEnabled())
			m_Sta2466.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta2468.IsWindowEnabled())
			m_Sta2468.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta2467.IsWindowEnabled())
			m_Sta2467.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnDareOut.IsWindowEnabled())
			m_BtnDareOut.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Img2430.IsWindowEnabled())
			m_Img2430.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1960.IsWindowEnabled())
			m_Sta1960.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1949.IsWindowEnabled())
			m_Sta1949.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1961.IsWindowEnabled())
			m_Sta1961.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta2239.IsWindowEnabled())
			m_Sta2239.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Sta1966.IsWindowEnabled())
			m_Sta1966.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_Img2433.IsWindowEnabled())
			m_Img2433.Show(m_Pnt.x + x, m_Pnt.y + y);
		m_BtnTutorial.Show(m_Pnt.x + x, m_Pnt.y + y);

		if (!m_Sta1941.IsWindowEnabled())
			return;
		CPoint pt;
		::GetCursorPos(&pt);
		CRect rect;
		::GetWindowRect(m_Sta1941.m_hWnd, rect);
		int nStrId = 0;
		CPoint ptTip;
		if (::PtInRect(rect, pt))
		{
			ptTip = rect.TopLeft();
			::ScreenToClient(CDlgKnightageBase::GetParent()->GetParent()->GetSafeHwnd(), &ptTip);
			nStrId = g_objHero.GetInfo1510()->usData14 + 129358;
		}
		else
		{
			::GetWindowRect(m_Sta1947.m_hWnd, rect);
			if (!::PtInRect(rect, pt))
				return;
			ptTip = rect.TopLeft();
			::ScreenToClient(CDlgKnightageBase::GetParent()->GetParent()->GetSafeHwnd(), &ptTip);
			nStrId = g_objHero.GetInfo1510()->dwData44 + 129370;
		}
		if (nStrId)
			::ShowTipText(GameDataSetQuery()->GetStr(nStrId), ptTip.x, ptTip.y, 20, 0xFFFFFFFF, 0);
	}
}

LRESULT CDlgKnightageBase::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE && wParam == 1)
		CDlgKnightageBase::SetKnightBaseData();

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgKnightageBase::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgKnightageBase::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_Img2430.Init(rect.left, rect.top, NULL, BOOTHITEM_IMAGE, -1, "PublicSash32");
	m_Img2430.SetBkOffset(0, 1);
	m_Img2430.SetItemPos(154);
	m_Img2433.Init(rect.left, rect.top, NULL, BOOTHITEM_IMAGE, -1, "PublicSash32");
	m_Img2433.SetBkOffset(0, 1);
	m_Img2433.SetItemPos(170);
	m_Sta2239.Init(rect.left, rect.top);
	m_Sta2239.SetFontName(0);
	m_Sta2239.SetFontType(3);
	m_Sta2239.SetFontColor(0xFFFFFF);
	m_Sta1966.Init(rect.left, rect.top);
	m_Sta1966.SetFontName(0);
	m_Sta1966.SetFontType(3);
	m_Sta1966.SetFontColor(0xFFFFFF);
	m_Sta1960.Init(rect.left, rect.top);
	m_Sta1960.SetFontName(0);
	m_Sta1960.SetFontType(3);
	m_Sta1960.SetWindowText(GameDataSetQuery()->GetStr(129355));
	m_Sta1949.Init(rect.left, rect.top);
	m_Sta1949.SetFontName(0);
	m_Sta1949.SetFontType(3);
	m_Sta1961.Init(rect.left, rect.top, 2);
	m_Sta1961.SetFontName(0);
	m_Sta1961.SetFontType(3);
	m_Sta1961.SetFontSize(8, 16);
	m_Sta1961.SetFontColor(0xFFFFFF);
	m_Sta1961.SetWindowText(GameDataSetQuery()->GetStr(127216));
	m_BtnJoin.Init(rect.left, rect.top, "SynJoinBtn");
	m_Sta1947.Init(rect.left, rect.top);
	m_Sta1947.SetFontType(2);
	m_Sta1946.Init(rect.left, rect.top, 3);
	m_Sta1946.SetFontType(2);
	m_Sta1945.Init(rect.left, rect.top);
	m_Sta1945.SetFontType(2);
	m_Sta1944.Init(rect.left, rect.top, 3);
	m_Sta1944.SetFontType(2);
	m_Sta1943.Init(rect.left, rect.top);
	m_Sta1943.SetFontType(2);
	m_Sta1942.Init(rect.left, rect.top, 3);
	m_Sta1942.SetFontType(2);
	m_Sta1941.Init(rect.left, rect.top);
	m_Sta1941.SetFontType(2);
	m_Sta1940.Init(rect.left, rect.top, 3);
	m_Sta1940.SetFontType(2);
	m_Sta1939.Init(rect.left, rect.top);
	m_Sta1939.SetFontType(2);
	m_Sta1938.Init(rect.left, rect.top, 3);
	m_Sta1938.SetFontType(2);
	m_Sta1937.Init(rect.left, rect.top);
	m_Sta1937.SetFontType(2);
	m_Sta1936.Init(rect.left, rect.top, 3);
	m_Sta1936.SetFontType(2);
	m_Sta1935.Init(rect.left, rect.top);
	m_Sta1935.SetFontType(2);
	m_Sta1934.Init(rect.left, rect.top, 3);
	m_Sta1934.SetFontType(2);
	m_BtnEndow.Init(rect.left, rect.top, "SynEndow");
	m_Sta1946.SetWindowText(GameDataSetQuery()->GetStr(129050));
	m_Sta1944.SetWindowText(GameDataSetQuery()->GetStr(129051));
	m_Sta1942.SetWindowText(GameDataSetQuery()->GetStr(129052));
	m_Sta1940.SetWindowText(GameDataSetQuery()->GetStr(129053));
	m_Sta1938.SetWindowText(GameDataSetQuery()->GetStr(129054));
	m_Sta1936.SetWindowText(GameDataSetQuery()->GetStr(129055));
	m_Sta1934.SetWindowText(GameDataSetQuery()->GetStr(129056));
	CDlgKnightageBase::ResetBaseData();
	m_Sta2466.Init(rect.left, rect.top);
	m_Sta2466.SetWindowText("");
	m_Sta2466.SetFontName(0);
	m_Sta2466.SetFontType(3);
	m_Sta2466.SetFontColor(0xC69608);
	m_Sta2468.Init(rect.left, rect.top);
	m_Sta2468.SetWindowText("");
	m_Sta2468.SetFontName(0);
	m_Sta2468.SetFontType(3);
	m_Sta2468.SetFontColor(0xFFFFFFFF);
	m_Sta2467.Init(rect.left, rect.top);
	m_Sta2467.SetWindowText("");
	m_Sta2467.SetFontName(0);
	m_Sta2467.SetFontType(3);
	m_BtnDareOut.Init(rect.left, rect.top, "Fam-dareout");
	m_BtnTutorial.Init(rect.left, rect.top, "Tutorial");

	return TRUE;
}

void CDlgKnightageBase::ResetBaseData()
{
	m_Sta1946.EnableWindow(TRUE);
	m_Sta1944.EnableWindow(TRUE);
	m_Sta1942.EnableWindow(TRUE);
	m_Sta1940.EnableWindow(TRUE);
	m_Sta1938.EnableWindow(TRUE);
	m_Sta1936.EnableWindow(TRUE);
	m_Sta1934.EnableWindow(TRUE);
	m_Sta1945.EnableWindow(TRUE);
	m_Sta1943.EnableWindow(TRUE);
	m_Sta1941.EnableWindow(TRUE);
	m_Sta1939.EnableWindow(TRUE);
	m_Sta1937.EnableWindow(TRUE);
	m_Sta1935.EnableWindow(TRUE);
	m_BtnEndow.EnableWindow(TRUE);
	m_BtnJoin.EnableWindow(TRUE);
	m_Img2430.EnableWindow(FALSE);
	m_Sta1960.EnableWindow(FALSE);
	m_Sta1949.EnableWindow(FALSE);
	m_Sta2239.EnableWindow(FALSE);
	m_Sta1966.EnableWindow(FALSE);
	m_Img2433.EnableWindow(FALSE);
	m_Sta1961.EnableWindow(FALSE);
	m_Img2430.RemoveImage();
	m_Img2433.RemoveImage();
	m_Sta2467.EnableWindow(FALSE);
	m_Sta2466.EnableWindow(FALSE);
	m_Sta2468.EnableWindow(FALSE);
	m_BtnDareOut.EnableWindow(FALSE);
}

void CDlgKnightageBase::SetKnightBaseData()
{
	CDlgKnightageBase::ResetBaseData();
	if (g_objHero.GetDataDD8()->idLink)
	{
		HeroInfo1510* pInfo = g_objHero.GetInfo1510();
		if (!pInfo)
			return;
		if (pInfo->dwData3C)
		{
			m_Sta2467.EnableWindow(TRUE);
			m_Sta2466.EnableWindow(TRUE);
			m_Sta2468.EnableWindow(TRUE);
			m_Sta2467.SetWindowText("");
			char szText[256] = "";
			GameMapFileInfo* pMap = GetGameMapFile(pInfo->dwData3C);
			strcpy(szText, GameDataSetQuery()->GetStr(143233));
			m_Sta2466.SetWindowText(szText);
			m_Sta2468.SetWindowText(pMap ? pMap->strName.c_str() : "unknow");
			if ((int)pInfo->dwData40 > 0)
			{
				m_Sta2467.SetWindowText(GameDataSetQuery()->GetStr(143234));
				m_Sta2467.SetFontColor(0xFFFF0000);
			}
			else
			{
				m_Sta2467.SetWindowText(GameDataSetQuery()->GetStr(143221));
				m_Sta2467.SetFontColor(0xFFFFFFFF);
			}
			CDlgKnightageBase::SetOccupyData();
		}
		if (pInfo->dwData38)
		{
			m_Sta2466.EnableWindow(TRUE);
			m_Sta2468.EnableWindow(TRUE);
			char szText[256] = "";
			GameMapFileInfo* pMap = GetGameMapFile(pInfo->dwData38);
			strcpy(szText, GameDataSetQuery()->GetStr(143235));
			m_Sta2466.SetWindowText(szText);
			m_Sta2468.SetWindowText(pMap ? pMap->strName.c_str() : "unknow");
			if (g_objHero.GetDataDD8()->usData == 100)
				m_BtnDareOut.EnableWindow(TRUE);
		}
		m_Sta1935.SetWindowText((char*)pInfo->dwData04);
		m_Sta1937.SetWindowText((char*)&pInfo->usData16);
		char szBuf[256] = "";
		sprintf(szBuf, "%d", pInfo->dwData30[1]);
		m_Sta1939.SetWindowText(szBuf);
		sprintf(szBuf, "%I64d", pInfo->i64Data28);
		InsertComma(szBuf);
		m_Sta1943.SetWindowText(szBuf);
		sprintf(szBuf, "%d", pInfo->dwData48[1]);
		m_Sta1945.SetWindowText(szBuf);
		m_BtnEndow.EnableWindow(TRUE);
		if (g_objHero.GetDataDD8()->usData == 100)
			m_BtnJoin.ChangeImage("Fam-Recruit");
		else
			m_BtnJoin.ChangeImage("Fam-Exit");
		CDlgKnightageBase::SetRankText();
	}
	else
	{
		m_Sta1947.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1945.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1943.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1941.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1939.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1937.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1935.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_BtnEndow.EnableWindow(FALSE);
		m_BtnJoin.ChangeImage("SynJoinBtn");
	}
}

void CDlgKnightageBase::SetRankText()
{
	HeroInfo1510* pInfo = g_objHero.GetInfo1510();
	if (!pInfo)
		return;
	m_Sta1941.SetWindowText(GameDataSetQuery()->GetStr(pInfo->usData14 + 129380));
	m_Sta1947.SetWindowText(GameDataSetQuery()->GetStr(pInfo->dwData44 + 129390));
}

void CDlgKnightageBase::SetOccupyData()
{
	if (!g_objHero.GetDataDD8()->idLink)
		return;
	HeroInfo1510* pInfo = g_objHero.GetInfo1510();
	HERO_RECORD1C04* pRec = g_objHero.GetRecord1C04();
	if (!pInfo)
		return;
	if (!pInfo->dwData3C)
		return;
	if (!pRec)
		return;
	if (pInfo->dwData3C != pRec->dwData0C)
		return;
	m_Sta1960.EnableWindow(TRUE);
	m_Sta1949.EnableWindow(TRUE);
	if (!(BYTE)pRec->dwData08)
		m_Sta1961.EnableWindow(TRUE);
	m_Img2430.EnableWindow(TRUE);
	m_Sta2239.EnableWindow(TRUE);
	m_Sta1966.EnableWindow(TRUE);
	m_Img2433.EnableWindow(TRUE);
	if (pRec->bData00 == 1)
	{
		m_Sta1949.SetWindowText(GameDataSetQuery()->GetStr(129354));
		m_Sta1949.SetFontColor(0xFFFFFF);
	}
	else
	{
		m_Sta1949.SetWindowText(GameDataSetQuery()->GetStr(129353));
		m_Sta1949.SetFontColor(0xFF0000);
	}
	char szText[256] = "";
	if ((int)pRec->dwData18 > 0 && (int)pRec->dwData18 % 7 == 0)
		sprintf(szText, GameDataSetQuery()->GetStr(127233));
	else
		sprintf(szText, GameDataSetQuery()->GetStr(127234), 7 - (int)pRec->dwData18 % 7);
	m_Sta1966.SetWindowText(szText);
	sprintf(szText, GameDataSetQuery()->GetStr(127235), pRec->dwData18);
	m_Sta2239.SetWindowText(szText);
	if (pRec->dwData10)
	{
		CItem* pItem = g_objHero.GetItem1BFC();
		if (pItem)
		{
			char szIcon[32];
			sprintf(szIcon, "Item%u", pItem->GetTypeID());
			m_Img2433.InsertImage(szIcon, 0, 0, TRUE, 0xFF);
		}
	}
	if (pRec->dwData04)
	{
		CItem* pItem = g_objHero.GetItem1BF8();
		if (pItem)
		{
			char szIcon[32];
			sprintf(szIcon, "Item%u", pItem->GetTypeID());
			m_Img2430.InsertImage(szIcon, 0, 0, TRUE, 0xFF);
		}
	}
}

void CDlgKnightageBase::OnBtnEndow()
{
	CDlgKnightageBase::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNB_ON_ENDOW, 0);
}

void CDlgKnightageBase::OnBtnJoin()
{
	if (g_objHero.GetDataDD8()->usData == 100)
	{
		int nAmount = g_objHero.GetRecord14ACAmount() - g_objHero.GetRecord14ACAmountByData6(50);
		if (nAmount >= 6)
		{
			g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129208));
			::PostCmd ( CMD_NORMAL + 86, 0 ) ;
			return;
		}
		CDlgKnightageBase::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNB_ON_RECRUIT, 0);
		return;
	}
	CDlgKnightageBase::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNB_ON_EXIT, 0);
}

void CDlgKnightageBase::OnBtnDareOut()
{
	if (gpDlgShell == NULL)
		return;
	if (CDlgFamilyWar::IsOutsideWarTime())
	{
		g_objHero.SetData1440(g_objHero.GetInfo1510()->dwData38);
		((CWnd*)gpDlgShell)->PostMessage(WM_MY_MESSAGE, KNB_ON_DAREOUT, 0);
		return;
	}
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143239), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0);
}

void CDlgKnightageBase::OnBtnTutorial()
{
	CDlgKnightageBase::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNB_ON_TUTORIAL, KNB_TUTORIAL_ARG);
}
