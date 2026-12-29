#if !defined(AFX_DLGFAMILYPRIZE_H__INCLUDED_)
#define AFX_DLGFAMILYPRIZE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

class CDlgFamilyPrize : public CMyDialog
{
public:
	CDlgFamilyPrize(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode		( int nMode );

public:
	enum { IDD = 684 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip;
	CMyImage	m_ImgItem2;
	CMyImage	m_ImgItem1;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyPrizeProbe ;
};

#endif
