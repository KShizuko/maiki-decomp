#if !defined(AFX_DLGHELP_H__87DF2D19_8209_4C10_BFFB_AF6ACACDE440__INCLUDED_)
#define AFX_DLGHELP_H__87DF2D19_8209_4C10_BFFB_AF6ACACDE440__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "Webbrowser.h"
#include "MyButton.h"

class CDlgHelp : public CMyDialog
{
public:
	void OpenHelpDlg( int nLink );
	CDlgHelp(CWnd* pParent = NULL);
	CWebBrowser	m_Web ;
	HBRUSH		m_Hbr ;
	enum { IDD = IDD_DIALOG_HELP };
	CButton	m_HelpMore;
	CMyButton	m_HelpClose;
	HBITMAP		m_hBmpBk ;
	HBITMAP		m_hBmpClose ;
	HBITMAP		m_hBmpMore ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnButtonClose();
	DECLARE_MESSAGE_MAP()
};

#endif
