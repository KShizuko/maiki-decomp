#if !defined(AFX_DLGSETUP_GRAPH_H__953135C0_D886_4785_94CE_302C86F3FBD3__INCLUDED_)
#define AFX_DLGSETUP_GRAPH_H__953135C0_D886_4785_94CE_302C86F3FBD3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyCheck.h"
#include "MyImage.h"

class CDlgSetup_Graph : public CMyDialog
{
public:
	void Show(int x,int y);
	void ResetChecks();
	CDlgSetup_Graph(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SETUP_GRAPH };
	CMyImage	m_ImgGraph;
	CMyCheck	m_ChkSimpleShadow;
	CMyCheck	m_ChkNoShadow;
	CMyCheck	m_ChkWeather;
	CMyCheck	m_ChkShadow;
	CMyCheck	m_ChkRoleName;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnChkRolename();
	afx_msg void OnChkShadow();
	afx_msg void OnChkWeather();
	afx_msg void OnChkSimpleShadow();
	afx_msg void OnChkNoShadow();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSetupGraphProbe ;
};

#endif
