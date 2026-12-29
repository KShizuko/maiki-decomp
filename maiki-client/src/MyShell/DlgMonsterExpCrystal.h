#if !defined(AFX_DLGMONSTEREXPCRYSTAL_H__INCLUDED_)
#define AFX_DLGMONSTEREXPCRYSTAL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

class CDlgMonsterExpCrystal : public CMyDialog
{
public:
	CDlgMonsterExpCrystal(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetItem(OBJID idItem);
	void ResetItem();

	int		m_nCost;
	OBJID	m_idItem;

	enum { IDD = 432 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyImage	m_ImgItem;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnImgItem();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
