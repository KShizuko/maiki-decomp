#if !defined(AFX_DLGBOOTHADBAR_H__INCLUDED_)
#define AFX_DLGBOOTHADBAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"

class CItem ;

class CDlgBoothAdBar : public CMyDialog
{
public:
	CDlgBoothAdBar(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	OpenBar ( BYTE btFull ) ;
	void	ShowPage () ;
	void	ShowBoothName () ;
	void	SetMyBoothEnable ( bool bEnable ) ;
	void	CloseBar () ;
	void	SlideClose ( int nData ) ;
	void	SetHeight ( int nHeight ) ;
	int		GetHeight () ;
	void	SetHeightMax ( int nHeight ) ;
	int		GetHeightMax () ;
	void	SetSlide ( int nSlide ) ;
	DWORD	GetSelEmoney () ;
	void	BuySelItem () ;
	int		HitTestItem () ;

	DWORD		m_dwQueryTime ;
	bool		m_bMyBoothEnable ;
	int			m_nHeight ;
	int			m_nHeightMax ;
	int			m_nSlide ;
	DWORD		m_dwData0F4 ;
	int			m_nFirst ;
	int			m_nPage ;
	bool		m_bEmoney[6] ;
	DWORD		m_dwEmoney[6] ;
	int			m_nSelIndex ;
	DWORD		m_dwSelEmoney ;
	OBJID		m_idSelItem ;
	bool		m_bSelListed ;
	BOOL		m_bWarned ;
	CMyImage*	m_pImgItem[6] ;
	CMyImage*	m_pImgSign[6] ;
	CMyStatic*	m_pStaPrice[6] ;
	CMyButton*	m_pBtnBuy[6] ;

	enum { IDD = 603 };
	CMyStatic	m_StaGoto;
	CMyButton	m_BtnMyBooth;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnView;
	CMyEdit		m_EdtNum;
	CMyStatic	m_StaPrice6;
	CMyStatic	m_StaPrice5;
	CMyStatic	m_StaPrice4;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice1;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaName;
	CMyImage	m_ImgSign6;
	CMyImage	m_ImgSign5;
	CMyImage	m_ImgSign4;
	CMyImage	m_ImgSign3;
	CMyImage	m_ImgSign2;
	CMyImage	m_ImgSign1;
	CMyImage	m_ImgNum;
	CMyImage	m_ImgItem6;
	CMyImage	m_ImgItem5;
	CMyImage	m_ImgItem4;
	CMyImage	m_ImgItem3;
	CMyImage	m_ImgItem2;
	CMyImage	m_ImgItem1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnNextBooth;
	CMyButton	m_BtnBuy6;
	CMyButton	m_BtnBuy5;
	CMyButton	m_BtnBuy4;
	CMyButton	m_BtnBuy3;
	CMyButton	m_BtnBuy2;
	CMyButton	m_BtnBuy1;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearItems ( BYTE btEnable ) ;
	DWORD	GetPriceColor ( int nPrice ) ;
	BOOL	TestSellPrice ( CItem* pItem ) ;
	void	BuyItem ( int nIndex ) ;
	BOOL	TestItemStatus ( CItem* pItem ) ;
	void	SetSelItem ( OBJID idItem ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnNextBooth();
	afx_msg void OnBtnNextPage();
	afx_msg void OnBtnPrevPage();
	afx_msg void OnBtnView();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnMyBooth();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothAdBarProbe ;
};

#endif
