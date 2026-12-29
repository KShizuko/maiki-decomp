#if !defined(AFX_DLGJANISSARY_H__INCLUDED_)
#define AFX_DLGJANISSARY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

const int	JANISSARY_STR_FIRST		= 161387 ;
const int	JANISSARY_STR_LAST		= 161392 ;

class CDlgJanissary : public CMyDialog
{
public:
	CDlgJanissary(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetText	( int nIndex );

public:
	enum { IDD = 674 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgJanissaryProbe ;
};

#endif
