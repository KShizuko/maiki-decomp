#if !defined(AFX_DLGCASTLEMAPBUY_H__INCLUDED_)
#define AFX_DLGCASTLEMAPBUY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgCastleMapBuy : public CMyDialog
{
public:
	virtual BOOL Show();
	void SetCastleMapInfo();
	CDlgCastleMapBuy(CWnd* pParent = NULL);

	enum { IDD = 633 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnInvest;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnEnterMain;
	CMyButton	m_BtnGiveUp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void DisableControls();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnGiveUp();
	afx_msg void OnBtnEnterMain();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnInvest();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleMapBuyProbe ;
};

#endif
