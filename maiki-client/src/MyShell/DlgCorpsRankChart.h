#if !defined(AFX_DLGCORPSRANKCHART_H__INCLUDED_)
#define AFX_DLGCORPSRANKCHART_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCorpsRankChart : public CMyDialog
{
public:
	CDlgCorpsRankChart(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode ( int nMode ) ;

	enum { IDD = 609 };
	CMyButton	m_BtnClose;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTeamLeader;
	CMyStatic	m_StaSmallLeader;
	CMyStatic	m_StaSecondLeader;
	CMyStatic	m_StaNewbie;
	CMyStatic	m_StaLeader;
	CMyStatic	m_StaGuard;
	CMyStatic	m_StaGroupLeader;
	CMyStatic	m_StaElder;
	CMyButton	m_BtnTeamLeader;
	CMyButton	m_BtnSmallLeader;
	CMyButton	m_BtnSecondLeader;
	CMyButton	m_BtnNewbie;
	CMyButton	m_BtnLeader;
	CMyButton	m_BtnGuard;
	CMyButton	m_BtnGroupLeader;
	CMyButton	m_BtnElder;
	CMyButton	m_BtnAllMember;

	int			m_nMode ;
	char		m_gap271C[0x40] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	ClearTexts () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAllMember();
	afx_msg void OnBtnElder();
	afx_msg void OnBtnGroupLeader();
	afx_msg void OnBtnGuard();
	afx_msg void OnBtnLeader();
	afx_msg void OnBtnNewbie();
	afx_msg void OnBtnSecondLeader();
	afx_msg void OnBtnSmallLeader();
	afx_msg void OnBtnTeamLeader();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsRankChartProbe ;
};

#endif
