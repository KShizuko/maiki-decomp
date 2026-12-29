#if !defined(AFX_DLGDELAY_H__INCLUDED_)
#define AFX_DLGDELAY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgDelay : public CMyDialog
{
public:
	CDlgDelay(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetType(int nType);
	void SetMode(int nMode);
	void ShowText(int nPosX, int nPosY, DWORD dwPass);

public:
	enum { IDD = 406 };
	CMyButton	m_BtnContinue;

private:
	DWORD		m_dwOpenTime;
	int			m_nSecond;
	int			m_nType;
	int			m_nMode;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnContinue();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgDelayProbe ;
};

#endif
