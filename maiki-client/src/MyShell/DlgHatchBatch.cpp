#include "stdafx.h"
#include "myshell.h"
#include "DlgHatchBatch.h"

#include <algorithm>
#include "MyShellDlg.h"
#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "ShopData.h"
#include "BitIdSet.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"
#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const WPARAM	HATCH_SLOT_RBUTTON		= 0x15 ;
const WPARAM	HATCH_DROP				= 0x13 ;
const WPARAM	HATCH_BUY				= 0x16 ;
const WPARAM	HATCH_EXCHANGE			= 0x159 ;
const WPARAM	HATCH_CLOSE				= 0x15E ;
const WPARAM	HATCH_FIRST_TYPE		= 0x20E ;
const WPARAM	HATCH_PRICE_OK			= 0x22E ;
const WPARAM	HATCH_PRICE_EMONEY		= 0x22F ;
const WPARAM	HATCH_PRICE_SCORE		= 0x230 ;
const WPARAM	HATCH_PRICE_NONE		= 0x231 ;
const WPARAM	HATCH_EXCHANGE_PRICE	= 0x295 ;
const WPARAM	HATCH_SET_2318			= 0x0B ;
const WPARAM	HATCH_SOFTKEY_DIGIT		= 0x20B ;
const UINT		WM_DRAG_CHILD			= 0x7E8 ;
const LPARAM	HATCH_OWNER				= 0x8E ;
const int		HATCH_SLOT_AMOUNT		= 40 ;
const DWORD		HATCH_EGG_KIND			= 107 ;
const DWORD		HATCH_EUDEMON_KIND		= 108 ;

CDlgHatchBatch::CDlgHatchBatch(CWnd* pParent )
	: CMyDialog(CDlgHatchBatch::IDD, pParent)
{
	m_nExchangeSent = 0 ;
	m_nExchangeDone = 0 ;
	m_nExchangeCost = 0 ;
	m_nListMax = 0 ;
	m_nListCol = 0 ;
	m_nListRow = 0 ;
	m_rcList.left = 0 ;
	m_rcList.top = 0 ;
	m_rcList.right = 0 ;
	m_rcList.bottom = 0 ;
}


void CDlgHatchBatch::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1349, m_Btn1349);
	DDX_Control(pDX, 1504, m_Sta1504);
	DDX_Control(pDX, 1093, m_Edt1093);
	DDX_Control(pDX, 1484, m_Sta1484);
	DDX_Control(pDX, 1439, m_Btn1439);
	DDX_Control(pDX, 1307, m_Btn1307);
	DDX_Control(pDX, 1308, m_Btn1308);
	DDX_Control(pDX, 2481, m_Img2481);
	DDX_Control(pDX, 1306, m_Btn1306);
	DDX_Control(pDX, 1305, m_Btn1305);
	DDX_Control(pDX, 1303, m_Btn1303);
	DDX_Control(pDX, 1304, m_Btn1304);
	DDX_Control(pDX, 1302, m_Btn1302);
	DDX_Control(pDX, 1465, m_Sta1465);
	DDX_Control(pDX, 1466, m_Sta1466);
	DDX_Control(pDX, 1269, m_Btn1269);
	DDX_Control(pDX, 1464, m_Sta1464);
	DDX_Control(pDX, 1438, m_Btn1438);
	DDX_Control(pDX, 2534, m_Img2534);
	DDX_Control(pDX, 2532, m_Img2532);
	DDX_Control(pDX, 2530, m_Img2530);
	DDX_Control(pDX, 2528, m_Img2528);
	DDX_Control(pDX, 2526, m_Img2526);
	DDX_Control(pDX, 2524, m_Img2524);
	DDX_Control(pDX, 2523, m_Img2523);
	DDX_Control(pDX, 2520, m_Img2520);
	DDX_Control(pDX, 2517, m_Img2517);
	DDX_Control(pDX, 2514, m_Img2514);
	DDX_Control(pDX, 2511, m_Img2511);
	DDX_Control(pDX, 2508, m_Img2508);
	DDX_Control(pDX, 2505, m_Img2505);
	DDX_Control(pDX, 2502, m_Img2502);
	DDX_Control(pDX, 2499, m_Img2499);
	DDX_Control(pDX, 2496, m_Img2496);
	DDX_Control(pDX, 2493, m_Img2493);
	DDX_Control(pDX, 2490, m_Img2490);
	DDX_Control(pDX, 2487, m_Img2487);
	DDX_Control(pDX, 2484, m_Img2484);
	DDX_Control(pDX, 2480, m_Img2480);
	DDX_Control(pDX, 2479, m_Img2479);
	DDX_Control(pDX, 2478, m_Img2478);
	DDX_Control(pDX, 2477, m_Img2477);
	DDX_Control(pDX, 2476, m_Img2476);
	DDX_Control(pDX, 2475, m_Img2475);
	DDX_Control(pDX, 2474, m_Img2474);
	DDX_Control(pDX, 2473, m_Img2473);
	DDX_Control(pDX, 2472, m_Img2472);
	DDX_Control(pDX, 2471, m_Img2471);
	DDX_Control(pDX, 2470, m_Img2470);
	DDX_Control(pDX, 2469, m_Img2469);
	DDX_Control(pDX, 2468, m_Img2468);
	DDX_Control(pDX, 2467, m_Img2467);
	DDX_Control(pDX, 2466, m_Img2466);
	DDX_Control(pDX, 2465, m_Img2465);
	DDX_Control(pDX, 2464, m_Img2464);
	DDX_Control(pDX, 2463, m_Img2463);
	DDX_Control(pDX, 2462, m_Img2462);
	DDX_Control(pDX, 2461, m_Img2461);
	DDX_Control(pDX, 1348, m_Btn1348);
	DDX_Control(pDX, 1346, m_Btn1346);
	DDX_Control(pDX, 1344, m_Btn1344);
	DDX_Control(pDX, 1342, m_Btn1342);
	DDX_Control(pDX, 1340, m_Btn1340);
	DDX_Control(pDX, 1338, m_Btn1338);
	DDX_Control(pDX, 1336, m_Btn1336);
	DDX_Control(pDX, 1334, m_Btn1334);
	DDX_Control(pDX, 1332, m_Btn1332);
	DDX_Control(pDX, 1330, m_Btn1330);
	DDX_Control(pDX, 1328, m_Btn1328);
	DDX_Control(pDX, 1326, m_Btn1326);
	DDX_Control(pDX, 1324, m_Btn1324);
	DDX_Control(pDX, 1322, m_Btn1322);
	DDX_Control(pDX, 1320, m_Btn1320);
	DDX_Control(pDX, 1318, m_Btn1318);
	DDX_Control(pDX, 1316, m_Btn1316);
	DDX_Control(pDX, 1314, m_Btn1314);
	DDX_Control(pDX, 1312, m_Btn1312);
	DDX_Control(pDX, 1310, m_Btn1310);
	DDX_Control(pDX, 1301, m_Btn1301);
	DDX_Control(pDX, 1299, m_Btn1299);
	DDX_Control(pDX, 1297, m_Btn1297);
	DDX_Control(pDX, 1295, m_Btn1295);
	DDX_Control(pDX, 1293, m_Btn1293);
	DDX_Control(pDX, 1291, m_Btn1291);
	DDX_Control(pDX, 1289, m_Btn1289);
	DDX_Control(pDX, 1287, m_Btn1287);
	DDX_Control(pDX, 1285, m_Btn1285);
	DDX_Control(pDX, 1283, m_Btn1283);
	DDX_Control(pDX, 1281, m_Btn1281);
	DDX_Control(pDX, 1279, m_Btn1279);
	DDX_Control(pDX, 1277, m_Btn1277);
	DDX_Control(pDX, 1275, m_Btn1275);
	DDX_Control(pDX, 1273, m_Btn1273);
	DDX_Control(pDX, 1271, m_Btn1271);
	DDX_Control(pDX, 1268, m_Btn1268);
	DDX_Control(pDX, 1266, m_Btn1266);
	DDX_Control(pDX, 1264, m_Btn1264);
	DDX_Control(pDX, 1262, m_Btn1262);
	DDX_Control(pDX, 1347, m_Btn1347);
	DDX_Control(pDX, 1345, m_Btn1345);
	DDX_Control(pDX, 1343, m_Btn1343);
	DDX_Control(pDX, 1341, m_Btn1341);
	DDX_Control(pDX, 1339, m_Btn1339);
	DDX_Control(pDX, 1337, m_Btn1337);
	DDX_Control(pDX, 1335, m_Btn1335);
	DDX_Control(pDX, 1333, m_Btn1333);
	DDX_Control(pDX, 1331, m_Btn1331);
	DDX_Control(pDX, 1329, m_Btn1329);
	DDX_Control(pDX, 1327, m_Btn1327);
	DDX_Control(pDX, 1325, m_Btn1325);
	DDX_Control(pDX, 1323, m_Btn1323);
	DDX_Control(pDX, 1321, m_Btn1321);
	DDX_Control(pDX, 1319, m_Btn1319);
	DDX_Control(pDX, 1317, m_Btn1317);
	DDX_Control(pDX, 1315, m_Btn1315);
	DDX_Control(pDX, 1313, m_Btn1313);
	DDX_Control(pDX, 1311, m_Btn1311);
	DDX_Control(pDX, 1309, m_Btn1309);
	DDX_Control(pDX, 1300, m_Btn1300);
	DDX_Control(pDX, 1298, m_Btn1298);
	DDX_Control(pDX, 1296, m_Btn1296);
	DDX_Control(pDX, 1294, m_Btn1294);
	DDX_Control(pDX, 1292, m_Btn1292);
	DDX_Control(pDX, 1290, m_Btn1290);
	DDX_Control(pDX, 1288, m_Btn1288);
	DDX_Control(pDX, 1286, m_Btn1286);
	DDX_Control(pDX, 1284, m_Btn1284);
	DDX_Control(pDX, 1282, m_Btn1282);
	DDX_Control(pDX, 1280, m_Btn1280);
	DDX_Control(pDX, 1278, m_Btn1278);
	DDX_Control(pDX, 1276, m_Btn1276);
	DDX_Control(pDX, 1274, m_Btn1274);
	DDX_Control(pDX, 1272, m_Btn1272);
	DDX_Control(pDX, 1270, m_Btn1270);
	DDX_Control(pDX, 1267, m_Btn1267);
	DDX_Control(pDX, 1265, m_Btn1265);
	DDX_Control(pDX, 1263, m_Btn1263);
	DDX_Control(pDX, 1261, m_Btn1261);
	DDX_Control(pDX, 1503, m_Sta1503);
	DDX_Control(pDX, 1502, m_Sta1502);
	DDX_Control(pDX, 1501, m_Sta1501);
	DDX_Control(pDX, 1500, m_Sta1500);
	DDX_Control(pDX, 1499, m_Sta1499);
	DDX_Control(pDX, 1498, m_Sta1498);
	DDX_Control(pDX, 1497, m_Sta1497);
	DDX_Control(pDX, 1496, m_Sta1496);
	DDX_Control(pDX, 1495, m_Sta1495);
	DDX_Control(pDX, 1494, m_Sta1494);
	DDX_Control(pDX, 1493, m_Sta1493);
	DDX_Control(pDX, 1492, m_Sta1492);
	DDX_Control(pDX, 1491, m_Sta1491);
	DDX_Control(pDX, 1490, m_Sta1490);
	DDX_Control(pDX, 1489, m_Sta1489);
	DDX_Control(pDX, 1488, m_Sta1488);
	DDX_Control(pDX, 1487, m_Sta1487);
	DDX_Control(pDX, 1486, m_Sta1486);
	DDX_Control(pDX, 1485, m_Sta1485);
	DDX_Control(pDX, 1483, m_Sta1483);
	DDX_Control(pDX, 1482, m_Sta1482);
	DDX_Control(pDX, 1481, m_Sta1481);
	DDX_Control(pDX, 1480, m_Sta1480);
	DDX_Control(pDX, 1479, m_Sta1479);
	DDX_Control(pDX, 1478, m_Sta1478);
	DDX_Control(pDX, 1477, m_Sta1477);
	DDX_Control(pDX, 1476, m_Sta1476);
	DDX_Control(pDX, 1475, m_Sta1475);
	DDX_Control(pDX, 1474, m_Sta1474);
	DDX_Control(pDX, 1473, m_Sta1473);
	DDX_Control(pDX, 1472, m_Sta1472);
	DDX_Control(pDX, 1471, m_Sta1471);
	DDX_Control(pDX, 1470, m_Sta1470);
	DDX_Control(pDX, 1469, m_Sta1469);
	DDX_Control(pDX, 1468, m_Sta1468);
	DDX_Control(pDX, 1467, m_Sta1467);
	DDX_Control(pDX, 1463, m_Sta1463);
	DDX_Control(pDX, 1462, m_Sta1462);
	DDX_Control(pDX, 1461, m_Sta1461);
	DDX_Control(pDX, 1460, m_Sta1460);
	DDX_Control(pDX, 2533, m_Img2533);
	DDX_Control(pDX, 2531, m_Img2531);
	DDX_Control(pDX, 2529, m_Img2529);
	DDX_Control(pDX, 2527, m_Img2527);
	DDX_Control(pDX, 2525, m_Img2525);
	DDX_Control(pDX, 2522, m_Img2522);
	DDX_Control(pDX, 2519, m_Img2519);
	DDX_Control(pDX, 2518, m_Img2518);
	DDX_Control(pDX, 2515, m_Img2515);
	DDX_Control(pDX, 2512, m_Img2512);
	DDX_Control(pDX, 2509, m_Img2509);
	DDX_Control(pDX, 2506, m_Img2506);
	DDX_Control(pDX, 2503, m_Img2503);
	DDX_Control(pDX, 2500, m_Img2500);
	DDX_Control(pDX, 2497, m_Img2497);
	DDX_Control(pDX, 2494, m_Img2494);
	DDX_Control(pDX, 2491, m_Img2491);
	DDX_Control(pDX, 2488, m_Img2488);
	DDX_Control(pDX, 2485, m_Img2485);
	DDX_Control(pDX, 2482, m_Img2482);
	DDX_Control(pDX, 2456, m_Img2456);
	DDX_Control(pDX, 2455, m_Img2455);
	DDX_Control(pDX, 2454, m_Img2454);
	DDX_Control(pDX, 2453, m_Img2453);
	DDX_Control(pDX, 2448, m_Img2448);
	DDX_Control(pDX, 2447, m_Img2447);
	DDX_Control(pDX, 2446, m_Img2446);
	DDX_Control(pDX, 2445, m_Img2445);
	DDX_Control(pDX, 2440, m_Img2440);
	DDX_Control(pDX, 2439, m_Img2439);
	DDX_Control(pDX, 2438, m_Img2438);
	DDX_Control(pDX, 2437, m_Img2437);
	DDX_Control(pDX, 2432, m_Img2432);
	DDX_Control(pDX, 2431, m_Img2431);
	DDX_Control(pDX, 2430, m_Img2430);
	DDX_Control(pDX, 2429, m_Img2429);
	DDX_Control(pDX, 2424, m_Img2424);
	DDX_Control(pDX, 2423, m_Img2423);
	DDX_Control(pDX, 2422, m_Img2422);
	DDX_Control(pDX, 2421, m_Img2421);
	DDX_Control(pDX, 1260, m_Btn1260);
	DDX_Control(pDX, 1259, m_Btn1259);
	DDX_Control(pDX, 1258, m_Btn1258);
	DDX_Control(pDX, 1459, m_Sta1459);
	DDX_Control(pDX, 1458, m_Sta1458);
	DDX_Control(pDX, 1457, m_Sta1457);
	DDX_Control(pDX, 2419, m_Img2419);
	DDX_Control(pDX, 2420, m_Img2420);
}


