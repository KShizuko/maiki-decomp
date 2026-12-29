#if !defined(AFX_DLGAUCPACKAGE_H__A81E682A_82CB_41DC_85B0_754CA172D482__INCLUDED_)
#define AFX_DLGAUCPACKAGE_H__A81E682A_82CB_41DC_85B0_754CA172D482__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyGrid.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgAucPackage : public CMyDialog
{
public:
	CDlgAucPackage(CWnd* pParent = NULL);
public:
	void SetAucPackage();
	void SetAuctionNpcId(OBJID idNpc, BOOL bForce);
	virtual BOOL Show();
	enum { IDD = IDD_DIALOG_AUCPACKAGE };
	CMyStatic	m_StaMoney;
	CMyStatic	m_StaItemName5;
	CMyStatic	m_StaItemName4;
	CMyStatic	m_StaItemName3;
	CMyStatic	m_StaItemName2;
	CMyStatic	m_StaItemName1;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyImage	m_ImgMoneyItem;
	CMyButton	m_BtnClose;
	CMyGrid	m_GridAucitem;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL m_bInfoAsked[5];
	OBJID m_AuctionNpcId;

	afx_msg void OnBtnClose();
	afx_msg void OnImgMoneyitem();
	virtual BOOL OnInitDialog();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgAucPackageProbe ;
};

#endif
