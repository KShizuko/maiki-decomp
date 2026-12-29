#if !defined(AFX_DLGFAMILYWARPRIZE_H__INCLUDED_)
#define AFX_DLGFAMILYWARPRIZE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"

class CDlgFamilyWarPrize : public CMyDialog
{
public:
	CDlgFamilyWarPrize(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	Reset			();
	void	SetTab			( int nTab );

public:
	enum { IDD = 503 };
	CMyButton	m_BtnHortation;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta2515;
	CMyStatic	m_Sta2498;
	CMyStatic	m_Sta2483;
	CMyStatic	m_Sta2473;
	CMyStatic	m_Sta2477;
	CMyStatic	m_Sta2476;
	CMyStatic	m_Sta2475;
	CMyStatic	m_Sta2474;
	CMyStatic	m_Sta2471;
	CMyStatic	m_Sta2466;
	CMyCheck	m_ChkOccupy;
	CMyCheck	m_ChkLucre;
	CMyCheck	m_ChkCircs;

	CMyStatic*	m_pStaPrize[2][5];
	CMyCheck*	m_pChkTab[3];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnChkCircs();
	afx_msg void OnChkLucre();
	afx_msg void OnChkOccupy();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyWarPrizeProbe ;
};

#endif
