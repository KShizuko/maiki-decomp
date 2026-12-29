#if !defined(AFX_DLGMERCENARY_H__INCLUDED_)
#define AFX_DLGMERCENARY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgMercenary : public CMyDialog
{
public:
	CDlgMercenary(CWnd* pParent = NULL);
	virtual BOOL Show();
	enum { IDD = 403 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnAll;
	CMyButton	m_BtnGradeA;
	CMyButton	m_BtnGradeB;
	CMyButton	m_BtnGradeC;
	CMyButton	m_BtnGradeD;
	CMyButton	m_BtnGradeS;
	CMyButton	m_BtnTaskName;
	CMyButton	m_BtnPublisher;
	CMyButton	m_BtnTaskLevel;
	CMyList		m_LstTask;
	CMyButton	m_BtnPageUp;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnInfo;
	CMyButton	m_BtnAccept;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void FillTestTasks();

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnAll();
	afx_msg void OnBtnGradeA();
	afx_msg void OnBtnGradeB();
	afx_msg void OnBtnGradeC();
	afx_msg void OnBtnGradeD();
	afx_msg void OnBtnGradeS();
	afx_msg void OnBtnTaskName();
	afx_msg void OnBtnPublisher();
	afx_msg void OnBtnTaskLevel();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnInfo();
	afx_msg void OnBtnAccept();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMercenaryProbe ;
};

#endif
