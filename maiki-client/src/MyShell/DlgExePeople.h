#if !defined(AFX_DLGEXEPEOPLE_H__INCLUDED_)
#define AFX_DLGEXEPEOPLE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

const int EXEPEOPLE_ROWS	= 10 ;

class CDlgExePeople : public CMyDialog
{
public:
	CDlgExePeople(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	FillRows	();
	void	ArrangeRows	();
	void	GetSelName	( char* pszName );

private:
	void	ClearRows		();
	void	SeePlayer		( OBJID idPlayer );
	void	CarryToPlayer	( OBJID idPlayer );

public:
	CMyButton*	m_pBtnSee[EXEPEOPLE_ROWS];
	CMyButton*	m_pBtnCarry[EXEPEOPLE_ROWS];
	CMyImage*	m_pImgFace[EXEPEOPLE_ROWS];
	CMyStatic*	m_pStaName[EXEPEOPLE_ROWS];
	CMyStatic*	m_pStaPotency[EXEPEOPLE_ROWS];
	CMyImage*	m_pImgBg[EXEPEOPLE_ROWS];
	CRect		m_rcBg;
	CRect		m_rcSee;
	CRect		m_rcCarry;
	CRect		m_rcFace;
	CRect		m_rcName;
	CRect		m_rcPotency;
	int			m_nSel;
	int			m_nPage;
	char		m_szName[256];

	enum { IDD = 685 };
	CMyImage	m_ImgBg1;
	CMyImage	m_ImgBg2;
	CMyImage	m_ImgBg3;
	CMyImage	m_ImgBg4;
	CMyImage	m_ImgBg5;
	CMyImage	m_ImgBg6;
	CMyImage	m_ImgBg7;
	CMyImage	m_ImgBg8;
	CMyImage	m_ImgBg9;
	CMyImage	m_ImgBg10;
	CMyButton	m_BtnSee1;
	CMyButton	m_BtnSee2;
	CMyButton	m_BtnSee3;
	CMyButton	m_BtnSee4;
	CMyButton	m_BtnSee5;
	CMyButton	m_BtnSee6;
	CMyButton	m_BtnSee7;
	CMyButton	m_BtnSee8;
	CMyButton	m_BtnSee9;
	CMyButton	m_BtnSee10;
	CMyButton	m_BtnCarry1;
	CMyButton	m_BtnCarry2;
	CMyButton	m_BtnCarry3;
	CMyButton	m_BtnCarry4;
	CMyButton	m_BtnCarry5;
	CMyButton	m_BtnCarry6;
	CMyButton	m_BtnCarry7;
	CMyButton	m_BtnCarry8;
	CMyButton	m_BtnCarry9;
	CMyButton	m_BtnCarry10;
	CMyImage	m_ImgFace1;
	CMyImage	m_ImgFace2;
	CMyImage	m_ImgFace3;
	CMyImage	m_ImgFace4;
	CMyImage	m_ImgFace5;
	CMyImage	m_ImgFace6;
	CMyImage	m_ImgFace7;
	CMyImage	m_ImgFace8;
	CMyImage	m_ImgFace9;
	CMyImage	m_ImgFace10;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaName10;
	CMyStatic	m_StaPotency1;
	CMyStatic	m_StaPotency2;
	CMyStatic	m_StaPotency3;
	CMyStatic	m_StaPotency4;
	CMyStatic	m_StaPotency5;
	CMyStatic	m_StaPotency6;
	CMyStatic	m_StaPotency7;
	CMyStatic	m_StaPotency8;
	CMyStatic	m_StaPotency9;
	CMyStatic	m_StaPotency10;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaTotal;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	DECLARE_MESSAGE_MAP()

	friend struct DlgExePeopleProbe ;
};

#endif
