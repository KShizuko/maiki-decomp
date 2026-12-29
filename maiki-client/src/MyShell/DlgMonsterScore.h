#if !defined(AFX_DLGMONSTERSCORE_H__INCLUDED_)
#define AFX_DLGMONSTERSCORE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "3dsimplerole.h"

class CDlgMonsterScore : public CMyDialog
{
public:
	CDlgMonsterScore(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetScore();
	void InsertMonster(OBJID idItem, int nSource, int nIndex);
	void OpenScore(BOOL bFree);

	OBJID	m_idType;
	OBJID	m_idMonster;
	OBJID	m_idLast;
	int		m_nIndex;
	C3DSimpleRole m_3dMonster;
	BOOL	m_bInsert;
	int		m_nOffsetX;
	int		m_nOffsetY;
	BOOL	m_bFree;
	int		m_nSource;

	enum { IDD = 422 };
	CMyStatic	m_StaRace;
	CMyStatic	m_StaTRace;
	CMyStatic	m_StaRebirth;
	CMyStatic	m_StaTRebirth;
	CMyStatic	m_StaQuality;
	CMyStatic	m_StaTQuality;
	CMyStatic	m_StaLuck;
	CMyStatic	m_StaTLuck;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaTLevel;
	CMyStatic	m_StaIdent;
	CMyStatic	m_StaTIdent;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyImage	m_ImgMonster;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnImgMonster();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterScoreProbe ;
};

#endif
