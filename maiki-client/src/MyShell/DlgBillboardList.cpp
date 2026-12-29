#include "stdafx.h"
#include "MyShell.h"
#include "DlgBillboardList.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BBL_PUBLISH		= 0x101 ;
const int	BBL_SELNAME		= 0x102 ;
const int	BBL_QUERY		= 0x106 ;

CDlgBillboardList::CDlgBillboardList(CWnd* pParent )
	: CMyDialog(CDlgBillboardList::IDD, pParent)
{
	m_nData74 = 0 ;
	m_nData78 = 0 ;
	m_nData7C = 0 ;
	strcpy ( m_szSelName, "" ) ;
	for ( int i = 0; i < 3; i++ )
	{
		strcpy ( m_infoBoard[i].szName, "" ) ;
		strcpy ( m_infoBoard[i].szText, "" ) ;
		m_strName[i] = "" ;
		m_pStaContent[i] = NULL ;
		m_pBtnPublish[i] = NULL ;
		m_pBtnMyAd[i] = NULL ;
		m_pBtnInstant[i] = NULL ;
		m_pBtnHelp[i] = NULL ;
		m_pStaFrame[i] = NULL ;
	}
}


void CDlgBillboardList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2307, m_StaFrame3);
	DDX_Control(pDX, 2306, m_StaFrame2);
	DDX_Control(pDX, 2310, m_StaNum3);
	DDX_Control(pDX, 2308, m_StaNum2);
	DDX_Control(pDX, 2303, m_StaNum1);
	DDX_Control(pDX, 2305, m_StaFrame);
	DDX_Control(pDX, 2311, m_StaContent3);
	DDX_Control(pDX, 2309, m_StaContent2);
	DDX_Control(pDX, 1121, m_BtnHelp3);
	DDX_Control(pDX, 1117, m_BtnHelp2);
	DDX_Control(pDX, 1123, m_BtnMyAd3);
	DDX_Control(pDX, 1119, m_BtnMyAd2);
	DDX_Control(pDX, 1122, m_BtnPublish3);
	DDX_Control(pDX, 1118, m_BtnPublish2);
	DDX_Control(pDX, 1124, m_BtnInstant3);
	DDX_Control(pDX, 1120, m_BtnInstant2);
	DDX_Control(pDX, 1116, m_BtnInstant1);
	DDX_Control(pDX, 2304, m_StaContent1);
	DDX_Control(pDX, 1113, m_BtnHelp1);
	DDX_Control(pDX, 1115, m_BtnMyAd1);
	DDX_Control(pDX, 1114, m_BtnPublish1);
}

BEGIN_MESSAGE_MAP(CDlgBillboardList, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnHelp1)
	ON_BN_CLICKED(1114, OnBtnPublish1)
	ON_BN_CLICKED(1115, OnBtnMyAd1)
	ON_BN_CLICKED(1116, OnBtnInstant1)
	ON_WM_TIMER()
	ON_BN_CLICKED(1118, OnBtnPublish2)
	ON_BN_CLICKED(1120, OnBtnInstant2)
	ON_BN_CLICKED(1124, OnBtnInstant3)
	ON_BN_CLICKED(1122, OnBtnPublish3)
	ON_BN_CLICKED(1119, OnBtnMyAd2)
	ON_BN_CLICKED(1123, OnBtnMyAd3)
	ON_BN_CLICKED(1117, OnBtnHelp2)
	ON_BN_CLICKED(1121, OnBtnHelp3)
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

LRESULT CDlgBillboardList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgBillboardList::OnTimer(UINT nIDEvent)
{
	CMyDialog::OnTimer(nIDEvent);
}

