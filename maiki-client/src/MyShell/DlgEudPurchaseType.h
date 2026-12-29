#if !defined(AFX_DLGEUDPURCHASETYPE_H__INCLUDED_)
#define AFX_DLGEUDPURCHASETYPE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"

class CDlgEudPurchaseType : public CMyDialog
{
public:
	CDlgEudPurchaseType(CWnd* pParent = NULL);

	enum { KIND_PAGE = 8 } ;

	void	Refresh		() ;
	void	SetPage		( int nPage )	{ m_nPage = nPage ; }

	virtual BOOL Show();

protected:
	CMyImage*	m_pImg[2 * KIND_PAGE] ;
	CMyButton*	m_pBtnSelect[KIND_PAGE] ;
	CMyStatic*	m_pStaName[KIND_PAGE] ;
	int			m_nPage ;
	int			m_nSelect ;
	BOOL		m_bEnd ;

public:
	enum { IDD = 474 };
	CMyImage	m_Img1465;
	CMyImage	m_Img1464;
	CMyImage	m_Img1463;
	CMyImage	m_Img1462;
	CMyImage	m_Img1461;
	CMyImage	m_Img1460;
	CMyImage	m_Img1459;
	CMyImage	m_Img1458;
	CMyImage	m_Img1456;
	CMyStatic	m_Sta1389;
	CMyImage	m_Img1455;
	CMyImage	m_Img1454;
	CMyImage	m_Img1453;
	CMyImage	m_Img1452;
	CMyImage	m_Img1451;
	CMyImage	m_Img1450;
	CMyImage	m_Img1449;
	CMyStatic	m_Sta1457;
	CMyStatic	m_Sta1396;
	CMyStatic	m_Sta1395;
	CMyStatic	m_Sta1394;
	CMyStatic	m_Sta1393;
	CMyStatic	m_Sta1392;
	CMyStatic	m_Sta1391;
	CMyStatic	m_Sta1390;
	CMyImage	m_Img1448;
	CMyButton	m_Btn1543;
	CMyButton	m_Btn1541;
	CMyButton	m_Btn1542;
	CMyButton	m_Btn1540;
	CMyButton	m_Btn1539;
	CMyButton	m_Btn1538;
	CMyButton	m_Btn1537;
	CMyButton	m_Btn1536;
	CMyButton	m_Btn1535;
	CMyButton	m_Btn1114;
	CMyButton	m_Btn1534;
	CMyButton	m_Btn1113;
	CMyButton	m_Btn1180;
	CMyButton	m_Btn1258;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnSelect0();
	afx_msg void OnBtnSelect1();
	afx_msg void OnBtnSelect2();
	afx_msg void OnBtnSelect3();
	afx_msg void OnBtnSelect4();
	afx_msg void OnBtnSelect5();
	afx_msg void OnBtnSelect6();
	afx_msg void OnBtnSelect7();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchaseTypeProbe ;
};

#endif
