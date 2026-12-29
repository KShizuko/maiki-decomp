#if !defined(AFX_DLGQUERY_H__F2781CE1_7667_4C8A_A2A8_55B1A147C7B5__INCLUDED_)
#define AFX_DLGQUERY_H__F2781CE1_7667_4C8A_A2A8_55B1A147C7B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyCheck.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "DlgEquip.h"
#include "DlgQuery_Role.h"
#include "DlgSkill.h"
#include "DlgQueryCount.h"

class CDlgQuery : public CMyDialog
{
public:
	void PopupCurChk ( );
	void ShowChildDlg ( );
	void HideCurDlg ( BYTE btCurDlgID );
	void ShowCurDlg ( BYTE btCurDlgID );
	virtual BOOL Show();
	virtual void BeforeClose();
	virtual void AfterOpen();
	CDlgQuery(CWnd* pParent = NULL);
public:
	void SetAddPoint();
	BOOL				m_bMouseMove ;
	BOOL				m_bLoad ;
	BYTE				m_btCurChildDlgID ;
	CDlgEquip			m_DlgEquip;
	CDlgQuery_Role		m_DlgRole;
	CDlgSkill			m_DlgSkill;
	CDlgQueryCount		m_DlgCount ;
	BYTE				m_btLastDlgID ;
	enum { IDD = IDD_DIALOG_QUERY };
	CMyButton	m_BtnHelp;
	CMyCheck	m_ChkSkill;
	CMyCheck	m_ChkRole;
	CMyCheck	m_ChkEquip;
	CMyCheck	m_ChkTSkill;
	CMyStatic	m_StaTitle;
	CMyButton	m_QueryCloseBtn ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:

	virtual BOOL OnInitDialog();
	afx_msg void OnQueryClose();
	afx_msg void OnChkEquip();
	afx_msg void OnChkRole();
	afx_msg void OnChkSkill();
	afx_msg void OnChkTskill();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
