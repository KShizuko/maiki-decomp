#if !defined(AFX_DLGGETMAGICSTONE_H__INCLUDED_)
#define AFX_DLGGETMAGICSTONE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgGetMagicStone : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgGetMagicStone(CWnd* pParent = NULL);

	enum { IDD = 640 };
	CMyButton	m_BtnGet;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnGet();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgGetMagicStoneProbe ;
};

#endif
