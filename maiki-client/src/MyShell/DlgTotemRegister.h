#if !defined(AFX_DLGTOTEMREGISTER_H__INCLUDED_)
#define AFX_DLGTOTEMREGISTER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "3DSimpleRole.h"

class CDlgTotemRegister : public CMyDialog
{
public:
	CDlgTotemRegister(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Open () ;
	void	Reset () ;
	void	SetMode ( BYTE ucMode ) ;
	void	PutForward ( OBJID idItem ) ;
	void	SetIconID ( OBJID idIcon ) ;

public:
	OBJID		m_idIcon ;
	OBJID		m_idItem ;
	BYTE		m_ucMode ;
	int			m_nRoleX ;
	int			m_nRoleY ;
	C3DSimpleRole	m_SimpleRole ;

	enum { IDD = 486 };
	CMyButton	m_BtnSecret;
	CMyStatic	m_StaErase;
	CMyStatic	m_StaPetName;
	CMyStatic	m_StaRefused;
	CMyStatic	m_StaRegistered;
	CMyStatic	m_StaTotemType;
	CMyStatic	m_StaStar;
	CMyStatic	m_StaChoose;
	CMyButton	m_BtnCancel2;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyImage	m_ImgPet;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnSecret();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTotemRegisterProbe ;
};

#endif
