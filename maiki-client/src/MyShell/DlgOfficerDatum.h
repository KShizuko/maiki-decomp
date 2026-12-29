#if !defined(AFX_DLGOFFICERDATUM_H__INCLUDED_)
#define AFX_DLGOFFICERDATUM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>

class CDlgOfficerDatum : public CMyDialog
{
public:
	CDlgOfficerDatum(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	Refresh			();

protected:
	void	ClearRows		();
	BOOL	GetReachInfo	( USHORT usHeroRank, int nMode, USHORT usRank, int* pResult );

public:
	enum { IDD = 523 };
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaLevelTip;
	CMyStatic	m_StaHeadShare;
	CMyStatic	m_StaHeadName;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName10;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaShare9;
	CMyStatic	m_StaShare8;
	CMyStatic	m_StaShare7;
	CMyStatic	m_StaShare6;
	CMyStatic	m_StaShare5;
	CMyStatic	m_StaShare4;
	CMyStatic	m_StaShare3;
	CMyStatic	m_StaShare2;
	CMyStatic	m_StaShare10;
	CMyStatic	m_StaShare1;
	CMyStatic	m_StaHeadNote;
	CMyStatic	m_StaHeadNum;
	CMyStatic	m_StaNum9;
	CMyStatic	m_StaNum8;
	CMyStatic	m_StaNum7;
	CMyStatic	m_StaNum6;
	CMyStatic	m_StaNum5;
	CMyStatic	m_StaNum4;
	CMyStatic	m_StaNum3;
	CMyStatic	m_StaNum2;
	CMyStatic	m_StaNum10;
	CMyStatic	m_StaNum1;
	CMyButton	m_BtnReach9;
	CMyButton	m_BtnReach8;
	CMyButton	m_BtnReach7;
	CMyButton	m_BtnReach6;
	CMyButton	m_BtnReach5;
	CMyButton	m_BtnReach4;
	CMyButton	m_BtnReach3;
	CMyButton	m_BtnReach2;
	CMyButton	m_BtnReach10;
	CMyButton	m_BtnReach1;
	CMyButton	m_BtnMoreInfo;
	CMyButton	m_BtnRequest9;
	CMyButton	m_BtnRequest8;
	CMyButton	m_BtnRequest7;
	CMyButton	m_BtnRequest6;
	CMyButton	m_BtnRequest5;
	CMyButton	m_BtnRequest4;
	CMyButton	m_BtnRequest3;
	CMyButton	m_BtnRequest2;
	CMyButton	m_BtnRequest10;
	CMyButton	m_BtnRequest1;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnVacant9;
	CMyButton	m_BtnVacant8;
	CMyButton	m_BtnVacant7;
	CMyButton	m_BtnVacant6;
	CMyButton	m_BtnVacant5;
	CMyButton	m_BtnVacant4;
	CMyButton	m_BtnVacant3;
	CMyButton	m_BtnVacant2;
	CMyButton	m_BtnVacant10;
	CMyButton	m_BtnVacant1;

	CMyStatic*	m_pStaName[10];
	CMyStatic*	m_pStaNum[10];
	CMyStatic*	m_pStaShare[10];
	CMyButton*	m_pBtnReach[10];
	CMyButton*	m_pBtnVacant[10];
	CMyButton*	m_pBtnRequest[10];
	std::string	m_strReachTip[10];
	std::string	m_strVacantTip[10];
	std::string	m_strRequestTip[10];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnMoreInfo();
	DECLARE_MESSAGE_MAP()

	friend struct DlgOfficerDatumProbe ;
};

#endif
