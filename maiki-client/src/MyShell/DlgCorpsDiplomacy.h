#if !defined(AFX_DLGCORPSDIPLOMACY_H__INCLUDED_)
#define AFX_DLGCORPSDIPLOMACY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include <string>

class CDlgCorpsDiplomacy : public CMyDialog
{
public:
	CDlgCorpsDiplomacy(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode ( int nMode ) ;
	void	ShowSynInfo () ;

	enum { IDD = 608 };
	CMyImage	m_ImgMagnifier;
	CMyButton	m_BtnUnbund;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaPopuTx;
	CMyStatic	m_StaPopTi;
	CMyStatic	m_StaPopAnt;
	CMyStatic	m_StaPopAlly;
	CMyStatic	m_StaNameTx;
	CMyStatic	m_StaNameTi;
	CMyStatic	m_StaNameAnt;
	CMyStatic	m_StaNameAlly;
	CMyStatic	m_StaLevTx;
	CMyStatic	m_StaLevTi;
	CMyStatic	m_StaLeaderTx;
	CMyStatic	m_StaLeaderTi;
	CMyStatic	m_StaAntTitle;
	CMyStatic	m_StaAllyTitle;
	CMyList		m_LstAnt;
	CMyList		m_LstAlly;
	CMyButton	m_BtnReconnoitre;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHostility;
	CMyButton	m_BtnBasedBund;

	std::string	m_strSynName ;
	int			m_nIndex ;
	int			m_nList ;
	int			m_nMode ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearPage () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBasedBund();
	afx_msg void OnBtnHostility();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnReconnoitre();
	afx_msg void OnBtnUnbund();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsDiplomacyProbe ;
};

#endif
