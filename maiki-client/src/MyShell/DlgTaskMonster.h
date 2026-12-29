#if !defined(AFX_DLGTASKMONSTER_H__A7A6E852_511E_4087_8EA0_438CBE141527__INCLUDED_)
#define AFX_DLGTASKMONSTER_H__A7A6E852_511E_4087_8EA0_438CBE141527__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "Mybutton.h"
#include "MyList.h"
#include "MyStatic.h"
#include "MyEdit.h"

class CDlgTaskMonster : public CMyDialog
{
public:
	BOOL IsSetOk();
	void ReSetDlg();
	virtual BOOL Show();
	CDlgTaskMonster(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TASKMONSTER };
	CMyEdit	m_EditMonsterType;
	CMyEdit	m_EditMonsterLev;
	CMyEdit	m_EditMonsterGrow;
	CMyButton	m_BtnSetOk;
	CMyButton	m_BtnSetCancel;
	CMyButton	m_BtnClose;
	int		m_nMonsterGrow;
	int		m_nMonsterLev;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	public:
	virtual BOOL	IsCaptureKey	() ;
	protected:

protected:
	BOOL m_bSetOk;

	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSetcancel();
	afx_msg void OnBtnSetok();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskMonsterProbe ;
};

#endif
