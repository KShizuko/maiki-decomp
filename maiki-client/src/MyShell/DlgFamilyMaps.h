#if !defined(AFX_DLGFAMILYMAPS_H__INCLUDED_)
#define AFX_DLGFAMILYMAPS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"

class CDlgFamilyMaps : public CMyDialog
{
public:
	CDlgFamilyMaps(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	Reset			();
	void	SetTab			( int nTab );

public:
	enum { IDD = 498 };
	CMyButton	m_BtnEnter8;
	CMyButton	m_BtnEnter7;
	CMyButton	m_BtnEnter6;
	CMyButton	m_BtnEnter5;
	CMyButton	m_BtnEnter4;
	CMyButton	m_BtnEnter3;
	CMyButton	m_BtnEnter2;
	CMyButton	m_BtnEnter1;
	CMyButton	m_BtnEnter0;
	CMyStatic	m_StaState8;
	CMyStatic	m_StaState7;
	CMyStatic	m_StaState6;
	CMyStatic	m_StaState5;
	CMyStatic	m_StaState4;
	CMyStatic	m_StaState3;
	CMyStatic	m_StaState2;
	CMyStatic	m_StaState1;
	CMyStatic	m_StaState0;
	CMyButton	m_BtnHortation;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnPageDown;
	CMyCheck	m_ChkCircs;
	CMyCheck	m_ChkOccupy;
	CMyCheck	m_ChkLucre;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta2483;
	CMyStatic	m_Sta2473;
	CMyStatic	m_Sta2466;
	CMyStatic	m_Sta2491;
	CMyStatic	m_Sta2490;
	CMyStatic	m_Sta2489;
	CMyStatic	m_Sta2488;
	CMyStatic	m_Sta2487;
	CMyStatic	m_Sta2486;
	CMyStatic	m_Sta2485;
	CMyStatic	m_Sta2484;
	CMyStatic	m_Sta2494;
	CMyStatic	m_Sta2495;
	CMyStatic	m_Sta2493;
	CMyStatic	m_Sta2492;
	CMyStatic	m_Sta2479;
	CMyStatic	m_Sta2478;
	CMyStatic	m_Sta2477;
	CMyStatic	m_Sta2476;
	CMyStatic	m_Sta2475;
	CMyStatic	m_Sta2474;
	CMyStatic	m_Sta2482;
	CMyStatic	m_Sta2481;
	CMyStatic	m_Sta2480;
	CMyStatic	m_Sta2471;
	CMyStatic	m_Sta2468;
	CMyStatic	m_Sta2470;
	CMyStatic	m_Sta2467;
	CMyStatic	m_Sta2472;
	CMyStatic	m_Sta2469;

	CMyButton*	m_pBtnEnter[9];
	CMyStatic*	m_pStaState[9];
	CMyStatic*	m_pStaMap1[3][2];
	CMyStatic*	m_pStaMap2[3][3];
	CMyStatic*	m_pStaMap3[3][4];
	CMyCheck*	m_pChkTab[3];

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnChkLucre();
	afx_msg void OnChkOccupy();
	afx_msg void OnChkCircs();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyMapsProbe ;
};

#endif
