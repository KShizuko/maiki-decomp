#if !defined(AFX_DLGTEAMINVITE_H__INCLUDED_)
#define AFX_DLGTEAMINVITE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyGrid.h"

class CDlgTeamInvite : public CMyDialog
{
public:
	virtual BOOL Show();
	void SetInviteInfo();
	CDlgTeamInvite(CWnd* pParent = NULL);

	enum { IDD = 392 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTeamXp;
	CMyStatic	m_StaProfession;
	CMyStatic	m_StaInviter;
	CMyStatic	m_StaInviteText;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaTime;
	CMyGrid	m_GridXp;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnRefuse;
	CMyButton	m_BtnAgree;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnAgree();
	afx_msg void OnBtnRefuse();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeamInviteProbe ;
};

#endif
