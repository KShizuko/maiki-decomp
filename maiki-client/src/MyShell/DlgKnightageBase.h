#if !defined(AFX_DLGKNIGHTAGEBASE_H__13BFB863_C310_48A1_98BB_A285B516EEBC__INCLUDED_)
#define AFX_DLGKNIGHTAGEBASE_H__13BFB863_C310_48A1_98BB_A285B516EEBC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "mystatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgKnightageBase : public CMyDialog
{
public:
	void SetKnightBaseData();
	void ResetBaseData();
	void SetRankText();
	void SetOccupyData();
	void Show(int x,int y);
	CDlgKnightageBase(CWnd* pParent = NULL);
	enum { IDD = 308 };
	CMyButton	m_BtnTutorial;
	CMyStatic	m_Sta2239;
	CMyStatic	m_Sta1966;
	CMyImage	m_Img2433;
	CMyStatic	m_Sta1961;
	CMyImage	m_Img2430;
	CMyStatic	m_Sta1960;
	CMyStatic	m_Sta1949;
	CMyStatic	m_Sta2468;
	CMyStatic	m_Sta2466;
	CMyStatic	m_Sta2467;
	CMyButton	m_BtnDareOut;
	CMyStatic	m_Sta13E0;
	CMyStatic	m_Sta1530;
	CMyStatic	m_Sta1680;
	CMyStatic	m_Sta17D0;
	CMyStatic	m_Sta1920;
	CMyStatic	m_Sta1A70;
	CMyButton	m_BtnJoin;
	CMyStatic	m_Sta1947;
	CMyStatic	m_Sta1946;
	CMyStatic	m_Sta1945;
	CMyStatic	m_Sta1944;
	CMyStatic	m_Sta1943;
	CMyStatic	m_Sta1942;
	CMyStatic	m_Sta1941;
	CMyStatic	m_Sta1940;
	CMyStatic	m_Sta1939;
	CMyStatic	m_Sta1938;
	CMyStatic	m_Sta1937;
	CMyStatic	m_Sta1936;
	CMyStatic	m_Sta1935;
	CMyStatic	m_Sta1934;
	CMyButton	m_BtnEndow;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnEndow();
	afx_msg void OnBtnJoin();
	afx_msg void OnBtnDareOut();
	afx_msg void OnBtnTutorial();
	DECLARE_MESSAGE_MAP()

	friend struct DlgKnightageBaseProbe ;
};

#endif
