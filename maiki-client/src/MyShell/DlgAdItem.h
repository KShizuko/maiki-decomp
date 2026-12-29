#if !defined(AFX_DLGADITEM_H__INCLUDED_)
#define AFX_DLGADITEM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "3DSimpleRole.h"

const int	ADITEM_OFFSCREEN		= -10000 ;
const DWORD	ADITEM_SHOW_DELAY		= 300 ;

class CDlgAdItem : public CMyDialog
{
public:
	CDlgAdItem(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Open	( int nMode );

protected:
	int				m_nMode ;
	C3DSimpleRole	m_SimpleRole ;
	int				m_nWidth ;
	int				m_nHeight ;
	int				m_nBtnWidth ;
	DWORD			m_dwShowTime ;
public:
	enum { IDD = 673 };
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgAdItemProbe ;
};

#endif
