#if !defined(AFX_DLGBIGMAP_H__23D70966_C9CE_4C91_88F7_84881A0B5E9F__INCLUDED_)
#define AFX_DLGBIGMAP_H__23D70966_C9CE_4C91_88F7_84881A0B5E9F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgBigmap : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgBigmap(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_BIGMAP };
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBigmapProbe ;
};

#endif
