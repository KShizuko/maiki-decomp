#if !defined(AFX_DLGEQUIP_H__681FB56F_D125_4A46_B581_6BF27C04BDAF__INCLUDED_)
#define AFX_DLGEQUIP_H__681FB56F_D125_4A46_B581_6BF27C04BDAF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"

class CItem ;

class CDlgEquip : public CMyDialog
{
public:
	void SetRoleInfo();
	int GetMouseMovePosition();
	int GetPickUpPosition();
	CPoint GetPickUpMousePnt();
	void SetPickUpItemID( int nID )	{ m_nPickUpItemID = nID ; }
	int GetSelPosition()	{ return m_nSelPosition ; }
	void FlashEquip();
	void HeroEquipItem( int nPos );
	void Show(int x,int y);
	static BOOL TestEmbedGem( CItem* pItem, CItem* pGem );
	CDlgEquip(CWnd* pParent = NULL);
	int     m_iShowMode;
private:
	int			m_nSelPosition ;
	CMyImage*	m_pImgEquip[8] ;
	int			m_nNumPos[4] ;
	int			m_nRotate ;
	BYTE		m_btTurn ;
	int			m_nPickUpItemID ;
	int			m_nNoteAmount ;

	CPoint				m_PickUpMousePnt ;
	int					m_nPickUpItemPosition ;

	int					m_nMouseMovePosition ;
	enum { IDD = IDD_DIALOG_EQUIP };
	CMyButton	m_BtnSecret;
	CMyStatic	m_StaNote;
	CMyImage	m_ImgNote;
	CMyImage	m_ImgNoteWeapon;
	CMyImage	m_ImgNoteShoe;
	CMyImage	m_ImgNoteNeck;
	CMyImage	m_ImgNoteHead;
	CMyImage	m_ImgNoteGear;
	CMyImage	m_ImgNoteBody;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyImage	m_ImgVr;
	CMyImage	m_ImgMount;
	CMyImage	m_ImgWeapon;
	CMyImage	m_ImgMantle;
	CMyImage	m_ImgShoe;
	CMyImage	m_ImgNeck;
	CMyImage	m_ImgHead;
	CMyImage	m_ImgGear;
	CMyImage	m_ImgBody;

	void SetEquipNote( int nPosition, int nMode );
	void CheckEquipNote();
	void ResetEquipNote();

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnSecret();
	afx_msg void OnImgEquip();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEquipProbe ;
};

#endif
