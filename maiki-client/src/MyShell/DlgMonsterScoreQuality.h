#if !defined(AFX_DLGMONSTERSCOREQUALITY_H__INCLUDED_)
#define AFX_DLGMONSTERSCOREQUALITY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "DlgMonsterScoreBase.h"
#include "DlgMonsterScoreGrow.h"

class CDlgMonsterScoreQuality : public CMyDialog
{
public:
	CDlgMonsterScoreQuality(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetMonster();
	void SetMonster(OBJID idItem, int nSource, int nIndex);
	void HidePages();

	OBJID	m_idItem;
	int		m_nSource;
	int		m_nIndex;
	CDlgMonsterScoreBase	m_DlgScoreBase;
	CDlgMonsterScoreGrow	m_DlgScoreGrow;

	enum { IDD = 423 };
	CMyStatic	m_StaRefineScore;
	CMyStatic	m_StaTRefineScore;
	CMyStatic	m_StaRefine;
	CMyStatic	m_StaTRefine;
	CMyStatic	m_StaAffinity;
	CMyStatic	m_StaAffinityScore;
	CMyStatic	m_StaTAffinityScore;
	CMyStatic	m_StaTAffinity;
	CMyButton	m_BtnExit;
	CMyStatic	m_StaTRace;
	CMyStatic	m_StaTotal;
	CMyStatic	m_StaTTotal;
	CMyStatic	m_StaTalentScore;
	CMyStatic	m_StaTTalent;
	CMyStatic	m_StaRebirthScore;
	CMyStatic	m_StaTRebirth;
	CMyStatic	m_StaRareScore;
	CMyStatic	m_StaTRare;
	CMyStatic	m_StaTQuality;
	CMyStatic	m_StaTName;
	CMyStatic	m_StaLuckScore;
	CMyStatic	m_StaTLuck;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaTIdent;
	CMyStatic	m_StaGrowScore;
	CMyStatic	m_StaTGrow;
	CMyStatic	m_StaBaseScore;
	CMyStatic	m_StaTBase;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaRace;
	CMyStatic	m_StaTTalentScore;
	CMyStatic	m_StaRebirth;
	CMyStatic	m_StaTRebirthScore;
	CMyStatic	m_StaRare;
	CMyStatic	m_StaTRareScore;
	CMyStatic	m_StaQuality;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLuck;
	CMyStatic	m_StaTLuckScore;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaIdent;
	CMyStatic	m_Sta0B9B0;
	CMyStatic	m_StaTBaseScore;
	CMyStatic	m_StaTGrowScore;
	CMyStatic	m_Sta0BD58;
	CMyStatic	m_StaTitle;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnDetail1();
	afx_msg void OnBtnDetail2();
	afx_msg void OnBtnExit();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterScoreQualityProbe ;
};

#endif
