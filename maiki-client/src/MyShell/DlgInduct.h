#if !defined(AFX_DLGINDUCT_H__INCLUDED_)
#define AFX_DLGINDUCT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgInduct : public CMyDialog
{
public:
	CDlgInduct(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetState ( int nState ) ;
	bool	TestDragonBall ( DWORD* pdwShort ) ;

	enum { IDD = 511 };
	CMyButton	m_BtnBuyHelp;
	CMyButton	m_BtnBuyClose;
	CMyButton	m_BtnBuy;
	CMyButton	m_BtnBuyLater;
	CMyStatic	m_StaTip6;
	CMyStatic	m_StaTip5;
	CMyStatic	m_StaTip4;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnLater;
	CMyButton	m_BtnUpLev;
	CMyButton	m_BtnClose;

	int			m_nBand[9][2] ;
	int			m_nNeed ;
	int			m_nState ;
	int			m_nBuy ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Reset () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnLater();
	afx_msg void OnBtnUpLev();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnBuy();
	afx_msg void OnBtnBuyLater();
	DECLARE_MESSAGE_MAP()

	friend struct DlgInductProbe ;
};

#endif
