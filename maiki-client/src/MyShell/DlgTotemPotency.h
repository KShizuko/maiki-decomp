#if !defined(AFX_DLGTOTEMPOTENCY_H__INCLUDED_)
#define AFX_DLGTOTEMPOTENCY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgTotemPotency : public CMyDialog
{
public:
	CDlgTotemPotency(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL IsCaptureKey();

	void	SetEudemon		( OBJID idEudemon );
	OBJID	GetEudemon ()	{ return m_idEudemon ; }

public:
	enum { IDD = 496 };
	DWORD		m_dwTotemKey;
	OBJID		m_idEudemon;
	CMyStatic	m_StaNoFund;
	CMyStatic	m_StaCost;
	CMyStatic	m_StaCostLabel;
	CMyStatic	m_StaTip;
	CMyEdit		m_EdtPotency;
	CMyButton	m_BtnAuto;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnCancel();

protected:

	afx_msg void OnBtnOk();
	afx_msg void OnBtnAuto();
	afx_msg void OnBtnCancel();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTotemPotencyProbe ;
};

#endif