BEGIN_MESSAGE_MAP(CDlgHatchBatch, CMyDialog)
	ON_BN_CLICKED(1260, OnBtnAllContrast)
	ON_BN_CLICKED(1259, OnBtnHelp)
	ON_BN_CLICKED(1258, OnBtnClose)
	ON_BN_CLICKED(1438, OnBtnList)
	ON_BN_CLICKED(1269, OnBtnBuy)
	ON_BN_CLICKED(1303, OnBtnDhjf)
	ON_BN_CLICKED(1304, OnBtnExchange)
	ON_BN_CLICKED(1305, OnBtnPartExchange)
	ON_BN_CLICKED(1306, OnBtnAllExchange)
	ON_BN_CLICKED(1308, OnBtnSoftKey)
	ON_BN_CLICKED(1307, OnBtnQuery)
	ON_BN_CLICKED(1439, OnBtnBatchList)
	ON_BN_CLICKED(1302, OnBtnCancel)
	ON_BN_CLICKED(1349, OnBtnAllJudge)
END_MESSAGE_MAP()

BOOL CDlgHatchBatch::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 0 ;
	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	m_dlgSoftKey.Register ( 516, this, 0, 0 ) ;
	m_dlgSoftKey.SetDlgPos ( 48, 148, 150, 150 ) ;
	m_dlgSoftKey.ShowWindow ( 1 ) ;
	m_dlgSoftKey.EnableWindow ( false ) ;

	m_Sta1457.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1457.SetFontType ( 2 ) ;
	m_Sta1457.SetWindowText ( GameDataSetQuery()->GetStr ( 129225 ) ) ;
	m_Sta1484.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1484.SetFontType ( 2 ) ;
	m_Sta1484.SetWindowText ( GameDataSetQuery()->GetStr ( 127241 ) ) ;
	m_Edt1093.Init ( rect.left, rect.top, false, "hatcheryrim01", 0, 0xFFFFFF ) ;
	m_Edt1093.SetOffset ( CPoint ( 4, 3 ) ) ;
	::SendMessage ( m_Edt1093.m_hWnd, EM_LIMITTEXT, 10, 0 ) ;
	m_Btn1307.Init ( rect.left, rect.top, "hat_confirm", 0, 0, "NULL", 0 ) ;
	m_Btn1308.Init ( rect.left, rect.top, "SoftKey", 0, 0, "NULL", 0 ) ;
	m_Btn1438.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "SelectSashBg01", 0 ) ;
	m_Btn1438.SetBkOffset ( 3, -1 ) ;
	m_Btn1439.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "SelectSashBg01", 0 ) ;
	m_Btn1439.SetBkOffset ( 3, -1 ) ;
	m_Sta1458.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta1458.SetFontName ( 0 ) ;
	m_Sta1458.SetFontType ( 3 ) ;
	m_Sta1458.SetFontSize ( 8, 16 ) ;
	m_Sta1458.SetFontColor ( 0xC69608 ) ;
	m_Sta1458.SetWindowText ( GameDataSetQuery()->GetStr ( 127238 ) ) ;
	m_Sta1465.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta1465.SetFontName ( 0 ) ;
	m_Sta1465.SetFontType ( 3 ) ;
	m_Sta1465.SetFontSize ( 8, 16 ) ;
	m_Sta1465.SetFontColor ( 0xFF0000 ) ;
	m_Sta1465.SetWindowText ( GameDataSetQuery()->GetStr ( 127239 ) ) ;
	m_Sta1466.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_Sta1466.SetFontColor ( 0xFFF0 ) ;
	m_Btn1269.Init ( rect.left, rect.top, "hat_buy", 0, 0, "NULL", 0 ) ;
	m_Sta1464.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_Sta1464.SetFontColor ( 0xFFFFFF ) ;
	m_Sta1504.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_Sta1504.SetFontColor ( 0xFFEA00 ) ;
	m_Sta1504.SetWindowText ( GameDataSetQuery()->GetStr ( 127276 ) ) ;
	m_Img2420.Init ( rect.left, rect.top, "PublicSash50", 2, -1, "NULL" ) ;
	m_Img2481.Init ( rect.left, rect.top, "hat_judge002", 2, -1, "NULL" ) ;
	m_Sta1459.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_Sta1459.SetFontColor ( 0xFFFFFF ) ;
	m_Btn1259.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_Btn1258.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_Btn1303.Init ( rect.left, rect.top, "dhjf", 0, 0, "NULL", 0 ) ;
	m_Btn1304.Init ( rect.left, rect.top, "allchange", 0, 0, "NULL", 0 ) ;
	m_Btn1302.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_Btn1260.Init ( rect.left, rect.top, "allcontrast", 0, 0, "NULL", 0 ) ;
	m_Btn1306.Init ( rect.left, rect.top, "AllChangeNewEgg", 0, 0, "NULL", 0 ) ;
	m_Btn1349.Init ( rect.left, rect.top, "alljudge", 0, 0, "NULL", 0 ) ;
	m_Btn1305.Init ( rect.left, rect.top, "ChangeNewEgg", 0, 0, "NULL", 0 ) ;
	m_Img2419.Init ( rect.left, rect.top, NULL, 18, -1, "NULL" ) ;
	m_Img2419.SetItemPos ( 142 ) ;

	m_pStaSlot[0] = &m_Sta1460 ;	m_pBtnSlotA[0] = &m_Btn1261 ;	m_pBtnSlotB[0] = &m_Btn1262 ;	m_pImgSlot[0] = &m_Img2421 ;	m_pImgSlotBk[0] = &m_Img2461 ;
	m_pStaSlot[1] = &m_Sta1461 ;	m_pBtnSlotA[1] = &m_Btn1263 ;	m_pBtnSlotB[1] = &m_Btn1264 ;	m_pImgSlot[1] = &m_Img2422 ;	m_pImgSlotBk[1] = &m_Img2462 ;
	m_pStaSlot[2] = &m_Sta1462 ;	m_pBtnSlotA[2] = &m_Btn1265 ;	m_pBtnSlotB[2] = &m_Btn1266 ;	m_pImgSlot[2] = &m_Img2423 ;	m_pImgSlotBk[2] = &m_Img2463 ;
	m_pStaSlot[3] = &m_Sta1463 ;	m_pBtnSlotA[3] = &m_Btn1267 ;	m_pBtnSlotB[3] = &m_Btn1268 ;	m_pImgSlot[3] = &m_Img2424 ;	m_pImgSlotBk[3] = &m_Img2464 ;
	m_pStaSlot[4] = &m_Sta1467 ;	m_pBtnSlotA[4] = &m_Btn1270 ;	m_pBtnSlotB[4] = &m_Btn1271 ;	m_pImgSlot[4] = &m_Img2429 ;	m_pImgSlotBk[4] = &m_Img2465 ;
	m_pStaSlot[5] = &m_Sta1468 ;	m_pBtnSlotA[5] = &m_Btn1272 ;	m_pBtnSlotB[5] = &m_Btn1273 ;	m_pImgSlot[5] = &m_Img2430 ;	m_pImgSlotBk[5] = &m_Img2466 ;
	m_pStaSlot[6] = &m_Sta1469 ;	m_pBtnSlotA[6] = &m_Btn1274 ;	m_pBtnSlotB[6] = &m_Btn1275 ;	m_pImgSlot[6] = &m_Img2431 ;	m_pImgSlotBk[6] = &m_Img2467 ;
	m_pStaSlot[7] = &m_Sta1470 ;	m_pBtnSlotA[7] = &m_Btn1276 ;	m_pBtnSlotB[7] = &m_Btn1277 ;	m_pImgSlot[7] = &m_Img2432 ;	m_pImgSlotBk[7] = &m_Img2468 ;
	m_pStaSlot[8] = &m_Sta1471 ;	m_pBtnSlotA[8] = &m_Btn1278 ;	m_pBtnSlotB[8] = &m_Btn1279 ;	m_pImgSlot[8] = &m_Img2437 ;	m_pImgSlotBk[8] = &m_Img2469 ;
	m_pStaSlot[9] = &m_Sta1472 ;	m_pBtnSlotA[9] = &m_Btn1280 ;	m_pBtnSlotB[9] = &m_Btn1281 ;	m_pImgSlot[9] = &m_Img2438 ;	m_pImgSlotBk[9] = &m_Img2470 ;
	m_pStaSlot[10] = &m_Sta1473 ;	m_pBtnSlotA[10] = &m_Btn1282 ;	m_pBtnSlotB[10] = &m_Btn1283 ;	m_pImgSlot[10] = &m_Img2439 ;	m_pImgSlotBk[10] = &m_Img2471 ;
	m_pStaSlot[11] = &m_Sta1474 ;	m_pBtnSlotA[11] = &m_Btn1284 ;	m_pBtnSlotB[11] = &m_Btn1285 ;	m_pImgSlot[11] = &m_Img2440 ;	m_pImgSlotBk[11] = &m_Img2472 ;
	m_pStaSlot[12] = &m_Sta1475 ;	m_pBtnSlotA[12] = &m_Btn1286 ;	m_pBtnSlotB[12] = &m_Btn1287 ;	m_pImgSlot[12] = &m_Img2445 ;	m_pImgSlotBk[12] = &m_Img2473 ;
	m_pStaSlot[13] = &m_Sta1476 ;	m_pBtnSlotA[13] = &m_Btn1288 ;	m_pBtnSlotB[13] = &m_Btn1289 ;	m_pImgSlot[13] = &m_Img2446 ;	m_pImgSlotBk[13] = &m_Img2474 ;
	m_pStaSlot[14] = &m_Sta1477 ;	m_pBtnSlotA[14] = &m_Btn1290 ;	m_pBtnSlotB[14] = &m_Btn1291 ;	m_pImgSlot[14] = &m_Img2447 ;	m_pImgSlotBk[14] = &m_Img2475 ;
	m_pStaSlot[15] = &m_Sta1478 ;	m_pBtnSlotA[15] = &m_Btn1292 ;	m_pBtnSlotB[15] = &m_Btn1293 ;	m_pImgSlot[15] = &m_Img2448 ;	m_pImgSlotBk[15] = &m_Img2476 ;
	m_pStaSlot[16] = &m_Sta1479 ;	m_pBtnSlotA[16] = &m_Btn1294 ;	m_pBtnSlotB[16] = &m_Btn1295 ;	m_pImgSlot[16] = &m_Img2453 ;	m_pImgSlotBk[16] = &m_Img2477 ;
	m_pStaSlot[17] = &m_Sta1480 ;	m_pBtnSlotA[17] = &m_Btn1296 ;	m_pBtnSlotB[17] = &m_Btn1297 ;	m_pImgSlot[17] = &m_Img2454 ;	m_pImgSlotBk[17] = &m_Img2478 ;
	m_pStaSlot[18] = &m_Sta1481 ;	m_pBtnSlotA[18] = &m_Btn1298 ;	m_pBtnSlotB[18] = &m_Btn1299 ;	m_pImgSlot[18] = &m_Img2455 ;	m_pImgSlotBk[18] = &m_Img2479 ;
	m_pStaSlot[19] = &m_Sta1482 ;	m_pBtnSlotA[19] = &m_Btn1300 ;	m_pBtnSlotB[19] = &m_Btn1301 ;	m_pImgSlot[19] = &m_Img2456 ;	m_pImgSlotBk[19] = &m_Img2480 ;
	m_pStaSlot[20] = &m_Sta1483 ;	m_pBtnSlotA[20] = &m_Btn1309 ;	m_pBtnSlotB[20] = &m_Btn1310 ;	m_pImgSlot[20] = &m_Img2482 ;	m_pImgSlotBk[20] = &m_Img2484 ;
	m_pStaSlot[21] = &m_Sta1485 ;	m_pBtnSlotA[21] = &m_Btn1311 ;	m_pBtnSlotB[21] = &m_Btn1312 ;	m_pImgSlot[21] = &m_Img2485 ;	m_pImgSlotBk[21] = &m_Img2487 ;
	m_pStaSlot[22] = &m_Sta1486 ;	m_pBtnSlotA[22] = &m_Btn1313 ;	m_pBtnSlotB[22] = &m_Btn1314 ;	m_pImgSlot[22] = &m_Img2488 ;	m_pImgSlotBk[22] = &m_Img2490 ;
	m_pStaSlot[23] = &m_Sta1487 ;	m_pBtnSlotA[23] = &m_Btn1315 ;	m_pBtnSlotB[23] = &m_Btn1316 ;	m_pImgSlot[23] = &m_Img2491 ;	m_pImgSlotBk[23] = &m_Img2493 ;
	m_pStaSlot[24] = &m_Sta1488 ;	m_pBtnSlotA[24] = &m_Btn1317 ;	m_pBtnSlotB[24] = &m_Btn1318 ;	m_pImgSlot[24] = &m_Img2494 ;	m_pImgSlotBk[24] = &m_Img2496 ;
	m_pStaSlot[25] = &m_Sta1489 ;	m_pBtnSlotA[25] = &m_Btn1319 ;	m_pBtnSlotB[25] = &m_Btn1320 ;	m_pImgSlot[25] = &m_Img2497 ;	m_pImgSlotBk[25] = &m_Img2499 ;
	m_pStaSlot[26] = &m_Sta1490 ;	m_pBtnSlotA[26] = &m_Btn1321 ;	m_pBtnSlotB[26] = &m_Btn1322 ;	m_pImgSlot[26] = &m_Img2500 ;	m_pImgSlotBk[26] = &m_Img2502 ;
	m_pStaSlot[27] = &m_Sta1491 ;	m_pBtnSlotA[27] = &m_Btn1323 ;	m_pBtnSlotB[27] = &m_Btn1324 ;	m_pImgSlot[27] = &m_Img2503 ;	m_pImgSlotBk[27] = &m_Img2505 ;
	m_pStaSlot[28] = &m_Sta1492 ;	m_pBtnSlotA[28] = &m_Btn1325 ;	m_pBtnSlotB[28] = &m_Btn1326 ;	m_pImgSlot[28] = &m_Img2506 ;	m_pImgSlotBk[28] = &m_Img2508 ;
	m_pStaSlot[29] = &m_Sta1493 ;	m_pBtnSlotA[29] = &m_Btn1327 ;	m_pBtnSlotB[29] = &m_Btn1328 ;	m_pImgSlot[29] = &m_Img2509 ;	m_pImgSlotBk[29] = &m_Img2511 ;
	m_pStaSlot[30] = &m_Sta1494 ;	m_pBtnSlotA[30] = &m_Btn1329 ;	m_pBtnSlotB[30] = &m_Btn1330 ;	m_pImgSlot[30] = &m_Img2512 ;	m_pImgSlotBk[30] = &m_Img2514 ;
	m_pStaSlot[31] = &m_Sta1495 ;	m_pBtnSlotA[31] = &m_Btn1331 ;	m_pBtnSlotB[31] = &m_Btn1332 ;	m_pImgSlot[31] = &m_Img2515 ;	m_pImgSlotBk[31] = &m_Img2517 ;
	m_pStaSlot[32] = &m_Sta1496 ;	m_pBtnSlotA[32] = &m_Btn1333 ;	m_pBtnSlotB[32] = &m_Btn1334 ;	m_pImgSlot[32] = &m_Img2518 ;	m_pImgSlotBk[32] = &m_Img2520 ;
	m_pStaSlot[33] = &m_Sta1497 ;	m_pBtnSlotA[33] = &m_Btn1335 ;	m_pBtnSlotB[33] = &m_Btn1336 ;	m_pImgSlot[33] = &m_Img2519 ;	m_pImgSlotBk[33] = &m_Img2523 ;
	m_pStaSlot[34] = &m_Sta1498 ;	m_pBtnSlotA[34] = &m_Btn1337 ;	m_pBtnSlotB[34] = &m_Btn1338 ;	m_pImgSlot[34] = &m_Img2522 ;	m_pImgSlotBk[34] = &m_Img2524 ;
	m_pStaSlot[35] = &m_Sta1499 ;	m_pBtnSlotA[35] = &m_Btn1339 ;	m_pBtnSlotB[35] = &m_Btn1340 ;	m_pImgSlot[35] = &m_Img2525 ;	m_pImgSlotBk[35] = &m_Img2526 ;
	m_pStaSlot[36] = &m_Sta1500 ;	m_pBtnSlotA[36] = &m_Btn1341 ;	m_pBtnSlotB[36] = &m_Btn1342 ;	m_pImgSlot[36] = &m_Img2527 ;	m_pImgSlotBk[36] = &m_Img2528 ;
	m_pStaSlot[37] = &m_Sta1501 ;	m_pBtnSlotA[37] = &m_Btn1343 ;	m_pBtnSlotB[37] = &m_Btn1344 ;	m_pImgSlot[37] = &m_Img2529 ;	m_pImgSlotBk[37] = &m_Img2530 ;
	m_pStaSlot[38] = &m_Sta1502 ;	m_pBtnSlotA[38] = &m_Btn1345 ;	m_pBtnSlotB[38] = &m_Btn1346 ;	m_pImgSlot[38] = &m_Img2531 ;	m_pImgSlotBk[38] = &m_Img2532 ;
	m_pStaSlot[39] = &m_Sta1503 ;	m_pBtnSlotA[39] = &m_Btn1347 ;	m_pBtnSlotB[39] = &m_Btn1348 ;	m_pImgSlot[39] = &m_Img2533 ;	m_pImgSlotBk[39] = &m_Img2534 ;

	for ( int i = 0; i < HATCH_SLOT_AMOUNT; i++ )
	{
		m_pImgSlot[i]->Init ( rect.left, rect.top, NULL, 18, -1, "NULL" ) ;
		m_pImgSlot[i]->SetItemPos ( 142 ) ;
		m_pStaSlot[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaSlot[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 129228 ) ) ;
		m_pStaSlot[i]->SetFontColor ( 0xFF0000 ) ;
		m_pBtnSlotA[i]->Init ( rect.left, rect.top, "hat_trybuy", 0, 0, "NULL", 0 ) ;
		m_pBtnSlotB[i]->Init ( rect.left, rect.top, "fh_identify", 0, 0, "NULL", 0 ) ;
		m_pImgSlotBk[i]->Init ( rect.left, rect.top, "", 2, -1, "NULL" ) ;
	}
	m_dlgList.Register ( 2329, CDlgHatchBatch::GetParent (), 2, 0 ) ;
	m_dlgList.ShowWindow ( SW_SHOW ) ;
	m_dlgList.EnableWindow ( false ) ;
	m_dlgList.m_hNotifyWnd = this->GetSafeHwnd () ;
	m_strBg = "fh_bg" ;
	return TRUE;
}

