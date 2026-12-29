#if !defined(AFX_MYCHECK_H__F0C0A6D1_8E7B_4E6A_9F1B_2A6D0F8C1E77__INCLUDED_)
#define AFX_MYCHECK_H__F0C0A6D1_8E7B_4E6A_9F1B_2A6D0F8C1E77__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "RoleEffect.h"

class CMyCheck : public CButton
{
public:
	CMyCheck();

private:
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
	char*	m_pszTip;
	DWORD m_dwTipColor;
	CRoleEffect m_objEffect ;
	DWORD m_dwEffectTime ;
	BYTE m_btEffectType ;
	struct MyCheckParameter
	{
		UINT		m_uFrame ;
		char		m_strCheckID[64] ;
		char		m_szBkImage[64] ;
		CPoint		m_IntPoint ;
		BYTE		m_btType ;
		BYTE		m_btCurrent ;
		CRect m_ShowRect ;
		int m_nWidth ;
		int m_nHeight ;
		BOOL m_bStaticMode;
		DWORD m_dwStaticColor;
	} m_ChkPar ;
	BYTE m_bEnable ;

public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void ShowTip(int x, int y);
	void SetTipShow(char* szTip, DWORD dwColor = 0xffffff);
	void SetStaticMode( BOOL bStatic = true,DWORD dwColor=0xffffff);
	void SetCheckValue( BYTE btValue );
	BYTE GetCheckValue();
	void Show ( int x, int y);
	BOOL IsMouseFocus ();
	BOOL Init ( int xPos, int yPos, char *CheckID, BYTE btType, char* pszBkImage = "NULL" );
	virtual ~CMyCheck();
	void SetEnable ( bool bEnable );
	BYTE GetEnable ()	{ return m_bEnable ; }
	void ChangeImage ( char* CheckID );
	void SetEffectType ( BYTE btType );
	void AddEffect ( const char* pszIndex, bool bEverPlay );
	void EmptyCall ( int x, int y );

protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
	friend struct MyCheckProbe;
};

#endif
