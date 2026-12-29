#if !defined(AFX_MYIMAGE_H__A0276D1F_52DC_4D7C_83DB_FB3D265B03F9__INCLUDED_)
#define AFX_MYIMAGE_H__A0276D1F_52DC_4D7C_83DB_FB3D265B03F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "RoleEffect.h"

const int NORMAL_IMAGE  = 0 ;
const int ITEM_IMAGE	= 1 ;
const int BG_IMAGE		= 2 ;
const int FACE_IMAGE	= 3 ;
const int MEDAL_IMAGE	= 4 ;
const int SKILL_IMAGE	= 5 ;
const int NPCITEM_IMAGE = 6 ;
const int EMBLEM_IMAGE	= 7 ;
const int BOOTHITEM_IMAGE = 8 ;
const int PETFACE_IMAGE = 9;
const int SMALLPETFACE_IMAGE = 10;
const int SHOPITEM_IMAGE	= 11 ;
const int ITEMICON_IMAGE	= 12 ;
const int EFFECT_IMAGE		= 13 ;
const int EQUIPITEM_IMAGE	= 14 ;
const int ITEM15_IMAGE		= 15 ;
const int ITEM16_IMAGE		= 16 ;
const int ITEM17_IMAGE		= 17 ;
const int PETICON_IMAGE		= 18 ;
const int COMMON_IMAGE		= 19 ;
const int ITEM20_IMAGE		= 20 ;
const int BOOK_IMAGE		= 21 ;
const int LIFESKILL_IMAGE	= 22 ;
const int ICON23_IMAGE		= 23 ;
const int ITEMICON24_IMAGE	= 24 ;
const int ITEM25_IMAGE		= 25 ;
const int ITEM26_IMAGE		= 26 ;


class CMyImage : public CButton
{
public:
	CMyImage();
	BOOL		m_bMouseMove ;
private:
	CPoint		m_IntPoint ;
	CPoint		m_Point ;
	BOOL		m_bImageLoad ;
	UINT		m_uFrame ;
	char		m_strImageID[64] ;
	char		m_strBkID[64] ;
	CPoint		m_BkOffset ;
	DWORD		m_dwImageID ;
	int			m_nWidth ;
	int			m_nHeight ;
	CRect		m_ShowRect ;
	BOOL		m_btItemType ;
	char		m_strAni[64] ;
	int			m_nItemPos ;
	int			m_nImageTypeID ;
	BOOL		m_bImgZoom ;
	int			m_nCurMoney ;
	BYTE		m_btMilNum ;
	BYTE		m_btThoNum ;
	BYTE		m_btHunNum ;
	BYTE		m_btGoldStar ;
	BYTE		m_btSillerStar ;
	BYTE		m_btCopperStar ;
	DWORD		m_dwCoolTime ;
	DWORD		m_dwCoolStart ;
	WORD		m_wMiniSize ;
	int			m_nAlpha ;
	int			m_nPosition ;
	CRoleEffect	m_objEffect;
	CRoleEffect	m_objCoolEffect ;
	char*		m_pszText ;
public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

public:
	void ShowItemEffect();
	void ChangeImageType(int nType);
	void SetItemPos( int nPos );
	void ShowMoney ( int x, int y );
	void SetMoney ( int nMoney );
	void SetCurFrame(UINT uFrame);
	UINT GetCurFrame();
	void ShowBk( const char* strBkID );
	void SetBkOffset ( int x, int y );
	BOOL IsMouseFocus ();
	void SetBkID ( const char* pszBkID ) { if ( pszBkID ) strcpy ( m_strBkID, pszBkID ) ; }
	void ShowFocus();
	BOOL Init ( int xPos, int yPos, char *ImageID = NULL, BYTE btItemType = 0, int nItemPos = -1, char *strBkID = "NULL" );
	void MouseMoveText();
	OBJID GetImageRealID() {return m_dwImageID;}
	int GetImageTypeID() {return m_nImageTypeID;}
	void SetImgZoom ( BOOL bImgZoom ) {m_bImgZoom = bImgZoom;}
	void SetMiniSize ( WORD wMiniSize ) {m_wMiniSize = wMiniSize;}
	BOOL GetImageLoadState ();
	void Show ( int x, int y );
	void RemoveImage ();
	BOOL InsertImage ( char *ImageID, DWORD dwImageID = 0, int nImageTypeID = 0, BOOL bImgZoom = false, int nAlpha = 0xFF );
	void SetIntPoint ( int x, int y );
	CPoint& GetIntPoint ();
	BOOL TestImageEffect ( const char* pszEffect );
	BOOL AddImageEffect ( const char* pszEffect, BOOL bEverPlay, bool bClear );
	void DelImageEffect ( const char* pszEffect, int nEffect = 0 );
	BOOL MoveImage ( int x, int y, int nWidth, int nHeight, BOOL bRepaint );
	BOOL AddCoolEffect ( const char* pszEffect, BOOL bEverPlay, bool bClear );
	void SetShowRect ( int nLeft, int nTop, int nRight, int nBottom, int nWidth, int nHeight );
	void SetCoolDown ( BOOL bCool, DWORD dwStart, DWORD dwTime );
	CRoleEffect& GetImageEffect ()	{ return m_objEffect ; }
	void ShowImageEffect ();
	void OnItemLButtonDown ();
	virtual ~CMyImage();

protected:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	friend struct MyImageProbe;
};

#endif
