#if !defined(AFX_DLGEIDOLONSAC_H__INCLUDED_)
#define AFX_DLGEIDOLONSAC_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyGrid.h"

class CDlgEidolonSac : public CMyDialog
{
public:
	CDlgEidolonSac(CWnd* pParent = NULL);
	void Show(int x, int y);
	void SetLock(BOOL bLock);
	void ResetBrood();
	void ResetEggs();
private:
	int			m_nBroodAmount;
public:
	enum { IDD = 378 };
	CMyButton	m_BtnBatchHatch;
	CMyStatic	m_StaTitle1;
	CMyStatic	m_StaTitle2;
	CMyGrid		m_GriEggs;
	CMyGrid		m_GriBrood;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnGriBrood();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBatchHatch();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEidolonSacProbe ;
};

#endif
