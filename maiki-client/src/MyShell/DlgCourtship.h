#if !defined(AFX_DLGCOURTSHIP_H__INCLUDED_)
#define AFX_DLGCOURTSHIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include <vector>
#include <string>

class CDlgCourtship : public CMyDialog
{
public:
	CDlgCourtship(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetInfo(const char* pszName, int nType, const char* pszWord);

public:
	enum { IDD = 463 };
	CMyButton	m_BtnThanks;
	CMyButton	m_BtnKissBack;
	CMyButton	m_BtnContact;
	CMyStatic	m_StaText;
public:
	std::vector<std::string>	m_setText;
private:
	char		m_szName[40];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnContact();
	afx_msg void OnBtnThanks();
	afx_msg void OnBtnKissBack();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCourtshipProbe ;
	friend class CMyShellDlg ;
};

#endif
