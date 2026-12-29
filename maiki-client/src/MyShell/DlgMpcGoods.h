#if !defined(AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_)
#define AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgMpcGoods : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgMpcGoods(CWnd* pParent = NULL);
private:
	BYTE		m_btCurPage ;

	CPoint				m_PickUpMousePnt ;
	int					m_nPickUpItemPosition ;
	int					m_nPickUpItemID ;

	int					m_nMouseMovePosition ;
public:
	void SetGridContain ();
	void SetPickUpItemID( int nID )	{ m_nPickUpItemID = nID ; }
protected:
	void BuildTidyOrder ();
	void TidyBag ();
public:
	enum { IDD = IDD_DIALOG_MPCGOODS };
	CMyStatic	m_StaToken;
	CMyButton	m_BtnToken;
	CMyStatic	m_StaWood;
	CMyButton	m_BtnWood;
	CMyButton	m_BtnTidy;
	CMyButton	m_BtnHowToGet;
	CMyButton	m_BtnEmoneyHelp;
	CMyButton	m_BtnPointHelp;
	CMyStatic	m_StaEmoney;
	CMyButton	m_BtnEmoney;
	CMyButton	m_BtnPoint;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyGrid		m_MpcGoodsGri;
	CMyStatic	m_MpcGoodsMoneySta ;
	CMyStatic	m_StaPoint;
	CMyButton	m_MpcGoodsCloseBtn ;
	CMyButton	m_MpcGoodsMoneyBtn ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnMpcgoodsBtnClose();
	afx_msg void OnMpcgoodsBtnMoney();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnTidy();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMpcGoodsProbe ;
	friend class CMyShellDlg ;
};

#endif
