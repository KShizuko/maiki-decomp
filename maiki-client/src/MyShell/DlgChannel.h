#if !defined(AFX_DLGCHANNEL_H__INCLUDED_)
#define AFX_DLGCHANNEL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyCheck.h"

class CDlgChannel : public CMyDialog
{
public:
	CDlgChannel(CWnd* pParent = NULL);
	virtual BOOL Show();

	enum { IDD = 405 };
	CMyCheck	m_ChkSetup;
	CMyCheck	m_ChkAll;
	CMyCheck	m_ChkSystem;
	CMyCheck	m_ChkAboutMe;
	CMyCheck	m_ChkAuction;
	CMyCheck	m_ChkSyndicate;
	CMyCheck	m_ChkFriend;
	CMyCheck	m_ChkTeam;
	CMyCheck	m_ChkPrivate;
	CMyCheck	m_ChkTalk;
private:
	void		SetChannel(BYTE btOn, int nCheck);

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnChkSetup();
	afx_msg void OnChkTalk();
	afx_msg void OnChkPrivate();
	afx_msg void OnChkTeam();
	afx_msg void OnChkFriend();
	afx_msg void OnChkSyndicate();
	afx_msg void OnChkAuction();
	afx_msg void OnChkAboutMe();
	afx_msg void OnChkSystem();
	afx_msg void OnChkAll();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend class CMyShellDlg ;
};

#endif