void CDlgHatchBatch::OnHatchResult(int nResult)
{
	if ( nResult != 2 && nResult != 1 && nResult != 3 )
		return ;
	char szName[64] = "" ;
	char szMsg[256] = "" ;
	m_dwHatchTime = ::TimeGet () ;
	m_Edt1093.GetWindowText ( szName, 64 ) ;
	if ( nResult == 2 )
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127243 ), szName ) ;
	else if ( nResult == 1 )
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127244 ), szName ) ;
	else if ( nResult == 3 )
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127245 ) ) ;
	g_objHero.SetActionMessage ( szMsg ) ;
	::PostCmd ( CMD_NORMAL + 86, 0 ) ;
	m_Img2419.RemoveImage () ;
	m_Sta1459.SetWindowText ( "" ) ;
	m_idMain = 0 ;
}

void CDlgHatchBatch::Reset()
{
	m_Edt1093.SetWindowText ( "" ) ;
	m_dwHatchTime = 0 ;
	m_Sta1458.SetFontColor ( 0xC69608 ) ;
	m_Sta1458.SetWindowText ( GameDataSetQuery()->GetStr ( 127238 ) ) ;
	m_Btn1303.ChangeImage ( "dhjfdisable" ) ;
	m_Btn1303.EnableWindow ( false ) ;
	m_Btn1305.ChangeImage ( "ChangeNewEgg_Disable" ) ;
	m_Btn1305.EnableWindow ( false ) ;
	m_Btn1260.ChangeImage ( "allcontrastdisable" ) ;
	m_Btn1260.EnableWindow ( false ) ;
	m_Sta1466.SetWindowText ( GameDataSetQuery()->GetStr ( 129229 ) ) ;
	m_Sta1464.SetWindowText ( GameDataSetQuery()->GetStr ( 129230 ) ) ;
	m_Img2419.RemoveImage () ;
	m_Sta1459.SetWindowText ( "" ) ;
	m_idDrag = 0 ;
	m_nDragMode = 0 ;
	m_idMain = 0 ;
	m_nRoomLimit = 0 ;
	m_setEgg.erase ( m_setEgg.begin (), m_setEgg.end () ) ;
	m_nData230C = -1 ;
	m_nSelSlot = -1 ;
	m_nHoverSlot = -1 ;
	m_infoExchange.nHatchSent = 0 ;
	m_bShowList = false ;
	m_bShowBatch = false ;
	m_nListMax = 0 ;
	m_nPickHitarte = 0 ;
	m_idPickType = 0 ;
	m_bExchangeFail = FALSE ;
	m_dwQueryTime = 0 ;
	m_nExchangeSent = 0 ;
	m_nExchangeDone = 0 ;
	memset ( m_dwSlotFlag, 0, sizeof ( m_dwSlotFlag ) ) ;
	for ( int i = 0; i < HATCH_SLOT_AMOUNT; i++ )
	{
		m_pStaSlot[i]->EnableWindow ( false ) ;
		m_pBtnSlotA[i]->EnableWindow ( false ) ;
		m_pBtnSlotB[i]->EnableWindow ( false ) ;
		m_pImgSlotBk[i]->EnableWindow ( false ) ;
		m_pImgSlot[i]->EnableWindow ( true ) ;
		m_pImgSlot[i]->RemoveImage () ;
	}
	int nMax = g_objHero.GetPackageMaxItemAmount () ;
	if ( nMax < HATCH_SLOT_AMOUNT )
	{
		for ( int j = nMax; j < HATCH_SLOT_AMOUNT; j++ )
		{
			m_pImgSlot[j]->EnableWindow ( false ) ;
			m_pImgSlot[j]->RemoveImage () ;
		}
	}
	if ( m_dlgSoftKey.IsWindowEnabled () )
		m_dlgSoftKey.EnableWindow ( false ) ;
}

