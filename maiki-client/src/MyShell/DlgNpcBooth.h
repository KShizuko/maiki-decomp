#if !defined(AFX_DLGNPCBOOTH_H__363C2C8D_01F3_4E85_AE19_AA22476C951D__INCLUDED_)
#define AFX_DLGNPCBOOTH_H__363C2C8D_01F3_4E85_AE19_AA22476C951D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CItem ;

class CDlgNpcBooth : public CMyDialog
{
public:
	int GetMouseMoveIndex();
	void ClearNpcBooth();
	void SetNpcBooth ();
	virtual BOOL Show();
	CDlgNpcBooth(CWnd* pParent = NULL);
	void OpenBooth();
	void OpenSignBooth();
	DWORD GetBuyEmoney();
	void BuyCurItem();
	static DWORD GetPriceColor ( int nPrice )
	{
		if ( nPrice <= 100 )
			return 0xffffffff ;
		if ( nPrice <= 1000 )
			return 0xff00f0ff ;
		return ( nPrice > 10000 ) ? 0xffff2626 : 0xffffcc00 ;
	}
private:
	void BuyItemByIndex ( int nIndex ) ;
	BOOL CheckStolen ( CItem* pItem ) ;
	void SetBuyItemID ( OBJID idItem ) ;
	BOOL CheckPrice ( CItem* pItem ) ;
	int					m_nCurBase ;
	int					m_nCurPage ;
	BYTE				m_bEmoney[4] ;
	int					m_nEmoney[4] ;
	int					m_nBuyIndex ;
	DWORD				m_dwBuyEmoney ;
	OBJID				m_idBuyItem ;
	BYTE				m_bBuyListed ;
	BOOL				m_bStolenWarned ;
	enum { IDD = IDD_DIALOG_NPCBOOTH };
	CMyButton	m_BtnMyStall;
	CMyImage	m_ImgBoothNo;
	CMyButton	m_BtnPetAuthen;
	CMyButton	m_BtnBanish;
	CMyStatic	m_StaStolen1;
	CMyStatic	m_StaStolen2;
	CMyStatic	m_StaStolen3;
	CMyStatic	m_StaStolen4;
	CMyStatic	m_StaSign;
	CMyStatic	m_StaSignName;
	CMyStatic	m_StaSignKind;
	CMyButton	m_BtnBuy;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyImage	m_ImgMoney4;
	CMyImage	m_ImgMoney3;
	CMyImage	m_ImgMoney2;
	CMyImage	m_ImgMoney1;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaPrice1;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice4;
	CMyImage	m_NpcBoothImaGood1;
	CMyImage	m_NpcBoothImaGood2;
	CMyImage	m_NpcBoothImaGood3;
	CMyImage	m_NpcBoothImaGood4;
	CMyButton	m_NpcBoothBtnClose;
	CMyButton	m_NpcBoothBtnUp;
	CMyButton	m_NpcBoothBtnDown;
	CMyButton	m_BtnBuy1;
	CMyButton	m_BtnBuy2;
	CMyButton	m_BtnBuy3;
	CMyButton	m_BtnBuy4;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnNpcboothBtnClose();
	afx_msg void OnNpcboothBtnUp();
	afx_msg void OnNpcboothBtnDown();
	afx_msg void OnNpcboothBtnBuy1();
	afx_msg void OnNpcboothBtnBuy2();
	afx_msg void OnNpcboothBtnBuy3();
	afx_msg void OnNpcboothBtnBuy4();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnBuy();
	afx_msg void OnBtnBanish();
	afx_msg void OnBtnPetAuthen();
	afx_msg void OnBtnMyStall();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNpcBoothProbe ;
	friend class CMyShellDlg ;
};

#endif