BOOL CDlgBillboardList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;
	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaNum1.Init(rect.left, rect.top, 1, "NO01");
	m_StaNum2.Init(rect.left, rect.top, 1, "NO02BILLBOARD");
	m_StaNum3.Init(rect.left, rect.top, 1, "NO03");
	m_BtnHelp1.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp2.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp3.Init(rect.left, rect.top, "PublicBtnHelp");
	m_pBtnHelp[0] = &m_BtnHelp1;
	m_pBtnHelp[1] = &m_BtnHelp2;
	m_pBtnHelp[2] = &m_BtnHelp3;
	m_BtnPublish1.Init(rect.left, rect.top, "promulgate", 0, 0, "NULL", 2);
	m_BtnPublish2.Init(rect.left, rect.top, "promulgate", 0, 0, "NULL", 2);
	m_BtnPublish3.Init(rect.left, rect.top, "promulgate", 0, 0, "NULL", 2);
	m_pBtnPublish[0] = &m_BtnPublish1;
	m_pBtnPublish[1] = &m_BtnPublish2;
	m_pBtnPublish[2] = &m_BtnPublish3;
	m_BtnMyAd1.Init(rect.left, rect.top, "myad1", 0, 0, "NULL", 2);
	m_BtnMyAd2.Init(rect.left, rect.top, "myad1", 0, 0, "NULL", 2);
	m_BtnMyAd3.Init(rect.left, rect.top, "myad1", 0, 0, "NULL", 2);
	m_pBtnMyAd[0] = &m_BtnMyAd1;
	m_pBtnMyAd[1] = &m_BtnMyAd2;
	m_pBtnMyAd[2] = &m_BtnMyAd3;
	m_BtnInstant1.Init(rect.left, rect.top, "instanter", 0, 0, "NULL", 2);
	m_BtnInstant2.Init(rect.left, rect.top, "instanter", 0, 0, "NULL", 2);
	m_BtnInstant3.Init(rect.left, rect.top, "instanter", 0, 0, "NULL", 2);
	m_pBtnInstant[0] = &m_BtnInstant1;
	m_pBtnInstant[1] = &m_BtnInstant2;
	m_pBtnInstant[2] = &m_BtnInstant3;
	m_StaContent1.Init(rect.left, rect.top, 2);
	m_StaContent2.Init(rect.left, rect.top, 2);
	m_StaContent3.Init(rect.left, rect.top, 2);
	m_StaContent1.SetFontName(2);
	m_StaContent2.SetFontName(2);
	m_StaContent3.SetFontName(2);
	m_StaContent1.SetFontType(1);
	m_StaContent2.SetFontType(1);
	m_StaContent3.SetFontType(1);
	m_StaContent1.SetWindowText("");
	m_StaContent2.SetWindowText("");
	m_StaContent3.SetWindowText("");
	m_pStaContent[0] = &m_StaContent1;
	m_pStaContent[1] = &m_StaContent2;
	m_pStaContent[2] = &m_StaContent3;
	m_StaFrame.Init(rect.left, rect.top);
	m_StaFrame2.Init(rect.left, rect.top);
	m_StaFrame3.Init(rect.left, rect.top);
	m_pStaFrame[0] = &m_StaFrame;
	m_pStaFrame[1] = &m_StaFrame2;
	m_pStaFrame[2] = &m_StaFrame3;
	m_strBg = "advertisement" ;
	return TRUE;
}

