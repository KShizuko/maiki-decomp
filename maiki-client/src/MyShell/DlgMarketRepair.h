#if !defined(AFX_DLGMARKETREPAIR_H__INCLUDED_)
#define AFX_DLGMARKETREPAIR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgMarketRepair : public CMyDialog
{
public:
	CDlgMarketRepair(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetRepairData( DWORD dwData );
	void SetPickUpItemID( OBJID idItem );
private:
	BOOL				m_bPriced ;
	enum { IDD = 407 };
	CMyEdit		m_EdtMoney;
	CMyImage	m_ImgMoney;
	CMyImage	m_ImgItemBk;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgItem;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	DWORD		m_dwRepairData ;
	OBJID		m_idItem ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnItem();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMarketRepairProbe ;
	friend class CMyShellDlg ;
};

#endif
