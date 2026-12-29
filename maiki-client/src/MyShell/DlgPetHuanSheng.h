#if !defined(AFX_DLGPETHUANSHENG_H__INCLUDED_)
#define AFX_DLGPETHUANSHENG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "3DSimpleRole.h"

class CDlgPetHuanSheng : public CMyDialog
{
public:
	CDlgPetHuanSheng(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	EnableDrop ();
	void	Open ( int nType );
	void	Reset ();
	void	SetPet ( OBJID idItem );

public:
	enum { IDD = 601 };
	C3DSimpleRole	m_SimpleRole;
	int			m_nHeadX;
	int			m_nHeadY;
	BOOL		m_bPet;
	BOOL		m_bCanDrop;
	int			m_nType;
	DWORD		m_idType;
	OBJID		m_idItem;
	CMyStatic	m_StaDesc3;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStarOld;
	CMyStatic	m_StaStarNew;
	CMyStatic	m_StaName;
	CMyStatic	m_StaTimesAdd;
	CMyStatic	m_StaTimesLeft;
	CMyButton	m_BtnHead;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaDesc1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnHead();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPetHuanShengProbe ;
};

#endif
