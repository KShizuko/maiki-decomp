#if !defined(AFX_DLGIPLANDIN_H__INCLUDED_)
#define AFX_DLGIPLANDIN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgIPlandin : public CMyDialog
{
public:
	CDlgIPlandin(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetText	( const char* pszText );

public:
	enum { IDD = 670 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgIPlandinProbe ;
};

#endif
