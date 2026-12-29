#if !defined(AFX_MYEDIT_H__F0A4A4E3_5C62_4B1A_9D57_3E5B8C2D6A19__INCLUDED_)
#define AFX_MYEDIT_H__F0A4A4E3_5C62_4B1A_9D57_3E5B8C2D6A19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyEditRect.h"

class CMySlider ;
class CMyScrollButton ;

const UINT WM_MYEDIT_SETRECT = 0x46D ;

class CMyEdit : public CEdit
{
public:
	CMyEdit();

public:
	CMyEditRect		m_EditRect;
private:
	struct MyEditParameter
	{
		CPoint m_Pnt ;
		CPoint m_IntPnt ;
		int m_nWidth ;
		int m_nHeight ;
		int m_nSelNum ;
		BYTE m_btRightLeft ;
		BYTE m_btEndCharPos ;
		DWORD m_dwSelColor ;
		UINT m_uFrame ;
		char m_strEditID[64] ;
		BOOL	m_bMultiLine ;
		BOOL	m_bChinese;
		int				m_nLastSelEnd;
		BOOL	m_bNumber ;
		CMyScrollButton*	m_pScrollUp ;
		CMyScrollButton*	m_pScrollDown ;
		BOOL	m_bScroll ;
		CMySlider*	m_pSlider ;
		BOOL	m_bZeroFirst ;
	} m_EdtPar ;
	struct MyEditFont
	{
		BOOL m_bPassword ;
		BYTE m_btFontWidth ;
		int m_nCharNum ;
		CPoint m_StartPoint ;
		CPoint m_EndPoint ;
		CPoint m_OffsetPoint ;
		DWORD m_dwFontColor ;
		DWORD m_dwBackColor ;
	} m_EdtFnt ;
	BYTE	m_bClearOnInput ;
	public:

	protected:
		virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	public:
		void SetEditBkID(char* EditID);
		void ReInit(int xPos, int yPos);
		void SetPasswordType ( BOOL bPassword ) ;
		void SetScroll ( CMyScrollButton* pScrollUp, CMyScrollButton* pScrollDown, CMySlider* pSlider ) ;
		void SetClearOnInput ( BYTE btClear ) ;
		BYTE IsClearOnInput () ;
		void SetWindowText ( LPCTSTR lpszString ) ;
		void UpdateSlider () ;
		void TrimLines () ;
		BOOL IsHalfChar ( char* pszString, int nIndex ) ;
		void SetOffset ( CPoint offsetPnt );
		void SetFontColor (DWORD dwColor );
		void SetNumber ( BOOL bNumber ) { m_EdtPar.m_bNumber = bNumber ; }
		void SetZeroFirst ( BOOL bZeroFirst ) { m_EdtPar.m_bZeroFirst = bZeroFirst ; }
		void SetNumber ( BOOL bNumber, BOOL bZeroFirst ) { m_EdtPar.m_bNumber = bNumber ; m_EdtPar.m_bZeroFirst = bZeroFirst ; }
		BOOL IsNumber () { return m_EdtPar.m_bNumber ; }
		int GetHeight () { return m_EdtPar.m_nHeight ; }
		int GetWidth () { return m_EdtPar.m_nWidth ; }
		BOOL Init ( int xPos, int yPos, BOOL bMultiLine = false, char *EditID = NULL, DWORD dwBkColor = 0x000000, DWORD dwFontColor = 0xffffff );
		void ShowChar();
		void Show( int x, int y );
		virtual ~CMyEdit();

	protected:
		void ShowMultiLine();
		afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
		afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
		afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
		afx_msg void OnEnable(BOOL bEnable);
		afx_msg void OnKillFocus(CWnd* pNewWnd);
		afx_msg void OnSetFocus(CWnd* pOldWnd);
		afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
		afx_msg void OnMove(int x, int y);

		DECLARE_MESSAGE_MAP()
		friend struct MyEditProbe;
};

#endif
