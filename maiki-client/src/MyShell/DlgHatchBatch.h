#if !defined(AFX_DLGHATCHBATCH_H__INCLUDED_)
#define AFX_DLGHATCHBATCH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "DlgHatchSoftKey.h"
#include "DlgDragHandle.h"
#include <string>
#include <vector>

class CItem ;

struct HATCH_EXCHANGE_INFO
{
	std::string		strData ;
	int				nPrice ;
	int				nCost ;
	int				nAmount ;
	int				nHatchDone ;
	int				nHatchSent ;
};

struct HATCH_RECOMMEND
{
	DWORD	dwIndex ;
	OBJID	idType ;
};

class CDlgHatchBatch : public CMyDialog
{
public:
	CDlgHatchBatch(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	OnHatchResult	( int nResult ) ;
	void	Reset			() ;
	void	SendHatch		() ;
	BOOL	TestList		( BOOL bClick ) ;
	void	SetDrag			( OBJID id, int nMode ) ;
	void	SetMain			( OBJID id ) ;
	void	SetRoomLimit	( int nLimit ) ;
	int		GetRoomLimit	() ;
	int		GetEggAmount	() ;
	OBJID	GetData2318		() ;
	void	SetData2318		( OBJID id ) ;
	void	Refresh			() ;
	void	OnHatchAnswer	() ;
	void	OnExchangeAnswer( BOOL bSuccess ) ;
	HATCH_EXCHANGE_INFO*	GetExchangeInfo () ;
	void	SendIdentify	( int nMode ) ;

	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

protected:
	int		CountEggs		() ;
	void	HatchConfirm	( int nAmount ) ;
	void	CompareEgg		( CItem* pMain, CItem* pEgg, int nIndex ) ;
	int		HitSlot			( int nKind ) ;
	bool	TestPickUp		() ;
	BOOL	TestEggs		( OBJID idType ) ;
	BOOL	TestTypePair	( OBJID idType1, OBJID idType2 ) ;
	BOOL	IsType9899		( OBJID idType ) ;
	BOOL	IsType7073		( OBJID idType ) ;
	BOOL	GetExchangeFail	() ;
	void	SetExchangeFail	( BOOL bFail ) ;
	bool	TestAlive		() ;

	bool				m_bAll ;
	int					m_nHatchAmount ;
	DWORD				m_dwHatchTime ;
	CDlgHatchSoftKey	m_dlgSoftKey ;
	HATCH_EXCHANGE_INFO	m_infoExchange ;
	DWORD				m_dwSlotFlag[40] ;
	CMyStatic*			m_pStaSlot[40] ;
	CMyButton*			m_pBtnSlotA[40] ;
	CMyButton*			m_pBtnSlotB[40] ;
	CMyImage*			m_pImgSlot[40] ;
	CMyImage*			m_pImgSlotBk[40] ;
	std::vector<OBJID>	m_setEgg ;
	int					m_nRoomLimit ;
	int					m_nListMax ;
	OBJID				m_idDrag ;
	OBJID				m_idMain ;
	int					m_nDragMode ;
	bool				m_bShowList ;
	bool				m_bShowBatch ;
	int					m_nData230C ;
	int					m_nPickHitarte ;
	OBJID				m_idPickType ;
	OBJID				m_idData2318 ;
	BOOL				m_bExchangeFail ;
	int					m_nSelSlot ;
	int					m_nHoverSlot ;
	DWORD				m_dwQueryTime ;
	DWORD				m_dwData232C ;
	int					m_nExchangeSent ;
	int					m_nExchangeDone ;
	int					m_nExchangeCost ;
	std::vector<HATCH_RECOMMEND>	m_setRecommend[3] ;
	int					m_nListCol ;
	int					m_nListRow ;
	CDlgDragHandle		m_dlgList ;
	CRect				m_rcList ;

public:
	enum { IDD = 481 };
	CMyButton	m_Btn1349;
	CMyStatic	m_Sta1504;
	CMyEdit	m_Edt1093;
	CMyStatic	m_Sta1484;
	CMyButton	m_Btn1439;
	CMyButton	m_Btn1307;
	CMyButton	m_Btn1308;
	CMyImage	m_Img2481;
	CMyButton	m_Btn1306;
	CMyButton	m_Btn1305;
	CMyButton	m_Btn1303;
	CMyButton	m_Btn1304;
	CMyButton	m_Btn1302;
	CMyStatic	m_Sta1465;
	CMyStatic	m_Sta1466;
	CMyButton	m_Btn1269;
	CMyStatic	m_Sta1464;
	CMyButton	m_Btn1438;
	CMyImage	m_Img2534;
	CMyImage	m_Img2532;
	CMyImage	m_Img2530;
	CMyImage	m_Img2528;
	CMyImage	m_Img2526;
	CMyImage	m_Img2524;
	CMyImage	m_Img2523;
	CMyImage	m_Img2520;
	CMyImage	m_Img2517;
	CMyImage	m_Img2514;
	CMyImage	m_Img2511;
	CMyImage	m_Img2508;
	CMyImage	m_Img2505;
	CMyImage	m_Img2502;
	CMyImage	m_Img2499;
	CMyImage	m_Img2496;
	CMyImage	m_Img2493;
	CMyImage	m_Img2490;
	CMyImage	m_Img2487;
	CMyImage	m_Img2484;
	CMyImage	m_Img2480;
	CMyImage	m_Img2479;
	CMyImage	m_Img2478;
	CMyImage	m_Img2477;
	CMyImage	m_Img2476;
	CMyImage	m_Img2475;
	CMyImage	m_Img2474;
	CMyImage	m_Img2473;
	CMyImage	m_Img2472;
	CMyImage	m_Img2471;
	CMyImage	m_Img2470;
	CMyImage	m_Img2469;
	CMyImage	m_Img2468;
	CMyImage	m_Img2467;
	CMyImage	m_Img2466;
	CMyImage	m_Img2465;
	CMyImage	m_Img2464;
	CMyImage	m_Img2463;
	CMyImage	m_Img2462;
	CMyImage	m_Img2461;
	CMyButton	m_Btn1348;
	CMyButton	m_Btn1346;
	CMyButton	m_Btn1344;
	CMyButton	m_Btn1342;
	CMyButton	m_Btn1340;
	CMyButton	m_Btn1338;
	CMyButton	m_Btn1336;
	CMyButton	m_Btn1334;
	CMyButton	m_Btn1332;
	CMyButton	m_Btn1330;
	CMyButton	m_Btn1328;
	CMyButton	m_Btn1326;
	CMyButton	m_Btn1324;
	CMyButton	m_Btn1322;
	CMyButton	m_Btn1320;
	CMyButton	m_Btn1318;
	CMyButton	m_Btn1316;
	CMyButton	m_Btn1314;
	CMyButton	m_Btn1312;
	CMyButton	m_Btn1310;
	CMyButton	m_Btn1301;
	CMyButton	m_Btn1299;
	CMyButton	m_Btn1297;
	CMyButton	m_Btn1295;
	CMyButton	m_Btn1293;
	CMyButton	m_Btn1291;
	CMyButton	m_Btn1289;
	CMyButton	m_Btn1287;
	CMyButton	m_Btn1285;
	CMyButton	m_Btn1283;
	CMyButton	m_Btn1281;
	CMyButton	m_Btn1279;
	CMyButton	m_Btn1277;
	CMyButton	m_Btn1275;
	CMyButton	m_Btn1273;
	CMyButton	m_Btn1271;
	CMyButton	m_Btn1268;
	CMyButton	m_Btn1266;
	CMyButton	m_Btn1264;
	CMyButton	m_Btn1262;
	CMyButton	m_Btn1347;
	CMyButton	m_Btn1345;
	CMyButton	m_Btn1343;
	CMyButton	m_Btn1341;
	CMyButton	m_Btn1339;
	CMyButton	m_Btn1337;
	CMyButton	m_Btn1335;
	CMyButton	m_Btn1333;
	CMyButton	m_Btn1331;
	CMyButton	m_Btn1329;
	CMyButton	m_Btn1327;
	CMyButton	m_Btn1325;
	CMyButton	m_Btn1323;
	CMyButton	m_Btn1321;
	CMyButton	m_Btn1319;
	CMyButton	m_Btn1317;
	CMyButton	m_Btn1315;
	CMyButton	m_Btn1313;
	CMyButton	m_Btn1311;
	CMyButton	m_Btn1309;
	CMyButton	m_Btn1300;
	CMyButton	m_Btn1298;
	CMyButton	m_Btn1296;
	CMyButton	m_Btn1294;
	CMyButton	m_Btn1292;
	CMyButton	m_Btn1290;
	CMyButton	m_Btn1288;
	CMyButton	m_Btn1286;
	CMyButton	m_Btn1284;
	CMyButton	m_Btn1282;
	CMyButton	m_Btn1280;
	CMyButton	m_Btn1278;
	CMyButton	m_Btn1276;
	CMyButton	m_Btn1274;
	CMyButton	m_Btn1272;
	CMyButton	m_Btn1270;
	CMyButton	m_Btn1267;
	CMyButton	m_Btn1265;
	CMyButton	m_Btn1263;
	CMyButton	m_Btn1261;
	CMyStatic	m_Sta1503;
	CMyStatic	m_Sta1502;
	CMyStatic	m_Sta1501;
	CMyStatic	m_Sta1500;
	CMyStatic	m_Sta1499;
	CMyStatic	m_Sta1498;
	CMyStatic	m_Sta1497;
	CMyStatic	m_Sta1496;
	CMyStatic	m_Sta1495;
	CMyStatic	m_Sta1494;
	CMyStatic	m_Sta1493;
	CMyStatic	m_Sta1492;
	CMyStatic	m_Sta1491;
	CMyStatic	m_Sta1490;
	CMyStatic	m_Sta1489;
	CMyStatic	m_Sta1488;
	CMyStatic	m_Sta1487;
	CMyStatic	m_Sta1486;
	CMyStatic	m_Sta1485;
	CMyStatic	m_Sta1483;
	CMyStatic	m_Sta1482;
	CMyStatic	m_Sta1481;
	CMyStatic	m_Sta1480;
	CMyStatic	m_Sta1479;
	CMyStatic	m_Sta1478;
	CMyStatic	m_Sta1477;
	CMyStatic	m_Sta1476;
	CMyStatic	m_Sta1475;
	CMyStatic	m_Sta1474;
	CMyStatic	m_Sta1473;
	CMyStatic	m_Sta1472;
	CMyStatic	m_Sta1471;
	CMyStatic	m_Sta1470;
	CMyStatic	m_Sta1469;
	CMyStatic	m_Sta1468;
	CMyStatic	m_Sta1467;
	CMyStatic	m_Sta1463;
	CMyStatic	m_Sta1462;
	CMyStatic	m_Sta1461;
	CMyStatic	m_Sta1460;
	CMyImage	m_Img2533;
	CMyImage	m_Img2531;
	CMyImage	m_Img2529;
	CMyImage	m_Img2527;
	CMyImage	m_Img2525;
	CMyImage	m_Img2522;
	CMyImage	m_Img2519;
	CMyImage	m_Img2518;
	CMyImage	m_Img2515;
	CMyImage	m_Img2512;
	CMyImage	m_Img2509;
	CMyImage	m_Img2506;
	CMyImage	m_Img2503;
	CMyImage	m_Img2500;
	CMyImage	m_Img2497;
	CMyImage	m_Img2494;
	CMyImage	m_Img2491;
	CMyImage	m_Img2488;
	CMyImage	m_Img2485;
	CMyImage	m_Img2482;
	CMyImage	m_Img2456;
	CMyImage	m_Img2455;
	CMyImage	m_Img2454;
	CMyImage	m_Img2453;
	CMyImage	m_Img2448;
	CMyImage	m_Img2447;
	CMyImage	m_Img2446;
	CMyImage	m_Img2445;
	CMyImage	m_Img2440;
	CMyImage	m_Img2439;
	CMyImage	m_Img2438;
	CMyImage	m_Img2437;
	CMyImage	m_Img2432;
	CMyImage	m_Img2431;
	CMyImage	m_Img2430;
	CMyImage	m_Img2429;
	CMyImage	m_Img2424;
	CMyImage	m_Img2423;
	CMyImage	m_Img2422;
	CMyImage	m_Img2421;
	CMyButton	m_Btn1260;
	CMyButton	m_Btn1259;
	CMyButton	m_Btn1258;
	CMyStatic	m_Sta1459;
	CMyStatic	m_Sta1458;
	CMyStatic	m_Sta1457;
	CMyImage	m_Img2419;
	CMyImage	m_Img2420;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	afx_msg void OnBtnAllContrast();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnDhjf();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnList();
	afx_msg void OnBtnBuy();
	afx_msg void OnBtnExchange();
	afx_msg void OnBtnPartExchange();
	afx_msg void OnBtnAllExchange();
	afx_msg void OnBtnSoftKey();
	afx_msg void OnBtnQuery();
	afx_msg void OnBtnBatchList();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnAllJudge();
	DECLARE_MESSAGE_MAP()

	friend struct DlgHatchBatchProbe ;
};

#endif