BOOL CDlgHatchBatch::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	if ( g_objHero.GetData1428 () )
		g_objHero.SetData1428 ( 0 ) ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;

	m_Sta1465.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1269.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1464.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1504.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1438.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Img2420.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn1260.IsWindowEnabled () )
	{
		m_Btn1260.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1459.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	else
	{
		if ( m_dwHatchTime && m_dwHatchTime + 10000 < ::TimeGet () )
		{
			m_dwHatchTime = 0 ;
			m_Sta1458.SetFontColor ( 0xC69608 ) ;
			m_Sta1458.SetWindowText ( GameDataSetQuery()->GetStr ( 127238 ) ) ;
		}
		m_Sta1458.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_Btn1259.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1258.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1457.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Img2419.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1303.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1304.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1306.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1349.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1305.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1302.Show ( m_Pnt.x, m_Pnt.y ) ;

	for ( int i = 0; i < HATCH_SLOT_AMOUNT; i++ )
	{
		m_pImgSlot[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaSlot[i]->IsWindowEnabled () )
			m_pStaSlot[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pItem )
		{
			if ( !pItem->GetRecord0A8 ()
				|| ( pItem->GetRecord0A8 () && ( ( DWORD* )pItem->GetRecord0A8 () )[2] + 600000 < ::TimeGet () ) )
			{
				pItem->FreeRecord0A8 () ;
				m_pBtnSlotA[i]->EnableWindow ( false ) ;
			}
		}
		else if ( m_pBtnSlotA[i]->IsWindowEnabled () )
			m_pBtnSlotA[i]->EnableWindow ( false ) ;
		if ( m_pBtnSlotA[i]->IsWindowEnabled () )
			m_pBtnSlotA[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( pItem && pItem->GetData0AC () == 1 && m_pBtnSlotB[i]->IsWindowEnabled () )
			m_pBtnSlotB[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgSlotBk[i]->IsWindowEnabled () )
			m_pImgSlotBk[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( ::TimeGet () - m_dwQueryTime > 5000 )
	{
		for ( int j = 0; j < g_objHero.GetPackageMaxItemAmount (); j++ )
		{
			CItem* pItem = g_objHero.GetPackageItemByIndex ( j ) ;
			if ( pItem && pItem->GetTypeID () % 10000000 / 10000 == HATCH_EUDEMON_KIND )
			{
				if ( ( int )( pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ) < 0
					|| pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 == 0 )
					g_objHero.QueryPackage () ;
			}
		}
		m_dwQueryTime = ::TimeGet () ;
	}
	m_Sta1484.Show ( m_Pnt.x, m_Pnt.y ) ;
	char szText[64] = "" ;
	m_Edt1093.GetWindowText ( szText, 64 ) ;
	if ( m_Edt1093.GetWindowTextLength () <= 1 && szText[0] == '0' )
		m_Edt1093.SetWindowText ( "" ) ;
	m_Edt1093.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1439.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1307.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1308.Show ( m_Pnt.x, m_Pnt.y ) ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	CRect rc ;
	CMyDialog::GetDlgRect ( rc ) ;
	m_dlgSoftKey.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( g_objHero.QueryData5E10 ( 0 ) )
	{
		m_Img2481.Show ( m_Pnt.x, m_Pnt.y ) ;
		::GetWindowRect ( m_Img2481.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
		{
			CPoint ptTip ( rc.left, rc.top ) ;
			::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &ptTip ) ;
			ShowTipText ( GameDataSetQuery()->GetStr ( 129999 ), ptTip.x, ptTip.y, 16, 0xFFFFFF, 0 ) ;
		}
	}
	::GetWindowRect ( m_Btn1269.m_hWnd, rc ) ;
	if ( ::PtInRect ( rc, pt ) )
	{
		CPoint ptTip ( rc.left, rc.top ) ;
		::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &ptTip ) ;
		ShowTipText ( GameDataSetQuery()->GetStr ( 127242 ), ptTip.x - 30, ptTip.y, 12, 0xFFFFFF, 0 ) ;
	}

	if ( m_bShowList )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogListBg", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp )
			{
				int nHeight = pBmp->GetHeight () ;
				int nWidth = pBmp->GetWidth () ;
				RECT rcSrc = { 0, 0, nWidth, nHeight } ;
				pAni->ShowEx ( 0, m_rcList.left, m_rcList.top, &rcSrc, m_rcList.right - m_rcList.left, m_rcList.bottom - m_rcList.top, 0, 0 ) ;
			}
		}
		IAni* pAniRow = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "hsp_bs", EXIGENCE_IMMEDIATE ) ;
		BOOL bHover = this->TestList ( false ) ;
		CMySize sizeFont ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		int x = m_rcList.left + 2 ;
		const char* pszTitle[3] = { "hsp_zspet", "hsp_fspet", "hsp_tspet" } ;
		for ( int nCol = 0; nCol < 3; nCol++ )
		{
			IAni* pAniTitle = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pszTitle[nCol], EXIGENCE_IMMEDIATE ) ;
			if ( pAniTitle )
				pAniTitle->Show ( 0, x, m_rcList.top + 4, 0, 0 ) ;
			for ( UINT nRow = 0; nRow < m_setRecommend[nCol].size (); nRow++ )
			{
				if ( pAniRow )
					pAniRow->Show ( 0, x, m_rcList.top + 28 + 16 * nRow, 0, 0 ) ;
				CItem* pItem = g_objShop.GetItemByTypeID ( m_setRecommend[nCol][nRow].idType ) ;
				if ( pItem )
				{
					if ( bHover && nCol == m_nListCol && ( int )nRow == m_nListRow )
						CMyBitmap::ShowString ( x + 16, m_rcList.top + 28 + 16 * nRow, 0xFFFF0000, pItem->GetName (), NULL, 0, 0 ) ;
					else
						CMyBitmap::ShowString ( x + 16, m_rcList.top + 28 + 16 * nRow, 0xFFFFFFFF, pItem->GetName (), NULL, 0, 0 ) ;
				}
			}
			x += ( sizeFont.iHeight / 2 ) * 20 + 4 ;
		}
		return true ;
	}
	if ( m_bShowBatch && RoleDataQueryEx()->GetBatchAmount () > 0 )
	{
		CMySize sizeFont ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		CRect rcEdit ;
		::GetWindowRect ( m_Edt1093.m_hWnd, rcEdit ) ;
		CPoint ptEdit ( rcEdit.left, rcEdit.bottom ) ;
		::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &ptEdit ) ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp )
			{
				int nHeight = pBmp->GetHeight () ;
				int nWidth = pBmp->GetWidth () ;
				RECT rcSrc = { 0, 0, nWidth, nHeight } ;
				pAni->ShowEx ( 0, ptEdit.x, ptEdit.y - 2, &rcSrc, ( sizeFont.iHeight / 2 ) * 20, RoleDataQueryEx()->GetBatchAmount () * 16 + 4, 0, 0 ) ;
			}
		}
		for ( int k = 0; k < RoleDataQueryEx()->GetBatchAmount (); k++ )
		{
			char szBatch[64] = "" ;
			sprintf ( szBatch, "%u", RoleDataQueryEx()->GetBatch ( k ) ) ;
			CMyBitmap::ShowString ( ptEdit.x + 2, ptEdit.y + 16 * k + 2, 0xFFFFFFFF, szBatch, NULL, 0, 0 ) ;
		}
	}
	if ( m_nHoverSlot == -1 )
		return true ;
	if ( gpDlgShell->m_DlgConfirm.m_bShow == 1 )
		return true ;
	char szTip[256] = "" ;
	DWORD dwFlag = m_dwSlotFlag[m_nHoverSlot] ;
	if ( ( dwFlag & 1 ) && ( dwFlag & 2 ) && ( dwFlag & 4 ) )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161360 ) ) ;
	else if ( ( dwFlag & 1 ) && ( dwFlag & 2 ) )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 129231 ) ) ;
	else if ( ( dwFlag & 1 ) && ( dwFlag & 4 ) )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161361 ) ) ;
	else if ( ( dwFlag & 2 ) && ( dwFlag & 4 ) )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161362 ) ) ;
	else if ( dwFlag & 1 )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 129232 ) ) ;
	else if ( dwFlag & 2 )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 129233 ) ) ;
	else if ( dwFlag & 4 )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161358 ) ) ;
	else
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 129234 ) ) ;
	CPoint ptTip ;
	::GetCursorPos ( &ptTip ) ;
	::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &ptTip ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			RECT rcSrc = { 0, 0, nWidth, nHeight } ;
			pAni->ShowEx ( 0, ptTip.x - 2, ptTip.y - 18, &rcSrc, strlen ( szTip ) * sizeFont.iWidth + 5, sizeFont.iHeight + 4, 0, 0 ) ;
		}
	}
	CMyBitmap::ShowString ( ptTip.x, ptTip.y - 16, 0xFFFFFFFF, szTip, NULL, 0, 0 ) ;
	return true ;
}

