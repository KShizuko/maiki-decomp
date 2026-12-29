#if !defined(AFX_DLGNEWSLIST_H__INCLUDED_)
#define AFX_DLGNEWSLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <deque>
#include "../HttpNews/IHttpNewsManager.h"

struct NEWS_LIST_LINE
{
	CMyStatic*	pStaIndex;
	CMyStatic*	pStaRead;
	CMyStatic*	pStaTitle;
};

class CDlgNewsList : public CMyDialog
{
public:
	CDlgNewsList(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	AddNews			( const NewsItem& item );
	void	Refresh			();
	int		GetPageAmount	();

protected:
	void	ShowUnderline	( int nPosX, int nPosY, const char* pszText );
	void	SetLinePointer	();
	void	OpenNews		( int nLine );

public:
	int			m_nPage;
	std::deque<NewsItem>	m_setNews;
	NEWS_LIST_LINE	m_Line[8];

	enum { IDD = 598 };
	CMyButton	m_BtnCustom;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaIndex8;
	CMyStatic	m_StaIndex7;
	CMyStatic	m_StaIndex6;
	CMyStatic	m_StaIndex5;
	CMyStatic	m_StaIndex4;
	CMyStatic	m_StaIndex3;
	CMyStatic	m_StaIndex2;
	CMyStatic	m_StaIndex1;
	CMyStatic	m_StaNews8;
	CMyStatic	m_StaNews7;
	CMyStatic	m_StaNews6;
	CMyStatic	m_StaNews5;
	CMyStatic	m_StaNews4;
	CMyStatic	m_StaNews3;
	CMyStatic	m_StaNews2;
	CMyStatic	m_StaNews1;
	CMyStatic	m_StaRead8;
	CMyStatic	m_StaRead7;
	CMyStatic	m_StaRead6;
	CMyStatic	m_StaRead5;
	CMyStatic	m_StaRead4;
	CMyStatic	m_StaRead3;
	CMyStatic	m_StaRead2;
	CMyStatic	m_StaRead1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnPageUp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnCustom();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNewsListProbe ;
};

#endif
