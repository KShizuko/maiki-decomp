#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Hotkey.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgSetup_Hotkey::CDlgSetup_Hotkey(CWnd* pParent )
	: CMyDialog(CDlgSetup_Hotkey::IDD, pParent)
{
	m_nListIndex = 0;
}


void CDlgSetup_Hotkey::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_KEY, m_StaKey);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_LIST_HOTKEYN, m_ListHotKeyN);
	DDX_Control(pDX, IDC_LIST_HOTKEYM, m_ListHotKeyM);
	DDX_Control(pDX, IDC_BTN_SETKEY, m_BtnSetKey);
	DDX_Control(pDX, IDC_BTN_RESETKEYS, m_BtnResetKey);
}

BEGIN_MESSAGE_MAP(CDlgSetup_Hotkey, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_RESETKEYS, OnBtnResetkeys)
	ON_BN_CLICKED(IDC_BTN_SETKEY, OnBtnSetkey)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
	ON_LBN_SELCHANGE(IDC_LIST_HOTKEYM, OnSelchangeListHotkeym)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

void CDlgSetup_Hotkey::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_StaKey.Show(m_Pnt.x +x,m_Pnt.y+y);

		m_ListHotKeyM.Show(m_Pnt.x +x,m_Pnt.y+y);
		m_ListHotKeyN.Show(m_Pnt.x +x,m_Pnt.y+y);

		m_BtnSetKey.Show(m_Pnt.x +x,m_Pnt.y+y);
		m_BtnResetKey.Show(m_Pnt.x +x,m_Pnt.y+y);

		if (m_BtnUp.IsWindowEnabled())
			m_BtnUp.Show(m_Pnt.x +x,m_Pnt.y+y);
		if (m_BtnDown.IsWindowEnabled())
			m_BtnDown.Show(m_Pnt.x +x,m_Pnt.y+y);
	}
}

BOOL CDlgSetup_Hotkey::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgSetup_Hotkey::GetDlgRect(rect);

	m_BtnResetKey.Init(rect.left,rect.top,"HotkeyRevert");
	m_BtnSetKey.Init(rect.left,rect.top,"HotkeyChange");

	m_BtnUp.Init(rect.left, rect.top, "PublicBtnPageU");
	m_BtnDown.Init(rect.left, rect.top, "PublicBtnPageD");

	m_ListHotKeyM.Init(rect.left,rect.top,"DialogSetHotkeys1");
	m_ListHotKeyM.SetOffset(CPoint(-10,-16));
	m_ListHotKeyM.SetFontColor(0xffffff);
	m_ListHotKeyM.SetParentCob ( this ) ;

	m_ListHotKeyN.Init(rect.left,rect.top,"DialogSetHotkeys2");
	m_ListHotKeyN.SetOffset(CPoint(-10,-16));
	m_ListHotKeyN.SetFontColor(0xffffff);
	m_ListHotKeyN.SetParentCob ( this ) ;

	m_StaKey.Init(rect.left,rect.top,0,NULL,"PublicSashName");
	m_ListHotKeyM.SetSelAni("HotkeySetSelect1");

	return TRUE;
}

LRESULT CDlgSetup_Hotkey::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
			CDlgSetup_Hotkey::SetHotKeyList();
	}
	else if ( message == LB_SETSEL)
	{
		if ( wParam == 0 || wParam == -1)
		{
			char strHotKey[32]="";
			m_nHotKeyIndex = lParam;
			m_ListHotKeyN.GetText(lParam,strHotKey);
			m_StaKey.SetWindowText(strHotKey);
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSetup_Hotkey::OnBtnResetkeys()
{
	LoadDefaultHotkeys () ;
	SetHotKeyList () ;
	gpDlgShell->m_DlgMain.SetHotKeyTips ( 99 ) ;
	gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200051 ), 0, 0 ) ;
}

