#if !defined(AFX_DLGCOACHTIP_H__INCLUDED_)
#define AFX_DLGCOACHTIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "RoleEffect.h"

class CDlgCoachTip : public CMyDialog
{
public:
	CDlgCoachTip(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	ShowEffect		();

public:
	enum { IDD = 655 };
	CMyButton	m_BtnEffect;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CRoleEffect	m_objEffect;
	DWORD		m_dwShowTime;
	DWORD		m_dwShowSpan;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCoachTipProbe ;
};

#endif
