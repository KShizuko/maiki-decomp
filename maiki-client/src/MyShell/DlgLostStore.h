#if !defined(AFX_DLGLOSTSTORE_H__INCLUDED_)
#define AFX_DLGLOSTSTORE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGrid.h"

const int LOSTSTORE_ROWS = 5 ;

class CDlgLostStore : public CMyDialog
{
public:
	CDlgLostStore(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();

public:
	enum { IDD = 662 };
	CMyButton	m_BtnPageU;
	CMyButton	m_BtnGet4;
	CMyButton	m_BtnGet3;
	CMyButton	m_BtnGet2;
	CMyButton	m_BtnGet1;
	CMyButton	m_BtnGet0;
	CMyButton	m_BtnPageD;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCloseX;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaName0;
	CMyImage	m_ImgBack4;
	CMyImage	m_ImgBack3;
	CMyImage	m_ImgBack2;
	CMyImage	m_ImgBack1;
	CMyImage	m_ImgBack0;
	CMyGrid		m_GridItem;
	CMyButton*	m_pBtnGet[LOSTSTORE_ROWS] ;
	CMyStatic*	m_pStaName[LOSTSTORE_ROWS] ;
	CMyImage*	m_pImgBack[LOSTSTORE_ROWS] ;
	int			m_nData79F4 ;
	int			m_nPage ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearRows		();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageD();
	afx_msg void OnBtnPageU();
	DECLARE_MESSAGE_MAP()

	friend struct DlgLostStoreProbe ;
};

#endif
