#if !defined(AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_)
#define AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include <string>

#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MySlider.h"

class CDlgTrade : public CMyDialog
{
public:
	CDlgTrade(CWnd* pParent = NULL);

private:
	int			m_nChange ;
	BOOL		m_bMoneyAdd ;
	BOOL		m_bEmoneyAdd ;
	int			m_nEdtAmount[2] ;
	int			m_nEdtChange[2] ;
	int			m_nNpcPage ;
	int			m_nMpcPage ;
	int			m_nUnknown90 ;
	BOOL		m_bTradeOk ;
	std::string	m_strChaw ;
public:
	void ResetTrade();
	void SetNpcMoney ();
	void SetNpcEmoney ();
	void SetNpcAgree ();
	void ResetMoney ();
	void SetNpcGridContain();
	void SetMpcGridContain();
	void ShowNpcPage ();
	void ShowMpcPage ();
	void OnChangeEdit ( int nIndex );
	virtual BOOL Show();
	void SetMpcAgree ();
	void ResetMpcAgree ();
	BOOL GetTradeOk () { return m_bTradeOk ; }
	void SetTradeOk ( BOOL bOk ) { m_bTradeOk = bOk ; }
	enum { IDD = IDD_DIALOG_TRADE };
	CMyImage	m_ImgNpcChaw ;
	CMyImage	m_ImgMpcChaw ;
	CMyButton	m_BtnPetAuthen ;
	CMyButton	m_BtnPartner ;
	CMyStatic	m_StaPartner ;
	CMyButton	m_TradeBtnCancel ;
	CMyCheck	m_EmoneyNpcOkChk ;
	CMyStatic	m_StaTitle ;
	CMyStatic	m_TradeStaNpcLevel ;
	CMyStatic	m_TradeStaNpcLev ;
	CMyStatic	m_TradeStaMpcLevel ;
	CMyStatic	m_TradeStaMpcLev ;
	CMyStatic	m_TradeStaNpcEmoney ;
	CMyImage	m_ImgNpcEmoney ;
	CMyImage	m_ImgMpcEmoney ;
	CMyEdit		m_TradeEdtMpcEmoney ;
	CMyImage	m_EmoneyMpcOkChk ;
	CMyButton	m_BtnHelp ;
	CMyImage	m_ImgNpcMoney ;
	CMyImage	m_ImgMpcMoney ;
	CMyImage	m_ImgMpcFace ;
	CMyImage	m_ImgNpcFace ;
	CMyCheck	m_NpcAgreeChk;
	CMyStatic	m_TradeStaMpcName;
	CMyImage	m_MpcAgreeChk;
	CMyCheck	m_MoneyNpcOkChk;
	CMyImage	m_MoneyMpcOkChk;
	CMyButton	m_TradeCloseB;
	CMyGrid	m_TradeGriNpc ;
	CMyGrid m_TradeGriMpc ;
	CMyStatic m_TradeStaNpcName ;
	CMyStatic m_TradeStaNpcMoney ;
	CMyEdit	  m_TradeEdtMpcMoney ;
	CMySlider	m_SliNpc ;
	CMySlider	m_SliMpc ;
	CMyButton	m_TradeBtnNpcU ;
	CMyButton	m_TradeBtnNpcD ;
	CMyButton	m_TradeBtnMpcU ;
	CMyButton	m_TradeBtnMpcD ;
	CMyStatic	m_TradeStaNpcPage ;
	CMyStatic	m_TradeStaMpcPage ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTradeBtnClose();
	afx_msg void OnTradeBtnMpcagree();
	afx_msg void OnBtnHelp();
	afx_msg void OnTradeCloseb();
	afx_msg void OnTradeBtnMoneynpcok();
	afx_msg void OnTradeBtnMoneympcok();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTradeBtnEmoneynpcok();
	afx_msg void OnTradeBtnEmoneympcok();
	afx_msg void OnChangeTradeEdtMpcmoney();
	afx_msg void OnChangeTradeEdtMpcemoney();
	afx_msg void OnTradeBtnNpcU();
	afx_msg void OnTradeBtnNpcD();
	afx_msg void OnTradeBtnMpcU();
	afx_msg void OnTradeBtnMpcD();
	afx_msg void OnBtnPartner();
	afx_msg void OnBtnPetAuthen();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTradeProbe ;
	friend class CMyShellDlg ;
};

#endif
