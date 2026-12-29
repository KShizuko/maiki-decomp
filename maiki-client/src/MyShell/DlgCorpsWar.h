#if !defined(AFX_DLGCORPSWAR_H__INCLUDED_)
#define AFX_DLGCORPSWAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "MyList.h"
#include "MyEdit.h"
#include "MySlider.h"
#include "MyScrollButton.h"
#include "MyProgress.h"
#include <time.h>

enum
{
	CORPSWAR_TAB_GUIDE		= 0,
	CORPSWAR_TAB_CHANNEL	= 1,
	CORPSWAR_TAB_PK			= 2,
	CORPSWAR_TAB_CONTRIBUTE	= 3,
	CORPSWAR_TAB_ATTENDEE	= 4,
	CORPSWAR_TAB_EXIT		= 5,
	CORPSWAR_TAB_AMOUNT		= 6,
};

class CDlgCorpsWar : public CMyDialog
{
public:
	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();
	void Refresh();
	void RefreshInfo();
	void FillList();
	CDlgCorpsWar(CWnd* pParent = NULL);

	enum { IDD = 626 };
	CMySlider	m_SliGuide;
	CMyList	m_LstGuide;
	CMyEdit	m_EditChannel;
	CMySlider	m_SliChannel;
	CMyScrollButton	m_BtnChannelUp;
	CMyScrollButton	m_BtnChannelDown;
	CMyButton	m_BtnNextTime;
	CMyStatic	m_StaResult;
	CMyStatic	m_StaDefTitle;
	CMyStatic	m_StaDef5;
	CMyStatic	m_StaDef4;
	CMyStatic	m_StaDef3;
	CMyStatic	m_StaDef2;
	CMyStatic	m_StaDef1;
	CMyStatic	m_StaDefender;
	CMyStatic	m_StaAttendee;
	CMyStatic	m_StaAtkTitle;
	CMyStatic	m_StaAtk5;
	CMyStatic	m_StaAtk4;
	CMyStatic	m_StaAtk3;
	CMyStatic	m_StaAtk2;
	CMyStatic	m_StaAtk1;
	CMyStatic	m_StaInvader;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMySlider	m_SliRank;
	CMyStatic	m_StaListTitle;
	CMyList	m_LstRank;
	CMyCheck	m_ChkExit;
	CMyCheck	m_ChkGuide;
	CMyCheck	m_ChkChannel;
	CMyCheck	m_ChkContribute;
	CMyCheck	m_ChkPk;
	CMyCheck	m_ChkAttendee;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaShieldInfo;
	CMyStatic	m_StaPoleInfo;
	CMyStatic	m_StaKillUnit;
	CMyStatic	m_StaPotency;
	CMyStatic	m_StaCountDown;
	CMyStatic	m_StaLand;
	CMyStatic	m_StaLandLabel;
	CMyStatic	m_StaLeader;
	CMyStatic	m_StaLeaderLabel;
	CMyStatic	m_StaPole;
	CMyStatic	m_StaPoleLabel;
	CMyStatic	m_StaMinor;
	CMyStatic	m_StaMain;
	CMyStatic	m_StaKill;
	CMyStatic	m_StaKillLabel;
	CMyStatic	m_StaGold;
	CMyStatic	m_StaGoldLabel;
	CMyStatic	m_StaPerson;
	CMyStatic	m_StaDefLabel;
	CMyStatic	m_StaAtkLabel;
	CMyStatic	m_StaDefAmount;
	CMyStatic	m_StaAtkAmount;
	CMyStatic	m_StaAttendeeLabel;
	CMyProgress	m_PrgShield;
	CMyProgress	m_PrgPole;
	CMySlider	m_SliData58A8;
	CMyScrollButton	m_BtnData59A0;
	CMyScrollButton	m_BtnData5A3C;
	DWORD		m_dwColorAtk;
	DWORD		m_dwColorDef;
	DWORD		m_dwColorText;
	int			m_nMapX;
	int			m_nMapY;
	int			m_nMapWidth;
	int			m_nMapHeight;
	int			m_nTab;
	CMyCheck*	m_pChkTab[CORPSWAR_TAB_AMOUNT];
	CMyStatic*	m_pStaDef[5];
	CMyStatic*	m_pStaAtk[5];
	int			m_nPage;
	struct tm*	m_pNextTime;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ClearInfo();
	void ClearPage();
	void SetTab(int nTab);

	virtual BOOL OnInitDialog();
	afx_msg void OnChkAttendee();
	afx_msg void OnChkPk();
	afx_msg void OnChkContribute();
	afx_msg void OnChkChannel();
	afx_msg void OnChkGuide();
	afx_msg void OnChkExit();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsWarProbe ;
};

#endif
