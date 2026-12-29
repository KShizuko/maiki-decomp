#if !defined(AFX_DLGOFFLINEEXERCISE_H__INCLUDED_)
#define AFX_DLGOFFLINEEXERCISE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MySlider.h"

class CDlgOfflineExercise : public CMyDialog
{
public:
	CDlgOfflineExercise(CWnd* pParent = NULL);
	virtual BOOL Show();
	void OpenExercise( int nExeTime, int nBlessTime, BOOL bFlag );
	void SetExpResult( int nTable );
	int  GetExeTime();
private:
	void ClearPetNames();
	void RequestExp();

	int					m_nExeTime ;
	int					m_nPayTime ;
	int					m_nBlessTime ;
	DWORD				m_dwData78[2] ;
	CMyStatic*			m_pStaPetName[12] ;
	CMyStatic*			m_pStaPetExp[12] ;

public:
	enum { IDD = 439 };
	CMyStatic	m_StaPetName12;
	CMyStatic	m_StaPetName11;
	CMyStatic	m_StaPetName10;
	CMyStatic	m_StaPetName9;
	CMyStatic	m_StaPetExp12;
	CMyStatic	m_StaPetExp11;
	CMyStatic	m_StaPetExp10;
	CMyStatic	m_StaPetExp9;
	CMyStatic	m_StaResult3;
	CMyStatic	m_StaSlideBg;
	CMyStatic	m_StaResult2;
	CMyStatic	m_StaBlessCost;
	CMyStatic	m_StaBless;
	CMyStatic	m_StaBlessMoney;
	CMyStatic	m_StaLine;
	CMyStatic	m_StaTitle;
	CMySlider	m_SliderTime;
	CMyStatic	m_StaResult1;
	CMyStatic	m_StaTimeAdjust;
	CMyStatic	m_StaBalance;
	CMyStatic	m_StaBalanceBg;
	CMyStatic	m_StaCost;
	CMyStatic	m_StaCostBg;
	CMyStatic	m_StaMoney1;
	CMyStatic	m_StaMoney2;
	CMyStatic	m_StaTime;
	CMyStatic	m_StaTimeBg;
	CMyStatic	m_StaHeroExp;
	CMyStatic	m_StaHero;
	CMyStatic	m_StaPetExp1;
	CMyStatic	m_StaPetExp2;
	CMyStatic	m_StaPetExp3;
	CMyStatic	m_StaPetExp4;
	CMyStatic	m_StaPetExp5;
	CMyStatic	m_StaPetExp6;
	CMyStatic	m_StaPetExp7;
	CMyStatic	m_StaPetExp8;
	CMyStatic	m_StaPetName1;
	CMyStatic	m_StaPetName2;
	CMyStatic	m_StaPetName3;
	CMyStatic	m_StaPetName4;
	CMyStatic	m_StaPetName5;
	CMyStatic	m_StaPetName6;
	CMyStatic	m_StaPetName7;
	CMyStatic	m_StaPetName8;
	CMyStatic	m_StaClock;
	CMyButton	m_BtnTimeRight;
	CMyButton	m_BtnTimeLeft;
	CMyButton	m_BtnContinue;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnPay;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnPay();
	afx_msg void OnBtnContinue();
	afx_msg void OnBtnTimeLeft();
	afx_msg void OnBtnTimeRight();
	DECLARE_MESSAGE_MAP()

	friend struct DlgOfflineExerciseProbe ;
};

#endif
