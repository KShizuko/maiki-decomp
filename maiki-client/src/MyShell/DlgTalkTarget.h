#if !defined(AFX_DLGTALKTARGET_H__4653F5D5_AED7_4B2E_894E_3AA097870924__INCLUDED_)
#define AFX_DLGTALKTARGET_H__4653F5D5_AED7_4B2E_894E_3AA097870924__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyList.h"

class CDlgTalkTarget : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgTalkTarget(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TALKTARGET };
	CMyList	m_ListBox;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	BOOL m_bLoad;

	friend struct DlgTalkTargetProbe ;
};

#endif
