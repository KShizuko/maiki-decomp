#if !defined(AFX_DLGTELEPORTTIMER_H__INCLUDED_)
#define AFX_DLGTELEPORTTIMER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyProgress.h"

class CDlgTeleportTimer : public CMyDialog
{
public:
	CDlgTeleportTimer(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Start			( int nSeconds );

public:
	DWORD		m_dwEndTime ;
	BOOL		m_bWarned ;
	enum { IDD = 647 };
	CMyStatic	m_StaBar;
	CMyProgress	m_PrgTime;
	CMyImage	m_ImgCountdown;
	CMyButton	m_BtnReturn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnReturn();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeleportTimerProbe ;
};

#endif
