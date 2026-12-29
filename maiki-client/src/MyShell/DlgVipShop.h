#if !defined(AFX_DLGVIPSHOP_H__INCLUDED_)
#define AFX_DLGVIPSHOP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include <deque>

const int VIPSHOP_AMOUNT1 = 4 ;
const int VIPSHOP_AMOUNT2 = 6 ;

const OBJID VIPSHOP_ITEM_STAR12 = 813000 ;
const OBJID VIPSHOP_ITEM_STAR6 = 813001 ;
const OBJID VIPSHOP_ITEM_STAR19 = 813002 ;
const OBJID VIPSHOP_ITEM_EXP = 729032 ;

const int VIPSHOP_STATE_SOLD = 0 ;
const int VIPSHOP_STATE_OPEN = 1 ;
const int VIPSHOP_STATE_BARRED = 2 ;

struct VIPSHOP_FLY
{
	int		nX, nY ;
	double	dSpeedX ;
	double	dAddY ;
};

struct VIPSHOP_BUY
{
	int		nGroup ;
	int		nIndex ;
};

inline DWORD VipShopItemLev ( OBJID idItem )
{
	switch ( idItem )
	{
	case VIPSHOP_ITEM_STAR12:	return 100 ;
	case VIPSHOP_ITEM_EXP:		return 100 ;
	case VIPSHOP_ITEM_STAR6:	return 90 ;
	case VIPSHOP_ITEM_STAR19:	return 110 ;
	}
	return 0 ;
}

inline DWORD VipShopNeedLev ( int nGroup, OBJID idItem )
{
	switch ( nGroup )
	{
	case 1:
	case 2:
		if ( idItem != VIPSHOP_ITEM_EXP )
			return VipShopItemLev ( idItem ) ;
		break ;
	case 3:
		if ( idItem == VIPSHOP_ITEM_EXP )
			return VipShopItemLev ( idItem ) ;
		break ;
	}
	return 0 ;
}

inline DWORD VipShopMinLev ( int nGroup, const int (&nState1)[VIPSHOP_AMOUNT1], const int (&nState2)[VIPSHOP_AMOUNT2] )
{
	DWORD dwLev = 0 ;
	switch ( nGroup )
	{
	case 1:
		if ( nState1[0] != VIPSHOP_STATE_SOLD || nState1[1] != VIPSHOP_STATE_SOLD )
			dwLev = 90 ;
		else if ( nState1[2] != VIPSHOP_STATE_SOLD )
			dwLev = 100 ;
		else if ( nState1[3] != VIPSHOP_STATE_SOLD )
			dwLev = 110 ;
		break ;
	case 2:
		{
			for ( int i = 0; i < 4; i++ )
				if ( nState2[i] != VIPSHOP_STATE_SOLD )
				{
					dwLev = 90 ;
					break ;
				}
			if ( nState2[4] != VIPSHOP_STATE_SOLD )
				dwLev = 100 ;
			else if ( nState2[5] != VIPSHOP_STATE_SOLD )
				dwLev = 110 ;
		}
		break ;
	case 3:
		dwLev = 100 ;
		break ;
	}
	return dwLev ;
}

inline int VipShopMinVip ( int nGroup, const int (&nState2)[VIPSHOP_AMOUNT2] )
{
	switch ( nGroup )
	{
	case 2:
		if ( nState2[0] != VIPSHOP_STATE_SOLD || nState2[1] != VIPSHOP_STATE_SOLD || nState2[4] != VIPSHOP_STATE_SOLD || nState2[5] != VIPSHOP_STATE_SOLD )
			return 1 ;
		return 4 ;
	case 3:
		return 1 ;
	}
	return 0 ;
}

inline int VipShopBuyKind ( int nGroup, int nIndex )
{
	switch ( nGroup )
	{
	case 1:
		if ( nIndex == 0 || nIndex == 1 )
			return 2 ;
		if ( nIndex == 2 )
			return 0 ;
		if ( nIndex == 3 )
			return 1 ;
		break ;
	case 2:
		if ( nIndex >= 0 && nIndex <= 3 )
			return 6 ;
		if ( nIndex == 4 )
			return 4 ;
		if ( nIndex == 5 )
			return 5 ;
		break ;
	case 3:
		return 7 ;
	}
	return -1 ;
}

