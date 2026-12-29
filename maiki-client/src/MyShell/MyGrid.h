#if !defined(AFX_MYGRID_H__891D9907_6DA2_4F0D_A12A_4C9620126950__INCLUDED_)
#define AFX_MYGRID_H__891D9907_6DA2_4F0D_A12A_4C9620126950__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "Item.h"
#include "RoleEffect.h"

enum { ICON_TYPE_ITEM = 0,
	   ICON_TYPE_ACTION,
	   ICON_TYPE_SKILL,
	   ICON_TYPE_LIFESKILL,
	   ICON_TYPE_XP,
	   ICON_TYPE_SHOP,
	   ICON_TYPE_DEPOT,
	   ICON_TYPE_EQUIP,
	   ICON_TYPE_QUSE,
	   ICON_TYPE_TRADE,
	   ICON_TYPE_TASKITEM,
	   ICON_TYPE_PACKAGE2,
	   ICON_TYPE_PETTANTLE,
	   ICON_TYPE_SEIZED2 = 14,
	   ICON_TYPE_SEIZED1,
	   ICON_TYPE_SEIZED4,
	   ICON_TYPE_SEIZED3};

class CMyGrid : public CButton
{
public:
	CMyGrid();

private:
	struct MyGridParameter
	{
		CPoint		m_IntPoint ;
		CPoint		m_Point ;
		BYTE		m_btGridLine ;
		BYTE		m_btGridRow ;
		int			m_iGridSpacex;
		int			m_iGridSpacey;
		BYTE		m_btGridHeight ;
		BYTE		m_btGridWidth ;
		POINT		m_PickUpMousePoint ;
		CPoint		m_PickUpIconLandR ;
		BOOL		m_bMouseMove ;
		CPoint		m_MouseMoveIconLandR ;
		BYTE		m_btOwnerID ;
		CPoint		m_InsetLandR ;
		OBJID		m_IconTypeID[128] ;
		OBJID		m_IconRealID[128] ;
		BOOL		m_bGridAble[128] ;
		DWORD		m_IconIndex[128] ;
		OBJID		m_PickUpIconTypeID ;
		BYTE		m_btPickUpIconType ;
		DWORD		m_dwPickUpIconIndex ;
		OBJID		m_PickUpIconRealID ;
		BYTE		m_btPickUpIconActType ;
		DWORD		m_dwMouseMoveIconIndex ;
		DWORD		m_dwMouseMoveIconTypeID;
		int			m_nGridAbleNum ;
		BOOL		m_bEnable ;
		BOOL		m_bIconEnable[128] ;
		DWORD		m_dwIconColor[128] ;
		BOOL		m_bPickEnable ;
		CRect		m_ClientRect ;
		int			m_IconNum[128] ;
		BYTE		m_btIconType[128] ;
		CItem		m_QUseItem[10] ;
		BOOL		m_bScale;
		int			m_nShowType ;
		BOOL		m_bIconSelect[128] ;
		CRoleEffect	m_objEffect[128];
		CRoleEffect	m_objCoolEffect[128];
		DWORD		m_dwCoolTime[128] ;
		DWORD		m_dwCoolStart[128] ;
		CPoint		m_DepotOffset ;
		WORD		m_wMiniSize ;
		BOOL		m_bWndSize ;
		BYTE		m_btShowFrame ;
		int			m_nAble3D ;
		int			m_nAble3E ;
		int			m_nAble50 ;
		BOOL		m_bShow ;
	}m_GriPar ;

public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void ShowTypeItem(OBJID idType,int nX,int nY);
	BOOL GetGridAbleByIndex(int nIndex);
	void ReSetGridSpace(int x,int y);
	int GetPickUpRealID();
	int GetIconRealID ( int nIndex );
	void SetIconRealID( int nIndex, OBJID rID );
	BYTE GetIconType( int nIndex );
	BYTE GetPickUpType();
	void SetIconNum ( int nIndex, int nNum);
	DWORD GetMouseMoveTypeID();
	CPoint GetGridPnt(int Line,int Row);
	int GetIconTypeID ( int nIndex );
	DWORD GetMouseMoveIndex ();
	void SetPickEnable ( BOOL bEnable );
	void SetEnable ( BOOL bEnable, int nIndex = -1 );
	void ReSumePickUp ();
	int GetPickUpIndex ();
	void RemoveIcon ( int nLine, int nRow, BOOL bAll = false );
	int ChangeIcon ( CPoint IconLandR, OBJID ItemTypeID, OBJID ItemRealID, DWORD dwItemIndex, BYTE btItemType = ICON_TYPE_ITEM );
	CPoint GetInsertLandR();
	CPoint GetPickUpMousePnt ();
	void MouseMoveTest();
	int GetGridIndex ( CPoint lrPoint );
	BOOL LoadIcon ( CPoint lrPoint, OBJID ItemTypeID, DWORD dwItemIndex, BYTE btItemType );
	void SetGridAble ( CPoint lrPoint, BOOL bAble );
	int InsertIcon ( int nLine, int nRow, OBJID ItemTypeID, DWORD dwItemIndex, BYTE btItemType = ICON_TYPE_ITEM, BOOL bAuto = true);
	BOOL GetGridAble ( CPoint lrPoint );
	CPoint GetLineAndRow ( CPoint MousePoint );
	void Show ( int x, int y );
	BOOL Init ( int xPos, int yPos, BYTE btLine, BYTE btRow, BYTE btOwnerID );
	virtual ~CMyGrid();
	OBJID GetPickUpTypeID ( ) ;
	void  SetMouseMoveIndex ( DWORD dwIndex ) { m_GriPar.m_dwMouseMoveIconIndex = dwIndex ; }
	void  SetShowScale(BOOL bScale) {m_GriPar.m_bScale = bScale;}
	void  SetShowType(int nType) {m_GriPar.m_nShowType = nType;}
	void  SetMiniSize(WORD wSize) {m_GriPar.m_wMiniSize = wSize;}
	void  SetAble3D(int nAble) {m_GriPar.m_nAble3D = nAble;}
	void  SetAble3E(int nAble) {m_GriPar.m_nAble3E = nAble;}
	void  SetAble50(int nAble) {m_GriPar.m_nAble50 = nAble;}
	void  SetShowFrame(BYTE btFrame) {m_GriPar.m_btShowFrame = btFrame;}
	BYTE  GetShowFrame() {return m_GriPar.m_btShowFrame;}
	void SetDepotOffset ( int x, int y ) { m_GriPar.m_DepotOffset.x = x ; m_GriPar.m_DepotOffset.y = y ; }
	void AddIconEffect ( int nLine, int nRow, const char* pszEffect ) ;
	void DelIconEffect ( int nLine, int nRow, const char* pszEffect, BOOL bCool = false ) ;
	void ClearCoolDown () ;
	void SetCoolDown ( int nLine, int nRow, BOOL bCool, DWORD dwStart, DWORD dwTime ) ;
	void AddCoolEffect ( int nLine, int nRow, const char* pszEffect ) ;
	void AddIconEffectByIndex ( int nIndex, const char* pszEffect ) ;
	void SetWndSize ( BOOL bWndSize ) { m_GriPar.m_bWndSize = bWndSize ; }
	void SetIconColor ( int nIndex, DWORD dwColor ) ;
	void SetIconSelect ( OBJID idType, BOOL bSelect ) ;
	void ClearIconSelect () ;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk (UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);

	DECLARE_MESSAGE_MAP()
	friend struct MyGridProbe;
};

#endif
