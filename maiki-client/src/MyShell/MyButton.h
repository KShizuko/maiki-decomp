#if !defined(AFX_NEWBUTTON_H__210E1717_078A_44B7_8C57_C239445F919F__INCLUDED_)
#define AFX_NEWBUTTON_H__210E1717_078A_44B7_8C57_C239445F919F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "RoleEffect.h"
#include <string>

class CMyButton : public CButton
{
public:
	CMyButton();

public:
	CRoleEffect m_objEffect ;
	CPoint m_BtnPnt ;
	CPoint m_IntPnt ;
	int	   m_nTipPosX;
	int    m_nTipPosY;
	BOOL   m_bStaticMode;
	DWORD  m_dwStaticColor;
	int	   m_nStaticFontSize ;
	CRect m_ShowRect ;
	int m_nWidth ;
	int m_nHeight ;
	UINT m_uFrame ;
	BYTE m_btOwnerID ;
	int m_nButtonID ;
	char* m_pszImage ;
	char m_szImage[5][64] ;
	char m_szBkImage[64] ;
	DWORD m_dwEffectTime ;
	BYTE m_btEffectType ;
	char m_szCoverImage[64] ;
	DWORD m_dwFrameTime ;
	CPoint m_ptImageOffset ;
	CPoint m_ptBkOffset ;
public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void SetTipPos(int x, int y);
	void SetTipShow(char* szTip, DWORD dwColor = 0xffffff);
	void ShowTip();
	BOOL IsMouseFocus();
	void ReInit( int xPos, int yPos );
	BOOL IsStaticMode() {return m_bStaticMode;}
	void ChangeImage ( char* ButtonID );
	void SetCurFrame(UINT uFrame);
	static UINT GetDisabledFrame(int nFrames) { return nFrames > 3 ? 3 : 0 ; }
	BOOL Init ( int xPos, int yPos, char *ButtonID, BYTE btOwnerID = 0, int nImageID = 0, char* pszBkImage = "NULL", int nShowType = 0 );
	void Show ( int x, int y );
	virtual ~CMyButton();
	void SetImages ( char* pszNormal, char* pszOver, char* pszLeave, char* pszCheck, char* pszUncheck );
	void SetState ( int nState );
	void SetCheck ( bool bCheck );
	bool GetCheck () ;
	void SetImageOffset ( int x, int y );
	void SetBkOffset ( int x, int y );
	void SetEffectType ( BYTE btType );
	void AddEffect ( const char* pszIndex, bool bEverPlay );
	void ShowEffect ();
	void ShowEffect ( int x, int y );

protected:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
private:
	std::string m_strTip;
	DWORD m_dwTipColor;
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
public:
	bool	m_bChecked ;
	bool	m_bPlaying ;
	bool	m_bMouseIn ;
	bool	m_bLink ;
	int		m_nShowType ;
	int		m_nState ;
	friend struct MyButtonProbe;
};

#endif
