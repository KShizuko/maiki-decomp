#if !defined(AFX_DLGPLAYERTASKLIST_H__0C47EE28_D613_4711_A160_F433B80A78DF__INCLUDED_)
#define AFX_DLGPLAYERTASKLIST_H__0C47EE28_D613_4711_A160_F433B80A78DF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyList.h"
#include "MyButton.h"

class CDlgPlayerTaskList : public CMyDialog
{
public:
	int m_nListKind;
	void ResetTaskList();
	void GetTaskList();
	void SetTaskListKind(int nKind);
	virtual BOOL Show();
	CDlgPlayerTaskList(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_PLAYERTASKLIST };
	CMyButton	m_BtnListUp;
	CMyButton	m_BtnListDown;
	CMyList	m_ListPlayerTask;
	CMyButton	m_BtnListClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	bool m_bListUp;
	bool m_bListDown;
	int m_nListUnPage;
	int m_nListAcPage;
	int m_nListMyPage;
	void SetLastPageTaskID(int nKind ,OBJID idTask);
	OBJID m_LastPageidUnTask[64];
	OBJID m_LastPageidAcTask[64];
	OBJID m_LastPageidMyTask[64];
	afx_msg void OnBtnListclose();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnListup();
	afx_msg void OnBtnLisdown();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPlayerTaskListProbe ;
};

#endif
