#if !defined(AFX_DLGMONSTERSCOREGROW_H__INCLUDED_)
#define AFX_DLGMONSTERSCOREGROW_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
class CDlgMonsterScoreQuality ;

class CDlgMonsterScoreGrow : public CMyDialog
{
public:
	CDlgMonsterScoreGrow(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetMonster(OBJID idItem, int nSource, int nIndex);
	void ResetMonster();

	CDlgMonsterScoreQuality*	m_pDlgOwner;
	DWORD	m_dwData64;
	DWORD	m_dwData68;
	BOOL	m_bMainAttr[7];
	float	m_fGrowRate[7];
	DWORD	m_dwScore[7];
	char	m_szRowName[7][255];

	enum { IDD = 424 };
	CMyButton	m_BtnExit;
	CMyStatic	m_StaPDefScore;
	CMyStatic	m_StaTPDefScore;
	CMyStatic	m_StaMinPAtkScore;
	CMyStatic	m_StaTMinPAtkScore;
	CMyStatic	m_StaMinMAtkScore;
	CMyStatic	m_StaTMinMAtkScore;
	CMyStatic	m_StaMaxPAtkScore;
	CMyStatic	m_StaTMaxPAtkScore;
	CMyStatic	m_StaMaxMAtkScore;
	CMyStatic	m_StaTMaxMAtkScore;
	CMyStatic	m_StaMDefScore;
	CMyStatic	m_StaTMDefScore;
	CMyStatic	m_StaLifeScore;
	CMyStatic	m_StaTLifeScore;
	CMyStatic	m_StaRace;
	CMyStatic	m_StaTRace;
	CMyStatic	m_StaName;
	CMyStatic	m_StaTName;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaIdent;
	CMyStatic	m_StaTIdent;
	CMyStatic	m_StaTMinor;
	CMyStatic	m_StaTMain;
	CMyStatic	m_StaPDefGrow;
	CMyStatic	m_StaTPDefGrow;
	CMyStatic	m_StaMinPAtkGrow;
	CMyStatic	m_StaTMinPAtkGrow;
	CMyStatic	m_StaMinMAtkGrow;
	CMyStatic	m_StaTMinMAtkGrow;
	CMyStatic	m_StaMaxMAtkGrow;
	CMyStatic	m_StaTMaxMAtkGrow;
	CMyStatic	m_StaMaxPAtkGrow;
	CMyStatic	m_StaTMaxPAtkGrow;
	CMyStatic	m_StaMDefGrow;
	CMyStatic	m_StaTMDefGrow;
	CMyStatic	m_StaLifeGrow;
	CMyStatic	m_StaTLifeGrow;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnExit();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterScoreGrowProbe ;
};

#endif
