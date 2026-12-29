#if !defined(AFX_DLGCASTLEMAPENTER_H__INCLUDED_)
#define AFX_DLGCASTLEMAPENTER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgCastleMapEnter : public CMyDialog
{
public:
	virtual BOOL Show();
	void SetCastleInfo();
	CDlgCastleMapEnter(CWnd* pParent = NULL);

	enum { IDD = 632 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnEnter;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnEnterMain;
	CMyButton	m_BtnMap;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void DisableControls();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnMap();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnEnterMain();
	afx_msg void OnBtnEnter();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleMapEnterProbe ;
};

#endif
