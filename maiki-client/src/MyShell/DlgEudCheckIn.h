#if !defined(AFX_DLGEUDCHECKIN_H__INCLUDED_)
#define AFX_DLGEUDCHECKIN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgEudCheckIn : public CMyDialog
{
public:
	CDlgEudCheckIn(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode ( int nMode ) ;
	void	ShowRows () ;
	void	CancelRegister () ;

public:
	int			m_nMode ;
	int			m_nPage ;
	int			m_nSel ;
	CMyStatic*	m_pStaContri[10] ;
	CMyStatic*	m_pStaName[10] ;
	CMyStatic*	m_pStaStar[10] ;
	CMyButton*	m_pBtnLogOn[10] ;

	enum { IDD = 493 };
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyStatic	m_StaDetail;
	CMyStatic	m_StaContri1;
	CMyStatic	m_StaContri2;
	CMyStatic	m_StaContri3;
	CMyStatic	m_StaContri4;
	CMyStatic	m_StaContri5;
	CMyStatic	m_StaContri6;
	CMyStatic	m_StaContri7;
	CMyStatic	m_StaContri8;
	CMyStatic	m_StaContri9;
	CMyStatic	m_StaContri10;
	CMyStatic	m_StaNameTitle;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStarTitle;
	CMyStatic	m_StaContriTitle;
	CMyStatic	m_StaStar1;
	CMyStatic	m_StaStar2;
	CMyStatic	m_StaStar3;
	CMyStatic	m_StaStar4;
	CMyStatic	m_StaStar5;
	CMyStatic	m_StaStar6;
	CMyStatic	m_StaStar7;
	CMyStatic	m_StaStar8;
	CMyStatic	m_StaStar9;
	CMyStatic	m_StaStar10;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaName10;
	CMyButton	m_BtnLogOn1;
	CMyButton	m_BtnLogOn2;
	CMyButton	m_BtnLogOn3;
	CMyButton	m_BtnLogOn4;
	CMyButton	m_BtnLogOn5;
	CMyButton	m_BtnLogOn6;
	CMyButton	m_BtnLogOn7;
	CMyButton	m_BtnLogOn8;
	CMyButton	m_BtnLogOn9;
	CMyButton	m_BtnLogOn10;
	CMyButton	m_BtnEudTotem;
	CMyButton	m_BtnTotemBookIn;
	CMyButton	m_BtnRankInfo;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearRows () ;
	void	SelectRow ( int nRow ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnLogOn1();
	afx_msg void OnBtnLogOn2();
	afx_msg void OnBtnLogOn3();
	afx_msg void OnBtnLogOn4();
	afx_msg void OnBtnLogOn5();
	afx_msg void OnBtnLogOn6();
	afx_msg void OnBtnLogOn7();
	afx_msg void OnBtnLogOn8();
	afx_msg void OnBtnLogOn9();
	afx_msg void OnBtnLogOn10();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnRight();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudCheckInProbe ;
};

#endif
