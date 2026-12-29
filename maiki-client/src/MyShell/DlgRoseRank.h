#if !defined(AFX_DLGROSERANK_H__INCLUDED_)
#define AFX_DLGROSERANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyList.h"

class CDlgRoseRank : public CMyDialog
{
public:
	CDlgRoseRank(CWnd* pParent = NULL);

	virtual BOOL Show();

	void SetMode(int nMode);

public:
	enum { IDD = 614 };
	CMyStatic	m_StaNotInRank;
	CMyStatic	m_StaRoseAmount;
	CMyButton	m_BtnRedRank;
	CMyStatic	m_StaWhiteAllNum;
	CMyStatic	m_StaWhiteGiven;
	CMyStatic	m_StaWhiteAll;
	CMyStatic	m_StaWhiteTodayNum;
	CMyStatic	m_StaWhiteToday;
	CMyStatic	m_StaRedTodayNum;
	CMyStatic	m_StaRedToday;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaGiverName;
	CMyStatic	m_StaRedGiven;
	CMyStatic	m_StaRedAllNum;
	CMyStatic	m_StaRedAll;
	CMyStatic	m_StaRankNo;
	CMyStatic	m_StaPlayerName;
	CMyStatic	m_StaLevel;
	CMyList		m_LstGiver;
	CMyList		m_LstRank;
	CMyButton	m_BtnWhiteRank;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnTodayGiver;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;

	int		m_nPage ;
	DWORD	m_dwQueryTime ;
	DWORD	m_dwQueryInterval ;
	int		m_nMode ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResetTexts ();
	void	ResetLists ();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnTodayGiver();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnWhiteRank();
	afx_msg void OnBtnRedRank();
	DECLARE_MESSAGE_MAP()

	friend struct DlgRoseRankProbe ;
};

#endif
