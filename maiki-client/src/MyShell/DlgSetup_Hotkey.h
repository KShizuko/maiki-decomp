#if !defined(AFX_DLGSETUP_HOTKEY_H__7C9858AF_855B_4F11_B485_8638C4BE511F__INCLUDED_)
#define AFX_DLGSETUP_HOTKEY_H__7C9858AF_855B_4F11_B485_8638C4BE511F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyList.h"
#include "MyButton.h"
#include "MyStatic.h"
#include <string>
#include <vector>
#include <map>

const int	HOTKEY_AMOUNT		= 12 ;
const int	HOTKEY_PAGE_LINES	= 7 ;

inline int GetKeyByName ( CString* pstrKey )
{
	static std::map<CString, int> s_mapKey ;
	static const char* const s_pszName[12] = { "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12" } ;
	for ( int i = 0; i < 12; i++ )
		s_mapKey.insert ( std::pair<const CString, int> ( CString ( s_pszName[i] ), VK_F1 + i ) ) ;
	std::map<CString, int>::iterator it = s_mapKey.find ( *pstrKey ) ;
	return it == s_mapKey.end () ? 0 : it->second ;
}

inline std::vector<std::string>::iterator FindHotkeyWord ( std::vector<std::string>::iterator itFrom, std::vector<std::string>::iterator itEnd, std::string strText )
{
	for ( ; itFrom != itEnd; ++itFrom )
	{
		if ( itFrom->find ( strText ) != std::string::npos )
			break ;
	}
	return itFrom ;
}

inline BOOL HotkeyFromWords ( std::vector<std::string>& setWord, int* pnValue )
{
	int nMod = 0 ;
	std::vector<std::string>::iterator it = FindHotkeyWord ( setWord.begin (), setWord.end (), "CTRL" ) ;
	if ( it != setWord.end () )
	{
		nMod = 2 ;
		setWord.erase ( it ) ;
	}
	it = FindHotkeyWord ( setWord.begin (), setWord.end (), "ALT" ) ;
	if ( it != setWord.end () )
	{
		nMod |= 4 ;
		setWord.erase ( it ) ;
	}
	it = FindHotkeyWord ( setWord.begin (), setWord.end (), "SHIFT" ) ;
	if ( it != setWord.end () )
	{
		nMod |= 1 ;
		setWord.erase ( it ) ;
	}
	int nValue = nMod * 1000 ;
	if ( setWord.size () == 0 )
		return FALSE ;
	CString strKey ( setWord[0].c_str () ) ;
	strKey.TrimLeft () ;
	strKey.TrimRight () ;
	int nKey = GetKeyByName ( &strKey ) ;
	if ( nKey > 0 )
		nValue += nKey ;
	else
		nValue += ( ( LPCTSTR )strKey )[0] ;
	*pnValue = nValue ;
	return TRUE ;
}

inline void HotkeyValueText ( int nValue, CString* pstrText )
{
	if ( nValue == -1 )
		return ;
	switch ( nValue / 1000 )
	{
	case 1:
		*pstrText = "SHIFT + " ;
		break ;
	case 2:
		*pstrText = "CTRL + " ;
		break ;
	case 3:
		*pstrText = "CTRL + SHIFT + " ;
		break ;
	case 4:
		*pstrText = "ALT + " ;
		break ;
	case 5:
		*pstrText = "SHIFT + ALT + " ;
		break ;
	case 6:
		*pstrText = "CTRL + ALT + " ;
		break ;
	}
	int nKey = nValue % 1000 ;
	CString strKey ;
	if ( nKey >= VK_F1 && nKey <= VK_F12 )
		strKey.Format ( "F%d", nKey - 111 ) ;
	else
	{
		strKey.Format ( "%c", nKey ) ;
		strKey.ReleaseBuffer () ;
	}
	*pstrText += strKey ;
}

inline BOOL HotkeyPressedText ( BOOL bAlt, BOOL bShift, BOOL bCtrl, UINT uKey, CString* pstrText )
{
	if ( bAlt )
		*pstrText += "ALT" ;
	if ( bShift )
	{
		if ( pstrText->GetLength () > 0 )
			*pstrText += " + " ;
		*pstrText += "SHIFT" ;
	}
	if ( bCtrl )
	{
		if ( pstrText->GetLength () > 0 )
			*pstrText += " + " ;
		*pstrText += "CTRL" ;
	}
	if ( uKey >= VK_F1 && uKey <= VK_F12 )
	{
		if ( pstrText->GetLength () > 0 )
			*pstrText += " + " ;
		CString strName ;
		strName.Format ( "F%d", uKey - 0x6F ) ;
		*pstrText += strName ;
	}
	else if ( ( uKey >= '0' && uKey <= '9' ) || ( uKey >= 'A' && uKey <= 'Z' ) || ( uKey >= 'a' && uKey <= 'z' ) )
	{
		if ( pstrText->GetLength () > 0 )
			*pstrText += " + " ;
		CString strName ;
		strName.Format ( "%c", uKey >= 'a' ? uKey - 32 : uKey ) ;
		*pstrText += strName ;
	}
	int nFirst = pstrText->Find ( '+' ) ;
	return !( pstrText->Find ( '+', nFirst + 1 ) > nFirst ) ;
}

void	GetHotkeyText		( int nIndex, CString* pstrText ) ;
void	LoadDefaultHotkeys	() ;

class CDlgSetup_Hotkey : public CMyDialog
{
public:
	void SetHotKeyList();
	void Show(int x,int y);
	CDlgSetup_Hotkey(CWnd* pParent = NULL);
	enum { IDD = IDD_DIALOG_SETUP_HOTKEY };
	CMyStatic	m_StaKey;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyList	m_ListHotKeyN;
	CMyList	m_ListHotKeyM;
	CMyButton	m_BtnSetKey;
	CMyButton	m_BtnResetKey;
	int m_nHotKeyIndex;
	int m_nListIndex;
	int m_nSelIndex;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnResetkeys();
	afx_msg void OnBtnSetkey();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	afx_msg void OnSelchangeListHotkeym();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	BOOL	IsHotkeyUsed ( int nValue ) ;
	void	SaveHotkey ( int nIndex ) ;

	friend struct DlgSetupHotkeyProbe ;
};

#endif
