#if !defined(AFX_DLGINSHELP_H__AA7EFB31_A361_4DA3_B32F_98B8A6F64099__INCLUDED_)
#define AFX_DLGINSHELP_H__AA7EFB31_A361_4DA3_B32F_98B8A6F64099__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgInsHelp : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgInsHelp(CWnd* pParent = NULL);
private:
	BOOL				m_bFlash ;
	BOOL				m_bTipShow ;
	int					m_nCurTipIndex ;
	int					m_nActivedHelpAmount;
public:
	enum { IDD = IDD_DIALOG_INSHELP };
	CMyButton	m_InsHelpBtnHelp;
	CMyStatic	m_StaTitle;
	CMyButton	m_InsHelpBtnTip;
	CMyButton	m_InsHelpBtnPageUp;
	CMyButton	m_InsHelpBtnPageDown;
	CMyButton	m_InsHelpBtnMore;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	int GetCurPageHelpAmount();
	int m_nCurTipLine;
	int m_nCurTipsIndex;
	virtual BOOL OnInitDialog();
	afx_msg void OnInshelpBtnCloses();
	afx_msg void OnInshelpBtnMore();
	afx_msg void OnInshelpBtnTip();
	afx_msg void OnInshelpBtnPageup();
	afx_msg void OnInshelpBtnPagedown();
	afx_msg void OnInshelpBtnHelp();
	DECLARE_MESSAGE_MAP()
protected:
	void ResetAcitvedHelp();

	friend struct DlgInsHelpProbe ;
};

#endif
