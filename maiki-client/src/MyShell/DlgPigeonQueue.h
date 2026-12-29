#if !defined(AFX_DLGPIGEONQUEUE_H__INCLUDED_)
#define AFX_DLGPIGEONQUEUE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"

class CDlgPigeonQueue : public CMyDialog
{
public:
	CDlgPigeonQueue(CWnd* pParent = NULL);
	virtual BOOL Show();
	WORD GetUrgentRow()	{ return m_usUrgentRow ; }
	void SetHaveList( BOOL bHaveList )	{ m_bHaveList = bHaveList ; }
	void SetResetOnPage( DWORD dwReset )	{ m_dwResetOnPage = dwReset ; }
	void ShowQueue();
	void SetMode( BYTE btMode )	{ m_btMode = btMode ; }
	void ApplyMode();
	WORD GetPage()	{ return m_usPage ; }
	void SetPage( WORD usPage );
	BYTE GetState()	{ return m_btState ; }
	void HideRows();
	void ShowVipFree();
	void Refresh();
	afx_msg void OnChkAdQueue();
	afx_msg void OnChkMyAd();

	BYTE				m_btMode ;
	BYTE				m_btState ;
	BYTE				m_btAdNo ;
private:
	void Urgent( WORD usCost );

	CMyButton*			m_pBtnUrgent[20] ;
	CMyButton*			m_pBtnContact[10] ;
	CMyStatic*			m_pStaRow[20] ;
	WORD				m_usPage ;
	WORD				m_usUrgentRow ;
	DWORD				m_dwResetOnPage ;
	BOOL				m_bHaveList ;
	DWORD				m_dw118 ;
public:
	DWORD				m_dwData1BC ;

	enum { IDD = 447 };
	CMyStatic	m_StaVipFree;
	CMyButton	m_BtnDown2;
	CMyButton	m_BtnUp2;
	CMyStatic	m_StaAnnounced;
	CMyButton	m_BtnContact9;
	CMyButton	m_BtnContact8;
	CMyButton	m_BtnContact7;
	CMyButton	m_BtnContact6;
	CMyButton	m_BtnContact5;
	CMyButton	m_BtnContact4;
	CMyButton	m_BtnContact3;
	CMyButton	m_BtnContact2;
	CMyButton	m_BtnContact1;
	CMyButton	m_BtnContact0;
	CMyCheck	m_ChkAdQueue;
	CMyCheck	m_ChkMyAd;
	CMyCheck	m_ChkAdPublish;
	CMyCheck	m_ChkMyPublish;
	CMyStatic	m_StaNoMsg;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta2285;
	CMyStatic	m_Sta2284;
	CMyStatic	m_Sta2283;
	CMyStatic	m_Sta2282;
	CMyStatic	m_Sta2281;
	CMyStatic	m_Sta2280;
	CMyStatic	m_Sta2279;
	CMyStatic	m_Sta2296;
	CMyStatic	m_Sta2278;
	CMyStatic	m_Sta2295;
	CMyStatic	m_Sta2294;
	CMyStatic	m_Sta2293;
	CMyStatic	m_Sta2292;
	CMyStatic	m_Sta2291;
	CMyStatic	m_Sta2290;
	CMyStatic	m_Sta2289;
	CMyStatic	m_Sta2288;
	CMyStatic	m_Sta2287;
	CMyStatic	m_Sta2286;
	CMyStatic	m_Sta2277;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnUrgent9_20;
	CMyButton	m_BtnUrgent9_5;
	CMyButton	m_BtnUrgent8_20;
	CMyButton	m_BtnUrgent8_5;
	CMyButton	m_BtnUrgent7_20;
	CMyButton	m_BtnUrgent7_5;
	CMyButton	m_BtnUrgent6_20;
	CMyButton	m_BtnUrgent5_20;
	CMyButton	m_BtnUrgent6_5;
	CMyButton	m_BtnUrgent5_5;
	CMyButton	m_BtnUrgent4_20;
	CMyButton	m_BtnUrgent4_5;
	CMyButton	m_BtnUrgent3_20;
	CMyButton	m_BtnUrgent3_5;
	CMyButton	m_BtnUrgent2_20;
	CMyButton	m_BtnUrgent2_5;
	CMyButton	m_BtnUrgent1_20;
	CMyButton	m_BtnUrgent1_5;
	CMyButton	m_BtnUrgent0_20;
	CMyButton	m_BtnUrgent0_5;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnUrgent0_5();
	afx_msg void OnBtnUrgent0_20();
	afx_msg void OnBtnUrgent1_5();
	afx_msg void OnBtnUrgent1_20();
	afx_msg void OnBtnUrgent2_5();
	afx_msg void OnBtnUrgent2_20();
	afx_msg void OnBtnUrgent3_5();
	afx_msg void OnBtnUrgent3_20();
	afx_msg void OnBtnUrgent4_5();
	afx_msg void OnBtnUrgent4_20();
	afx_msg void OnBtnUrgent5_5();
	afx_msg void OnBtnUrgent5_20();
	afx_msg void OnBtnUrgent6_5();
	afx_msg void OnBtnUrgent6_20();
	afx_msg void OnBtnUrgent7_5();
	afx_msg void OnBtnUrgent7_20();
	afx_msg void OnBtnUrgent8_5();
	afx_msg void OnBtnUrgent8_20();
	afx_msg void OnBtnUrgent9_5();
	afx_msg void OnBtnUrgent9_20();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnUp();
	afx_msg void OnChkAdPublish();
	afx_msg void OnChkMyPublish();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPigeonQueueProbe ;
};

#endif
