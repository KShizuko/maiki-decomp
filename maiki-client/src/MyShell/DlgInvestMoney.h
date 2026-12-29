#if !defined(AFX_DLGINVESTMONEY_H__INCLUDED_)
#define AFX_DLGINVESTMONEY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"

class CDlgInvestMoney : public CMyDialog
{
public:
	CDlgInvestMoney(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetType( int nType );
private:
	int					m_nType ;
	CRect				m_rcBtnDepot ;
	CRect				m_rcBtnOk ;
	CRect				m_rcBtnCancel ;
	int					m_nChangeCount ;
	enum { IDD = 454 };
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyImage	m_ImgMoney;
	CMyEdit		m_EdtMoney;
	CMyButton	m_BtnDepot;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

protected:
	void ResetButtons();

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnDepot();
	afx_msg void OnChangeEdtMoney();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgInvestMoneyProbe ;
};

#endif
