#if !defined(AFX_DLGSTONESHOP_H__INCLUDED_)
#define AFX_DLGSTONESHOP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyGrid.h"
#include "MyStatic.h"
#include "MyCheck.h"

class CItem ;

class CDlgStoneShop : public CMyDialog
{
public:
	CDlgStoneShop(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	OpenShop		( OBJID idNpc ) ;
	BOOL	GetMouseGrid	( int* pIndex ) ;
	void	RefreshGoods	( int nKind ) ;

protected:
	void	SetPageKind		( int nKind ) ;
	void	ShowGoods		( int nKind, int nBegin, int nEnd ) ;
	void	ShowRecommend	() ;
	void	CloseShop		() ;
	void	TurnPage		( int nKind, int nDir ) ;
	void	ShowPage		( int nDir ) ;
	void	ShowFirstPage	( int nKind ) ;

public:
	enum { IDD = 480 };
	CMyButton	m_BtnAuctionDepot;
	CMyButton	m_BtnWantedInfo;
	CMyButton	m_BtnSalePet;
	CMyButton	m_BtnRecruit;
	CMyButton	m_BtnBar4;
	CMyButton	m_BtnBar3;
	CMyButton	m_BtnBar2;
	CMyButton	m_BtnBar1;
	CMyGrid		m_GriRecommend3;
	CMyGrid		m_GriRecommend2;
	CMyGrid		m_GriRecommend1;
	CMyStatic	m_StaRecommend3;
	CMyStatic	m_StaRecommend2;
	CMyStatic	m_StaRecommend1;
	CMyStatic	m_StaPage;
	CMyGrid		m_GriGoods;
	CMyCheck	m_ChkItem;
	CMyCheck	m_ChkEquipment;
	CMyCheck	m_ChkEgg;
	CMyCheck	m_ChkAll;
	CMyButton	m_BtnPageRight;
	CMyButton	m_BtnPageLeft;
	CMyButton	m_BtnShopBar;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnBuyPet;
	CMyButton	m_BtnClose;
	CMyGrid*	m_pGriRecommend[3] ;
	CMyStatic*	m_pStaRecommend[3] ;
	CMyCheck*	m_pChkPage[4] ;
	int			m_nCurPage ;
	int			m_nPageAmount ;
	CItem*		m_pBuyItem ;
	int			m_nBuyAmount ;
	int			m_nPageEnd ;
	int			m_nPageKind ;
	DWORD		m_dwData164A8 ;
	DWORD		m_dwData164AC[6] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnChkItem();
	afx_msg void OnChkEgg();
	afx_msg void OnChkEquipment();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnBuyPet();
	afx_msg void OnBtnPageLeft();
	afx_msg void OnBtnPageRight();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnChkAll();
	afx_msg void OnBtnRecruit();
	afx_msg void OnBtnSalePet();
	afx_msg void OnBtnWantedInfo();
	afx_msg void OnBtnAuctionDepot();
	DECLARE_MESSAGE_MAP()

	friend struct DlgStoneShopProbe ;
};

#endif