void CDlgSetup_Hotkey::OnBtnSetkey()
{
	CString strNew ;
	m_StaKey.GetWindowText ( strNew ) ;
	CString strText ( strNew ) ;
	if ( strNew.GetLength () == 0 )
	{
		gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200052 ), 0, 0 ) ;
		return ;
	}
	CString strOld ;
	int nSel = m_ListHotKeyM.GetCurSel () ;
	if ( nSel >= 0 )
		m_ListHotKeyN.GetText ( nSel, strOld ) ;
	if ( strOld == strNew )
		return ;
	int nRow = m_nHotKeyIndex - m_nListIndex ;
	std::vector<std::string> setWord ;
	StringSplit ( std::string ( strNew ), setWord, '+' ) ;
	int nValue ;
	if ( !HotkeyFromWords ( setWord, &nValue ) )
	{
		gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200053 ), 0, 0 ) ;
		return ;
	}
	if ( IsHotkeyUsed ( nValue ) )
	{
		gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200000 ), 0, 0 ) ;
		return ;
	}
	if ( nValue < 1000 )
	{
		gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200050 ), 0, 0 ) ;
		return ;
	}
	m_ListHotKeyN.DeleteString ( nRow ) ;
	m_ListHotKeyN.InsertString ( nRow, strText ) ;
	CMyShellDlg::m_nHotkeyValue[m_nHotKeyIndex] = nValue ;
	SaveHotkey ( m_nHotKeyIndex ) ;
	gpDlgShell->m_DlgMain.SetHotKeyTips ( m_nHotKeyIndex ) ;
	gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200054 ), 0, 0 ) ;
}

void CDlgSetup_Hotkey::SetHotKeyList()
{
	m_StaKey.SetWindowText("");
	m_ListHotKeyM.ResetContent();
	m_ListHotKeyN.ResetContent();
	int nEnd = HOTKEY_AMOUNT - 1;
	if (m_nListIndex + HOTKEY_PAGE_LINES < HOTKEY_AMOUNT)
		nEnd = m_nListIndex + HOTKEY_PAGE_LINES - 1;
	m_BtnUp.EnableWindow(m_nListIndex > 0);
	m_ListHotKeyM.GetCount();
	m_BtnDown.EnableWindow(m_nListIndex + HOTKEY_PAGE_LINES < HOTKEY_AMOUNT);
	CString strKey;
	for (int i = m_nListIndex; i <= nEnd; i++)
	{
		m_ListHotKeyM.InsertString(i - m_nListIndex, GameDataSetQuery()->GetStr(10300 + i));
		GetHotkeyText(i, &strKey);
		if (strKey.GetLength() > 0)
			m_ListHotKeyN.InsertString(i - m_nListIndex, strKey);
		else
			m_ListHotKeyN.InsertString(i - m_nListIndex, GameDataSetQuery()->GetStr(100122));
	}
	if (m_nSelIndex >= m_nListIndex && m_nSelIndex < m_nListIndex + HOTKEY_PAGE_LINES)
		m_ListHotKeyM.SetCurSel(m_nSelIndex - m_nListIndex);
}




void CDlgSetup_Hotkey::OnBtnDown()
{
	if (m_nListIndex + HOTKEY_PAGE_LINES < HOTKEY_AMOUNT)
	{
		m_nListIndex++;
		SetHotKeyList();
	}
}

void CDlgSetup_Hotkey::OnBtnUp()
{
	if (m_nListIndex >= 0)
	{
		m_nListIndex--;
		SetHotKeyList();
	}
}

void CDlgSetup_Hotkey::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDlgSetup_Hotkey::OnSelchangeListHotkeym () ;
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgSetup_Hotkey::OnSelchangeListHotkeym()
{
	CString strKey ;
	int nSel = m_ListHotKeyM.GetCurSel () ;
	if ( nSel >= 0 )
	{
		m_nSelIndex = m_nListIndex + nSel ;
		m_ListHotKeyN.GetText ( nSel, strKey ) ;
		m_StaKey.SetWindowText ( strKey ) ;
	}
	m_nHotKeyIndex = m_nListIndex + nSel ;
}

BOOL CDlgSetup_Hotkey::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message != WM_KEYDOWN && pMsg->message != WM_SYSKEYDOWN )
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	CString strKey ;
	BYTE btState[256] ;
	::GetKeyboardState ( btState ) ;
	if ( !HotkeyPressedText ( btState[VK_MENU] & 0x80, btState[VK_SHIFT] & 0x80, btState[VK_CONTROL] & 0x80, pMsg->wParam, &strKey ) )
		gpDlgShell->m_DlgConfirm.SetConfirmDlg ( 999999, GameDataSetQuery()->GetStr ( 200055 ), 0, 0 ) ;
	else
		m_StaKey.SetWindowText ( strKey ) ;
	return TRUE ;
}

