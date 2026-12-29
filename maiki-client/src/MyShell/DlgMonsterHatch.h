#if !defined(AFX_DLGMONSTERHATCH_H__85ADCAA4_355D_437A_A6C9_D3B812474A43__INCLUDED_)
#define AFX_DLGMONSTERHATCH_H__85ADCAA4_355D_437A_A6C9_D3B812474A43__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGrid.h"

class CDlgMonsterHatch : public CMyDialog
{
public:
	CString m_strBack;
	OBJID m_IdAddEggs[5];
	void SetGrid();
	void OpenHatch(OBJID idNpc, int nType);
	virtual BOOL Show();
	void AddEgg(OBJID idEgg);
	CDlgMonsterHatch(CWnd* pParent = NULL);

	enum { IDD = 340 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCheckOk;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaNpcInfo;
	CMyImage	m_ImgNpcFace;
	CMyGrid	m_GridEggs;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ResetAddEggs();
	void SetVipBack();
	int m_nAddEggs;
	DWORD m_dwNpcFace;

	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnCheckok();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterHatchProbe ;
};

#endif
