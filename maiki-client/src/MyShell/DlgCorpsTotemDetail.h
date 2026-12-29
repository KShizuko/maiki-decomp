#if !defined(AFX_DLGCORPSTOTEMDETAIL_H__INCLUDED_)
#define AFX_DLGCORPSTOTEMDETAIL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCorpsTotemDetail : public CMyDialog
{
public:
	CDlgCorpsTotemDetail(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh () ;

	enum { IDD = 611 };
	CMyButton	m_BtnSecretInfo;
	CMyStatic	m_StaSecretInfo;
	CMyStatic	m_StaBlessTerm;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaPower;
	CMyStatic	m_StaPowerTitle;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStarRank5;
	CMyStatic	m_StaStarRank4;
	CMyStatic	m_StaStarRank3;
	CMyStatic	m_StaStarRank2;
	CMyStatic	m_StaStarRank1;
	CMyStatic	m_StaStarRankTitle;
	CMyStatic	m_StaStar5;
	CMyStatic	m_StaStar4;
	CMyStatic	m_StaStar3;
	CMyStatic	m_StaStar2;
	CMyStatic	m_StaStar1;
	CMyStatic	m_StaStarTitle;
	CMyStatic	m_StaPlace5;
	CMyStatic	m_StaPlace4;
	CMyStatic	m_StaPlace3;
	CMyStatic	m_StaPlace2;
	CMyStatic	m_StaPlace1;
	CMyStatic	m_StaPlaceTitle;
	CMyStatic	m_StaOwner5;
	CMyStatic	m_StaOwner4;
	CMyStatic	m_StaOwner3;
	CMyStatic	m_StaOwner2;
	CMyStatic	m_StaOwner1;
	CMyStatic	m_StaOwnerTitle;
	CMyStatic	m_StaLine;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaNameTitle;
	CMyStatic	m_StaReward5;
	CMyStatic	m_StaReward4;
	CMyStatic	m_StaReward3;
	CMyStatic	m_StaReward2;
	CMyStatic	m_StaReward1;
	CMyStatic	m_StaRewardTitle;
	CMyStatic	m_StaBless;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnSecret;
	CMyButton	m_BtnBless;

	int			m_nPage ;
	OBJID		m_idEudemon ;
	int			m_nMode ;
	int			m_nType ;
	CMyStatic*	m_pStaPlace[5] ;
	CMyStatic*	m_pStaStarRank[5] ;
	CMyStatic*	m_pStaReward[5] ;
	CMyStatic*	m_pStaName[5] ;
	CMyStatic*	m_pStaStar[5] ;
	CMyStatic*	m_pStaOwner[5] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearTexts () ;
	void	ShowRanks () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBless();
	afx_msg void OnBtnSecret();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnSecretInfo();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsTotemDetailProbe ;
};

#endif
