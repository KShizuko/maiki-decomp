#if !defined(AFX_DLGEUDPURCHASE_H__INCLUDED_)
#define AFX_DLGEUDPURCHASE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "3DSimpleRole.h"

class CDlgEudPurchase : public CMyDialog
{
public:
	CDlgEudPurchase(CWnd* pParent = NULL);

	void	ChangeState	( BYTE btState ) ;
	void	SetState	( BYTE btState ) ;
	void	SetIconID	( OBJID idIcon ) ;
	void	SetEudemonID ( OBJID idEudemon )	{ m_idEudemon = idEudemon ; }

protected:
	BYTE		m_btState ;
	OBJID		m_idEudemon ;
	int			m_nPetX ;
	int			m_nPetY ;
	C3DSimpleRole	m_SimpleRole ;
	OBJID		m_idIcon ;

public:
	enum { IDD = 468 };
	CMyButton	m_BtnClose2;
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnAutoPost;
	CMyButton	m_BtnManualPost;
	CMyButton	m_BtnBuyInfo;
	CMyButton	m_BtnSaleEud;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnLookInfo;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL Show () ;

protected:

	afx_msg void OnBtnSaleEud();
	afx_msg void OnBtnLookInfo();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnBuyInfo();
	afx_msg void OnBtnManualPost();
	afx_msg void OnBtnAutoPost();
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnClose2();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchaseProbe ;
};

#endif
