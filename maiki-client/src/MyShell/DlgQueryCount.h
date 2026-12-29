#if !defined(AFX_DLGQUERYCOUNT_H__INCLUDED_)
#define AFX_DLGQUERYCOUNT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MySlider.h"
#include "MyButton.h"

class CDlgQueryCount : public CMyDialog
{
public:
	CDlgQueryCount(CWnd* pParent = NULL);

	void	Show ( int x, int y ) ;
	void	Refresh () ;
	void	SetPage ( BYTE btPage ) ;

public:
	BYTE		m_btPage ;
	BYTE		m_btCountType ;

	enum { IDD = 478 };
	CMyStatic	m_StaSpecial5;
	CMyStatic	m_StaKill4;
	CMyStatic	m_StaStarEvolveTitle;
	CMyStatic	m_StaFace4;
	CMyStatic	m_StaSpecial4;
	CMyStatic	m_StaKill3;
	CMyStatic	m_StaAberranceTitle;
	CMyStatic	m_StaFace3;
	CMyStatic	m_StaSpecial3;
	CMyStatic	m_StaKill2;
	CMyStatic	m_StaComposeTitle;
	CMyStatic	m_StaFace2;
	CMyStatic	m_StaSpecial2;
	CMyStatic	m_StaKill1;
	CMyStatic	m_StaEvolveTitle;
	CMyStatic	m_StaFace1;
	CMyStatic	m_StaSpecial1;
	CMyStatic	m_StaHatchTitle;
	CMyStatic	m_StaCatalogTitle;
	CMyStatic	m_StaKillTotal;
	CMyStatic	m_StaKillTitle;
	CMyImage	m_ImgFace4;
	CMyImage	m_ImgFace3;
	CMyImage	m_ImgFace2;
	CMyImage	m_ImgFace1;
	CMyImage	m_ImgHint;
	CMyCheck	m_ChkCountType02;
	CMyCheck	m_ChkCountType01;
	CMySlider	m_SliPage;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnPageUp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearCount () ;
	void	UpdateCount () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	afx_msg void OnChkCountType01();
	afx_msg void OnChkCountType02();
	DECLARE_MESSAGE_MAP()

	friend struct DlgQueryCountProbe ;
};

#endif
