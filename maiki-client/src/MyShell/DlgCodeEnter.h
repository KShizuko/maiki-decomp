#if !defined(AFX_DLGCODEENTER_H__INCLUDED_)
#define AFX_DLGCODEENTER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"

class CDlgCodeEnter : public CMyDialog
{
public:
	CDlgCodeEnter(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	SetLetters ( const char* pszLetters );
	void	ResetCode ();
	void	Open ( DWORD dwType );
	void	DisableEdits ();
	DWORD	GetType () { return m_dwType ; }

private:
	DWORD		m_dwType;

public:
	enum { IDD = 492 };
	CMyStatic	m_StaLetter3;
	CMyStatic	m_StaLetter2;
	CMyStatic	m_StaLetter1;
	CMyStatic	m_StaText;
	CMyEdit		m_EdtCode3;
	CMyEdit		m_EdtCode2;
	CMyEdit		m_EdtCode1;
	CMyButton	m_BtnAfresh;
	CMyButton	m_BtnRefer;
	CMyButton	m_BtnLater;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAfresh();
	afx_msg void OnBtnRefer();
	afx_msg void OnBtnLater();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCodeEnterProbe ;
};

#endif
