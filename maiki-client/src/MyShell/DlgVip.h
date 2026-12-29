#if !defined(AFX_DLGVIP_H__INCLUDED_)
#define AFX_DLGVIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgVip : public CMyDialog
{
public:
	CDlgVip(CWnd* pParent = NULL);

	virtual BOOL Show();

	enum { IDD = 476 };
	CMyButton	m_BtnLottery;
	CMyButton	m_BtnValueGoods;
	CMyButton	m_BtnWebLink;
	CMyButton	m_BtnHatch3;
	CMyButton	m_BtnHatch2;
	CMyButton	m_BtnHatch1;
	CMyButton	m_BtnHatch0;
	CMyButton	m_BtnQuery;
	CMyButton	m_BtnSpecialRepair;
	CMyImage	m_ImgHatchery;
	CMyImage	m_ImgEudDepot;
	CMyButton	m_BtnEudDepotEx;
	CMyButton	m_BtnRepair;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgFunction;
	CMyButton	m_BtnDepot7;
	CMyButton	m_BtnDepot6;
	CMyButton	m_BtnDepot5;
	CMyButton	m_BtnDepot4;
	CMyButton	m_BtnDepot3;
	CMyButton	m_BtnDepot2;
	CMyButton	m_BtnDepot1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnDepot0;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	OpenHatch ( DWORD idVip ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDepot0();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDepot1();
	afx_msg void OnBtnDepot2();
	afx_msg void OnBtnDepot3();
	afx_msg void OnBtnDepot4();
	afx_msg void OnBtnDepot5();
	afx_msg void OnBtnDepot6();
	afx_msg void OnBtnDepot7();
	afx_msg void OnBtnRepair();
	afx_msg void OnBtnEudDepotEx();
	afx_msg void OnBtnSpecialRepair();
	afx_msg void OnBtnQuery();
	afx_msg void OnBtnValueGoods();
	afx_msg void OnBtnLottery();
	afx_msg void OnBtnHatch0();
	afx_msg void OnBtnHatch1();
	afx_msg void OnBtnHatch2();
	afx_msg void OnBtnHatch3();
	afx_msg void OnBtnWebLink();
	DECLARE_MESSAGE_MAP()

	friend struct DlgVipProbe ;
};

class CDlgVipInfo : public CMyDialog
{
public:
	CDlgVipInfo(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetVipLevel ( int nLevel ) ;

	enum { IDD = 600 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnReturn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnReturn();
	DECLARE_MESSAGE_MAP()

	friend struct DlgVipProbe ;
};

#endif