void CDlgHatchBatch::OnBtnAllContrast()
{
	if ( this->TestPickUp () == 1 )
		return ;
	if ( !this->TestAlive () )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idMain, true ) ;
	if ( !pItem )
	{
		pItem = g_objHero.GetItem1C00 () ;
		if ( !pItem || pItem->GetID () != m_idMain )
		{
			::PostCmd ( CMD_NORMAL + 197, 161482 ) ;
			m_Img2419.RemoveImage () ;
			m_Sta1459.SetWindowText ( "" ) ;
			m_idMain = 0 ;
			return ;
		}
	}
	pItem->SetData0AC ( 0 ) ;
	m_bAll = false ;
	this->CountEggs () ;
}

int CDlgHatchBatch::CountEggs()
{
	int nCount = 0 ;
	bool bEgg = false ;
	bool bMatch = false ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pEgg )
			continue ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 != HATCH_EGG_KIND )
			continue ;
		if ( m_bAll )
		{
			if ( !pEgg->GetData0AC () )
				nCount++ ;
		}
		else
		{
			CItem* pMain = g_objHero.GetItem ( m_idMain, true ) ;
			if ( !pMain )
			{
				pMain = g_objHero.GetItem1C00 () ;
				if ( pMain && pMain->GetID () != m_idMain )
					pMain = NULL ;
			}
			if ( pMain )
			{
				OBJID idType = pMain->GetTypeID () % 10000 / 10 * 10 ;
				if ( pEgg->GetTypeID () % 1000 == idType % 1000 || this->TestTypePair ( idType, pEgg->GetTypeID () ) )
				{
					if ( !pEgg->GetData0AC () )
						nCount++ ;
					if ( !bMatch )
						bMatch = true ;
				}
			}
		}
		if ( !bEgg )
			bEgg = true ;
	}
	if ( bEgg && ( m_bAll || bMatch || nCount ) )
	{
		m_nSelSlot = -1 ;
		this->HatchConfirm ( nCount ) ;
		return nCount ;
	}
	::PostCmd ( CMD_NORMAL + 197, 127278 ) ;
	return 0 ;
}

void CDlgHatchBatch::SendHatch()
{
	m_infoExchange.nHatchSent = 0 ;
	m_infoExchange.nHatchDone = 0 ;
	CItem* pMain = g_objHero.GetItem ( m_idMain, true ) ;
	if ( !pMain )
	{
		pMain = g_objHero.GetItem1C00 () ;
		if ( pMain && pMain->GetID () != m_idMain )
			pMain = NULL ;
	}
	g_objHero.SendPackage78ActionB ( m_nHatchAmount ) ;
	if ( pMain && !m_bAll )
	{
		g_objHero.SendPackage78Action4 ( pMain->GetID (), 12 ) ;
		m_infoExchange.nHatchSent++ ;
	}
	if ( m_nSelSlot != -1 )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( m_nSelSlot ) ;
		if ( pEgg && !pEgg->GetData0AC () )
		{
			g_objHero.SendPackage78Action4 ( pEgg->GetID (), 13 ) ;
			m_infoExchange.nHatchSent++ ;
		}
		return ;
	}
	int nSent = 0 ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT && nSent < m_nHatchAmount; i++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pEgg )
			continue ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 != HATCH_EGG_KIND )
			continue ;
		if ( pEgg->GetData0AC () )
			continue ;
		if ( !m_bAll )
		{
			if ( !pMain )
				continue ;
			OBJID idType = pMain->GetTypeID () % 10000 / 10 * 10 ;
			if ( pEgg->GetData0AC () )
				continue ;
			if ( pEgg->GetTypeID () % 1000 != idType % 1000 && !this->TestTypePair ( idType, pEgg->GetTypeID () ) )
				continue ;
		}
		g_objHero.SendPackage78Action4 ( pEgg->GetID (), 13 ) ;
		m_infoExchange.nHatchSent++ ;
		nSent++ ;
	}
}

