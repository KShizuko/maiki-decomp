#if !defined(AFX_DLGMONSTERSCOREBASE_H__INCLUDED_)
#define AFX_DLGMONSTERSCOREBASE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
class CDlgMonsterScoreQuality ;

class CDlgMonsterScoreBase : public CMyDialog
{
public:
	CDlgMonsterScoreBase(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetMonster(OBJID idItem, int nSource, int nIndex);
	void ResetMonster();

	CDlgMonsterScoreQuality*	m_pDlgOwner;

	enum { IDD = 425 };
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
	CMyStatic	m_StaTMDefScore;
	CMyStatic	m_StaMDefScore;
	CMyStatic	m_StaLifeScore;
	CMyStatic	m_StaTLifeScore;
	CMyStatic	m_StaRace;
	CMyStatic	m_StaTRace;
	CMyStatic	m_StaPDef;
	CMyStatic	m_StaTPDef;
	CMyStatic	m_StaName;
	CMyStatic	m_StaTName;
	CMyStatic	m_StaMinPAtk;
	CMyStatic	m_StaTMinPAtk;
	CMyStatic	m_StaMinMAtk;
	CMyStatic	m_StaTMinMAtk;
	CMyStatic	m_StaMaxPAtk;
	CMyStatic	m_StaTMaxPAtk;
	CMyStatic	m_StaMaxMAtk;
	CMyStatic	m_StaTMaxMAtk;
	CMyStatic	m_StaMDef;
	CMyStatic	m_StaTMDef;
	CMyStatic	m_StaLife;
	CMyStatic	m_StaTLife;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaIdent;
	CMyStatic	m_StaTIdent;
	CMyStatic	m_StaTBase;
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

	friend struct DlgMonsterScoreBaseProbe ;
};

#endif
