#if !defined(AFX_DLGMONSTERNEWTALENT_H__INCLUDED_)
#define AFX_DLGMONSTERNEWTALENT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGrid.h"
#include "RoleEffect.h"
#include "3dsimplerole.h"

class CDlgMonsterNewTalent : public CMyDialog
{
public:
	CDlgMonsterNewTalent(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetNewTalent();
	void InsertMonster(OBJID idItem);
	void SelectTalent(OBJID idType);
	void SelectSkill(OBJID idType);
	void SendNewTalent();
	void NewTalentSuccess();

	int		m_nOffsetX;
	int		m_nOffsetY;
	OBJID	m_idMonster;
	int		m_nLook;
	C3DSimpleRole m_3dMonster;
	CRoleEffect	m_objEffect;
	OBJID	m_idNpc;
	OBJID	m_idTalent1;
	OBJID	m_idTalent2;
	OBJID	m_idSkill1;
	OBJID	m_idSkill2;

	enum { IDD = 384 };
	CMyImage	m_ImgMonster;
	CMyStatic	m_StaTTalent;
	CMyStatic	m_StaTSkill;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTGrow;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaGrow;
	CMyGrid		m_GridSkill;
	CMyGrid		m_GridTalent;
	CMyButton	m_BtnNewTalent;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnNewTalent();
	afx_msg void OnImgMonster();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterNewTalentProbe ;
};

#endif
