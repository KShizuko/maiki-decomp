#if !defined(AFX_DLGROLERESUME_H__INCLUDED_)
#define AFX_DLGROLERESUME_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgRoleResume : public CMyDialog
{
public:
	CDlgRoleResume(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetInfo () ;

	enum { IDD = 692 };
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyStatic	m_StaProText;
	CMyStatic	m_StaPro;
	CMyStatic	m_StaNameText;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLevText;
	CMyStatic	m_StaLev;
	CMyButton	m_BtnResume;
	CMyButton	m_BtnLink;
	CMyButton	m_BtnCreate;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCreate();
	afx_msg void OnBtnLink();
	afx_msg void OnBtnResume();
	DECLARE_MESSAGE_MAP()
};

#endif
