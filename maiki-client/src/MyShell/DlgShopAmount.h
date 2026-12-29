#if !defined(AFX_DLGSHOPAMOUNT_H__INCLUDED_)
#define AFX_DLGSHOPAMOUNT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"

class CDlgShopAmount : public CMyDialog
{
public:
	CDlgShopAmount(CWnd* pParent = NULL);

	void	Reset			() ;
	void	SetItemType		( OBJID idType ) ;
	BOOL	SetConfirm		( UINT uType, const char* pszName, DWORD dwData ) ;
	void	SetAmount		( int nAmount ) ;
	void	Open			() ;
	void	SetCount		( DWORD dwCount ) ;
	DWORD	GetPayMode		() ;
	void	SetGift			( BOOL bGift ) ;

	char		m_szText[256] ;
protected:
	char		m_szName[256] ;
	UINT		m_uType ;
	DWORD		m_dwData ;
	OBJID		m_idType ;
	DWORD		m_dwCount ;
	DWORD		m_dwState ;
	DWORD		m_dwPayMode ;
	BOOL		m_bGift ;

public:
	enum { IDD = 471 };
	CMyButton	m_BtnCancel2;
	CMyButton	m_BtnEmoney;
	CMyButton	m_BtnGift;
	CMyStatic	m_StaBuyTip;
	CMyStatic	m_StaTip5;
	CMyButton	m_BtnName;
	CMyButton	m_BtnIcon;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnOK;
	CMyStatic	m_StaTip4;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyEdit		m_EdtAmount;
	CMyButton	m_BtnMax;
	CMyButton	m_Btn10;
	CMyButton	m_Btn5;
	CMyButton	m_Btn2;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL Show () ;
	virtual BOOL IsCaptureKey () ;

protected:

	afx_msg void OnBtn2();
	afx_msg void OnBtn5();
	afx_msg void OnBtn10();
	afx_msg void OnBtnMax();
	afx_msg void OnBtnOK();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnGift();
	afx_msg void OnBtnCancel2();
	afx_msg void OnBtnEmoney();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgShopAmountProbe ;
};

#endif
