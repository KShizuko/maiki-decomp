#if !defined(AFX_DLGIDENTIFY_H__276DF337_1146_4A29_8B97_397D47C2BEF2__INCLUDED_)
#define AFX_DLGIDENTIFY_H__276DF337_1146_4A29_8B97_397D47C2BEF2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgIdentify : public CMyDialog
{
public:
	DWORD GetIdentifyItemId();
	void SetPickUpItemID( int nID );
	void SetType( int nType );
	virtual BOOL Show();
	CDlgIdentify(CWnd* pParent = NULL);
private:
	int					m_nPickUpItemID ;
	int					m_nType ;
	enum { IDD = 284 };
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgSword;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgGood;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaIdentMoney;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnImgGood();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgIdentifyProbe ;
	friend class CMyShellDlg ;
};

#endif
