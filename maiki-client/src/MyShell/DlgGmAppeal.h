#if !defined(AFX_DLGGMAPPEAL_H__INCLUDED_)
#define AFX_DLGGMAPPEAL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"

inline bool GmAppealIsShut ( int nPage, BOOL bNotPopToday, int nDayOfMonth, WORD wDay )
{
	return nPage == 1 && bNotPopToday && wDay == nDayOfMonth ;
}

inline BOOL GmAppealAddError ( DWORD& dwTimes )
{
	dwTimes ++ ;
	return dwTimes >= 2 ;
}

class CDlgGmAppeal : public CMyDialog
{
public:
	CDlgGmAppeal(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	OpenPage ( int nPage ) ;
	BOOL	AddErrorTimes () ;

private:
	void	SaveSetup () ;
	void	LoadSetup () ;
	void	OpenLink ( const char* pszSection ) ;
public:

	enum { IDD = 687 };
	CMyStatic	m_StaNotPop;
	CMyCheck	m_ChkNotPop;
	CMyStatic	m_StaText;
	CMyButton	m_BtnRetakeCode;
	CMyButton	m_BtnReport;
	CMyButton	m_BtnFreeze;
	CMyButton	m_BtnDelRole;
	CMyButton	m_BtnCodeLose;
	CMyButton	m_BtnEquipLose;
	CMyButton	m_BtnClose;

	BOOL		m_bNotPopToday ;
	int			m_nPage ;
	DWORD		m_dwErrorTimes ;
	int			m_nDayOfMonth ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnEquipLose();
	afx_msg void OnBtnCodeLose();
	afx_msg void OnBtnDelRole();
	afx_msg void OnBtnFreeze();
	afx_msg void OnBtnReport();
	afx_msg void OnBtnRetakeCode();
	afx_msg void OnChkNotPop();
	DECLARE_MESSAGE_MAP()
};

#endif
