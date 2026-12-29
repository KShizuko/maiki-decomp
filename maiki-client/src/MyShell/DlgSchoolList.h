#if !defined(AFX_DLGSCHOOLLIST_H__22685B6A_C9A6_48C5_922E_D8AB60F8028A__INCLUDED_)
#define AFX_DLGSCHOOLLIST_H__22685B6A_C9A6_48C5_922E_D8AB60F8028A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgSchoolList : public CMyDialog
{
public:
	void SetSchoolList();
	void ClearSchoolList();
	virtual BOOL Show();
	CDlgSchoolList(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SCHOOLLIST };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyList	m_ListSecSchool;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSchoolListProbe ;
};

#endif
