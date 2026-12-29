#if !defined(AFX_DLGTELEPORTLIST_H__INCLUDED_)
#define AFX_DLGTELEPORTLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>
#include <vector>

class CDlgTeleportList : public CMyDialog
{
public:
	CDlgTeleportList(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	Open			( DWORD dwKind );
	void	Refresh			();

public:
	enum { ROW_AMOUNT = 5 };
	std::vector<std::string>	m_setData0E0 ;
	DWORD		m_dwData0F0 ;
	int			m_nPage ;
	int			m_nPageMax ;
	BOOL		m_bMore ;
	DWORD		m_dwKind ;
	CMyStatic*	m_pStaName[ROW_AMOUNT] ;
	enum { IDD = 646 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnPageUp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeleportListProbe ;
};

#endif
