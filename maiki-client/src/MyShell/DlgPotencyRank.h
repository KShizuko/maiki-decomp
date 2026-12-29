#if !defined(AFX_DLGPOTENCYRANK_H__INCLUDED_)
#define AFX_DLGPOTENCYRANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgPotencyRank : public CMyDialog
{
public:
	CDlgPotencyRank(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetData ( DWORD dwData ) ;

	DWORD		m_dwData ;
	enum { IDD = 470 };
	CMyStatic	m_Sta2421;
	CMyStatic	m_Sta1481;
	CMyStatic	m_Sta1480;
	CMyStatic	m_Sta1479;
	CMyStatic	m_Sta1478;
	CMyStatic	m_Sta1485;
	CMyStatic	m_Sta1486;
	CMyStatic	m_Sta1487;
	CMyStatic	m_Sta1484;
	CMyStatic	m_Sta1483;
	CMyStatic	m_Sta1482;
	CMyButton	m_Btn1180;
	CMyButton	m_Btn1113;
	CMyButton	m_Btn2234;
	CMyStatic	m_Sta1459;
	CMyStatic	m_Sta1458;
	CMyStatic	m_Sta1457;
	CMyStatic	m_Sta1468;
	CMyStatic	m_Sta1467;
	CMyStatic	m_Sta1466;
	CMyStatic	m_Sta1465;
	CMyStatic	m_Sta1464;
	CMyStatic	m_Sta1463;
	CMyStatic	m_Sta1462;
	CMyStatic	m_Sta1461;
	CMyStatic	m_Sta1477;
	CMyStatic	m_Sta1476;
	CMyStatic	m_Sta1475;
	CMyStatic	m_Sta1474;
	CMyStatic	m_Sta1473;
	CMyStatic	m_Sta1472;
	CMyStatic	m_Sta1471;
	CMyStatic	m_Sta1470;
	CMyStatic	m_Sta1469;
	CMyStatic	m_Sta2337;
	CMyStatic*	m_pStaRank[9] ;
	CMyStatic*	m_pStaPotency[9] ;

	public:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	Reset () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPotencyRankProbe ;
};

#endif
