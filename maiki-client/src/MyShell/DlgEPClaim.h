#if !defined(AFX_DLGEPCLAIM_H__INCLUDED_)
#define AFX_DLGEPCLAIM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgEPClaim : public CMyDialog
{
public:
	CDlgEPClaim(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetInfo		();

public:
	enum { IDD = 657 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnConfirm;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEPClaimProbe ;
};

#endif
