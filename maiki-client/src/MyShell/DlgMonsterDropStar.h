#if !defined(AFX_DLGMONSTERDROPSTAR_H__INCLUDED_)
#define AFX_DLGMONSTERDROPSTAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"
#include "3DSimpleRole.h"

class CDlgMonsterDropStar : public CMyDialog
{
public:
	CDlgMonsterDropStar(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetMonster(int nIndex, int nType);

	CPoint	m_RolePnt;
	C3DSimpleRole	m_SimpleRole;
	int		m_nMonster;
	int		m_nTurn;
	int		m_nRotate;
	int		m_nType;

	enum { IDD = 449 };
	CMyImage	m_ImgMood;
	CMyStatic	m_StaHead;
	CMyStatic	m_StaRace;
	CMyStatic	m_StaQuality;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaIdent;
	CMyImage	m_BtnType;
	CMyButton	m_BtnTurnR;
	CMyButton	m_BtnTurnL;
	CMyStatic	m_StaName;
	CMyImage	m_ImgBg;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaText2;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
