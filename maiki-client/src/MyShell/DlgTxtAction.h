#if !defined(AFX_DLGTXTACTION_H__FC7766D6_CB92_4300_9154_7CED9F5DE545__INCLUDED_)
#define AFX_DLGTXTACTION_H__FC7766D6_CB92_4300_9154_7CED9F5DE545__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyList.h"

class CDlgTxtAction : public CMyDialog
{
public:
	CDlgTxtAction(CWnd* pParent = NULL);
	virtual BOOL Show();
	enum { IDD = IDD_DIALOG_TXTACTION };
	CMyList	m_ListTxtAction;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL		m_bLoad ;

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTxtActionProbe ;
};

#endif
