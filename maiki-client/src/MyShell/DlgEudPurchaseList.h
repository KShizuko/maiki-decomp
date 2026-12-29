#if !defined(AFX_DLGEUDPURCHASELIST_H__INCLUDED_)
#define AFX_DLGEUDPURCHASELIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgEudPurchaseList : public CMyDialog
{
public:
	CDlgEudPurchaseList(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ShowList		( int nListType ) ;
	void	SetListType		( int nListType ) ;
	void	SetPage			( int nPage ) ;
	int		GetListType		() ;

protected:
	CMyButton*	m_pBtnDetail[6] ;
	CMyStatic*	m_pStaLine[6] ;
	int			m_nPageEnd ;
	int			m_nListType ;
	int			m_nHeadRow ;

public:
	enum { IDD = 469 };
	CMyStatic	m_StaAttr;
	CMyStatic	m_StaKind;
	CMyButton	m_BtnPageLeft;
	CMyStatic	m_StaHead;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaLine6;
	CMyStatic	m_StaLine5;
	CMyStatic	m_StaLine4;
	CMyStatic	m_StaLine3;
	CMyStatic	m_StaLine2;
	CMyStatic	m_StaLine1;
	CMyButton	m_BtnPageRight;
	CMyButton	m_BtnOK;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDetail6;
	CMyButton	m_BtnDetail5;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnDetail1();
	afx_msg void OnBtnDetail2();
	afx_msg void OnBtnDetail3();
	afx_msg void OnBtnDetail4();
	afx_msg void OnBtnDetail5();
	afx_msg void OnBtnDetail6();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageLeft();
	afx_msg void OnBtnOK();
	afx_msg void OnBtnPageRight();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchaseListProbe ;
};

#endif