BOOL CDlgBillboardList::Show()
{
	CMyDialog::Show () ;
	if (!m_bShow)
		return TRUE;

	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
		CDlgBillboardList::ShowFrames ( ShowAni ) ;

	m_StaNum1.Show(m_Pnt.x, m_Pnt.y);
	m_StaNum2.Show(m_Pnt.x, m_Pnt.y);
	m_StaNum3.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp1.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp2.Show(m_Pnt.x, m_Pnt.y);
	m_BtnHelp3.Show(m_Pnt.x, m_Pnt.y);
	m_BtnPublish1.Show(m_Pnt.x, m_Pnt.y);
	m_BtnPublish2.Show(m_Pnt.x, m_Pnt.y);
	m_BtnPublish3.Show(m_Pnt.x, m_Pnt.y);
	m_BtnMyAd1.Show(m_Pnt.x, m_Pnt.y);
	m_BtnMyAd2.Show(m_Pnt.x, m_Pnt.y);
	m_BtnMyAd3.Show(m_Pnt.x, m_Pnt.y);
	m_BtnInstant1.Show(m_Pnt.x, m_Pnt.y);
	m_BtnInstant2.Show(m_Pnt.x, m_Pnt.y);
	m_BtnInstant3.Show(m_Pnt.x, m_Pnt.y);

	CPoint pt;
	::GetCursorPos(&pt);
	CRect rcContent[3];
	CRect rcName[3];
	for (int i = 0; i < 3; i++)
	{
		if (strlen(m_infoBoard[i].szName) == 0)
		{
			const char* pszEmpty = GameDataSetQuery()->GetStr(160080);
			if (pszEmpty)
				m_pStaContent[i]->SetWindowText(pszEmpty);
			m_pStaContent[i]->SetFontColor(0xff0000);
			m_pStaContent[i]->Show(m_Pnt.x, m_Pnt.y);
			continue;
		}
		m_pStaContent[i]->GetWindowRect(&rcContent[i]);
		rcName[i].left = rcContent[i].left + 14;
		rcName[i].top = rcContent[i].top;
		rcName[i].right = rcName[i].left + strlen(m_infoBoard[i].szName) * 7;
		rcName[i].bottom = rcContent[i].top + 14;
		m_objScroll[i].Process();
		m_objScroll[i].Show();
		if (m_objScroll[i].IsShowing())
		{
			CDlgBillboardList::ScreenToClient(rcContent[i]);
			int nPosX = rcContent[i].left + m_Pnt.x;
			int nPosY = m_Pnt.y + rcContent[i].top;
			DWORD dwColor = strtol(GameDataSetQuery()->GetStr(160030), NULL, 16);
			int nFontSize = strtol(GameDataSetQuery()->GetStr(160031), NULL, 10);
			CMyBitmap::ShowString(nPosX, nPosY, dwColor, m_strName[i].c_str(),
				GameDataSetQuery()->GetStr(160032), nFontSize);

			static DWORD s_dwBlink = 0;
			DWORD dwStep = ++s_dwBlink % 31;
			int nYellow, nBlue;
			if (dwStep <= 15)
			{
				nYellow = dwStep * 17;
				nBlue = 255 - nYellow;
			}
			else
			{
				nBlue = 0x20F - dwStep * 17;
				nYellow = dwStep * 17 - 0x110;
			}
			if ((::GetKeyState(VK_MENU) & 0xff00) && ::PtInRect(&rcName[i], pt) && strlen(m_infoBoard[i].szName) != 0)
			{
				CDlgBillboardList::ScreenToClient(rcName[i]);
				DWORD dwFrame = ( ( ( ( nYellow + 0xFF00 ) << 8 ) + nYellow ) << 8 ) + nBlue ;
				CMyBitmap::ShowRect(m_Pnt.x + rcName[i].left, m_Pnt.y + rcName[i].top, m_Pnt.x + rcName[i].right,
					m_Pnt.y + rcName[i].bottom, dwFrame);
			}
		}
	}
	return TRUE;
}

void CDlgBillboardList::ShowFrames(IAni* pAni)
{
	if (pAni == NULL)
		return;
	for (int i = 0; i < 3; i++)
	{
		CRect rect;
		m_pStaFrame[i]->GetWindowRect(rect);
		CDlgBillboardList::ScreenToClient(rect);
		pAni->Show(0, m_ptWnd.x + rect.left, m_ptWnd.y + rect.top);
	}
}

void CDlgBillboardList::OnBtnPublish1()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_PUBLISH, 1);
}

void CDlgBillboardList::OnBtnMyAd1()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x10001);
}

void CDlgBillboardList::OnBtnInstant1()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x20001);
}

void CDlgBillboardList::OnBtnPublish2()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_PUBLISH, 2);
}

void CDlgBillboardList::OnBtnInstant2()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x20002);
}

void CDlgBillboardList::OnBtnInstant3()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x20003);
}

void CDlgBillboardList::OnBtnPublish3()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_PUBLISH, 3);
}

void CDlgBillboardList::OnBtnMyAd2()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x10002);
}

void CDlgBillboardList::OnBtnMyAd3()
{
	CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_QUERY, 0x10003);
}

void CDlgBillboardList::OnBtnHelp1()
{
}

void CDlgBillboardList::OnBtnHelp2()
{
}

void CDlgBillboardList::OnBtnHelp3()
{
}

