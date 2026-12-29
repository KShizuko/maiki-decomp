#if !defined(AFX_DLGKNIGHTAGEMEMLIST_H__F3726C6E_F297_4719_BA0B_2ED51F7BC93E__INCLUDED_)
#define AFX_DLGKNIGHTAGEMEMLIST_H__F3726C6E_F297_4719_BA0B_2ED51F7BC93E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "myedit.h"
#include "mybutton.h"
#include "mylist.h"
#include "mystatic.h"
#include "DlgFacState.h"
#include <string>

class CDlgKnightageMemList : public CMyDialog
{
public:
	void SetMemList();
	BOOL GetMemberName(int nIndex, char* szName);
	void SetKgButtonStatus();
	void OpenFacState();
	void ResetSelMember();
	DWORD GetSelMemberId();
	void ShowFocusRect();
	void Show(int x, int y);
	CDlgKnightageMemList(CWnd* pParent = NULL);
	DWORD m_idSelMember;
	std::string m_strDataE4;
	int  m_nCurSelMember;
	int m_nMemberIndex;
	std::string m_strSelName;
	CDlgFacState m_DlgFacState;
	enum { IDD = 309 };
	CMyButton	m_BtnExpel;
	CMyButton	m_BtnDemise;
	CMyStatic	m_StaBg;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyStatic	m_StaTeamHead1;
	CMyList	m_MemberList;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDemise();
	afx_msg void OnBtnExpel();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgKnightageMemListProbe ;
	friend class CMyShellDlg ;
};

#endif
