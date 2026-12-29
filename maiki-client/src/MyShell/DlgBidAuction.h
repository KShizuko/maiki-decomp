#if !defined(AFX_DLGBIDAUCTION_H__A9137852_759A_4B8F_A6CC_944629F02696__INCLUDED_)
#define AFX_DLGBIDAUCTION_H__A9137852_759A_4B8F_A6CC_944629F02696__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyImage.h"

class CDlgBidAuction : public CMyDialog
{
public:
	void SetAuctionData();
	void SetAuctionNpcId(OBJID idNpc);
	void SetDepositMoney();
	OBJID m_AuctionNpcId;
protected:
	BOOL m_bPriceAsked;
	BOOL m_bStolenAsked;
	int m_nChange;
	__int64 m_i64Money;
public:
	virtual BOOL Show();
	CDlgBidAuction(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_BIDAUCTION };
	CMyStatic	m_StaMoney;
	CMyStatic	m_StaMoneyText;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaValueText;
	CMyStatic	m_StaNameText;
	CMyStatic	m_StaNowValue;
	CMyStatic	m_StaBidName;
	CMyImage	m_ImgAuctionItem;
	CMyEdit	m_EditBidValue;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnBid;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:

protected:
	BOOL m_bInfoAsked;

	void BidItem();
	BOOL AskPriceLow();

	afx_msg void OnBtnBid();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnHelp();
	afx_msg void OnChangeEditBidvalue();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBidAuctionProbe ;
	friend class CMyShellDlg ;
};

#endif