BOOL CDlgBillboardList::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgBillboardList::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_bCreated)
		return;
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	CPoint pt;
	::GetCursorPos(&pt);
	CRect rcContent[3];
	CRect rcName[3];
	for (int i = 0; i < 3; i++)
	{
		m_pStaContent[i]->GetWindowRect(&rcContent[i]);
		rcName[i].left = rcContent[i].left + 14;
		rcName[i].top = rcContent[i].top;
		rcName[i].right = rcName[i].left + strlen(m_infoBoard[i].szName) * 7;
		rcName[i].bottom = rcName[i].top + 14;
	}
	for (int i = 0; i < 3; i++)
	{
		if (::GetKeyState(VK_MENU) & 0xff00)
		{
			if (::PtInRect(&rcName[i], pt))
			{
				CDlgBillboardList::SetSelName(m_infoBoard[i].szName);
				CDlgBillboardList::GetParent()->PostMessage(WM_MY_MESSAGE, BBL_SELNAME, 0);
			}
		}
		else if (!m_pBtnPublish[i]->IsMouseFocus() && !m_pBtnMyAd[i]->IsMouseFocus()
			&& !m_pBtnInstant[i]->IsMouseFocus() && !m_pBtnHelp[i]->IsMouseFocus())
		{
			LPARAM lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
			CDlgBillboardList::GetParent()->PostMessage(WM_LBUTTONDOWN, nFlags, lParam);
		}
	}
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgBillboardList::OnLButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgBillboardList::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnLButtonUp(nFlags, point);
}

void CDlgBillboardList::SetSelName(const char* pszName)
{
	memset(m_szSelName, 0, sizeof(m_szSelName));
	strcpy(m_szSelName, pszName);
}

void CDlgBillboardList::SetAdInfo(const char* pszName, const char* pszText, int nBoard)
{
	if (!m_bCreated)
		return;
	switch (nBoard)
	{
	case 1:
		strcpy(m_infoBoard[0].szName, pszName);
		strcpy(m_infoBoard[0].szText, pszText);
		CDlgBillboardList::UpdateBoard(0);
		break;
	case 2:
		strcpy(m_infoBoard[1].szName, pszName);
		strcpy(m_infoBoard[1].szText, pszText);
		CDlgBillboardList::UpdateBoard(1);
		break;
	case 3:
		strcpy(m_infoBoard[2].szName, pszName);
		strcpy(m_infoBoard[2].szText, pszText);
		CDlgBillboardList::UpdateBoard(2);
		break;
	default:
		break;
	}
}

void CDlgBillboardList::UpdateBoard(int nIndex)
{
	if (!m_bCreated)
		return;
	m_setText[nIndex].clear();
	m_strName[nIndex] = "";
	char szText[160] = "";
	char szName[256] = "";
	strcpy(szName, m_infoBoard[nIndex].szName);
	if (strlen(m_infoBoard[nIndex].szName) != 0)
		sprintf(szName, GameDataSetQuery()->GetStr(142105), m_infoBoard[nIndex].szName);
	m_strName[nIndex] = szName;
	strcpy(szText, m_strName[nIndex].c_str());
	strncat(szText, m_infoBoard[nIndex].szText, 120);

	CRect rect;
	m_pStaContent[nIndex]->GetWindowRect(rect);
	CDlgBillboardList::ScreenToClient(rect);
	DWORD dwDelay = strtol(GameDataSetQuery()->GetStr(160028), NULL, 10);
	DWORD dwColor = strtol(GameDataSetQuery()->GetStr(160029), NULL, 16);
	int nFontSize = strtol(GameDataSetQuery()->GetStr(160031), NULL, 10);
	if (nFontSize == 0)
		nFontSize = 12;
	m_objScroll[nIndex].Create(szText, m_ptWnd.x + rect.left, m_ptWnd.y + rect.top, rect.right - rect.left, 7000, dwDelay, dwColor,
		nFontSize, GameDataSetQuery()->GetStr(160032), 999);
	m_objScroll[nIndex].SetStep(strtol(GameDataSetQuery()->GetStr(160033), NULL, 10));
}
