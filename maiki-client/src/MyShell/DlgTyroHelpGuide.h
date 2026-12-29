#if !defined(AFX_DLGTYROHELPGUIDE_H__INCLUDED_)
#define AFX_DLGTYROHELPGUIDE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyStatic.h"
#include "3DRoleData.h"

class CDlgTyroHelpGuide : public CDialog
{
public:
	CDlgTyroHelpGuide(CWnd* pParent = NULL);
	void Show ();
	void SetGuide ( OBJID idHelp, OBJID idGuide );
public:
	BOOL		m_bShow;
private:
	CPoint		m_Pnt;
	MonsterGuideInfo*	m_pGuideInfo;
	DWORD		m_dwData70;
	OBJID		m_idHelp;
public:
	enum { IDD = 457 };
	CMyButton	m_BtnClose;
	CMyStatic	m_StaText;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnMove(int x, int y);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTyroHelpGuideProbe ;
};

#endif
