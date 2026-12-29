#if !defined(AFX_DLGAFFINITY_H__INCLUDED_)
#define AFX_DLGAFFINITY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgAffinity : public CMyDialog
{
public:
	CDlgAffinity(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetAffinityItem(OBJID idItem, OBJID idTarget, BYTE btAffinity);
	void ResetBtn();
private:
	BYTE		m_btAffinity;
	OBJID		m_idTarget;
	OBJID		m_idItem;
public:

	enum { IDD = 444 };
	CMyButton	m_BtnAffinity4;
	CMyButton	m_BtnAffinity3;
	CMyButton	m_BtnAffinity2;
	CMyButton	m_BtnAffinity1;
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnAffinity1();
	afx_msg void OnBtnAffinity2();
	afx_msg void OnBtnAffinity3();
	afx_msg void OnBtnAffinity4();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgAffinityProbe ;
};

#endif
