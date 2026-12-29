#if !defined(AFX_DLGCASTLEBUILD_H__INCLUDED_)
#define AFX_DLGCASTLEBUILD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"

class CDlgCastleBuild : public CMyDialog
{
public:
	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();
	void Refresh();
	CDlgCastleBuild(CWnd* pParent = NULL);

	enum { IDD = 624 };
	CMyStatic	m_StaCost;
	CMyStatic	m_StaCastleName;
	CMyImage	m_ImgRes3;
	CMyImage	m_ImgRes1;
	CMyImage	m_ImgRes2;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaRes3;
	CMyStatic	m_StaRes2;
	CMyStatic	m_StaRes1;
	CMyEdit		m_EditName;
	CMyButton	m_BtnConfirm;
	__int64		m_i64CostMoney;
	DWORD		m_dwCostEmoney;
	DWORD		m_dwCostData664C;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void ClearInfo();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleBuildProbe ;
};

#endif
