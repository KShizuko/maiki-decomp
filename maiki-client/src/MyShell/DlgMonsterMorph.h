#if !defined(AFX_DLGMONSTERMORPH_H__INCLUDED_)
#define AFX_DLGMONSTERMORPH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyProgress.h"
#include "MyCheck.h"
#include "3dsimplerole.h"

class CDlgMonsterMorph : public CMyDialog
{
public:
	CDlgMonsterMorph(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetMode(int nMode, int nParam);
	BOOL InsertItem(OBJID idItem);
	void ResetMonsters();
	void CheckWarning();
	void ResetMinor();
	void SendMorph();
	void SetView();
	BOOL InsertLuckItem(OBJID idItem);
	void ClearMaskAsk();
	CString	GetStoneName()		{return m_strStone;}
	OBJID	GetMainID()			{return m_idMain;}
	OBJID	GetMinorID()		{return m_idMinor;}
	int		GetStone()			{return m_nStone;}
	int		GetMainQuality()	{return m_nMainQuality;}
	int		GetMainLevel()		{return m_nMainLevel;}
	int		GetMainLuck()		{return m_nMainLuck;}
	int		GetMainRebirth()	{return m_nMainRebirth;}
	int		GetMode()			{return m_nMode;}

	OBJID	m_idMain;
	OBJID	m_idMinor;
	int		m_nMainLevel;
	BOOL	m_bMain;
	BOOL	m_bMinor;
	BOOL	m_bView;
	BOOL	m_bChecked;
	BOOL	m_bStone1;
	BOOL	m_bStone2;
	int		m_nPick;
	CPoint	m_posMain;
	CPoint	m_posMinor;
	int		m_nMainLuck;
	BOOL	m_bMouseExp;
	int		m_nMainQuality;
	int		m_nMinorQuality;
	int		m_nMode;
	BOOL	m_bWarn[1];
	int		m_nMainRebirth;
	int		m_nStone;
	BOOL	m_bPetKilled;
	C3DSimpleRole m_3dMain;
	C3DSimpleRole m_3dMinor;
	CString	m_strStone1;
	CString	m_strStone2;
	CString	m_strStone;

	enum { IDD = 417 };
	CMyStatic	m_StaTip;
	CMyCheck	m_ChkFit;
	CMyCheck	m_ChkMain;
	CMyCheck	m_ChkLuck;
	CMyCheck	m_ChkInitial;
	CMyCheck	m_ChkFigure;
	CMyCheck	m_ChkCompose;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyStatic	m_StaMinorStar;
	CMyStatic	m_StaMainStar;
	CMyStatic	m_StaMinorName;
	CMyStatic	m_StaMainName;
	CMyStatic	m_StaMinor;
	CMyStatic	m_StaMain;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyImage	m_ImgExpBg;
	CMyProgress	m_PrgExp;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnMinor;
	CMyButton	m_BtnMain;
	CMyStatic	m_StaLuckItemName;
	CMyStatic	m_StaLuckName;
	CMyStatic	m_StaLuckMonster;
	CMyImage	m_ImgLuckItem;
	CMyImage	m_ImgLuckMonster;

	OBJID	m_idLuckItem;
	OBJID	m_idLuckMonster;
	C3DSimpleRole m_3dLuckMonster;
	BOOL	m_bLuckMonster;
	int		m_nLuckPage;
	CMyCheck*	m_pChk[6];
	int		m_nCheck;
	int		m_nMaskAsk;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void SetMainInfo();
	void SetMinorInfo();
	void SetMinor();
	void SelectCheck(int nIndex);
	void ChangeMode(int nMode, int nParam);
	void HideControls();
	void CallPet(OBJID idItem);
	void ResetLuck();
	afx_msg void OnBtnMain();
	afx_msg void OnBtnMinor();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnChkCompose();
	afx_msg void OnChkFigure();
	afx_msg void OnChkInitial();
	afx_msg void OnChkLuck();
	afx_msg void OnChkMain();
	afx_msg void OnChkFit();
	afx_msg void OnImgLuckMonster();
	afx_msg void OnImgLuckItem();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterMorphProbe ;
	friend class CMyShellDlg ;
};

#endif
