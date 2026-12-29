#if !defined(AFX_DLGCORPSNOTICE_H__INCLUDED_)
#define AFX_DLGCORPSNOTICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include <string>

class CDlgCorpsNotice : public CMyDialog
{
public:
	virtual BOOL Show();
	void SetNotice(int nKind, std::string strText, DWORD dwData);
	CDlgCorpsNotice(CWnd* pParent = NULL);

	enum { IDD = 639 };
	CMyStatic	m_StaTip;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnClose;
	DWORD		m_dwData;
	std::string	m_strText;
	int			m_nKind;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnConfirm();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsNoticeProbe ;
};

#endif
