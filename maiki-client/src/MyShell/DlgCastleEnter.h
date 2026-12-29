#if !defined(AFX_DLGCASTLEENTER_H__INCLUDED_)
#define AFX_DLGCASTLEENTER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCastleEnter : public CMyDialog
{
public:
	CDlgCastleEnter(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetKind			( int nKind );

public:
	enum { IDD = 631 };
	CMyStatic	m_StaName1;
	CMyStatic	m_StaLevel1;
	CMyButton	m_BtnEnter1;
	CMyStatic	m_StaLevel0;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName0;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOther;
	CMyButton	m_BtnEnter0;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	DWORD		m_dwData1748 ;
	int			m_nKind ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Reset			();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnEnter0();
	afx_msg void OnBtnOther();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnEnter1();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleEnterProbe ;
};

#endif
