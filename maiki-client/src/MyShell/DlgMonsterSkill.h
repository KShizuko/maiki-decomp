#if !defined(AFX_DLGMONSTERSKILL_H__8F0C2141_C623_4C66_BFEF_77D73B8DA9B4__INCLUDED_)
#define AFX_DLGMONSTERSKILL_H__8F0C2141_C623_4C66_BFEF_77D73B8DA9B4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgMonsterSkill : public CMyDialog
{
private:
	OBJID m_IdMonster;
public:
	void Show(int x, int y);
	CDlgMonsterSkill(CWnd* pParent = NULL);
	void ResetMonsterSkill();
	void SetMonsterID(int nIndex, int nList);
	void SetMonsterSKill();
	void SetMonsterSkillKept();
	void ForgetSkill();
	void ClearForget();
	int	 m_nData64;
	OBJID m_idForgetMagic;
	int	 m_nMonsterIndex;
	int	 m_nListType;
	int	 m_nCurSkillIndex;
	enum { IDD = IDD_DIALOG_MONSTERSKILL };
	CMyImage	m_ImgBigBack;
	CMyStatic	m_Sta084;
	CMyStatic	m_Sta1BC;
	CMyStatic	m_Sta2F4;
	CMyButton	m_BtnForget8;
	CMyButton	m_BtnForget7;
	CMyButton	m_BtnForget6;
	CMyButton	m_BtnForget5;
	CMyButton	m_BtnForget4;
	CMyButton	m_BtnForget3;
	CMyButton	m_BtnForget2;
	CMyButton	m_BtnForget1;
	CMyStatic	m_StaBack8;
	CMyStatic	m_StaBack7;
	CMyStatic	m_StaBack6;
	CMyStatic	m_StaBack5;
	CMyStatic	m_StaBack4;
	CMyStatic	m_StaBack3;
	CMyStatic	m_StaBack2;
	CMyStatic	m_StaBack1;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaDescM8;
	CMyStatic	m_StaDescM7;
	CMyStatic	m_StaDescM6;
	CMyStatic	m_StaDescM5;
	CMyStatic	m_StaDescM4;
	CMyStatic	m_StaDescM3;
	CMyStatic	m_StaDescM2;
	CMyStatic	m_StaDescM1;
	CMyImage	m_ImgSkill8;
	CMyImage	m_ImgSkill7;
	CMyImage	m_ImgSkill6;
	CMyImage	m_ImgSkill5;
	CMyImage	m_ImgSkill4;
	CMyImage	m_ImgSkill3;
	CMyImage	m_ImgSkill2;
	CMyImage	m_ImgSkill1;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnForget1();
	afx_msg void OnBtnForget2();
	afx_msg void OnBtnForget3();
	afx_msg void OnBtnForget4();
	afx_msg void OnBtnForget5();
	afx_msg void OnBtnForget6();
	afx_msg void OnBtnForget7();
	afx_msg void OnBtnForget8();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterSkillProbe ;
	friend class CMyShellDlg ;
};

#endif
