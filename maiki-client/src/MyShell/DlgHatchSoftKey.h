#if !defined(AFX_DLGHATCHSOFTKEY_H__INCLUDED_)
#define AFX_DLGHATCHSOFTKEY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"

class CDlgHatchSoftKey : public CMyDialog
{
public:
	CDlgHatchSoftKey(CWnd* pParent = NULL);

	void	Show	( int x, int y ) ;

protected:
	CMyButton*	m_pBtnKey[10] ;

public:
	enum { IDD = 516 };
	CMyButton	m_BtnKey0;
	CMyButton	m_BtnKey1;
	CMyButton	m_BtnKey2;
	CMyButton	m_BtnKey3;
	CMyButton	m_BtnKey4;
	CMyButton	m_BtnKey5;
	CMyButton	m_BtnKey6;
	CMyButton	m_BtnKey7;
	CMyButton	m_BtnKey8;
	CMyButton	m_BtnKey9;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgHatchSoftKeyProbe ;
};

#endif