void CDlgHatchBatch::HatchConfirm(int nAmount)
{
	m_nHatchAmount = 0 ;
	if ( nAmount > 0 )
	{
		int nScore = 0 ;
		bool bEnough = false ;
		for ( int i = 0; i < g_objHero.GetItemAmount ( PACKAGE_BAG ); i++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
			if ( pItem && pItem->IsSpellEudScore () )
				nScore += pItem->GetAmount () ;
		}
		if ( ( g_objHero.QueryData5E10 ( 0 ) != 0 ) + nScore >= nAmount )
			bEnough = true ;
		else
		{
			int nRest = nAmount - nScore ;
			int nCost = nRest / 2 ;
			if ( nRest % 2 )
			{
				if ( !g_objHero.QueryData5E10 ( 0 ) )
					nCost++ ;
			}
			if ( nCost == 0 )
				nCost = 1 ;
			if ( g_objHero.TestEmoney ( nCost, 0 ) )
				bEnough = true ;
			else
			{
				int nVip = ( g_objHero.QueryData5E10 ( 0 ) != 0 ) ;
				if ( nScore + nVip + g_objHero.GetEmoneyEx ( 0 ) * 2 >= 4 )
					bEnough = true ;
				m_nHatchAmount = ( g_objHero.QueryData5E10 ( 0 ) != 0 ) + nScore ;
				m_nHatchAmount += g_objHero.GetEmoneyEx ( 0 ) * 2 ;
			}
		}
		if ( bEnough )
			m_nHatchAmount = nAmount ;
		if ( bEnough )
			::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_PRICE_OK, m_nHatchAmount ) ;
		else if ( nScore > 0 )
		{
			if ( g_objHero.GetEmoney () > 0 )
				::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_PRICE_SCORE, m_nHatchAmount ) ;
			else
				::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_PRICE_EMONEY, m_nHatchAmount ) ;
		}
		else if ( g_objHero.GetEmoney () > 0 )
			::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_PRICE_NONE, m_nHatchAmount ) ;
		else
			::PostCmd ( CMD_NORMAL + 197, 129235 ) ;
		return ;
	}
	if ( m_bAll )
		return ;
	if ( !m_idMain )
		return ;
	CItem* pMain = g_objHero.GetItem ( m_idMain, true ) ;
	if ( !pMain )
	{
		pMain = g_objHero.GetItem1C00 () ;
		if ( pMain && pMain->GetID () != m_idMain )
			pMain = NULL ;
	}
	if ( pMain && !pMain->GetData0AC () )
	{
		m_nHatchAmount = 0 ;
		this->SendHatch () ;
		return ;
	}
	if ( m_nSelSlot != -1 )
	{
		this->CompareEgg ( pMain, g_objHero.GetPackageItemByIndex ( m_nSelSlot ), m_nSelSlot ) ;
		m_pImgSlotBk[m_nSelSlot]->EnableWindow ( true ) ;
		if ( m_dwSlotFlag[m_nSelSlot] & 7 )
			m_pImgSlotBk[m_nSelSlot]->InsertImage ( "highquality", 0, 0, false, 0xFF ) ;
		else if ( m_dwSlotFlag[m_nSelSlot] & 8 )
		{
			m_pImgSlotBk[m_nSelSlot]->InsertImage ( "lowquality", 0, 0, false, 0xFF ) ;
			if ( !m_Btn1303.IsWindowEnabled () )
			{
				m_Btn1303.ChangeImage ( "dhjf" ) ;
				m_Btn1303.EnableWindow ( true ) ;
				m_Btn1303.SetTipShow ( "", 0xFFFFFF ) ;
			}
			if ( !m_Btn1305.IsWindowEnabled () )
			{
				m_Btn1305.ChangeImage ( "ChangeNewEgg" ) ;
				m_Btn1305.EnableWindow ( true ) ;
				m_Btn1305.SetTipShow ( "", 0xFFFFFF ) ;
			}
		}
		return ;
	}
	memset ( m_dwSlotFlag, 0, sizeof ( m_dwSlotFlag ) ) ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pMain )
			return ;
		OBJID idType = pMain->GetTypeID () % 10000 / 10 * 10 ;
		if ( !pEgg )
			continue ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 != HATCH_EGG_KIND )
			continue ;
		if ( pEgg->GetData0AC () != 1 )
			continue ;
		if ( pEgg->GetTypeID () % 1000 != idType % 1000 && !this->TestTypePair ( idType, pEgg->GetTypeID () ) )
			continue ;
		this->CompareEgg ( pMain, pEgg, i ) ;
		m_pImgSlotBk[i]->EnableWindow ( true ) ;
		if ( m_dwSlotFlag[i] & 7 )
			m_pImgSlotBk[i]->InsertImage ( "highquality", 0, 0, false, 0xFF ) ;
		else if ( m_dwSlotFlag[i] & 8 )
		{
			m_pImgSlotBk[i]->InsertImage ( "lowquality", 0, 0, false, 0xFF ) ;
			if ( !m_Btn1303.IsWindowEnabled () )
			{
				m_Btn1303.ChangeImage ( "dhjf" ) ;
				m_Btn1303.EnableWindow ( true ) ;
			}
			if ( !m_Btn1305.IsWindowEnabled () )
			{
				m_Btn1305.ChangeImage ( "ChangeNewEgg" ) ;
				m_Btn1305.EnableWindow ( true ) ;
			}
		}
	}
}

