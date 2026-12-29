#if !defined(AFX_DLGMONSTERDETAIL_H__INCLUDED_)
#define AFX_DLGMONSTERDETAIL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyProgress.h"
#include "3DSimpleRole.h"
#include "RoleEffect.h"

class CItem ;

class CDlgMonsterDetail : public CMyDialog
{
public:
	CDlgMonsterDetail(CWnd* pParent = NULL);
	void Show(int x, int y);
	void SetMonsterInfo(int nListType);
	void ShowRefineTip(int x, int y, CItem* pItem, int nMode);

	int		m_nMonster;
	int		m_nListType;
	CPoint	m_RolePnt;
	C3DSimpleRole	m_SimpleRole;
private:
	BYTE	m_btDataF8;
public:
	BYTE	m_btDescribe;
	CStringArray	m_setDesc;
	int		m_nTurn;
	int		m_nRotate;
	CRoleEffect	m_EffectRefine;

	enum { IDD = 410 };
	CMyImage	m_ImgSpecial;
	CMyButton	m_BtnRefine;
	CMyImage	m_ImgSuspicious;
	CMyImage	m_ImgUnbind;
	CMyButton	m_BtnRegister;
	CMyImage	m_ImgCrown;
	CMyImage	m_ImgLocked;
	CMyImage	m_ImgLock;
	CMyImage	m_ImgType;
	CMyImage	m_ImgBigBg;
	CMyImage	m_ImgBg4;
	CMyImage	m_ImgBg3;
	CMyImage	m_ImgBg2;
	CMyImage	m_Img18A8;
	CMyButton	m_BtnTurnR;
	CMyButton	m_BtnTurnL;
	CMyImage	m_ImgRebirthBg;
	CMyStatic	m_StaDesc;
	CMyProgress	m_PrgExp;
	CMyStatic	m_StaCommand;
	CMyStatic	m_StaRebirth;
	CMyStatic	m_StaInitMagicDef;
	CMyStatic	m_StaMagicDef;
	CMyStatic	m_StaInitMagicAtk;
	CMyStatic	m_StaMagicAtk;
	CMyStatic	m_StaLuck;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaIdent;
	CMyStatic	m_StaLife;
	CMyStatic	m_StaInitLife;
	CMyStatic	m_StaQuality;
	CMyStatic	m_StaAttack;
	CMyStatic	m_StaInitDef;
	CMyStatic	m_StaDefence;
	CMyStatic	m_StaInitAtk;
	CMyStatic	m_StaExp;
	CMyStatic	m_StaHeadBg;
	CMyStatic	m_StaName;
	CMyButton	m_BtnRename;
	CMyButton	m_BtnCollect;
	CMyImage	m_ImgExpBg;
	CMyImage	m_Img4318;
	CMyImage	m_ImgMood;
	CMyImage	m_ImgBgTop;
	CMyImage	m_ImgBgBig;
private:
	char	m_szPicture4988[64];
	void SetRefineButton(CItem* pItem);
public:

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnRename();
	afx_msg void OnBtnTurnR();
	afx_msg void OnBtnTurnL();
	afx_msg void OnImgCrown();
	afx_msg void OnBtnRegister();
	afx_msg void OnBtnRefine();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterDetailProbe ;
};

#endif
