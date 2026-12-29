#if !defined(AFX_DLGCOST_H__INCLUDED_)
#define AFX_DLGCOST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "RoleEffect.h"

class CDlgCost : public CMyDialog
{
public:
	CDlgCost(CWnd* pParent = NULL);
	virtual BOOL Show();
	BOOL IsPointPrice();
	void SetItemID(OBJID idItem);
private:
	BOOL		m_bReset[2];
	CRoleEffect	m_objEffect;
	CPoint		m_ptEffect;
	BYTE		m_btPriceType;
	CString		m_str94;
	int			m_nSkipPoint;
	int			m_nSkipGold;
	BOOL		m_bPriceAsked;
	OBJID		m_idItem;

public:
	enum { IDD = 431 };
	CMyImage	m_ImgPoint;
	CMyImage	m_ImgGold;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyEdit		m_EdtPoint;
	CMyEdit		m_EdtGold;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResetEdit(CMyEdit* pEdit, BOOL* pbReset);
	int		TestMouse(CRect* pRect);
	void	FormatEdit(CMyEdit* pEdit, int* pnSkip);

	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnSetfocusEdtGold();
	afx_msg void OnKillfocusEdtGold();
	afx_msg void OnKillfocusEdtPoint();
	afx_msg void OnSetfocusEdtPoint();
	afx_msg void OnChangeEdtGold();
	afx_msg void OnChangeEdtPoint();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCostProbe ;
};

#endif
