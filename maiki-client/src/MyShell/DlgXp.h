#if !defined(AFX_DLGXP_H__F6B281AF_5C64_48B6_AB7F_DFAC3A3CEC07__INCLUDED_)
#define AFX_DLGXP_H__F6B281AF_5C64_48B6_AB7F_DFAC3A3CEC07__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyImage.h"
#include "MyButton.h"
#include "RoleEffect.h"

const int XPDLG_IMAGE_AMOUNT = 14 ;

class CDlgXp : public CMyDialog
{
public:
	void ChooseXp(OBJID XpId);
	void CheckXpSkill();
	void SetBooth ( BOOL bOpen );
	void SetReborn(BOOL bDie=true);
	void InitXpDialog(int nType);
	void SetLeaderFar(bool bFar);
	virtual BOOL Show();
	void ShowReliveEgis();
	void HideReliveEgis();
	void SetFlyDescent(BOOL bShow);
	CDlgXp(CWnd* pParent = NULL);

	BYTE		m_btBoothType;
	BOOL		m_bDie;
	BOOL		m_bTransform;
	BOOL		m_bFly;
	BOOL		m_bSkillEnable[XPDLG_IMAGE_AMOUNT];
	BYTE		m_btXpType;
private:
	CMyImage*	m_pXpImg[XPDLG_IMAGE_AMOUNT];
	CRoleEffect	m_objEffect;
	BYTE		m_btScaleTimes;
	bool		m_bLeaderFar;
	bool		m_bTeamEffect;
	bool		m_bXpSkill;
	bool		m_bTeamSkill;
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
public:
	DWORD		m_dwXpTime;
	BYTE		m_btChoose;
	DWORD		m_XpIdType[XPDLG_IMAGE_AMOUNT];
private:
	int			m_nCurBase;
	BYTE		m_btMode;
	int			m_nReviveMode;
	enum { IDD = IDD_DIALOG_XP };
	CMyImage	m_XpImg14;
	CMyImage	m_XpImg13;
	CMyImage	m_XpImg12;
	CMyImage	m_XpImg11;
	CMyImage	m_XpImg10;
	CMyImage	m_XpImg9;
	CMyImage	m_XpImg8;
	CMyImage	m_XpImg7;
	CMyImage	m_XpImg6;
	CMyImage	m_XpImg5;
	CMyImage	m_XpImg4;
	CMyImage	m_XpImg3;
	CMyImage	m_XpImg2;
	CMyImage	m_XpImg1;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL m_bMouseMove;

	void ShowEffect();
	void ShowXpState(int x, int y);
	void ClearXpImage();
	friend class CDlgMain ;
	friend class CMyShellDlg ;

	virtual BOOL OnInitDialog();
	afx_msg void OnXpImg1();
	afx_msg void OnXpImg2();
	afx_msg void OnXpImg3();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgXpProbe ;
};

#endif
