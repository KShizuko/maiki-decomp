#if !defined(AFX_DLGDEPOT_H__DFE57E0E_6953_49F6_9820_AE06E69745A3__INCLUDED_)
#define AFX_DLGDEPOT_H__DFE57E0E_6953_49F6_9820_AE06E69745A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyButton.h"
#include "MyEdit.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "MyGrid.h"

const int	DEPOT_PAGE_AMOUNT = 20 ;
const int	DEPOT_PAGE_MAX = 5 ;

class CDlgDepot : public CMyDialog
{
public:
	virtual BOOL Show ();
	CDlgDepot(CWnd* pParent = NULL);
	int					m_nCurPage ;
private:
	BYTE				m_bMoneyPage ;
	int					m_nChange ;
	CString				m_strBankBg ;

public:
	void OnDepotClose();
	void CloseDepot ();
	void SetItem ();
	void SetMoney ();
	BOOL OpenDepot ( OBJID DepotID );
	void SetDepotVip ( BOOL bVip );
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	enum { IDD = IDD_DIALOG_DEPOT };
	CMyStatic	m_StaPwdTip ;
	CMyStatic	m_StaName;
	CMyButton	m_DepotBtnU ;
	CMyButton	m_DepotBtnD ;
	CMyStatic	m_StaMoney ;
	CMyStatic	m_StaSaved ;
	CMyButton	m_BtnHelp ;
	CMyCheck	m_ChkMoney ;
	CMyCheck	m_ChkItem ;
	CMyStatic	m_StaFaction;
	CMyButton	m_DepotCloseB;
	CMyButton	m_DepotBtnAdd ;
	CMyButton	m_DepotBtnGet ;
	CMyEdit		m_DepotEdtMoney ;
	CMyStatic	m_DepotStaLay ;
	CMyGrid		m_DepotGriLay ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnDepotBtnGet();
	afx_msg void OnDepotBtnAdd();
	afx_msg void OnDepotCloseb();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnHelp();
	afx_msg void OnChkMoney();
	afx_msg void OnChkItem();
	afx_msg void OnDepotBtnD();
	afx_msg void OnDepotBtnU();
	afx_msg void OnChangeDepotEdtMoney();
	DECLARE_MESSAGE_MAP()

	friend struct DlgDepotProbe ;
};

#endif
