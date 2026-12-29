#if !defined(AFX_DLGBOOTHMONEY_H__INCLUDED_)
#define AFX_DLGBOOTHMONEY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"

class CDlgBoothMoney : public CMyDialog
{
public:
	CDlgBoothMoney(CWnd* pParent = NULL);
	virtual BOOL Show();
	void ResetMoney(int nType);
private:
	int			m_nType;
	int			m_nChange;

public:
	enum { IDD = 452 };
	CMyStatic	m_StaText4;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaGold;
	CMyImage	m_ImgGold;
	CMyImage	m_ImgEmoney;
	CMyButton	m_BtnHelp;
	CMyEdit		m_EdtEmoney;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

protected:

	afx_msg void OnBtnOk();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	afx_msg void OnChangeEdtEmoney();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothMoneyProbe ;
};

#endif
