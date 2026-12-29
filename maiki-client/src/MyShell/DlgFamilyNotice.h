#if !defined(AFX_DLGFAMILYNOTICE_H__INCLUDED_)
#define AFX_DLGFAMILYNOTICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"

class CDlgFamilyNotice : public CMyDialog
{
public:
	CDlgFamilyNotice(CWnd* pParent = NULL);

	void	SetMode		( int nMode ) ;

protected:
	bool		m_bEdited ;
	int			m_nMode ;

public:
	enum { IDD = 466 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaNotice;
	CMyEdit		m_EdtNotice;
	CMyImage	m_ImgBg;
	CMyButton	m_BtnSend;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL Show () ;
	virtual void AfterCreate () ;
	virtual BOOL IsCaptureKey () ;

protected:

	afx_msg void OnBtnSend();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnEditMaxText();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyNoticeProbe ;
};

#endif
