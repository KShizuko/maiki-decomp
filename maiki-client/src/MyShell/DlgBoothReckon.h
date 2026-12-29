#if !defined(AFX_DLGBOOTHRECKON_H__INCLUDED_)
#define AFX_DLGBOOTHRECKON_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>

class CBoothRecord ;

struct BOOTH_RECKON_LINE
{
	std::string		strName;
	DWORD			dwColor;
	std::string		strAddition;
};

class CDlgBoothReckon : public CMyDialog
{
public:
	CDlgBoothReckon(CWnd* pParent = NULL);
	virtual ~CDlgBoothReckon();

	virtual BOOL Show();

	void	Open			( int nState );
	void	Refresh			();
	void	RefreshCount	();
	int		GetRowAmount	( int nState );
	const char*	GetBgName	( int nState );
	void	ShowState		();

public:
	int			m_nState;
	int			m_nRows;
	int			m_nPage;
	int			m_nLastPage;
	CMyStatic*	m_pStaMoney[9];
	CMyStatic*	m_pStaName[9];
	CMyStatic*	m_pStaEmoney[9];
	CBoothRecord*	m_pRecord;
	BOOTH_RECKON_LINE	m_Line[9];

	enum { IDD = 597 };
	CMyStatic	m_StaRemoteMoney;
	CMyStatic	m_StaRemoteMoneyLabel;
	CMyStatic	m_StaRemoteEmoney;
	CMyStatic	m_StaRemoteEmoneyLabel;
	CMyStatic	m_StaRemoteView;
	CMyStatic	m_StaRemoteViewLabel;
	CMyStatic	m_StaLocalView;
	CMyStatic	m_StaLocalViewLabel;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaSoldLabel;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyStatic	m_StaMoney1;
	CMyStatic	m_StaMoney2;
	CMyStatic	m_StaMoney3;
	CMyStatic	m_StaMoney4;
	CMyStatic	m_StaMoney5;
	CMyStatic	m_StaMoney6;
	CMyStatic	m_StaMoney7;
	CMyStatic	m_StaMoney8;
	CMyStatic	m_StaMoney9;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaEmoney1;
	CMyStatic	m_StaEmoney2;
	CMyStatic	m_StaEmoney3;
	CMyStatic	m_StaEmoney4;
	CMyStatic	m_StaEmoney5;
	CMyStatic	m_StaEmoney6;
	CMyStatic	m_StaEmoney7;
	CMyStatic	m_StaEmoney8;
	CMyStatic	m_StaEmoney9;
	CMyStatic	m_StaTime;
	CMyStatic	m_StaTimeLabel;
	CMyStatic	m_StaMoneySum;
	CMyStatic	m_StaMoneySumLabel;
	CMyStatic	m_StaEmoneySum;
	CMyStatic	m_StaEmoneySumLabel;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaMoneyTitle;
	CMyStatic	m_StaNameTitle;
	CMyStatic	m_StaEmoneyTitle;
	CMyButton	m_BtnSold;
	CMyButton	m_BtnSelling;
	CMyButton	m_BtnConfirm;
	DWORD		m_dwData5180;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnSelling();
	afx_msg void OnBtnSold();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothReckonProbe ;
};

#endif