BOOL CDlgSetup_Hotkey::IsHotkeyUsed(int nValue)
{
	for ( int i = 0; i < HOTKEY_AMOUNT; i++ )
	{
		if ( i != m_nHotKeyIndex && CMyShellDlg::m_nHotkeyValue[i] == nValue )
			return TRUE ;
	}
	return FALSE ;
}

void CDlgSetup_Hotkey::SaveHotkey(int nIndex)
{
	CString strText = g_objHero.GetName () ;
	strText.Replace ( '[', '(' ) ;
	strText.Replace ( ']', ')' ) ;
	char szSection[32] ;
	char szKey[32] ;
	sprintf ( szSection, "%sRecord", ( LPCTSTR )strText ) ;
	if ( nIndex >= 0 )
	{
		strText.Format ( "%d", CMyShellDlg::m_nHotkeyValue[nIndex] ) ;
		sprintf ( szKey, "_HotKey%d", nIndex ) ;
		::WritePrivateProfileString ( szSection, szKey, strText, gpDlgShell->m_strOwnerIni ) ;
	}
	else
	{
		for ( int i = 0; i < HOTKEY_AMOUNT; i++ )
		{
			strText.Format ( "%d", CMyShellDlg::m_nHotkeyValue[i] ) ;
			sprintf ( szKey, "_HotKey%d", i ) ;
			::WritePrivateProfileString ( szSection, szKey, strText, gpDlgShell->m_strOwnerIni ) ;
		}
	}
}

void LoadDefaultHotkeys()
{
	CString strText ;
	char szFile[260] = "ini/Hotkey.ini" ;
	char szSection[260] = "HotKey" ;
	for ( int i = 0; i < HOTKEY_AMOUNT; i++ )
	{
		char szKey[32] ;
		char szValue[64] ;
		sprintf ( szKey, "_HotKey%d", i ) ;
		::GetPrivateProfileString ( szSection, szKey, "", szValue, 64, szFile ) ;
		if ( strlen ( szValue ) <= 1 )
		{
			CMyShellDlg::m_nHotkeyValue[i] = -1 ;
			continue ;
		}
		strText = szValue ;
		strText.MakeUpper () ;
		std::vector<std::string> setWord ;
		StringSplit ( std::string ( strText ), setWord, '+' ) ;
		int nValue ;
		if ( HotkeyFromWords ( setWord, &nValue ) )
			CMyShellDlg::m_nHotkeyValue[i] = nValue ;
	}
	static const char s_szLetter[HOTKEY_AMOUNT + 1] = "QWIOMGSHABPR" ;
	for ( int j = 0; j < HOTKEY_AMOUNT; j++ )
	{
		if ( CMyShellDlg::m_nHotkeyValue[j] == -1 )
			CMyShellDlg::m_nHotkeyValue[j] = 2000 + s_szLetter[j] ;
	}
	strText = g_objHero.GetName () ;
	strText.Replace ( '[', '(' ) ;
	strText.Replace ( ']', ')' ) ;
	sprintf ( szSection, "%sRecord", ( LPCTSTR )strText ) ;
	for ( int k = 0; k < HOTKEY_AMOUNT; k++ )
	{
		char szKey[32] ;
		sprintf ( szKey, "_HotKey%d", k ) ;
		strText.Format ( "%d", CMyShellDlg::m_nHotkeyValue[k] ) ;
		::WritePrivateProfileString ( szSection, szKey, strText, gpDlgShell->m_strOwnerIni ) ;
	}
}

void GetHotkeyText(int nIndex, CString* pstrText)
{
	pstrText->Empty () ;
	if ( nIndex >= HOTKEY_AMOUNT || nIndex < 0 )
		return ;
	HotkeyValueText ( CMyShellDlg::m_nHotkeyValue[nIndex], pstrText ) ;
}
