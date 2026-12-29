#if !defined(AFX_DLGEUDEMONRANK_H__INCLUDED_)
#define AFX_DLGEUDEMONRANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>

class CDlgEudemonRank : public CMyDialog
{
public:
	CDlgEudemonRank(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			() ;
	void	SetRankInfo		( int nRank, int nType, const char* pszName, const char* pszAttr ) ;
	void	SetPageAmount	( int nAmount )	{ m_nPageAmount = nAmount ; }
protected:
	void	ClearCells		() ;
	void	Reset			() ;

public:
	enum { IDD = 484 };
	CMyButton	m_BtnSecret;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStar9;
	CMyStatic	m_StaStar8;
	CMyStatic	m_StaStar7;
	CMyStatic	m_StaStar6;
	CMyStatic	m_StaStar5;
	CMyStatic	m_StaStar4;
	CMyStatic	m_StaStar3;
	CMyStatic	m_StaStar2;
	CMyStatic	m_StaStar10;
	CMyStatic	m_StaStar1;
	CMyStatic	m_StaStarHead;
	CMyStatic	m_StaRank9;
	CMyStatic	m_StaRank8;
	CMyStatic	m_StaRank7;
	CMyStatic	m_StaRank6;
	CMyStatic	m_StaRank5;
	CMyStatic	m_StaRank4;
	CMyStatic	m_StaRank3;
	CMyStatic	m_StaRank2;
	CMyStatic	m_StaRank10;
	CMyStatic	m_StaRank1;
	CMyStatic	m_StaRankHead;
	CMyStatic	m_StaOwner9;
	CMyStatic	m_StaOwner8;
	CMyStatic	m_StaOwner7;
	CMyStatic	m_StaOwner6;
	CMyStatic	m_StaOwner5;
	CMyStatic	m_StaOwner4;
	CMyStatic	m_StaOwner3;
	CMyStatic	m_StaOwner2;
	CMyStatic	m_StaOwner10;
	CMyStatic	m_StaOwner1;
	CMyStatic	m_StaOwnerHead;
	CMyStatic	m_StaStar0;
	CMyStatic	m_StaRank0;
	CMyStatic	m_StaOwner0;
	CMyStatic	m_StaEudemon0;
	CMyStatic	m_StaAttr0;
	CMyStatic	m_StaEudemon9;
	CMyStatic	m_StaEudemon8;
	CMyStatic	m_StaEudemon7;
	CMyStatic	m_StaEudemon6;
	CMyStatic	m_StaEudemon5;
	CMyStatic	m_StaEudemon4;
	CMyStatic	m_StaEudemon3;
	CMyStatic	m_StaEudemon2;
	CMyStatic	m_StaEudemon10;
	CMyStatic	m_StaEudemon1;
	CMyStatic	m_StaEudemonHead;
	CMyStatic	m_StaAttr9;
	CMyStatic	m_StaAttr8;
	CMyStatic	m_StaAttr7;
	CMyStatic	m_StaAttr6;
	CMyStatic	m_StaAttr5;
	CMyStatic	m_StaAttr4;
	CMyStatic	m_StaAttr2;
	CMyStatic	m_StaAttr3;
	CMyStatic	m_StaAttr10;
	CMyStatic	m_StaAttr1;
	CMyStatic	m_StaAttrHead;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;

	DWORD		m_dwRefreshInterval ;
	OBJID		m_idEudemon ;
	int			m_nPageAmount ;
	int			m_nRank ;
	int			m_nType ;
	char		m_szName[128] ;
	std::string	m_strAttr ;
	DWORD		m_dwRefreshTime ;
	int			m_nPage ;
	CMyStatic*	m_pStaCell[5][11] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnSecret();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudemonRankProbe ;
};

#endif
