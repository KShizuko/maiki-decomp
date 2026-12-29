#if !defined(AFX_DLGBATTLEHINT_H__INCLUDED_)
#define AFX_DLGBATTLEHINT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyProgress.h"

class CDlgBattleHint : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	CDlgBattleHint(CWnd* pParent = NULL);

	enum { IDD = 636 };
	CMyStatic	m_StaTime;
	CMyImage	m_ImgBg;
	CMyStatic	m_StaPotency;
	CMyProgress	m_PrgTime;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
