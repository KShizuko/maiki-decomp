#if !defined(AFX_DLGEUDPURCHASEEDIT_H__INCLUDED_)
#define AFX_DLGEUDPURCHASEEDIT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"

class CDlgEudPurchaseEdit : public CMyDialog
{
public:
	CDlgEudPurchaseEdit(CWnd* pParent = NULL);

	void	SetListPage		( int nPage ) ;
	void	SetPurchase		( int nIndex ) ;
	void	ConfirmQuash	() ;

protected:
	bool		m_bEdited ;
	bool		m_bDecimal ;
	int			m_nIndex ;
	int			m_nListPage ;
	DWORD		m_dwValue ;
	DWORD		m_dwPayType ;
	DWORD		m_dwFee ;
	float		m_fMinValue ;
	int			m_nAttr ;

public:
	enum { IDD = 472 };
	CMyStatic	m_StaPriceLabel;
	CMyStatic	m_StaValueLabel;
	CMyStatic	m_StaAttr;
	CMyStatic	m_StaAttrLabel;
	CMyStatic	m_StaKind;
	CMyStatic	m_StaKindLabel;
	CMyImage	m_ImgMoney;
	CMyEdit		m_EdtValue;
	CMyEdit		m_EdtPrice;
	CMyStatic	m_StaFee;
	CMyStatic	m_StaNote;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnList;
	CMyButton	m_BtnQuash;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnModify;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
public:
	virtual BOOL Show () ;
	virtual void AfterCreate () ;
	virtual BOOL IsCaptureKey () ;

protected:

	afx_msg void OnBtnModify();
	afx_msg void OnBtnQuash();
	afx_msg void OnBtnList();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchaseEditProbe ;
};

#endif
