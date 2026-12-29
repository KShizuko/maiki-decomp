#if !defined(AFX_DLGSTAROFFER_H__INCLUDED_)
#define AFX_DLGSTAROFFER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgStarOffer : public CMyDialog
{
public:
	CDlgStarOffer(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetProgress	( int nProgress );

public:
	enum { IDD = 667 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaText;
	CMyButton	m_BtnOffer;
	CMyButton	m_BtnRefuse;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOffer();
	afx_msg void OnBtnRefuse();
	DECLARE_MESSAGE_MAP()

	friend struct DlgStarOfferProbe ;
};

#endif
