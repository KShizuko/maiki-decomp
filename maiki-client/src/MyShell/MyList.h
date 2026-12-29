#if !defined(AFX_MYLIST_H__A7857E9D_70A8_4A65_86E6_93923883A587__INCLUDED_)
#define AFX_MYLIST_H__A7857E9D_70A8_4A65_86E6_93923883A587__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyScrollButton.h"

class CMySlider ;

const int SIMPLE_LIST = 1 ;
const int COMPLEX_LIST = 2 ;

class CMyList : public CListBox
{
public:
	CMyList();

private:
	struct MyListParameter
	{
		BYTE		m_btType ;
		BYTE		m_btListCount ;
		BYTE		m_btListLineNum ;
		BYTE		m_btShowLineNum ;
		int			m_nWidth ;
		int			m_nHeight ;
		CPoint		m_ListPoint ;
		CPoint		m_IntPoint ;
		CRect		m_SelRect ;
		CRect		m_ItemRect ;
		int			m_nTopIndex ;
		int			m_nCurIndex ;
		CPoint		m_OffsetPoint ;
		BOOL		m_bVShow ;
		CWnd*		m_ParentCob ;
		char		m_strListID[64] ;
		int			m_nLastClkIndex ;
		int			m_nListRealIndex[64] ;
		BOOL		m_bIsFlash[64] ;
		int			m_nLine;
		DWORD       m_dwShowTime[64] ;
		char		m_strSelAni[32] ;
		BOOL		m_bLButtonDown ;
		DWORD		m_dwInitData ;
	} m_LstPar;
	struct MyListFont
	{
		BYTE		m_btFontHeight ;
		DWORD		m_dwFontColor ;
		BYTE		m_btCharNum ;
	} m_LstFnt;
	struct MyScrParameter
	{
		CRect		m_ScrUpRect ;
		CRect		m_ScrDoRect ;
		CMyScrollButton m_ScrUpBtn ;
		CMyScrollButton m_ScrDoBtn ;
	} m_LstScr;
	CMySlider*	m_pSlider ;
	int			m_nColumn[4] ;
public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual void ShowMLine(int x , int y, DWORD dwColor, char* szText);
	virtual void SetItemFlash(int nIndex,BOOL bFlag);
	virtual void SetListLine(int nLine);
	virtual void SetShowBack(bool bFlag);
	virtual int GetListRealIndex ( int nIndex );
	virtual void SetListRealIndex ( int nIndex, int nRealIndex );
	virtual void SetParentCob( CWnd *ParentCob ) ;
	virtual void SetParameter ();
	virtual void SetOffset ( CPoint XandY );
	virtual BOOL Init ( int xPos, int yPos, char *ListID = NULL, BYTE btType = 0, BYTE btUpType = MYSCROLL_UP, BYTE btDownType = MYSCROLL_DOWN, CMySlider* pSlider = NULL, DWORD dwData = 0 );
	virtual void SetFontColor ( DWORD dwColor );
	virtual void ShowVScroll();
	virtual void ShowChar ();
	virtual void ShowSel ();
	virtual void Show ( int x, int y);
	virtual BYTE GetPageAmount ();
	virtual BYTE GetCurPage ();
	virtual void SetSelAni ( const char* pszAni );
	virtual void SetShowFocus ( bool bFlag );
	virtual BYTE GetTopLine ();
	virtual BYTE GetShowLineNum ();
	virtual CPoint GetListPoint ();
	virtual CPoint GetIntPoint ();
	virtual int GetCurIndex ();
	virtual void SetColumn ( int nCol0, int nCol1, int nCol2, int nCol3 );
	virtual void SetLastClkIndex ( int nIndex );
	virtual void UpdateSlider ();
	void SetListSize ( int nWidth, int nHeight );
	virtual ~CMyList();

protected:
	bool m_bShowBack;
	bool m_bShowFocus;
	afx_msg virtual void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg virtual void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg virtual void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg virtual void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg virtual HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg virtual void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg virtual void OnMove(int x, int y);

	DECLARE_MESSAGE_MAP()
	friend struct MyListProbe;
	friend class CMyTreeList ;
};

#endif
