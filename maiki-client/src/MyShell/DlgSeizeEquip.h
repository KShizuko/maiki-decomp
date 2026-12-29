#if !defined(AFX_DLGSEIZEEQUIP_H__INCLUDED_)
#define AFX_DLGSEIZEEQUIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyGrid.h"

const int SEIZE_EQUIP_AMOUNT = 4 ;
const int SEIZE_REDEEM_DAYS = 7 ;

inline int SeizePageNum ( int nTotal, int nPerPage )
{
	int nPageNum = nTotal / nPerPage + 1 ;
	if ( nPageNum != 1 && nTotal % nPerPage == 0 )
		nPageNum-- ;
	return nPageNum ;
}

class CDlgSeizeEquip : public CMyDialog
{
public:
	CDlgSeizeEquip(CWnd* pParent = NULL);

	virtual BOOL Show();
	void	QueryPage () ;
	void	ClearItem () ;
	void	SetItem () ;
	void	Redeem ( int nIndex ) ;

	int			m_nPage ;
	int			m_nPageNum ;
	CMyStatic*	m_pStaPriceTip[SEIZE_EQUIP_AMOUNT] ;
	CMyButton*	m_pBtnMoney[SEIZE_EQUIP_AMOUNT] ;
	CMyStatic*	m_pStaPrice[SEIZE_EQUIP_AMOUNT] ;
	CMyButton*	m_pBtnRedeem[SEIZE_EQUIP_AMOUNT] ;
	enum { IDD = 701 };
	CMyStatic	m_StaPriceTip4;
	CMyStatic	m_StaPriceTip3;
	CMyStatic	m_StaPriceTip2;
	CMyStatic	m_StaPriceTip1;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaPrice4;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice1;
	CMyGrid		m_GriEquip;
	CMyButton	m_BtnTitle;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnMoney4;
	CMyButton	m_BtnMoney3;
	CMyButton	m_BtnMoney2;
	CMyButton	m_BtnMoney1;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnRedeem4;
	CMyButton	m_BtnRedeem3;
	CMyButton	m_BtnRedeem2;
	CMyButton	m_BtnRedeem1;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnRedeem1();
	afx_msg void OnBtnRedeem2();
	afx_msg void OnBtnRedeem3();
	afx_msg void OnBtnRedeem4();
	DECLARE_MESSAGE_MAP()
};

#endif
