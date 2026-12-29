#if !defined(AFX_DLGPORTALREQUIRE_H__INCLUDED_)
#define AFX_DLGPORTALREQUIRE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>
#include <vector>

struct PORTAL_REQUIRE_LINE
{
	BYTE			ucMet ;
	std::string		strText ;
};

class CDlgPortalRequire : public CMyDialog
{
public:
	CDlgPortalRequire(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ClearLines		();
	BOOL	GetRequireText	( int nType, const char* pszRequire, int nData, std::string* pStr, BYTE* pMet );
	void	AddLine			( const char* pszText, BYTE ucMet );

public:
	std::vector<PORTAL_REQUIRE_LINE>	m_setLine ;
	int			m_nPage ;
	int			m_nPageMax ;
	int			m_nPageLines ;
	int			m_nFontSize ;
	int			m_nLineSpace ;
	int			m_nLineWidth ;
	enum { IDD = 664 };
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyStatic	m_StaText;
	CMyButton	m_BtnOk;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ShowText		( int nPosX, int nPosY );
	void	ResetPage		();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPortalRequireProbe ;
};

#endif
