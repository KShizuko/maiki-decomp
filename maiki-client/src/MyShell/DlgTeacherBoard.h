#if !defined(AFX_DLGTEACHERBOARD_H__27AE49FE_0352_4D42_9D93_B19AA96DB7DB__INCLUDED_)
#define AFX_DLGTEACHERBOARD_H__27AE49FE_0352_4D42_9D93_B19AA96DB7DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyStatic.h"

class CDlgTeacherBoard : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgTeacherBoard(CWnd* pParent = NULL);
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

	enum { IDD = IDD_DIALOG_TEACHERBOARD };
	CMyButton	m_BtnCloseB;
	CMyStatic	m_StaTitleLabel;
	CMyStatic	m_StaInfoLabel;
	CMyStatic	m_StaCaption;
	CMyButton	m_BtnHelp;
	CMyEdit	m_EditTitle;
	CMyEdit	m_EditInfo;
	CMyButton	m_BtnUpBoard;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnUpboard();
	afx_msg void OnBtnCloseB();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeacherBoardProbe ;
};

#endif
