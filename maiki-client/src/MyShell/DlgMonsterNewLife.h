#if !defined(AFX_DLGMONSTERNEWLIFE_H__INCLUDED_)
#define AFX_DLGMONSTERNEWLIFE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "RoleEffect.h"
#include "3dsimplerole.h"

class CDlgMonsterNewLife : public CMyDialog
{
public:
	CDlgMonsterNewLife(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetNewLife();
	void InsertMonster(OBJID idItem);
	void NewLifeSuccess();
	void SetNewLifeData();
	void SendNewLife();

	CRoleEffect	m_objEffect;
	int		m_nOffsetX;
	int		m_nOffsetY;
	OBJID	m_idNpc;
	OBJID	m_idMonster;
	int		m_nLook;
	C3DSimpleRole m_3dMonster;
	int		m_nChoose;

	enum { IDD = 383 };
	CMyImage	m_ImgChoose3;
	CMyImage	m_ImgChoose2;
	CMyImage	m_ImgChoose1;
	CMyImage	m_ImgMonster;
	CMyStatic	m_StaTMagicGrow3;
	CMyStatic	m_StaTMagicGrow2;
	CMyStatic	m_StaTMagicGrow1;
	CMyStatic	m_StaTMagicDef;
	CMyStatic	m_StaTMagicAtk;
	CMyStatic	m_StaTLifeGrow3;
	CMyStatic	m_StaTLifeGrow2;
	CMyStatic	m_StaTLifeGrow1;
	CMyStatic	m_StaTLife;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTGrow;
	CMyStatic	m_StaTDefence;
	CMyStatic	m_StaTAtkGrow3;
	CMyStatic	m_StaTAtkGrow2;
	CMyStatic	m_StaTAtkGrow1;
	CMyStatic	m_StaTAttack;
	CMyStatic	m_StaName;
	CMyStatic	m_StaMagicGrow3;
	CMyStatic	m_StaMagicGrow2;
	CMyStatic	m_StaMagicGrow1;
	CMyStatic	m_StaMagicDef;
	CMyStatic	m_StaMagicAtk;
	CMyStatic	m_StaLifeGrow3;
	CMyStatic	m_StaLifeGrow2;
	CMyStatic	m_StaLifeGrow1;
	CMyStatic	m_StaLife;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaGrow;
	CMyStatic	m_StaDefence;
	CMyStatic	m_StaAtkGrow3;
	CMyStatic	m_StaAtkGrow2;
	CMyStatic	m_StaAtkGrow1;
	CMyStatic	m_StaAttack;
	CMyButton	m_BtnNewLife;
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
	afx_msg void OnBtnNewLife();
	afx_msg void OnImgMonster();
	afx_msg void OnImgChoose1();
	afx_msg void OnImgChoose2();
	afx_msg void OnImgChoose3();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterNewLifeProbe ;
};

#endif
