#if !defined(AFX_DLGRETRIEVENOTICE_H__INCLUDED_)
#define AFX_DLGRETRIEVENOTICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgRetrieveNotice : public CMyDialog
{
public:
	CDlgRetrieveNotice(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	SetNotice	();

public:
	enum { IDD = 663 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnGoto;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnGoto();
	DECLARE_MESSAGE_MAP()

	friend struct DlgRetrieveNoticeProbe ;
};

class CDlgOccupyNotice : public CMyDialog
{
public:
	CDlgOccupyNotice(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetInfo		( int nDays, const char* pszName, int nBonus );

public:
	enum { IDD = 514 };
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnConfirm;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	DECLARE_MESSAGE_MAP()

	friend struct DlgOccupyNoticeProbe ;
};

#endif
