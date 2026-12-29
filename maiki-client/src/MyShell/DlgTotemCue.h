#if !defined(AFX_DLGTOTEMCUE_H__INCLUDED_)
#define AFX_DLGTOTEMCUE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTotemCue : public CMyDialog
{
public:
	CDlgTotemCue(CWnd* pParent = NULL);

	virtual BOOL Show();

	OBJID		m_idItem ;

	enum { IDD = 505 };
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnAgree;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnCancel();

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAgree();
	afx_msg void OnBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTotemCueProbe ;
};

#endif
