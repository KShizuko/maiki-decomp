#if !defined(AFX_DLGTRUSTEESHIP_H__INCLUDED_)
#define AFX_DLGTRUSTEESHIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "3DSimpleRole.h"

class CDlgTrusteeship : public CMyDialog
{
public:
	CDlgTrusteeship(CWnd* pParent = NULL);

	void	Open		( OBJID idNpc, int nType ) ;
	void	Refresh		() ;
	void	PutIn		( OBJID idItem ) ;
	void	Reset		() ;

	OBJID	GetSelItem	()	{ return m_idSelItem ; }
	DWORD	GetSelLimit	()	{ return m_dwSelLimit ; }

protected:
	void	ShowTime	() ;
	void	ShowPets	() ;
	void	OnImgEud	( int nIndex ) ;
	void	OnBtnView	( int nIndex ) ;

public:
	enum { IDD = 483 };
	CMyImage	m_ImgEud4;
	CMyImage	m_ImgEud3;
	CMyImage	m_ImgEud2;
	CMyImage	m_ImgEud1;
	CMyButton	m_BtnModel4;
	CMyButton	m_BtnModel3;
	CMyButton	m_BtnModel2;
	CMyButton	m_BtnModel1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaScore4;
	CMyStatic	m_StaScore3;
	CMyStatic	m_StaScore2;
	CMyStatic	m_StaScore1;
	CMyStatic	m_StaTip4;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaTime4;
	CMyStatic	m_StaTime3;
	CMyStatic	m_StaTime2;
	CMyStatic	m_StaTime1;
	CMyStatic	m_StaData2830;
	CMyStatic	m_StaData2980;
	CMyStatic	m_StaData2AD0;
	CMyStatic	m_StaData2C20;
	CMyButton	m_BtnView4;
	CMyButton	m_BtnView3;
	CMyButton	m_BtnView2;
	CMyButton	m_BtnView1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

protected:
	CMyStatic*	m_pStaName[4] ;
	CMyImage*	m_pImgEud[4] ;
	CMyStatic*	m_pStaScore[4] ;
	CMyStatic*	m_pStaTime[4] ;
	CMyButton*	m_pBtnView[4] ;
	CMyStatic*	m_pStaTip[4] ;
	CMyButton*	m_pBtnModel[4] ;
	OBJID		m_idItem[4] ;
	OBJID		m_idType[4] ;
	C3DSimpleRole	m_SimpleRole[4] ;
	BOOL		m_bTimed[4] ;
	OBJID		m_idSelItem ;
	DWORD		m_dwLimit[4] ;
	DWORD		m_dwSelLimit ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL Show () ;

protected:

	afx_msg void OnBtnView1();
	afx_msg void OnBtnView2();
	afx_msg void OnBtnView3();
	afx_msg void OnBtnView4();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnImgEud1();
	afx_msg void OnImgEud2();
	afx_msg void OnImgEud3();
	afx_msg void OnImgEud4();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTrusteeshipProbe ;
};

#endif
