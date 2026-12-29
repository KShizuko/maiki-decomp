#if !defined(MK_CHAT_CHATBUTTON_H)
#define MK_CHAT_CHATBUTTON_H

#if _MSC_VER > 1000
#pragma once
#endif

class CDib;

class CChatButton : public CButton
{
public:
	CChatButton();
	virtual ~CChatButton();

public:
	void	SetImage(const char* pszTitle);
	void	SetDib(CDib* pDibUp, CDib* pDibDown);
	void	Draw(HDC hdc);

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

protected:
	BOOL	m_bDown;
	CDib*	m_pDibUp;
	CDib*	m_pDibDown;

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	DECLARE_MESSAGE_MAP()
};

#endif
