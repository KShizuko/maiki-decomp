#if !defined(AFX_DLGFAMILYWAR_H__INCLUDED_)
#define AFX_DLGFAMILYWAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"

class CDlgFamilyWar : public CMyDialog
{
public:
	CDlgFamilyWar(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetWarInfo		( DWORD dwMode, DWORD dwChallenge ) ;
	void	Refresh			() ;
	void	ShowAvoidWar	( int nMode ) ;
	BOOL	IsEntryOpen		() ;
	static BOOL	IsOutsideWarTime () ;
	DWORD	GetOccupyMap	() ;

protected:
	DWORD		m_dwMode ;
	DWORD		m_dwChallenge ;

public:
	enum { IDD = 501 };
	CMyStatic	m_StaAvoidWar;
	CMyButton	m_BtnAvoidWar;
	CMyButton	m_BtnDetail;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaEnterTip;
	CMyButton	m_BtnAbandon;
	CMyStatic	m_StaGainDays;
	CMyImage	m_ImgGain;
	CMyStatic	m_StaGainTip;
	CMyButton	m_BtnGain;
	CMyImage	m_ImgPrize;
	CMyStatic	m_StaPrize;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaApplied;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaOccupier;
	CMyStatic	m_StaOccupy;
	CMyStatic	m_StaFee;
	CMyStatic	m_StaFeeLabel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnChallenge;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	afx_msg void OnBtnChallenge();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnGain();
	afx_msg void OnBtnAbandon();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnDetail();
	afx_msg void OnBtnAvoidWar();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyWarProbe ;
};

#endif
