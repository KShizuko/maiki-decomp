#if !defined(AFX_DLGGROUPINFO_H__INCLUDED_)
#define AFX_DLGGROUPINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MenuGroup.h"
#include "MenuGroupInfo.h"
#include <string>

class CDlgGroupInfo : public CMyDialog
{
public:
	CDlgGroupInfo(CWnd* pParent = NULL);
	virtual BOOL Show ();
	void UpdateInfo ();
	void ResetChecks ();
	void ResetInfo ();
	void SetViewMode ( int nMode );
	void UpdateSearchInfo ();
	void SetViewTime ( DWORD dwTime );
private:
	void ShowMemberTip ();
	OBJID		m_idMember[5];
	BYTE		m_btMenuIndex;
	DWORD		m_dwCreateTime;
	OBJID		m_idSearchLeader;
public:
	CMenuGroup		m_MenuGroup;
	CMenuGroupInfo	m_MenuGroupInfo;
private:
	DWORD		m_dwData1C14[8];
	int			m_nMenuWidth;
	int			m_nMenuHeight;
public:
	std::string	m_strTalkName;
private:
	CMyStatic*	m_pStaMember[5];
	int			m_nViewMode;
	DWORD		m_dwViewTime;
public:
	enum { IDD = 390 };
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnJoin;
	CMyButton	m_BtnLeader;
	CMyStatic	m_Sta2024;
	CMyStatic	m_Sta1395;
	CMyStatic	m_Sta1965;
	CMyStatic	m_Sta1392;
	CMyStatic	m_Sta1390;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta1393;
	CMyStatic	m_Sta1708;
	CMyStatic	m_Sta1389;
	CMyStatic	m_Sta1716;
	CMyStatic	m_Sta1715;
	CMyStatic	m_Sta1714;
	CMyStatic	m_Sta1713;
	CMyStatic	m_Sta1964;
	CMyStatic	m_Sta1399;
	CMyStatic	m_Sta1397;
	CMyStatic	m_Sta1398;
	CMyStatic	m_Sta1396;
	CMyStatic	m_Sta1711;
	CMyStatic	m_Sta1712;
	CMyStatic	m_Sta1391;
	CMyStatic	m_Sta1709;
	CMyStatic	m_Sta1710;
	CMyStatic	m_Sta1394;
	CMyImage	m_ImgFace;
	CMyImage	m_ImgNobility;
	CMyButton	m_BtnXp;
	CMyCheck	m_ChkForbid;
	CMyCheck	m_ChkAutoInvite;
	CMyButton	m_BtnMember4;
	CMyButton	m_BtnMember3;
	CMyButton	m_BtnMember2;
	CMyButton	m_BtnMember1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnAllot;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ShowMemberMenu ( int nIndex, CWnd* pBtn );

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnMember1();
	afx_msg void OnBtnMember2();
	afx_msg void OnBtnMember3();
	afx_msg void OnBtnMember4();
	afx_msg void OnChkAutoInvite();
	afx_msg void OnChkForbid();
	afx_msg void OnBtnAllot();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnLeader();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnJoin();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgGroupInfoProbe ;
	friend class CMyShellDlg ;
};

#endif
