#if !defined(AFX_DLGCOATTRADE_H__INCLUDED_)
#define AFX_DLGCOATTRADE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGrid.h"
#include <vector>
#include <string>

class CItem ;

class CDlgCoatTrade : public CMyDialog
{
public:
	CDlgCoatTrade(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	BuildList () ;
	void	SetNewType ( OBJID idType ) ;
	void	SetPendingItem ( OBJID idItem ) { m_idPending = idItem ; }
	const char*	GetConfirmText () { return m_strConfirm.c_str () ; }
	void	Confirm () ;
	void	SetEditable ( BOOL bEditable ) ;

	std::vector<CItem*>	m_setItem ;
	OBJID		m_idPending ;
	int			m_nPage ;
	std::string	m_strConfirm ;
	BOOL		m_bEditable ;

	enum { IDD = 504 };
	CMyStatic	m_StaPage;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaCost;
	CMyStatic	m_StaOldPrice;
	CMyStatic	m_StaOldName;
	CMyStatic	m_StaInput;
	CMyStatic	m_StaNewPrice;
	CMyStatic	m_StaNewName;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyImage	m_ImgOld;
	CMyImage	m_ImgNew;
	CMyGrid		m_GridCoat;
	CMyButton	m_BtnTrade;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnOK();

protected:
	void	FillGrid () ;
	static bool	GreaterPrice ( CItem* pItem1, CItem* pItem2 ) ;
	void	Clear () ;
	void	SetOldItem ( OBJID idItem ) ;
	int		GetCost () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnTrade();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCoatTradeProbe ;
};

#endif
