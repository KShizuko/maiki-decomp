#if !defined(AFX_DLGKNIGHTAGE_H__F393BD90_38F7_433B_8F97_112591833FCB__INCLUDED_)
#define AFX_DLGKNIGHTAGE_H__F393BD90_38F7_433B_8F97_112591833FCB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "mybutton.h"
#include "myCheck.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "DlgKnightagebase.h"
#include "DlgKnightageMemList.h"

class CDlgKnightage : public CMyDialog
{
public:
	void HideCurDlg(BOOL flag);
	void ShowChildDlg();
	void FlashKnightage();
	void ShowSynPage();
	void OpenSynPage();
	int  GetCurDlg()	{ return m_iCurDlg ; }
	BYTE GetPageMode()	{ return (BYTE)m_nPageMode ; }
	int  m_nPageMode;
	DWORD m_dwDataE4;
	int m_iCurDlg;
	CDlgKnightageBase		m_DlgKnightageBase;
	CDlgKnightageMemList	m_DlgKnightageMemList;
	virtual BOOL Show();
	CDlgKnightage(CWnd* pParent = NULL);
	enum { IDD = 307 };
	CMyButton	m_BtnUpPower;
	CMyButton	m_BtnRecon;
	CMyButton	m_BtnRecruit;
	CMyCheck	m_ChkFamily;
	CMyButton	m_BtnDisband;
	CMyStatic	m_Sta1706;
	CMyStatic	m_Sta1705;
	CMyStatic	m_Sta1704;
	CMyStatic	m_Sta1703;
	CMyStatic	m_Sta1702;
	CMyStatic	m_Sta1701;
	CMyStatic	m_Sta1700;
	CMyStatic	m_Sta1699;
	CMyStatic	m_Sta1698;
	CMyStatic	m_Sta1697;
	CMyStatic	m_Sta1696;
	CMyStatic	m_Sta1695;
	CMyImage	m_ImgSynIcon;
	CMyImage	m_ImgFamilyIcon;
	CMyButton	m_BtnQuitFamily;
	CMyButton	m_BtnQuitSyn;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyCheck	m_ChkMember;
	CMyCheck	m_ChkEnemy;
	CMyCheck	m_ChkBillBoard;
	CMyCheck	m_ChkBase;
	CMyButton	m_CloseBtn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnChkBase();
	afx_msg void OnChkBillboard();
	afx_msg void OnChkEnemy();
	afx_msg void OnChkMember();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnQuitSyn();
	afx_msg void OnBtnQuitFamily();
	afx_msg void OnBtnDisband();
	afx_msg void OnChkFamily();
	afx_msg void OnBtnRecruit();
	afx_msg void OnBtnRecon();
	afx_msg void OnBtnUpPower();
	DECLARE_MESSAGE_MAP()

	friend struct DlgKnightageProbe ;
	friend class CMyShellDlg ;
};

#endif
