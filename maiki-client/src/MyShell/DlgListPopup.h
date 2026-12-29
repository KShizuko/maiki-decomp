#if !defined(AFX_DLGLISTPOPUP_H__INCLUDED_)
#define AFX_DLGLISTPOPUP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyList.h"

class CDlgListPopup : public CMyDialog
{
public:
	CDlgListPopup(CWnd* pParent = NULL);

	void	SetMode ( int nMode ) ;
	void	Show ( int x, int y ) ;

	enum { IDD = 490 };
	int			m_nMode;
	CMyList		m_LstMsg;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResizeList () ;

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgListPopupProbe ;
};

#endif
