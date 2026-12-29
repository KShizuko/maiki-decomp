#if !defined(AFX_DLGTODOSUMMARY_H__INCLUDED_)
#define AFX_DLGTODOSUMMARY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGameDataImp.h"

class CDlgToDoSummary : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	CDlgToDoSummary(CWnd* pParent = NULL);

	enum { IDD = 622 };
	CMyStatic	m_StaItem8;
	CMyStatic	m_StaItem7;
	CMyStatic	m_StaItem6;
	CMyButton	m_BtnImg8;
	CMyButton	m_BtnImg7;
	CMyButton	m_BtnImg6;
	CMyStatic	m_StaMore;
	CMyImage	m_ImgMore;
	CMyStatic	m_StaItem5;
	CMyStatic	m_StaItem4;
	CMyStatic	m_StaItem3;
	CMyStatic	m_StaItem2;
	CMyStatic	m_StaItem1;
	CMyButton	m_BtnImg5;
	CMyButton	m_BtnImg4;
	CMyButton	m_BtnImg3;
	CMyButton	m_BtnImg2;
	CMyButton	m_BtnImg1;
	CMyButton	m_BtnMore;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic*	m_pStaItem[8] ;
	CMyButton*	m_pBtnImg[8] ;
	DWORD		m_dwColorDone ;
	DWORD		m_dwColorOpen ;
	DWORD		m_dwColorShut ;
	VEC_INSTRUCTINFO	m_setInfo ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ResetList();
	void FillInfo(VEC_INSTRUCTINFO& setInfo);

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnMore();
	DECLARE_MESSAGE_MAP()

	friend struct DlgToDoSummaryProbe ;
};

#endif
