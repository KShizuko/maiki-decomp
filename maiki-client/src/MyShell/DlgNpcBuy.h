#if !defined(AFX_DLGNPCBUY_H__1D440B00_667A_4B83_96A1_EAE50D717B19__INCLUDED_)
#define AFX_DLGNPCBUY_H__1D440B00_667A_4B83_96A1_EAE50D717B19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"

const int SHOP_AMOUNT = 24 ;

class CDlgNpcBuy : public CMyDialog
{
public:
	virtual BOOL Show ();
	CDlgNpcBuy(CWnd* pParent = NULL);
private:
	int			m_nCurrentAmount ;
	int			m_nCurPage ;
	CItem*		m_pBuyItem ;
	int			m_nBuyAmount ;
public:
	void ReSetShop();
	void OnCloseB();
	void CloseShop();
	DWORD GetShopID() {return m_IdShopNpc;}
	int  OpenShop (OBJID idNpc );
	int  GetShopType4 () ;
	enum { IDD = IDD_DIALOG_NPCBUY };
	CMyStatic	m_StaRightLine;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaFix;
	CMyButton	m_BtnHelp;
	CMyGrid		m_NpcBuySaleGri;
	CMyButton	m_NpcBuyCloseBtn ;
	CMyButton	m_NpcBuyFixBtn ;
	CMyButton	m_NpcButUpBtn ;
	CMyButton	m_NpcButDownBtn ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	OBJID m_IdShopNpc;

	virtual BOOL OnInitDialog();
	afx_msg void OnNpcbuyBtnClose();
	afx_msg void OnDoubleclickedNpcbuyGriSale();
	afx_msg void OnNpcbuyBtnFix();
	afx_msg void OnNpcbuyBtnUp();
	afx_msg void OnNpcbuyBtnDown();
	afx_msg void OnBtnHelp();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgNpcBuyProbe ;
	friend class CMyShellDlg ;
};

#endif
