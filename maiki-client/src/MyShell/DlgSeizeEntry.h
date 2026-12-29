#if !defined(AFX_DLGSEIZEENTRY_H__INCLUDED_)
#define AFX_DLGSEIZEENTRY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyGrid.h"

const int SEIZE_ENTRY_SEIZED = 0 ;
const int SEIZE_ENTRY_AWARD = 1 ;
const int SEIZE_ENTRY_SEIZED_AMOUNT = 3 ;
const int SEIZE_ENTRY_AWARD_AMOUNT = 9 ;

inline int SeizeEntryPageNum ( int nTotal, int nPerPage )
{
	int nPageNum = nTotal / nPerPage + 1 ;
	if ( nTotal != 1 && nTotal % nPerPage == 0 )
		nPageNum-- ;
	return nPageNum ;
}

class CDlgSeizeEntry : public CMyDialog
{
public:
	CDlgSeizeEntry(CWnd* pParent = NULL);

	virtual BOOL Show();
	void	ResetMode () ;
	void	ClearItem () ;
	void	QueryPage () ;
	void	Refresh ( int nMode ) ;
	void	Open ( int nMode ) ;
	void	SetItem () ;

	int			m_nPage ;
	int			m_nPageNum ;
	BOOL		m_bGotSeized ;
	CMyStatic*	m_pStaPriceTip[SEIZE_ENTRY_SEIZED_AMOUNT] ;
	CMyButton*	m_pBtnMoney[SEIZE_ENTRY_SEIZED_AMOUNT] ;
	CMyStatic*	m_pStaPrice[SEIZE_ENTRY_SEIZED_AMOUNT] ;
	int			m_nMode ;
	enum { IDD = 699 };
	CMyGrid		m_GriAward;
	CMyButton	m_BtnKeep;
	CMyButton	m_BtnAward;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice1;
	CMyButton	m_BtnMoney3;
	CMyButton	m_BtnMoney2;
	CMyButton	m_BtnMoney1;
	CMyStatic	m_StaPriceTip3;
	CMyStatic	m_StaPriceTip2;
	CMyStatic	m_StaPriceTip1;
	CMyGrid		m_GriSeized;
	CMyStatic	m_StaTitle;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnAward();
	afx_msg void OnBtnKeep();
	DECLARE_MESSAGE_MAP()
};

#endif