void CDlgHatchBatch::CompareEgg(CItem* pMain, CItem* pEgg, int nIndex)
{
	if ( !pMain || !pEgg )
		return ;
	const EudRbnTypeInfo* pInfo = RoleDataQueryEx()->GetEudRbnType ( pMain->GetTypeID () / 10 * 10, 0 ) ;
	if ( !pInfo )
		return ;
	BOOL bLuck = FALSE ;
	int nKind = 0 ;
	if ( pMain->IsType7073 () && pEgg->IsType9899 () )
		nKind = pMain->IsType7071 () ? 1 : 2 ;
	for ( int i = 0; i < 16; i++ )
	{
		if ( bLuck == TRUE )
			break ;
		if ( pInfo->dwData[i + 1] == ( DWORD )-1 )
			continue ;
		BOOL bGrowth = FALSE ;
		switch ( i )
		{
		case 0:
			if ( ( int )pMain->GetData2C4 () < ( int )pEgg->GetData2C4 () )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 1:
			if ( ( int )( pMain->GetData2B8 () / 100 % 100 ) < ( int )( pEgg->GetData2B8 () / 100 % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 2:
			if ( ( int )( pMain->GetData2B8 () % 100 ) < ( int )( pEgg->GetData2B8 () % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 3:
			if ( nKind == 1 )
				break ;
			if ( ( int )( pMain->GetData2BC () / 100 % 100 ) < ( int )( pEgg->GetData2BC () / 100 % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 4:
			if ( nKind == 1 )
				break ;
			if ( ( int )( pMain->GetData2BC () % 100 ) < ( int )( pEgg->GetData2BC () % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 5:
			if ( ( int )( pMain->GetData2C0 () / 100 % 100 ) < ( int )( pEgg->GetData2C0 () / 100 % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 6:
			if ( ( int )( pMain->GetData2C0 () % 100 ) < ( int )( pEgg->GetData2C0 () % 100 ) )
			{
				m_dwSlotFlag[nIndex] = 1 ;
				i = 7 ;
			}
			break ;
		case 8:
			if ( pMain->GetData2D6 ( 4 ) < pEgg->GetData2D6 ( 4 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 9:
			if ( nKind == 2 )
				break ;
			if ( pMain->GetData2D6 ( 0 ) < pEgg->GetData2D6 ( 0 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 10:
			if ( nKind == 2 )
				break ;
			if ( pMain->GetData2D6 ( 1 ) < pEgg->GetData2D6 ( 1 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 11:
			if ( nKind == 1 )
				break ;
			if ( pMain->GetData2D6 ( 2 ) < pEgg->GetData2D6 ( 2 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 12:
			if ( nKind == 1 )
				break ;
			if ( pMain->GetData2D6 ( 3 ) < pEgg->GetData2D6 ( 3 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 13:
			if ( pMain->GetData2D6 ( 5 ) < pEgg->GetData2D6 ( 5 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 14:
			if ( pMain->GetData2D6 ( 6 ) < pEgg->GetData2D6 ( 6 ) )
			{
				bGrowth = TRUE ;
				i = 14 ;
			}
			break ;
		case 15:
			if ( pMain->GetTypeLuck () < pEgg->GetTypeLuck () )
				bLuck = TRUE ;
			break ;
		}
		if ( bGrowth == TRUE )
			m_dwSlotFlag[nIndex] |= 2 ;
		if ( bLuck == TRUE )
			m_dwSlotFlag[nIndex] |= 4 ;
	}
	if ( !( m_dwSlotFlag[nIndex] & 7 ) )
		m_dwSlotFlag[nIndex] = 8 ;
}

void CDlgHatchBatch::OnBtnClose()
{
	if ( this->TestPickUp () == 1 )
		return ;
	::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_CLOSE, 0 ) ;
	this->EnableWindow ( false ) ;
}

BOOL CDlgHatchBatch::TestList(BOOL bClick)
{
	if ( !m_bShowList )
		return false ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &pt ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	for ( int nCol = 0; nCol < 3; nCol++ )
	{
		for ( UINT nRow = 0; nRow < m_setRecommend[nCol].size (); nRow++ )
		{
			int nWidth = ( sizeFont.iHeight / 2 ) * 20 ;
			RECT rc ;
			rc.left = ( nWidth + 4 ) * nCol + m_rcList.left + 2 ;
			rc.top = m_rcList.top + 16 * nRow + 28 ;
			rc.right = rc.left + nWidth ;
			rc.bottom = rc.top + 16 ;
			if ( ::PtInRect ( &rc, pt ) )
			{
				if ( bClick )
				{
					CItem* pItem = g_objShop.GetItemByTypeID ( m_setRecommend[nCol][nRow].idType ) ;
					if ( pItem )
					{
						m_nPickHitarte = pItem->GetHitarte () ;
						m_idPickType = pItem->GetTypeID () ;
						m_Sta1464.SetWindowText ( pItem->GetName () ) ;
					}
					m_bShowList = false ;
					m_dlgList.EnableWindow ( false ) ;
				}
				m_nListCol = nCol ;
				m_nListRow = nRow ;
				return true ;
			}
		}
	}
	return false ;
}

int CDlgHatchBatch::HitSlot(int nKind)
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	CRect rc ;
	if ( m_dlgSoftKey.m_bShow )
	{
		m_dlgSoftKey.GetDlgRect ( rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			return -1 ;
	}
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		switch ( nKind )
		{
		case 0:	::GetWindowRect ( m_pBtnSlotA[i]->m_hWnd, rc ) ;	break ;
		case 1:	::GetWindowRect ( m_pBtnSlotB[i]->m_hWnd, rc ) ;	break ;
		case 2:	::GetWindowRect ( m_pImgSlot[i]->m_hWnd, rc ) ;		break ;
		case 3:	::GetWindowRect ( m_pImgSlotBk[i]->m_hWnd, rc ) ;	break ;
		}
		if ( ::PtInRect ( rc, pt ) )
			return i ;
	}
	return -1 ;
}

BOOL CDlgHatchBatch::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_MOUSEMOVE )
	{
		int nIndex = this->HitSlot ( 3 ) ;
		if ( nIndex != -1 && m_pImgSlotBk[nIndex]->IsWindowEnabled () )
			m_nHoverSlot = nIndex ;
		else
			m_nHoverSlot = -1 ;
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	if ( pMsg->message == WM_RBUTTONDOWN )
	{
		int nIndex = this->HitSlot ( 2 ) ;
		if ( nIndex != -1 && m_pImgSlotBk[nIndex]->GetImageLoadState () )
			::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_SLOT_RBUTTON, MAKELONG ( nIndex, HATCH_OWNER ) ) ;
	}
	else if ( pMsg->message == WM_LBUTTONDOWN )
	{
		if ( m_bShowBatch && RoleDataQueryEx()->GetBatchAmount () > 0 )
		{
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			int nAmount = RoleDataQueryEx()->GetBatchAmount () ;
			CRect rcEdit ;
			::GetWindowRect ( m_Edt1093.m_hWnd, rcEdit ) ;
			int y = rcEdit.bottom + 2 ;
			for ( int i = 0; i < nAmount; i++ )
			{
				CRect rc ( rcEdit.left, y + 16 * i, rcEdit.left + 140, y + 16 * i + 16 ) ;
				if ( ::PtInRect ( rc, pt ) )
				{
					char szBatch[64] = "" ;
					sprintf ( szBatch, "%u", RoleDataQueryEx()->GetBatch ( i ) ) ;
					m_Edt1093.SetWindowText ( szBatch ) ;
					m_bShowBatch = false ;
					return true ;
				}
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONUP )
	{
		if ( m_nDragMode == 1 || m_nDragMode == 2 )
		{
			::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_DROP, HATCH_OWNER ) ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		int nIndex = this->HitSlot ( 1 ) ;
		if ( nIndex != -1 && m_pBtnSlotB[nIndex]->IsWindowEnabled () && this->TestAlive () )
		{
			CItem* pEgg = g_objHero.GetPackageItemByIndex ( nIndex ) ;
			if ( pEgg && pEgg->GetData0AC () == 1 )
				::PostCmd ( CMD_NORMAL + 419, pEgg->GetID () ) ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		nIndex = this->HitSlot ( 0 ) ;
		m_nSelSlot = nIndex ;
		if ( nIndex != -1 && m_pBtnSlotA[nIndex]->IsWindowEnabled () && this->TestAlive () )
		{
			CItem* pEgg = g_objHero.GetPackageItemByIndex ( nIndex ) ;
			if ( pEgg && pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EGG_KIND )
				::PostCmd ( CMD_NORMAL + 252, pEgg->GetID () ) ;
		}
	}
	else if ( pMsg->message == WM_DRAG_CHILD )
		this->TestList ( true ) ;
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

bool CDlgHatchBatch::TestPickUp()
{
	return g_bPickUp != 0 ;
}

void CDlgHatchBatch::SetDrag(OBJID id, int nMode)
{
	m_idDrag = id ;
	m_nDragMode = nMode ;
}

BOOL CDlgHatchBatch::TestEggs(OBJID idType)
{
	if ( g_objHero.GetPackageItemAmount () == 0 )
		return true ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pEgg )
		{
			if ( pEgg->GetTypeID () % 1000 == idType % 1000 )
				return true ;
			if ( this->TestTypePair ( idType, pEgg->GetTypeID () ) )
				return true ;
		}
	}
	return false ;
}

BOOL CDlgHatchBatch::TestTypePair(OBJID idType1, OBJID idType2)
{
	if ( ( this->IsType7073 ( idType1 ) && this->IsType9899 ( idType2 ) ) || ( this->IsType9899 ( idType1 ) && this->IsType7073 ( idType2 ) ) )
		return true ;
	return false ;
}

BOOL CDlgHatchBatch::IsType9899(OBJID idType)
{
	DWORD dwKind = idType / 10 % 100 ;
	if ( dwKind == 99 || dwKind == 98 )
		return true ;
	return false ;
}

BOOL CDlgHatchBatch::IsType7073(OBJID idType)
{
	DWORD dwKind = idType / 10 % 100 ;
	if ( dwKind == 70 || dwKind == 71 || dwKind == 72 || dwKind == 73 || dwKind == 46 || dwKind == 56 )
		return true ;
	return false ;
}

void CDlgHatchBatch::SetMain(OBJID id)
{
	if ( m_bCreated && id && m_idMain != id )
	{
		CItem* pItem = g_objHero.GetItem ( id, true ) ;
		if ( !pItem )
		{
			pItem = g_objHero.GetItem1C00 () ;
			if ( pItem && pItem->GetID () != id )
				pItem = NULL ;
			if ( !pItem && m_nDragMode == 1 )
			{
				m_nDragMode = 0 ;
				return ;
			}
		}
		if ( m_nDragMode == 1 )
		{
			if ( !this->TestEggs ( pItem->GetTypeID () % 10000 / 10 * 10 ) )
			{
				g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129238 ) ) ;
				::PostCmd ( CMD_NORMAL + 86, 0 ) ;
				m_nDragMode = 0 ;
				return ;
			}
			m_Btn1260.EnableWindow ( true ) ;
			m_Btn1260.ChangeImage ( "allcontrast" ) ;
			memset ( m_dwSlotFlag, 0, sizeof ( m_dwSlotFlag ) ) ;
			for ( int i = 0; i < HATCH_SLOT_AMOUNT; i++ )
			{
				m_pImgSlotBk[i]->IsWindowEnabled () ;
				m_pImgSlotBk[i]->EnableWindow ( false ) ;
			}
			m_idMain = id ;
			m_Sta1459.SetWindowText ( pItem->GetMonsterName () ) ;
			m_Img2419.InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), false, 0xFF ) ;
			m_nDragMode = 0 ;
			return ;
		}
		if ( m_nDragMode == 2 )
		{
			if ( g_objHero.GetPackageItemAmount () >= m_nRoomLimit )
				return ;
			g_objHero.CheckInItem ( id ) ;
		}
	}
	m_nDragMode = 0 ;
}

void CDlgHatchBatch::SetRoomLimit(int nLimit)
{
	m_nRoomLimit = nLimit ;
}

void CDlgHatchBatch::OnBtnList()
{
	if ( this->TestPickUp () == 1 )
		return ;
	m_bShowList = !m_bShowList ;
	m_dlgList.EnableWindow ( m_bShowList ) ;
	m_nListMax = 0 ;
	if ( !m_bShowList )
		return ;
	m_bShowBatch = false ;
	if ( !g_objShop.Open ( ID_SHOP_RECOMMEND ) )
	{
		m_bShowList = false ;
		return ;
	}
	int nCount[3] = { 0, 0, 0 } ;
	const char* pszTitle[3] ;
	for ( int j = 0; j < 3; j++ )
	{
		m_setRecommend[j].erase ( m_setRecommend[j].begin (), m_setRecommend[j].end () ) ;
		pszTitle[j] = g_objBitIdSet.GetMonsterPlantSortTitle ( j ) ;
	}
	for ( UINT i = 0; i < g_objShop.GetItemAmount (); i++ )
	{
		CItem* pItem = g_objShop.GetItem ( i ) ;
		ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( i ) ;
		if ( !pItem || !pInfo )
			continue ;
		if ( pItem->GetHitarte () / 10000 != HATCH_EUDEMON_KIND )
			continue ;
		if ( !_stricmp ( pInfo->szType, "recommend" ) )
			continue ;
		for ( int nCol = 0; nCol < 3; nCol++ )
		{
			const char* pszSort = pszTitle[nCol] ;
			int nAmount = g_objBitIdSet.GetMonsterPlantAmount ( pszSort ) ;
			int k = 0 ;
			for ( k = 0; k < nAmount; k++ )
			{
				int idPlant = g_objBitIdSet.GetMonsterPlantId ( pszSort, k ) ;
				if ( idPlant && pItem->GetHitarte () % 10000 == ( int )( ( UINT )idPlant % 10000 ) )
				{
					HATCH_RECOMMEND info ;
					info.dwIndex = i ;
					info.idType = pItem->GetTypeID () ;
					m_setRecommend[nCol].push_back ( info ) ;
					nCount[nCol]++ ;
					break ;
				}
			}
			if ( k != nAmount )
				break ;
		}
	}
	for ( int n = 0; n < 3; n++ )
	{
		if ( m_nListMax < nCount[n] )
			m_nListMax = nCount[n] ;
	}
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	CRect rc ;
	::GetWindowRect ( m_Sta1464.m_hWnd, rc ) ;
	CPoint pt ( rc.left, rc.bottom ) ;
	::ScreenToClient ( CDlgHatchBatch::GetParent ()->GetSafeHwnd (), &pt ) ;
	this->SetWindowPos ( &m_dlgList, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE ) ;
	m_rcList.left = pt.x ;
	m_rcList.top = pt.y - 2 ;
	m_rcList.right = pt.x + ( sizeFont.iHeight / 2 ) * 60 + 12 ;
	m_rcList.bottom = m_nListMax * 16 + m_rcList.top + 28 ;
	m_dlgList.MoveWindow ( &m_rcList, false ) ;
}

int CDlgHatchBatch::GetRoomLimit()
{
	return m_nRoomLimit ;
}

int CDlgHatchBatch::GetEggAmount()
{
	return g_objHero.GetPackageItemAmount () ;
}

void CDlgHatchBatch::OnBtnBuy()
{
	if ( this->TestPickUp () == 1 )
		return ;
	if ( !m_idPickType )
		return ;
	::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_BUY, m_idPickType ) ;
}

LRESULT CDlgHatchBatch::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( !wParam )
		{
			::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_CLOSE, 0 ) ;
			m_dlgList.EnableWindow ( false ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == IDOK )
			this->OnBtnQuery () ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == HATCH_SET_2318 )
			this->SetData2318 ( lParam ) ;
		else if ( wParam == HATCH_SOFTKEY_DIGIT )
		{
			char szText[32] = "" ;
			m_Edt1093.GetWindowText ( szText, 32 ) ;
			if ( strlen ( szText ) < 10 )
				sprintf ( szText, "%s%d", szText, lParam ) ;
			m_Edt1093.SetWindowText ( szText ) ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

OBJID CDlgHatchBatch::GetData2318()
{
	return m_idData2318 ;
}

void CDlgHatchBatch::SetData2318(OBJID id)
{
	m_idData2318 = id ;
}

void CDlgHatchBatch::Refresh()
{
	if ( !m_bCreated )
		return ;
	if ( g_objHero.GetPackageType () != 120 )
		return ;
	if ( m_idMain )
	{
		DWORD dwFlag[40] ;
		memcpy ( dwFlag, m_dwSlotFlag, sizeof ( dwFlag ) ) ;
		for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < ( int )m_setEgg.size () && i < HATCH_SLOT_AMOUNT; i++ )
		{
			CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
			if ( !pEgg )
				continue ;
			OBJID idEgg = pEgg->GetID () ;
			std::vector<OBJID>::iterator it = std::find ( m_setEgg.begin (), m_setEgg.end (), idEgg ) ;
			if ( it != m_setEgg.end () )
			{
				int nOld = it - m_setEgg.begin () ;
				if ( nOld >= 0 && nOld < HATCH_SLOT_AMOUNT )
				{
					m_dwSlotFlag[i] = dwFlag[nOld] ;
					if ( m_dwSlotFlag[i] & 7 )
					{
						m_pImgSlotBk[i]->EnableWindow ( true ) ;
						m_pImgSlotBk[i]->InsertImage ( "highquality", 0, 0, false, 0xFF ) ;
					}
					else if ( m_dwSlotFlag[i] & 8 )
					{
						m_pImgSlotBk[i]->EnableWindow ( true ) ;
						m_pImgSlotBk[i]->InsertImage ( "lowquality", 0, 0, false, 0xFF ) ;
					}
					else
						m_pImgSlotBk[i]->EnableWindow ( false ) ;
				}
			}
			else
				m_pImgSlotBk[i]->EnableWindow ( false ) ;
			if ( ( !m_dwSlotFlag[i] && pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EGG_KIND )
				|| pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EUDEMON_KIND )
				m_pImgSlotBk[i]->EnableWindow ( false ) ;
		}
	}
	m_setEgg.erase ( m_setEgg.begin (), m_setEgg.end () ) ;
	int nAmount = g_objHero.GetPackageItemAmount () ;
	if ( nAmount == 0 )
		m_Sta1464.SetWindowText ( GameDataSetQuery()->GetStr ( 129230 ) ) ;
	for ( int j = 0; j < nAmount; j++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( j ) ;
		if ( !pEgg )
			continue ;
		if ( g_objHero.GetPackageItemAmount () > m_nRoomLimit )
			break ;
		m_pImgSlot[j]->InsertImage ( NULL, pEgg->GetID (), pEgg->GetTypeID (), 3, 0xFF ) ;
		if ( ( int )( pEgg->GetAvailabeTime () - ( ::TimeGet () - pEgg->GetData2A4 () ) / 1000 ) < 0
			|| pEgg->GetAvailabeTime () - ( ::TimeGet () - pEgg->GetData2A4 () ) / 1000 == 0 )
			m_pStaSlot[j]->EnableWindow ( false ) ;
		else
			m_pStaSlot[j]->EnableWindow ( true ) ;
		if ( pEgg->GetRecord0A8 () )
			m_pBtnSlotA[j]->EnableWindow ( true ) ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EGG_KIND )
		{
			if ( pEgg->GetData0AC () == 1 )
			{
				m_pBtnSlotB[j]->EnableWindow ( true ) ;
				m_pBtnSlotB[j]->ChangeImage ( "fh_xx" ) ;
			}
			else if ( !pEgg->GetData0AC () )
			{
				m_pBtnSlotB[j]->EnableWindow ( true ) ;
				m_pBtnSlotB[j]->ChangeImage ( "fh_identify" ) ;
			}
		}
		else
			m_pBtnSlotB[j]->EnableWindow ( false ) ;
		OBJID idEgg = pEgg->GetID () ;
		m_setEgg.push_back ( idEgg ) ;
	}
	for ( int k = g_objHero.GetPackageItemAmount (); k < m_nRoomLimit && k < HATCH_SLOT_AMOUNT; k++ )
	{
		m_pStaSlot[k]->EnableWindow ( false ) ;
		m_pBtnSlotB[k]->EnableWindow ( false ) ;
		m_pImgSlotBk[k]->EnableWindow ( false ) ;
		m_pImgSlot[k]->EnableWindow ( true ) ;
		m_pImgSlot[k]->RemoveImage () ;
	}
	if ( m_pImgSlot[0]->IsWindowEnabled () )
		::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_FIRST_TYPE, m_pImgSlot[0]->GetImageTypeID () ) ;
}

void CDlgHatchBatch::OnCancel()
{
	this->OnBtnClose () ;
}

void CDlgHatchBatch::OnHatchAnswer()
{
	if ( m_infoExchange.nHatchSent )
	{
		m_infoExchange.nHatchDone++ ;
		if ( m_infoExchange.nHatchSent <= m_infoExchange.nHatchDone )
			this->HatchConfirm ( 0 ) ;
	}
}

void CDlgHatchBatch::OnExchangeAnswer(BOOL bSuccess)
{
	m_nExchangeDone++ ;
	int nAmount = g_objHero.GetPackageItemAmount () ;
	if ( nAmount >= 1 )
		m_pImgSlot[nAmount - 1]->AddImageEffect ( "newegg", 0, 0 ) ;
	if ( bSuccess )
		m_nExchangeCost += m_infoExchange.nPrice ;
	else
	{
		if ( !this->GetExchangeFail () )
			this->SetExchangeFail ( 1 ) ;
		m_nExchangeSent-- ;
		m_nExchangeDone-- ;
	}
	if ( m_nExchangeSent > 0 )
	{
		if ( m_nExchangeSent == m_nExchangeDone )
		{
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( ( UINT )m_nPickHitarte % 10000 + 1070000, infoType ) )
			{
				char szMsg[256] = "" ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 161376 ), m_nExchangeDone, m_infoExchange.nCost ) ;
				g_objHero.SetActionMessage ( szMsg ) ;
				::PostCmd ( CMD_NORMAL + 86, 0 ) ;
			}
			m_nExchangeSent = 0 ;
			m_nExchangeDone = 0 ;
		}
		return ;
	}
	m_nExchangeDone = 0 ;
}

void CDlgHatchBatch::OnBtnExchange()
{
	if ( this->TestPickUp () == 1 )
		return ;
	if ( m_nExchangeSent != m_nExchangeDone )
	{
		g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129250 ) ) ;
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		return ;
	}
	::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_EXCHANGE, 0 ) ;
}

BOOL CDlgHatchBatch::GetExchangeFail()
{
	return m_bExchangeFail ;
}

void CDlgHatchBatch::SetExchangeFail(BOOL bFail)
{
	m_bExchangeFail = bFail ;
}

void CDlgHatchBatch::OnBtnPartExchange()
{
	if ( this->TestPickUp () == 1 )
		return ;
	if ( m_nExchangeSent != m_nExchangeDone )
		return ;
	int nAmount = 0 ;
	int nCost = 0 ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		if ( !m_pImgSlotBk[i]->IsWindowEnabled () )
			continue ;
		if ( m_dwSlotFlag[i] & 7 )
			continue ;
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pEgg )
			continue ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 != HATCH_EGG_KIND )
			continue ;
		int nPrice = RoleDataQuery ()->GetChangeEgg ( pEgg->GetTypeID () % 10000 + 1070000 ) ;
		if ( nPrice > 0 )
		{
			nCost += nPrice ;
			nAmount++ ;
		}
	}
	if ( !nAmount )
	{
		::PostCmd ( CMD_NORMAL + 197, 161374 ) ;
		return ;
	}
	m_infoExchange.nAmount = nAmount ;
	m_infoExchange.nCost = nCost ;
	if ( !g_objHero.TestEmoney ( nCost, 0 ) )
		::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_EXCHANGE_PRICE, 1 ) ;
	else
		::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_EXCHANGE_PRICE, 3 ) ;
}

void CDlgHatchBatch::OnBtnAllExchange()
{
	if ( this->TestPickUp () == 1 )
		return ;
	int nAmount = 0 ;
	int nCost = 0 ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
	{
		CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( !pEgg )
			continue ;
		if ( pEgg->GetTypeID () % 10000000 / 10000 != HATCH_EGG_KIND )
			continue ;
		int nPrice = RoleDataQuery ()->GetChangeEgg ( pEgg->GetTypeID () % 10000 + 1070000 ) ;
		if ( nPrice > 0 )
		{
			nCost += nPrice ;
			nAmount++ ;
		}
	}
	if ( !nAmount )
	{
		::PostCmd ( CMD_NORMAL + 197, 161374 ) ;
		return ;
	}
	m_infoExchange.nAmount = nAmount ;
	m_infoExchange.nCost = nCost ;
	if ( !g_objHero.TestEmoney ( nCost, 0 ) )
		::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_EXCHANGE_PRICE, 1 ) ;
	else
		::PostMessage ( CDlgHatchBatch::GetParent ()->m_hWnd, WM_MY_MESSAGE, HATCH_EXCHANGE_PRICE, 2 ) ;
}

