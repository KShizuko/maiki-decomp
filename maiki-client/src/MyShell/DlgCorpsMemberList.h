#if !defined(AFX_DLGCORPSMEMBERLIST_H__INCLUDED_)
#define AFX_DLGCORPSMEMBERLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include "DlgFacState.h"
#include <string>

class CDlgCorpsMemberList : public CMyDialog
{
public:
	CDlgCorpsMemberList(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ShowMemberList ( int nType ) ;
	BOOL	GetMemberName ( int nIndex, char* pszName ) ;
	void	ShowMemberState () ;

	std::string	GetSelName ()	{ return m_strSelName ; }
	int			GetMode ()		{ return m_nMode ; }
	OBJID		GetMemberId ()	{ return m_idMember ; }
	void		SetTargetName ( std::string strName )	{ m_strTargetName = strName ; }

public:
	enum { IDD = 612 };
	CDlgFacState	m_DlgFacState;
	CMyButton	m_BtnReturn;
	CMyImage	m_ImgMark8;
	CMyImage	m_ImgMark7;
	CMyImage	m_ImgMark6;
	CMyImage	m_ImgMark5;
	CMyImage	m_ImgMark4;
	CMyImage	m_ImgMark3;
	CMyImage	m_ImgMark2;
	CMyImage	m_ImgMark1;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaRankName;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLev;
	CMyList		m_LstMember;
	CMyButton	m_BtnExpel;
	CMyButton	m_BtnUnpost;
	CMyButton	m_BtnDemise;
	CMyButton	m_BtnTenure;
	CMyButton	m_BtnAppoint;

	int			m_nType ;
	std::string	m_strTargetName ;
	OBJID		m_idTarget ;
	OBJID		m_idMember ;
	int			m_nMode ;
	int			m_nUnpostMode ;
	int			m_nFirst ;
	int			m_nSel ;
	WORD		m_wRank ;
	std::string	m_strSelName ;
	CMyImage*	m_pImgMark[8] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResetList ();
	void	UpdateButtons ();
	void	EnableRankButtons ();
	void	SetUnpostButton ();
	void	ShowFlash ();
	void	DisableButtons ();
	void	ShowTip ();
	void	MarkMembers ();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAppoint();
	afx_msg void OnBtnTenure();
	afx_msg void OnBtnDemise();
	afx_msg void OnBtnUnpost();
	afx_msg void OnBtnExpel();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnClose();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnReturn();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsMemberListProbe ;
};

#endif