inline int VipShopState ( BOOL bAble )
{
	return bAble ? VIPSHOP_STATE_OPEN : VIPSHOP_STATE_BARRED ;
}

inline void VipShopSetFly ( VIPSHOP_FLY& stFly, int nX0, int nY0, int nX1, int nY1, DWORD dwTime )
{
	stFly.nX = nX0 ;
	stFly.nY = nY0 ;
	stFly.dSpeedX = ( nX1 - nX0 ) / ( double )dwTime ;
	stFly.dAddY = ( nY1 - nY0 ) / ( ( double )( dwTime * dwTime ) * 0.5f ) ;
}

inline CPoint VipShopFlyPoint ( const VIPSHOP_FLY& stFly, DWORD dwTime, int nBagX, int nBagY )
{
	int nX = ( int )( ( double )dwTime * stFly.dSpeedX + stFly.nX ) ;
	int nY = ( int )( ( double )dwTime * ( double )dwTime * stFly.dAddY * 0.5 + stFly.nY ) ;
	if ( nX > nBagX )
		nX = nBagX ;
	if ( nY > nBagY )
		nY = nBagY ;
	return CPoint ( nX, nY ) ;
}

inline int VipShopTipWidth ( int nMaxLen, BOOL bEnglish )
{
	int nWidth = ( nMaxLen * 3 + 42 ) * 2 + 10 + ( bEnglish ? 25 : 0 ) ;
	return nWidth < 84 ? 84 : nWidth ;
}
inline int VipShopTipHeight ( int nLine )
{
	int nHeight = nLine * 17 + 90 ;
	return nHeight < 84 ? 84 : nHeight ;
}

class CDlgVipShop : public CMyDialog
{
public:
	CDlgVipShop(CWnd* pParent = NULL);

