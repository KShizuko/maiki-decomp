#if !defined(AFX_DLGTELEPORT_H__INCLUDED_)
#define AFX_DLGTELEPORT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"

class CDlgTeleport : public CMyDialog
{
public:
	CDlgTeleport(CWnd* pParent = NULL);

	virtual BOOL Show();

	BOOL	IsPicking		();
	void	ResetMode		();
	void	SetMode			( int nMode );

public:
	DWORD		m_dwData0E0 ;
	int			m_nMode ;
	enum { IDD = 645 };
	CMyButton	m_BtnClose;
	CMyStatic	m_StaInfo3;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaInfo2;
	CMyStatic	m_StaInfo;
	CMyCheck	m_ChkMentor;
	CMyCheck	m_ChkLegion;
	CMyCheck	m_ChkFriend;
	CMyCheck	m_ChkFamily;
	CMyCheck	m_ChkEnemy;
	CMyCheck	m_ChkBusiness;
	CMyButton	m_BtnCloseX;
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnStay;
	CMyButton	m_BtnHelp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	SelectList		( CMyCheck* pCheck, int nList );
	void	UncheckOthers	( int nList );

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnReturn();
	afx_msg void OnChkBusiness();
	afx_msg void OnBtnCloseX();
	afx_msg void OnChkEnemy();
	afx_msg void OnChkFamily();
	afx_msg void OnChkFriend();
	afx_msg void OnBtnStay();
	afx_msg void OnChkLegion();
	afx_msg void OnChkMentor();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeleportProbe ;
};

#endif
