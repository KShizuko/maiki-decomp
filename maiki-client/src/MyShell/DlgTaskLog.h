#if !defined(AFX_DLGTASKLOG_H__INCLUDED_)
#define AFX_DLGTASKLOG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <vector>
#include "MyDialog.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyEdit.h"
#include "MyList.h"
#include "MyStatic.h"
#include "RoleEffect.h"

class CDlgTaskLog : public CMyDialog
{
public:
	CDlgTaskLog(CWnd* pParent = NULL);
	virtual BOOL Show();
	void UpdateTaskList();
	bool SwitchFlash();
	void SetCurIndex( int nIndex );
private:
	void ShowEffect();
	void SetListFlash( int nIndex, bool bFlag );
	void SelectTask( int nIndex );
	void SetKindCheck( int nKind );

public:
	BYTE				m_btNewTask ;
	BYTE				m_byData61[3] ;
	DWORD				m_dwFlashTime ;
	bool				m_bFlash ;
	int					m_nCurIndex ;
private:
	CRoleEffect			m_objEffect ;
public:
private:
	int					m_nMode ;
	int					m_nKind ;
	std::vector<OBJID>	m_setTaskIndex ;
public:
	enum { IDD = 386 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyCheck	m_ChkLegend;
	CMyCheck	m_ChkNormal;
	CMyCheck	m_ChkAll;
	CMyCheck	m_ChkMercenary;
	CMyCheck	m_ChkRoyal;
	CMyCheck	m_ChkPotential;
	CMyCheck	m_ChkCurrent;
	CMyCheck	m_ChkComplete;
	CMyEdit		m_EdtInfo;
	CMyList		m_LstTask;
	CMyButton	m_BtnLevel;
	CMyButton	m_BtnName;
	CMyButton	m_BtnDifficulty;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnChkCurrent();
	afx_msg void OnChkComplete();
	afx_msg void OnChkPotential();
	afx_msg void OnChkAll();
	afx_msg void OnChkNormal();
	afx_msg void OnChkMercenary();
	afx_msg void OnChkLegend();
	afx_msg void OnChkRoyal();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskLogProbe ;
	friend class CMyShellDlg ;
};

#endif
