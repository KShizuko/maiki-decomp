#if !defined(AFX_DLGTBOARDDETIAL_H__B1025286_FE20_4F8B_91FD_B8AD5C8A297D__INCLUDED_)
#define AFX_DLGTBOARDDETIAL_H__B1025286_FE20_4F8B_91FD_B8AD5C8A297D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTboardDetial : public CMyDialog
{
public:
	void SetTboardInfo();
	void SetInfoMode(int nMode);
	virtual BOOL Show();
	CDlgTboardDetial(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TBOARDDETIAL };
	CMyButton	m_BtnCloseB;
	CMyStatic	m_StaCaption;
	CMyStatic	m_StaTDegreeLabel;
	CMyStatic	m_StaJobLabel;
	CMyStatic	m_StaNameLabel;
	CMyStatic	m_StaLevelLabel;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTDegree;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaJob;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancelBoard;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	int m_nViewMode;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancelboard();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnCloseB();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTboardDetialProbe ;
};

#endif
