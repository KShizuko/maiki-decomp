#if !defined(AFX_DLGSYNOFFICER_H__INCLUDED_)
#define AFX_DLGSYNOFFICER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyList.h"
#include "MyButton.h"

class CDlgSynOfficer : public CMyDialog
{
public:
	CDlgSynOfficer(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	USHORT	GetAssistantPos	();

public:
	enum { IDD = 520 };
	CMyStatic	m_StaPos;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLev;
	CMyList		m_LstOfficer;
	CMyButton	m_BtnDismiss;
	CMyButton	m_BtnClose;
	OBJID		m_idOfficer;
	int			m_nSel;
	int			m_nMode;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDismiss();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSynOfficerProbe ;
};

#endif
