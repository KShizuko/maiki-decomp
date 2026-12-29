#if !defined(AFX_DLGFAMILYMAPS2_H__INCLUDED_)
#define AFX_DLGFAMILYMAPS2_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"

class CDlgFamilyMaps2 : public CMyDialog
{
public:
	CDlgFamilyMaps2(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	Reset			();
	void	SetTab			( int nTab );

public:
	enum { IDD = 502 };
	CMyStatic	m_StaState10;
	CMyStatic	m_StaState9;
	CMyStatic	m_StaState8;
	CMyStatic	m_StaState7;
	CMyStatic	m_StaState6;
	CMyStatic	m_StaState5;
	CMyStatic	m_StaState4;
	CMyStatic	m_StaState3;
	CMyStatic	m_StaState2;
	CMyStatic	m_StaState1;
	CMyStatic	m_StaState0;
	CMyButton	m_BtnEnter10;
	CMyButton	m_BtnEnter9;
	CMyButton	m_BtnEnter8;
	CMyButton	m_BtnEnter7;
	CMyButton	m_BtnEnter6;
	CMyButton	m_BtnEnter5;
	CMyButton	m_BtnEnter4;
	CMyButton	m_BtnEnter3;
	CMyButton	m_BtnEnter2;
	CMyButton	m_BtnEnter1;
	CMyButton	m_BtnEnter0;
	CMyButton	m_BtnHortation;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_Sta2514;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta2527;
	CMyStatic	m_Sta2526;
	CMyStatic	m_Sta2525;
	CMyStatic	m_Sta2524;
	CMyStatic	m_Sta2523;
	CMyStatic	m_Sta2522;
	CMyStatic	m_Sta2521;
	CMyStatic	m_Sta2520;
	CMyStatic	m_Sta2519;
	CMyStatic	m_Sta2518;
	CMyStatic	m_Sta2517;
	CMyStatic	m_Sta2516;
	CMyStatic	m_Sta2533;
	CMyStatic	m_Sta2532;
	CMyStatic	m_Sta2531;
	CMyStatic	m_Sta2530;
	CMyStatic	m_Sta2529;
	CMyStatic	m_Sta2528;
	CMyStatic	m_Sta2507;
	CMyStatic	m_Sta2515;
	CMyStatic	m_Sta2509;
	CMyStatic	m_Sta2508;
	CMyStatic	m_Sta2506;
	CMyStatic	m_Sta2505;
	CMyStatic	m_Sta2504;
	CMyStatic	m_Sta2503;
	CMyStatic	m_Sta2502;
	CMyStatic	m_Sta2501;
	CMyStatic	m_Sta2499;
	CMyStatic	m_Sta2513;
	CMyStatic	m_Sta2512;
	CMyStatic	m_Sta2511;
	CMyStatic	m_Sta2510;
	CMyStatic	m_Sta2498;
	CMyCheck	m_ChkOccupy;
	CMyCheck	m_ChkLucre;
	CMyCheck	m_ChkCircs;
	CMyButton	m_BtnPageUp;

	CMyStatic*	m_pStaMap4[3][5];
	CMyStatic*	m_pStaMap5[3][6];
	CMyStatic*	m_pStaState[11];
	CMyButton*	m_pBtnEnter[11];
	CMyCheck*	m_pChkTab[3];

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnPageUp();
	afx_msg void OnChkCircs();
	afx_msg void OnChkLucre();
	afx_msg void OnChkOccupy();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyMaps2Probe ;
};

#endif
