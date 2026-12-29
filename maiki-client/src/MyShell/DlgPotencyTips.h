#if !defined(AFX_DLGPOTENCYTIPS_H__INCLUDED_)
#define AFX_DLGPOTENCYTIPS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

const int	POTENCYTIPS_ROWS	= 10 ;

class CDlgPotencyTips : public CMyDialog
{
public:
	CDlgPotencyTips(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Set			( int nMode, int nTopic );

public:
	enum { IDD = 668 };
	CMyStatic	m_StaCastle;
	CMyButton	m_BtnDetail10;
	CMyButton	m_BtnAnchor;
	CMyButton	m_BtnTotem;
	CMyButton	m_BtnContribute;
	CMyButton	m_BtnLegion;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnFunction;
	CMyStatic	m_StaMentor;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaLegionRow;
	CMyStatic	m_StaOther;
	CMyStatic	m_StaNobility;
	CMyStatic	m_StaDomain;
	CMyStatic	m_StaFamily;
	CMyStatic	m_StaCounsellor;
	CMyStatic	m_StaEquip;
	CMyStatic	m_StaPetOut;
	CMyStatic	m_StaBaseText;
	CMyStatic	m_StaBase;
	CMyStatic	m_StaChange;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDetail9;
	CMyButton	m_BtnDetail8;
	CMyButton	m_BtnDetail7;
	CMyButton	m_BtnDetail6;
	CMyButton	m_BtnDetail5;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnClose;
	int			m_nPage ;
	int			m_nPageLines ;
	int			m_nMode ;
	int			m_nTopic ;
	DWORD		m_dwColorHead ;
	DWORD		m_dwColorText ;
	CMyStatic*	m_pStaRow[POTENCYTIPS_ROWS] ;
	CMyButton*	m_pBtnRow[POTENCYTIPS_ROWS] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Refresh		();
	void	ShowLines	( int x, int y );

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnFunction();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnLegion();
	afx_msg void OnBtnTotem();
	afx_msg void OnBtnContribute();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPotencyTipsProbe ;
};

#endif
