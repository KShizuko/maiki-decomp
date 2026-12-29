#if !defined(AFX_DLGEUDPURCHASEPOST_H__INCLUDED_)
#define AFX_DLGEUDPURCHASEPOST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "DlgDragHandle.h"
#include "3DRoleDataEx.h"
#include <vector>

struct EUD_PURCHASE_LIST
{
	int							nIndex ;
	const EudPurchaseTypeInfo*	pInfo ;
};

class CDlgEudPurchasePost : public CMyDialog
{
public:
	CDlgEudPurchasePost(CWnd* pParent = NULL);

	enum { ATTR_AMOUNT = 15 } ;

	void	SetItem			( OBJID idItem ) ;
	void	SelectType		( WORD wIndex ) ;
	void	FillUtmost		() ;
	int		GetTypeIndex	() ;
	OBJID	GetItemID		() ;
	char*	GetValueText	( int nIndex ) ;
	BOOL	TestList		( BOOL bClick ) ;

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

protected:
	void	ProcessHold		() ;

	CMyEdit*	m_pEdtValue[ATTR_AMOUNT] ;
	OBJID		m_idItem ;
	BOOL		m_bItem ;
	CMyStatic*	m_pStaLimit[ATTR_AMOUNT] ;
	float		m_fLimit[ATTR_AMOUNT] ;
	CMyButton*	m_pBtnAttr[4 * ATTR_AMOUNT] ;
	bool		m_bDecimal[ATTR_AMOUNT] ;
	bool		m_bUtmost ;
	char		m_szValue[32] ;
	bool		m_bShowList ;
	int			m_nType ;
	int			m_nHold ;
	int			m_nEdit ;
	std::vector<EUD_PURCHASE_LIST>	m_setList[3] ;
	int			m_nListCol ;
	int			m_nListRow ;
	CDlgDragHandle	m_dlgList ;
	CRect		m_rcList ;
	int			m_nListMax ;

public:
	enum { IDD = 473 };
	CMyImage	m_Img2399;
	CMyStatic	m_Sta2398;
	CMyImage	m_Img1448;
	CMyButton	m_Btn1438;
	CMyButton	m_Btn1259;
	CMyButton	m_Btn1260;
	CMyStatic	m_Sta2394;
	CMyEdit	m_Edt2395;
	CMyButton	m_Btn2397;
	CMyButton	m_Btn2396;
	CMyButton	m_Btn1665;
	CMyButton	m_Btn1664;
	CMyStatic	m_Sta2346;
	CMyStatic	m_Sta2345;
	CMyStatic	m_Sta2344;
	CMyStatic	m_Sta2343;
	CMyStatic	m_Sta2342;
	CMyStatic	m_Sta2341;
	CMyStatic	m_Sta2340;
	CMyStatic	m_Sta2339;
	CMyStatic	m_Sta2351;
	CMyStatic	m_Sta2350;
	CMyStatic	m_Sta2349;
	CMyStatic	m_Sta2348;
	CMyStatic	m_Sta2347;
	CMyStatic	m_Sta2338;
	CMyEdit	m_Edt2360;
	CMyEdit	m_Edt2359;
	CMyEdit	m_Edt2358;
	CMyEdit	m_Edt2357;
	CMyEdit	m_Edt2356;
	CMyEdit	m_Edt2355;
	CMyEdit	m_Edt2354;
	CMyEdit	m_Edt2353;
	CMyEdit	m_Edt2365;
	CMyEdit	m_Edt2364;
	CMyEdit	m_Edt2363;
	CMyEdit	m_Edt2362;
	CMyEdit	m_Edt2361;
	CMyEdit	m_Edt2352;
	CMyButton	m_Btn2388;
	CMyButton	m_Btn2387;
	CMyButton	m_Btn2386;
	CMyButton	m_Btn2385;
	CMyButton	m_Btn2384;
	CMyButton	m_Btn2383;
	CMyButton	m_Btn2382;
	CMyButton	m_Btn2381;
	CMyButton	m_Btn2393;
	CMyButton	m_Btn2392;
	CMyButton	m_Btn2391;
	CMyButton	m_Btn2390;
	CMyButton	m_Btn2389;
	CMyButton	m_Btn2380;
	CMyButton	m_Btn2374;
	CMyButton	m_Btn2373;
	CMyButton	m_Btn2372;
	CMyButton	m_Btn2371;
	CMyButton	m_Btn2370;
	CMyButton	m_Btn2369;
	CMyButton	m_Btn2368;
	CMyButton	m_Btn2367;
	CMyButton	m_Btn2379;
	CMyButton	m_Btn2378;
	CMyButton	m_Btn2377;
	CMyButton	m_Btn2376;
	CMyButton	m_Btn2375;
	CMyButton	m_Btn2366;
	CMyButton	m_Btn1658;
	CMyButton	m_Btn1657;
	CMyButton	m_Btn1656;
	CMyButton	m_Btn1655;
	CMyButton	m_Btn1654;
	CMyButton	m_Btn1653;
	CMyButton	m_Btn1652;
	CMyButton	m_Btn1651;
	CMyButton	m_Btn1663;
	CMyButton	m_Btn1662;
	CMyButton	m_Btn1661;
	CMyButton	m_Btn1660;
	CMyButton	m_Btn1659;
	CMyButton	m_Btn1650;
	CMyButton	m_Btn1644;
	CMyButton	m_Btn1643;
	CMyButton	m_Btn1642;
	CMyButton	m_Btn1641;
	CMyButton	m_Btn1640;
	CMyButton	m_Btn1639;
	CMyButton	m_Btn1638;
	CMyButton	m_Btn1637;
	CMyButton	m_Btn1649;
	CMyButton	m_Btn1648;
	CMyButton	m_Btn1647;
	CMyButton	m_Btn1646;
	CMyButton	m_Btn1645;
	CMyButton	m_Btn1636;
	CMyStatic	m_Sta1458;
	CMyStatic	m_Sta1457;
	CMyButton	m_Btn1114;
	CMyButton	m_Btn1115;
	CMyButton	m_Btn1113;
	CMyButton	m_Btn1180;
	CMyButton	m_Btn1258;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnChoose();
	afx_msg void OnBtnList();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudPurchasePostProbe ;
};

#endif
