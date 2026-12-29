#if !defined(AFX_DLGBOOTHTARGET_H__INCLUDED_)
#define AFX_DLGBOOTHTARGET_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include <string>
#include <vector>
#include "3DRoleDataEx.h"

struct FEATUREHUB_ENTRY08 ;

struct BOOTH_TARGET
{
	FEATUREHUB_ENTRY08*		pEntry ;
	const MarketTargetInfo*	pInfo ;
};

class CDlgBoothTarget : public CMyDialog
{
public:
	CDlgBoothTarget(CWnd* pParent = NULL);

	virtual BOOL Show();

	void Refresh();

protected:
	void ShowList();

	DWORD					m_dwDataE0 ;
	std::string				m_strDataE4 ;
	DWORD					m_dwDataF4 ;
	DWORD					m_dwDataF8 ;
public:
	int						m_nPosX ;
	int						m_nPosY ;
	std::string				m_strName ;
protected:
	std::vector<BOOTH_TARGET>	m_setTarget ;
	int						m_nPage ;
	int						m_nLastPage ;
	DWORD					m_dwData12C ;
	BOOL					m_bPressed ;
public:
	enum { IDD = 606 };
	CMyButton	m_BtnNext;
	CMyButton	m_BtnPrev;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgList;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothTargetProbe ;
};

#endif