HATCH_EXCHANGE_INFO* CDlgHatchBatch::GetExchangeInfo()
{
	return &m_infoExchange ;
}

void CDlgHatchBatch::SendIdentify(int nMode)
{
	m_nExchangeSent = 0 ;
	m_nExchangeDone = 0 ;
	m_nExchangeCost = 0 ;
	m_bExchangeFail = FALSE ;
	switch ( nMode )
	{
	case 0:
	case 2:
		{
			for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
			{
				CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
				if ( !pEgg )
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120132 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				else if ( pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EGG_KIND )
				{
					g_objHero.SendPackageItemAction ( pEgg->GetID (), 1 ) ;
					m_nExchangeSent++ ;
				}
			}
		}
		break ;
	case 1:
	case 3:
		{
			if ( !m_idMain )
				break ;
			for ( int i = 0; i < g_objHero.GetPackageItemAmount () && i < HATCH_SLOT_AMOUNT; i++ )
			{
				if ( !m_pImgSlotBk[i]->IsWindowEnabled () )
					continue ;
				CItem* pEgg = g_objHero.GetPackageItemByIndex ( i ) ;
				if ( !pEgg )
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120132 ), 0x7D5, 0xFF0000, 0, false, false ) ;
				else if ( pEgg->GetTypeID () % 10000000 / 10000 == HATCH_EGG_KIND && !( m_dwSlotFlag[i] & 7 ) )
				{
					g_objHero.SendPackageItemAction ( pEgg->GetID (), 1 ) ;
					m_nExchangeSent++ ;
				}
			}
			m_Btn1303.ChangeImage ( "dhjfdisable" ) ;
			m_Btn1303.EnableWindow ( false ) ;
			m_Btn1305.ChangeImage ( "ChangeNewEgg_Disable" ) ;
			m_Btn1305.EnableWindow ( false ) ;
		}
		break ;
	}
}

void CDlgHatchBatch::OnBtnSoftKey()
{
	BOOL bEnable = m_dlgSoftKey.IsWindowEnabled () ;
	m_dlgSoftKey.EnableWindow ( !bEnable ) ;
	if ( !bEnable )
		m_dlgSoftKey.ArrangeTop () ;
}

void CDlgHatchBatch::OnBtnQuery()
{
	char szText[64] = "" ;
	m_Edt1093.GetWindowText ( szText, 64 ) ;
	g_objHero.SendEudPackage9 ( atoi ( szText ) ) ;
}

void CDlgHatchBatch::OnBtnBatchList()
{
	if ( this->TestPickUp () == 1 )
		return ;
	m_nListMax = 0 ;
	m_bShowBatch = !m_bShowBatch ;
	if ( m_bShowBatch )
		m_bShowList = false ;
}

void CDlgHatchBatch::AfterCreate()
{
	m_Edt1093.SetFont ( g_pGameFont ) ;
}

BOOL CDlgHatchBatch::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_Edt1093 )
		return true ;
	return false ;
}

bool CDlgHatchBatch::TestAlive()
{
	if ( g_objHero.IsDead () )
	{
		::PostCmd ( CMD_NORMAL + 197, 127277 ) ;
		return false ;
	}
	return true ;
}

void CDlgHatchBatch::OnBtnAllJudge()
{
	if ( this->TestPickUp () == 1 )
		return ;
	if ( !this->TestAlive () )
		return ;
	m_bAll = true ;
	this->CountEggs () ;
}

void CDlgHatchBatch::OnBtnCancel()
{
	this->OnCancel () ;
}

void CDlgHatchBatch::OnBtnHelp()
{
}

void CDlgHatchBatch::OnBtnDhjf()
{
}
