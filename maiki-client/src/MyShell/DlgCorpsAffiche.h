#if !defined(AFX_DLGCORPSAFFICHE_H__INCLUDED_)
#define AFX_DLGCORPSAFFICHE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgCorpsAffiche : public CMyDialog
{
public:
	CDlgCorpsAffiche(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void Refresh();

protected:
	void Reset();
public:
	enum { IDD = 618 };
	CMyStatic	m_StaTime;
	CMyStatic	m_StaWriter;
	CMyStatic	m_StaTitle;
	CMyEdit		m_EdtAffiche;
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnAmend;

protected:
	bool		m_bEditing ;
public:
	int			m_nMode ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAmend();
	afx_msg void OnBtnReturn();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsAfficheProbe ;
};

#endif
