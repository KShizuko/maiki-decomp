#if !defined(AFX_DLGMONSTERLUCK_H__INCLUDED_)
#define AFX_DLGMONSTERLUCK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "3dsimplerole.h"

class CDlgMonsterLuck : public CMyDialog
{
public:
	CDlgMonsterLuck(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetCompose();

	int		m_nPick;
	OBJID	m_idItem;
	OBJID	m_idMonster;
	C3DSimpleRole m_3dMonster;
	BOOL	m_bMonster;
	BOOL	m_bItem;
	BOOL	m_bSuccess;
	int		m_nMode;

	enum { IDD = 438 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaItemName;
	CMyStatic	m_StaMonsterName;
	CMyStatic	m_StaMonster;
	CMyImage	m_ImgItem;
	CMyImage	m_ImgMonster;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnImgMonster();
	afx_msg void OnImgItem();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterLuckProbe ;
};

#endif
