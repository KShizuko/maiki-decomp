#if !defined(AFX_DLGCARDLIST_H__INCLUDED_)
#define AFX_DLGCARDLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

const int CARDLIST_ROWS		= 8 ;

class CDlgCardList : public CMyDialog
{
public:
	CDlgCardList(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ShowPage	();

private:
	void	ClearPage	();
	void	ShowCard	();
	void	ShowSelect	();

public:
	enum { IDD = 682 };
	CMyStatic	m_StaNumberNew;
	CMyStatic	m_StaNumber;
	CMyStatic	m_StaText;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaCard1;
	CMyStatic	m_StaCard2;
	CMyStatic	m_StaCard3;
	CMyStatic	m_StaCard4;
	CMyStatic	m_StaCard5;
	CMyStatic	m_StaCard6;
	CMyStatic	m_StaCard7;
	CMyStatic	m_StaCard8;
	CMyImage	m_ImgCard;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	CMyStatic*	m_pStaCard[CARDLIST_ROWS];
	BOOL		m_bCardSel[CARDLIST_ROWS];
	int			m_n1BBC;
	int			m_nPage;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCardListProbe ;
};

#endif
