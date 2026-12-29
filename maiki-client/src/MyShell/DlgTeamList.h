#if !defined(AFX_DLGTEAMLIST_H__INCLUDED_)
#define AFX_DLGTEAMLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgTeamList : public CMyDialog
{
public:
	CDlgTeamList(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	ClearRows		();
	void	Join			( int nRow );
	void	Detail			( int nRow );

	enum { ROW_AMOUNT = 5 };

public:
	DWORD		m_dwPage;
	DWORD		m_dwPageAmount;
	CMyButton*	m_pBtnDetail[ROW_AMOUNT];
	CMyButton*	m_pBtnJoin[ROW_AMOUNT];
	CMyStatic*	m_pStaActive[ROW_AMOUNT];
	CMyStatic*	m_pStaMember[ROW_AMOUNT];
	CMyStatic*	m_pStaLeader[ROW_AMOUNT];
	CMyImage*	m_pImgExp[ROW_AMOUNT];
	CMyStatic*	m_pStaLeaderLabel[ROW_AMOUNT];
	CMyStatic*	m_pStaMemberLabel[ROW_AMOUNT];
	CMyStatic*	m_pStaActiveLabel[ROW_AMOUNT];
	enum { IDD = 650 };
	CMyStatic	m_StaPage;
	CMyStatic	m_StaLeaderLabel1;
	CMyStatic	m_StaLeaderLabel2;
	CMyStatic	m_StaLeaderLabel3;
	CMyStatic	m_StaLeaderLabel4;
	CMyStatic	m_StaLeaderLabel5;
	CMyStatic	m_StaLeader1;
	CMyStatic	m_StaLeader2;
	CMyStatic	m_StaLeader3;
	CMyStatic	m_StaLeader4;
	CMyStatic	m_StaLeader5;
	CMyStatic	m_StaMemberLabel1;
	CMyStatic	m_StaMemberLabel2;
	CMyStatic	m_StaMemberLabel3;
	CMyStatic	m_StaMemberLabel4;
	CMyStatic	m_StaMemberLabel5;
	CMyStatic	m_StaMember1;
	CMyStatic	m_StaMember2;
	CMyStatic	m_StaMember3;
	CMyStatic	m_StaMember4;
	CMyStatic	m_StaMember5;
	CMyStatic	m_StaActiveLabel1;
	CMyStatic	m_StaActiveLabel2;
	CMyStatic	m_StaActiveLabel3;
	CMyStatic	m_StaActiveLabel4;
	CMyStatic	m_StaActiveLabel5;
	CMyStatic	m_StaActive1;
	CMyStatic	m_StaActive2;
	CMyStatic	m_StaActive3;
	CMyStatic	m_StaActive4;
	CMyStatic	m_StaActive5;
	CMyImage	m_ImgExp5;
	CMyImage	m_ImgExp4;
	CMyImage	m_ImgExp3;
	CMyImage	m_ImgExp2;
	CMyImage	m_ImgExp1;
	CMyButton	m_BtnDetail5;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnJoin5;
	CMyButton	m_BtnJoin4;
	CMyButton	m_BtnJoin3;
	CMyButton	m_BtnJoin2;
	CMyButton	m_BtnJoin1;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCloseX;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeamListProbe ;
};

#endif
