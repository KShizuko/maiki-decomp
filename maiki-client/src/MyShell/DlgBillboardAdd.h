#if !defined(AFX_DLGBILLBOARDADD_H__INCLUDED_)
#define AFX_DLGBILLBOARDADD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"

class CDlgBillboardAdd : public CMyDialog
{
public:
	CDlgBillboardAdd(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ClearEdit();

	enum { IDD = 460 };
	CMyStatic	m_StaEditPos;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyEdit		m_EdtAd;
	CMyStatic	m_StaCost;
	CMyStatic	m_StaTitle;
private:
	BOOL		m_bEditFocus;
public:
	WORD		m_wBoardIndex;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

protected:

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnSetfocusEdtAd();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBillboardAddProbe ;
};

#endif