	virtual BOOL Show();
	void	InitGoods () ;
	void	OnBuyOk () ;
	void	SetBagPos ( BOOL bBagShow ) ;
	void	OnBuyFail () ;

protected:
	void	RefreshState () ;
	void	RefreshGoods () ;
	char*	GetItemAni ( OBJID idItem ) ;
	char*	GetDescAni ( OBJID idItem ) ;
	char*	GetBuyEffect ( OBJID idItem ) ;
	void	MakeFly ( int nX0, int nY0, int nX1, int nY1, DWORD dwTime, VIPSHOP_FLY* pFly ) ;
	CPoint	ShowFly ( OBJID idItem, VIPSHOP_FLY stFly, DWORD dwTime ) ;
	BOOL	IsAble ( int nGroup, int nIndex ) ;
	BOOL	CheckBuy ( int nGroup, int nIndex, bool bMsg ) ;
	void	Buy ( int nGroup, int nIndex ) ;
	void	ShowTip ( int nX, int nY, int nGroup, int nIndex, int nMode ) ;
	DWORD	GetNeedLev ( int nGroup, int nIndex ) ;
	DWORD	GetMinLev ( int nGroup ) ;
	int		GetMinVip ( int nGroup ) ;
	void	SetSold ( int nGroup, int nIndex ) ;
	bool	AddBuy ( int nGroup, int nIndex ) ;
	int		GetBuyKind ( int nGroup, int nIndex ) ;

public:
	CMyStatic*	m_pStaDesc2[VIPSHOP_AMOUNT2] ;
	CMyStatic*	m_pStaDesc1[VIPSHOP_AMOUNT1] ;
	CMyImage*	m_pImgItem2[VIPSHOP_AMOUNT2] ;
	CMyImage*	m_pImgItem1[VIPSHOP_AMOUNT1] ;
	CMyStatic*	m_pStaSold2[VIPSHOP_AMOUNT2] ;
	CMyStatic*	m_pStaSold1[VIPSHOP_AMOUNT1] ;
	CMyImage*	m_pImgRim2[VIPSHOP_AMOUNT2] ;
	CMyImage*	m_pImgRim1[VIPSHOP_AMOUNT1] ;
	OBJID		m_idItem1[VIPSHOP_AMOUNT1] ;
	OBJID		m_idItem2[VIPSHOP_AMOUNT2] ;
	OBJID		m_idItem3 ;
	VIPSHOP_FLY	m_stFly1[VIPSHOP_AMOUNT1] ;
	VIPSHOP_FLY	m_stFly2[VIPSHOP_AMOUNT2] ;
	VIPSHOP_FLY	m_stFly3 ;
	int			m_nFlyTime ;
	int			m_nFlyDelay ;
	DWORD		m_dwFly3 ;
	DWORD		m_dwFly1[VIPSHOP_AMOUNT1] ;
	DWORD		m_dwFly2[VIPSHOP_AMOUNT2] ;
	int			m_nBagX ;
	int			m_nBagY ;
	int			m_nState1[VIPSHOP_AMOUNT1] ;
	int			m_nState2[VIPSHOP_AMOUNT2] ;
	int			m_nState3 ;
	CRoleEffect	m_objEffect3 ;
	CRoleEffect	m_objEffect2[VIPSHOP_AMOUNT2] ;
	CRoleEffect	m_objEffect1[VIPSHOP_AMOUNT1] ;
	BOOL		m_bShowTip ;
	int			m_nTipX ;
	int			m_nTipY ;
	int			m_nTipGroup ;
	int			m_nTipIndex ;
	int			m_nTipMode ;
	int			m_nMoreDelay ;
	std::deque<VIPSHOP_BUY>	m_setBuy ;
	bool		m_bAsked1[VIPSHOP_AMOUNT1] ;
	bool		m_bAsked2[VIPSHOP_AMOUNT2] ;
	bool		m_bAsked3 ;
	enum { IDD = 695 };
	CMyImage	m_ImgRim2_6;
	CMyImage	m_ImgRim2_5;
	CMyImage	m_ImgRim2_4;
	CMyImage	m_ImgRim2_3;
	CMyImage	m_ImgRim2_2;
	CMyImage	m_ImgRim2_1;
	CMyImage	m_ImgRim1_4;
	CMyImage	m_ImgRim1_3;
	CMyImage	m_ImgRim1_2;
	CMyImage	m_ImgRim1_1;
	CMyImage	m_ImgRim3;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaSold2_6;
	CMyStatic	m_StaSold2_5;
	CMyStatic	m_StaSold2_4;
	CMyStatic	m_StaSold2_3;
	CMyStatic	m_StaSold2_2;
	CMyStatic	m_StaSold2_1;
	CMyStatic	m_StaSold1_4;
	CMyStatic	m_StaSold1_3;
	CMyStatic	m_StaSold1_2;
	CMyStatic	m_StaSold1_1;
	CMyStatic	m_StaSold3;
	CMyStatic	m_StaDesc3;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgItem3;
	CMyStatic	m_StaDesc2_6;
	CMyStatic	m_StaDesc2_5;
	CMyStatic	m_StaDesc2_4;
	CMyStatic	m_StaDesc2_3;
	CMyStatic	m_StaDesc2_2;
	CMyStatic	m_StaDesc2_1;
	CMyStatic	m_StaDesc1_4;
	CMyStatic	m_StaDesc1_3;
	CMyStatic	m_StaDesc1_2;
	CMyStatic	m_StaDesc1_1;
	CMyImage	m_ImgItem2_6;
	CMyImage	m_ImgItem2_5;
	CMyImage	m_ImgItem2_4;
	CMyImage	m_ImgItem2_3;
	CMyImage	m_ImgItem2_2;
	CMyImage	m_ImgItem2_1;
	CMyImage	m_ImgItem1_4;
	CMyImage	m_ImgItem1_3;
	CMyImage	m_ImgItem1_2;
	CMyImage	m_ImgItem1_1;
	CMyButton	m_BtnBuyAll3;
	CMyButton	m_BtnBuyAll2;
	CMyButton	m_BtnBuyAll1;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBuyAll1();
	afx_msg void OnBtnBuyAll2();
	afx_msg void OnBtnBuyAll3();
	afx_msg void OnBtnClose();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()
};

#endif
