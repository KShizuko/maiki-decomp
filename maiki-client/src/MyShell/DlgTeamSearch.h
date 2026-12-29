#if !defined(AFX_DLGTEAMSEARCH_H__INCLUDED_)
#define AFX_DLGTEAMSEARCH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

const int TEAMSEARCH_PAGE_AMOUNT	= 10 ;

class CDlgTeamSearch : public CMyDialog
{
public:
	virtual BOOL Show();
	void UpdateList();
	CDlgTeamSearch(CWnd* pParent = NULL);

	CMyButton*	m_pBtnDetail[TEAMSEARCH_PAGE_AMOUNT] ;
	CMyButton*	m_pBtnInvite[TEAMSEARCH_PAGE_AMOUNT] ;
	CMyStatic*	m_pStaName[TEAMSEARCH_PAGE_AMOUNT] ;
	CMyStatic*	m_pStaLev[TEAMSEARCH_PAGE_AMOUNT] ;
	CMyImage*	m_pImgExp[TEAMSEARCH_PAGE_AMOUNT] ;
	DWORD		m_nCurPage ;
	int			m_nPageAmount ;

	enum { IDD = 649 };
	CMyStatic	m_StaPage;
	CMyButton	m_BtnTurnL;
	CMyButton	m_BtnTurnR;
	CMyStatic	m_StaNameTitle;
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
	CMyStatic	m_StaLevTitle;
	CMyStatic	m_StaLev1;
	CMyStatic	m_StaLev2;
	CMyStatic	m_StaLev3;
	CMyStatic	m_StaLev4;
	CMyStatic	m_StaLev5;
	CMyStatic	m_StaLev6;
	CMyStatic	m_StaLev7;
	CMyStatic	m_StaLev8;
	CMyStatic	m_StaLev9;
	CMyStatic	m_StaLev10;
	CMyImage	m_ImgExp1;
	CMyImage	m_ImgExp2;
	CMyImage	m_ImgExp3;
	CMyImage	m_ImgExp4;
	CMyImage	m_ImgExp5;
	CMyImage	m_ImgExp6;
	CMyImage	m_ImgExp7;
	CMyImage	m_ImgExp8;
	CMyImage	m_ImgExp9;
	CMyImage	m_ImgExp10;
	CMyButton	m_BtnInvite1;
	CMyButton	m_BtnInvite2;
	CMyButton	m_BtnInvite3;
	CMyButton	m_BtnInvite4;
	CMyButton	m_BtnInvite5;
	CMyButton	m_BtnInvite6;
	CMyButton	m_BtnInvite7;
	CMyButton	m_BtnInvite8;
	CMyButton	m_BtnInvite9;
	CMyButton	m_BtnInvite10;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail5;
	CMyButton	m_BtnDetail6;
	CMyButton	m_BtnDetail7;
	CMyButton	m_BtnDetail8;
	CMyButton	m_BtnDetail9;
	CMyButton	m_BtnDetail10;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCloseX;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void HideList();
	void OnBtnInvite(int nIndex);
	void OnBtnDetail(int nIndex);

	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnTurnL();
	afx_msg void OnBtnTurnR();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeamSearchProbe ;
};

#endif
