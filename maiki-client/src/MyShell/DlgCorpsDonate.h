#if !defined(AFX_DLGCORPSDONATE_H__INCLUDED_)
#define AFX_DLGCORPSDONATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"

inline DWORD CorpsDonateColor ( int nValue )
{
	if ( nValue <= 100 )
		return 0xFFFFFFFF ;
	if ( nValue <= 1000 )
		return 0xFF00F0FF ;
	if ( nValue <= 10000 )
		return 0xFFFFCC00 ;
	return 0xFFFF2626 ;
}

class CDlgCorpsDonate : public CMyDialog
{
public:
	CDlgCorpsDonate(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	OpenDonate () ;

private:
	void	ChangeEdit ( CMyEdit* pEdt, int* pnChange, BOOL bMoney ) ;
	void	ResetEdit ( CMyEdit* pEdt, BOOL* pbReset ) ;
public:

	enum { IDD = 615 };
	CMyStatic	m_StaDescEmoney;
	CMyImage	m_ImgEmoney;
	CMyEdit		m_EdtEmoney;
	CMyEdit		m_EdtMoney;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaDesc;
	CMyImage	m_ImgMoney;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnCancel;

	int			m_nChange ;
	int			m_nAmount ;
	int			m_nChangeEmoney ;
	int			m_nChangeMoney ;
	BOOL		m_bMoney ;
	BOOL		m_bResetEmoney ;
	BOOL		m_bResetMoney ;
	CRoleEffect	m_objEffect ;
	CPoint		m_ptEffect ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnConfirm();
	afx_msg void OnChangeEdtMoney();
	afx_msg void OnSetfocusEdtMoney();
	afx_msg void OnKillfocusEdtMoney();
	afx_msg void OnChangeEdtEmoney();
	afx_msg void OnKillfocusEdtEmoney();
	afx_msg void OnSetfocusEdtEmoney();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsDonateProbe ;
};

#endif
