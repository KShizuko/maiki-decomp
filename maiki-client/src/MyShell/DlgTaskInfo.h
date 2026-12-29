#if !defined(AFX_DLGTASKINFO_H__INCLUDED_)
#define AFX_DLGTASKINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyButton.h"
#include "MyEdit.h"
#include "MySlider.h"
#include "MyStatic.h"

class CDlgTaskInfo : public CMyDialog
{
public:
	CDlgTaskInfo(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetTaskInfo();

private:
	OBJID				m_idTask ;
public:
	enum { IDD = 387 };
	CMyStatic	m_StaName;
	CMyStatic	m_StaInfo1;
	CMyStatic	m_StaInfo2;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnDownNext;
	CMyButton	m_BtnUpNext;
	CMyButton	m_BtnDownPrev;
	CMyButton	m_BtnUpPrev;
	CMySlider	m_SliDown;
	CMySlider	m_SliUp;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyEdit		m_EdtDown;
	CMyEdit		m_EdtUp;
	CMyButton	m_BtnSynopsis;
	CMyButton	m_BtnAbandon;
	CMyButton	m_BtnDetail;
	CMyButton	m_BtnCloseX;
	CString		m_strUp;
	CString		m_strDown;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnAbandon();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskInfoProbe ;
	friend class CMyShellDlg ;
};

#endif
