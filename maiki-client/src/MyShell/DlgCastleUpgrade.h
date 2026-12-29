#if !defined(AFX_DLGCASTLEUPGRADE_H__INCLUDED_)
#define AFX_DLGCASTLEUPGRADE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCastleUpgrade : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	CDlgCastleUpgrade(CWnd* pParent = NULL);

	enum { IDD = 634 };
	CMyStatic	m_StaEmoney;
	CMyStatic	m_StaEmoneyTitle;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaBuildNeed;
	CMyStatic	m_StaPopulation;
	CMyStatic	m_StaPopulationTitle;
	CMyStatic	m_StaWoods;
	CMyStatic	m_StaWoodsTitle;
	CMyStatic	m_StaMoney;
	CMyStatic	m_StaMoneyTitle;
	CMyStatic	m_StaNextLevel;
	CMyStatic	m_StaNextLevelTitle;
	CMyStatic	m_StaLevelTitle;
	CMyButton	m_BtnUpgrade;
	CMyButton	m_BtnDetail;
	CMyButton	m_BtnClose;
	bool		m_bShort ;
	bool		m_bBuildingLow ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void Reset();

	afx_msg void OnBtnClose();
	afx_msg void OnBtnDetail();
	afx_msg void OnBtnUpgrade();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleUpgradeProbe ;
};

#endif
