#if !defined(AFX_DLGCASTLEMANAGE_H__INCLUDED_)
#define AFX_DLGCASTLEMANAGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "DlgCastleBuildingInfo.h"
#include "DlgCastleDecoration.h"

const int	CASTLEMANAGE_TABS		= 3 ;
enum { CASTLEMANAGE_TAB_CASTLE = 0, CASTLEMANAGE_TAB_BUILDING = 1, CASTLEMANAGE_TAB_DECORATION = 2 };
const int	CASTLEMANAGE_KIND_BASE	= 999 ;

class CDlgCastleManage : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	void SelectTab(int nTab);
	bool IsDecorationBuy();
	CDlgCastleManage(CWnd* pParent = NULL);

	enum { IDD = 627 };
	CDlgCastleBuildingInfo	m_DlgCastleBuildingInfo;
	CDlgCastleDecoration	m_DlgCastleDecoration;
	CMyStatic	m_StaBuildTodayTx;
	CMyStatic	m_StaBuildToday;
	CMyStatic	m_StaOwnerPotency;
	CMyStatic	m_StaLineBg;
	CMyButton	m_BtnNext;
	CMyStatic	m_StaDecoMaxTx;
	CMyStatic	m_StaDecoMax;
	CMyStatic	m_StaDecoTotalTx;
	CMyStatic	m_StaDecoTotal;
	CMyStatic	m_StaDecoKindChoiceTx;
	CMyStatic	m_StaDecoKindChoice;
	CMyStatic	m_StaDecoKindPlacedTx;
	CMyStatic	m_StaDecoKindPlaced;
	CMyStatic	m_StaDecoPlacedTx;
	CMyStatic	m_StaDecoPlaced;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnUpgrade;
	CMyStatic	m_StaLine3;
	CMyStatic	m_StaLine2;
	CMyStatic	m_StaLine1;
	CMyStatic	m_StaSatisfyAmountTx;
	CMyStatic	m_StaSatisfyAmount;
	CMyStatic	m_StaBaseAmountTx;
	CMyStatic	m_StaBaseAmount;
	CMyStatic	m_StaHouseAmountTx;
	CMyStatic	m_StaHouseAmount;
	CMyStatic	m_StaFoodMaxTx;
	CMyStatic	m_StaFoodTx;
	CMyStatic	m_StaFarmAmount;
	CMyStatic	m_StaFarmAmountTx;
	CMyStatic	m_StaSatisfyTx;
	CMyStatic	m_StaPopulationTx;
	CMyStatic	m_StaPopStateTx;
	CMyStatic	m_StaLevelTx;
	CMyStatic	m_StaUpgradableTx;
	CMyStatic	m_StaUpgradable;
	CMyStatic	m_StaBuildingTotalTx;
	CMyStatic	m_StaBuildingTotal;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaFoodMax;
	CMyStatic	m_StaFood;
	CMyStatic	m_StaSatisfy;
	CMyStatic	m_StaPopState;
	CMyStatic	m_StaPopulation;
	CMyStatic	m_StaCastleName;
	CMyStatic	m_StaLevel;
	CMyCheck	m_ChkDecoration;
	CMyCheck	m_ChkOverview;
	CMyCheck	m_ChkBuilding;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnRename;
	CMyCheck*	m_pChkTab[CASTLEMANAGE_TABS];
	int			m_nTab;
	DWORD		m_dwColorValue;
	DWORD		m_dwColorLabel;
	DWORD		m_dwColorUnused;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ShowPage();
	void ShowCastle();
	void ClearCastle();
	void SetCheck(int nTab);
	void EnablePage(bool bEnable);
	void ShowCastleInfo();
	int GetUpgradableAmount();
	int GetObjAmountByKind(int nKind);
	int GetUnitTypeAmount();
	OBJID GetPopStateStr();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnRename();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkBuilding();
	afx_msg void OnChkOverview();
	afx_msg void OnChkDecoration();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnUpgrade();
	afx_msg void OnBtnNext();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleManageProbe ;
};

#endif
