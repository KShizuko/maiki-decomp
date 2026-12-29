#if !defined(AFX_DLGSETUP_MONSTER_H__INCLUDED_)
#define AFX_DLGSETUP_MONSTER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyCheck.h"
#include "MyStatic.h"

class CDlgSetup_Monster : public CMyDialog
{
public:
	void ResetAttach () ;
	void SetAutoAttach ( BOOL bAuto ) ;
	void Show(int x,int y);
	CDlgSetup_Monster(CWnd* pParent = NULL);

	enum { IDD = 441 };
	CMyStatic	m_StaManual;
	CMyCheck	m_ChkManual;
	CMyCheck	m_ChkAuto;
	CMyStatic	m_StaAuto;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnChkAuto();
	afx_msg void OnChkManual();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSetupMonsterProbe ;
};

#endif
