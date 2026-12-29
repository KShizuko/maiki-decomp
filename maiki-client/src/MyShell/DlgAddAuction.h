#if !defined(AFX_DLGADDAUCTION_H__B1B88F0D_4FA5_47DF_A9CF_8963C945064B__INCLUDED_)
#define AFX_DLGADDAUCTION_H__B1B88F0D_4FA5_47DF_A9CF_8963C945064B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgAddAuction : public CMyDialog
{
public:
	int m_nAucMoney;
	void SetPickUpIcon(OBJID idItem);
	void SetAuctionNpcId(OBJID idNpc);
	int m_nMoney;
	BOOL m_bPriceAsked;
	virtual BOOL Show();
	CDlgAddAuction(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_ADDAUCITEM };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaAucMoney;
	CMyImage	m_ImgAucItem;
	CMyButton	m_BtnAddCancel;
	CMyButton	m_BtnAddOk;
	CMyEdit	m_EditAucMoney;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:

protected:
	OBJID m_AucNpcID;
	OBJID m_AucItemID;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAddcancel();
	afx_msg void OnBtnAddok();
	afx_msg void OnBtnClose();
	afx_msg void OnImgAucitem();
	afx_msg void OnBtnHelp();
	afx_msg void OnChangeEditAucmoney();
	DECLARE_MESSAGE_MAP()

	friend struct DlgAddAuctionProbe ;
};

#endif
