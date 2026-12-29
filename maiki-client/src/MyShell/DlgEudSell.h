#if !defined(AFX_DLGEUDSELL_H__INCLUDED_)
#define AFX_DLGEUDSELL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "3DSimpleRole.h"

class CDlgEudSell : public CMyDialog
{
public:
	CDlgEudSell(CWnd* pParent = NULL);

	void	Reset		() ;
	void	SetMode		( BYTE btMode ) ;
	void	InsertEudemon ( OBJID idItem ) ;
	void	SetIconID	( OBJID idIcon )	{ m_idIcon = idIcon ; }

protected:
	OBJID		m_idIcon ;
	OBJID		m_idEudemon ;
	int			m_nPetX ;
	int			m_nPetY ;
	C3DSimpleRole	m_SimpleRole ;
	BYTE		m_btTurn ;
	int			m_nAngle ;
	BYTE		m_bQueried ;
	BYTE		m_btMode ;

public:
	enum { IDD = 467 };
	CMyStatic	m_StaMoney4;
	CMyStatic	m_StaMoney3;
	CMyStatic	m_StaMoney2;
	CMyStatic	m_StaMoney1;
	CMyImage	m_ImgMoney3;
	CMyImage	m_ImgMoney2;
	CMyImage	m_ImgMoney1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaPortrait;
	CMyImage	m_ImgCrown;
	CMyButton	m_BtnTurnR;
	CMyButton	m_BtnOK;
	CMyButton	m_BtnTurnL;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnCancel();
public:
	virtual BOOL Show () ;

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOK();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudSellProbe ;
};

#endif
