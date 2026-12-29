#if !defined(AFX_DLGFRIENDSHARE_H__INCLUDED_)
#define AFX_DLGFRIENDSHARE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgFriendShare : public CMyDialog
{
public:
	CDlgFriendShare(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	UpdateList		();

public:
	enum { ROW_AMOUNT = 15 };
	CMyStatic*	m_pStaRank[ROW_AMOUNT] ;
	CMyStatic*	m_pStaName[ROW_AMOUNT] ;
	CMyStatic*	m_pStaExp[ROW_AMOUNT] ;
	CMyButton*	m_pBtnChat[ROW_AMOUNT] ;
	int			m_nPage ;
	int			m_nPageMax ;
	int			m_nSelect ;
	int			m_nIconSize ;
	enum { IDD = 644 };
	CMyImage	m_ImgTitle;
	CMyStatic	m_StaRank15;
	CMyStatic	m_StaRank14;
	CMyStatic	m_StaRank13;
	CMyStatic	m_StaRank12;
	CMyStatic	m_StaRank11;
	CMyStatic	m_StaName15;
	CMyStatic	m_StaName14;
	CMyStatic	m_StaName13;
	CMyStatic	m_StaName12;
	CMyStatic	m_StaName11;
	CMyStatic	m_StaExp15;
	CMyStatic	m_StaExp14;
	CMyStatic	m_StaExp13;
	CMyStatic	m_StaExp12;
	CMyStatic	m_StaExp11;
	CMyButton	m_BtnChat15;
	CMyButton	m_BtnChat14;
	CMyButton	m_BtnChat13;
	CMyButton	m_BtnChat12;
	CMyButton	m_BtnChat11;
	CMyButton	m_BtnChat1;
	CMyButton	m_BtnChat2;
	CMyButton	m_BtnChat3;
	CMyButton	m_BtnChat4;
	CMyButton	m_BtnChat5;
	CMyButton	m_BtnChat6;
	CMyButton	m_BtnChat7;
	CMyButton	m_BtnChat8;
	CMyButton	m_BtnChat9;
	CMyButton	m_BtnChat10;
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnPageUp;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaRankTitle;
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
	CMyStatic	m_StaNameTitle;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName10;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaExp9;
	CMyStatic	m_StaExp8;
	CMyStatic	m_StaExp7;
	CMyStatic	m_StaExp6;
	CMyStatic	m_StaExp5;
	CMyStatic	m_StaExp4;
	CMyStatic	m_StaExp3;
	CMyStatic	m_StaExp2;
	CMyStatic	m_StaExp10;
	CMyStatic	m_StaExp1;
	CMyStatic	m_StaExpTitle;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnClaim;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCloseX;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResetList		();
	void	ShowIcon		( int nPosX, int nPosY );
	void	Refresh			();
	void	ShowSelect		();
	void	ResetChatFrame	();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnClaim();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFriendShareProbe ;
};

#endif
