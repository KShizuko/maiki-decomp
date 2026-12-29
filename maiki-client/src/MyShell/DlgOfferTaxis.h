#if !defined(AFX_DLGOFFERTAXIS_H__INCLUDED_)
#define AFX_DLGOFFERTAXIS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyList.h"
#include "DlgFacState.h"
#include "DlgListPopup.h"

class CDlgOfferTaxis : public CMyDialog
{
public:
	CDlgOfferTaxis(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ShowTopList ( int nCategory, int nMode ) ;
	void	ShowMemberState () ;

public:
	enum { IDD = 489 };
	CDlgFacState	m_DlgFacState;
	CMyStatic	m_StaRoseRank;
	CMyButton	m_BtnMyEudemon;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyStatic	m_StaPosition4;
	CMyStatic	m_StaPosition3;
	CMyStatic	m_StaPosition2;
	CMyStatic	m_StaPosition1;
	CMyStatic	m_StaFeedback;
	CMyStatic	m_StaPersonal;
	CMyStatic	m_StaMinValue4;
	CMyStatic	m_StaMinValue3;
	CMyStatic	m_StaMinValue2;
	CMyStatic	m_StaMinValue1;
	CMyStatic	m_StaMinTitle;
	CMyStatic	m_StaGuardMin;
	CMyStatic	m_StaContri5;
	CMyStatic	m_StaContri4;
	CMyStatic	m_StaContri3;
	CMyStatic	m_StaContri2;
	CMyStatic	m_StaContri1;
	CMyStatic	m_StaContriValue5;
	CMyStatic	m_StaContriValue4;
	CMyStatic	m_StaContriValue3;
	CMyStatic	m_StaContriValue2;
	CMyStatic	m_StaContriValue1;
	CMyStatic	m_StaRankTip;
	CMyStatic	m_StaRankTitle;
	CMyStatic	m_StaContriText;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaIdentityText;
	CMyStatic	m_StaIdentity;
	CMyStatic	m_StaContri;
	CMyStatic	m_StaNameText;
	CMyStatic	m_StaName;
	CMyStatic	m_StaColIdentity;
	CMyStatic	m_StaColContri;
	CMyStatic	m_StaColPos;
	CMyList		m_LstRank;
	CMyButton	m_BtnTotemBookIn;
	CMyButton	m_BtnCorpsInfo;
	CMyButton	m_BtnEudTotem;
	CMyButton	m_BtnHelp;
	CMyButton	m_Btn6A50;
	CMyStatic	m_StaColName;
	CMyStatic	m_StaLevelText;
	CMyStatic	m_StaLevel;
	CMyButton	m_BtnType;
	CMyButton	m_BtnHowGain;
	CMyButton	m_BtnClose;

	int		m_nPage ;
	int		m_nCategory ;
	int		m_nSel ;
	int		m_nMode ;
	CDlgListPopup	m_DlgType ;
	CMyStatic*	m_pStaGrid[2][4] ;
	CMyStatic*	m_pStaContri[5] ;
	CMyStatic*	m_pStaContriValue[5] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ResetPage ( int nMode ) ;
	BOOL	GetNextRank ( USHORT usRank, int nCategory, USHORT* pRank ) ;
	bool	GetLineInfo ( int nIndex, char* pszName ) ;
	void	ShowLineTip () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnHowGain();
	afx_msg void OnBtnType();
	afx_msg void OnBtnEudTotem();
	afx_msg void OnBtnCorpsInfo();
	afx_msg void OnBtnTotemBookIn();
	afx_msg void OnBtnMyEudemon();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgOfferTaxisProbe ;
};

#endif
