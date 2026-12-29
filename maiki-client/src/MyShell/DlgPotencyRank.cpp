#include "stdafx.h"
#include "myshell.h"
#include "DlgPotencyRank.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern char	g_strControlAni[32] ;

CDlgPotencyRank::CDlgPotencyRank(CWnd* pParent )
	: CMyDialog(CDlgPotencyRank::IDD, pParent)
{
	m_pStaRank[0] = &m_Sta2337 ;
	m_pStaRank[1] = &m_Sta1461 ;
	m_pStaRank[2] = &m_Sta1462 ;
	m_pStaRank[3] = &m_Sta1463 ;
	m_pStaRank[4] = &m_Sta1464 ;
	m_pStaRank[5] = &m_Sta1465 ;
	m_pStaRank[6] = &m_Sta1466 ;
	m_pStaPotency[0] = &m_Sta1469 ;
	m_pStaPotency[1] = &m_Sta1470 ;
	m_pStaPotency[2] = &m_Sta1471 ;
	m_pStaPotency[3] = &m_Sta1472 ;
	m_pStaPotency[4] = &m_Sta1473 ;
	m_pStaPotency[5] = &m_Sta1474 ;
	m_pStaPotency[6] = &m_Sta1475 ;
	m_pStaPotency[7] = &m_Sta1476 ;
	m_pStaRank[8] = &m_Sta1468 ;
	m_pStaPotency[8] = &m_Sta1477 ;
	m_pStaRank[7] = &m_Sta1467 ;
	m_dwData = 1 ;
}


void CDlgPotencyRank::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2421, m_Sta2421);
	DDX_Control(pDX, 1481, m_Sta1481);
	DDX_Control(pDX, 1480, m_Sta1480);
	DDX_Control(pDX, 1479, m_Sta1479);
	DDX_Control(pDX, 1478, m_Sta1478);
	DDX_Control(pDX, 1485, m_Sta1485);
	DDX_Control(pDX, 1486, m_Sta1486);
	DDX_Control(pDX, 1487, m_Sta1487);
	DDX_Control(pDX, 1484, m_Sta1484);
	DDX_Control(pDX, 1483, m_Sta1483);
	DDX_Control(pDX, 1482, m_Sta1482);
	DDX_Control(pDX, 1180, m_Btn1180);
	DDX_Control(pDX, 1113, m_Btn1113);
	DDX_Control(pDX, 2234, m_Btn2234);
	DDX_Control(pDX, 1459, m_Sta1459);
	DDX_Control(pDX, 1458, m_Sta1458);
	DDX_Control(pDX, 1457, m_Sta1457);
	DDX_Control(pDX, 1468, m_Sta1468);
	DDX_Control(pDX, 1467, m_Sta1467);
	DDX_Control(pDX, 1466, m_Sta1466);
	DDX_Control(pDX, 1465, m_Sta1465);
	DDX_Control(pDX, 1464, m_Sta1464);
	DDX_Control(pDX, 1463, m_Sta1463);
	DDX_Control(pDX, 1462, m_Sta1462);
	DDX_Control(pDX, 1461, m_Sta1461);
	DDX_Control(pDX, 1477, m_Sta1477);
	DDX_Control(pDX, 1476, m_Sta1476);
	DDX_Control(pDX, 1475, m_Sta1475);
	DDX_Control(pDX, 1474, m_Sta1474);
	DDX_Control(pDX, 1473, m_Sta1473);
	DDX_Control(pDX, 1472, m_Sta1472);
	DDX_Control(pDX, 1471, m_Sta1471);
	DDX_Control(pDX, 1470, m_Sta1470);
	DDX_Control(pDX, 1469, m_Sta1469);
	DDX_Control(pDX, 2337, m_Sta2337);
}


BEGIN_MESSAGE_MAP(CDlgPotencyRank, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnConfirm)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgPotencyRank::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
			this->Reset () ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return 1 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgPotencyRank::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_Sta2421.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2421.SetWindowText ( GameDataSetQuery ()->GetStr ( 160248 ) ) ;
	m_Sta2421.SetFontType ( 2 ) ;
	m_Sta1457.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1458.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1459.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2337.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1461.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1462.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1463.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1464.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1465.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1466.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1467.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1468.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1469.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1470.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1471.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1472.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1473.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1474.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1475.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1476.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1477.Init ( rect.left, rect.top, 3 ) ;
	m_Btn2234.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_Btn1180.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_Btn1113.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_Sta1478.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1479.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1480.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1481.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1487.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1486.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1485.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1482.Init ( rect.left, rect.top, 0 ) ;
	m_Sta1483.Init ( rect.left, rect.top, 0 ) ;
	m_Sta1484.Init ( rect.left, rect.top, 0 ) ;

	this->Reset () ;

	m_strBg = "EudBattleLev";
	return TRUE;
}

BOOL CDlgPotencyRank::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_Btn2234.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2421.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1457.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1458.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1459.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1180.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1113.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0 ; i < 9 ; i++ )
	{
		m_pStaRank[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaPotency[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_Sta1478.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1479.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1480.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1481.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1487.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1486.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1485.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1482.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1483.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1484.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgPotencyRank::Reset ()
{
	m_Sta1457.SetWindowText ( GameDataSetQuery ()->GetStr ( 160090 ) ) ;
	m_Sta1458.SetWindowText ( GameDataSetQuery ()->GetStr ( 160091 ) ) ;
	m_Sta1459.SetWindowText ( GameDataSetQuery ()->GetStr ( 160092 ) ) ;
	m_Sta2337.SetWindowText ( GameDataSetQuery ()->GetStr ( 160093 ) ) ;
	m_Sta1461.SetWindowText ( GameDataSetQuery ()->GetStr ( 160094 ) ) ;
	m_Sta1462.SetWindowText ( GameDataSetQuery ()->GetStr ( 160095 ) ) ;
	m_Sta1463.SetWindowText ( GameDataSetQuery ()->GetStr ( 160096 ) ) ;
	m_Sta1464.SetWindowText ( GameDataSetQuery ()->GetStr ( 160097 ) ) ;
	m_Sta1465.SetWindowText ( GameDataSetQuery ()->GetStr ( 160098 ) ) ;
	m_Sta1466.SetWindowText ( GameDataSetQuery ()->GetStr ( 160099 ) ) ;
	m_Sta1467.SetWindowText ( GameDataSetQuery ()->GetStr ( 160100 ) ) ;
	m_Sta1468.SetWindowText ( GameDataSetQuery ()->GetStr ( 160101 ) ) ;
	m_Sta1469.SetWindowText ( GameDataSetQuery ()->GetStr ( 160102 ) ) ;
	m_Sta1470.SetWindowText ( GameDataSetQuery ()->GetStr ( 160103 ) ) ;
	m_Sta1471.SetWindowText ( GameDataSetQuery ()->GetStr ( 160104 ) ) ;
	m_Sta1472.SetWindowText ( GameDataSetQuery ()->GetStr ( 160105 ) ) ;
	m_Sta1473.SetWindowText ( GameDataSetQuery ()->GetStr ( 160106 ) ) ;
	m_Sta1474.SetWindowText ( GameDataSetQuery ()->GetStr ( 160107 ) ) ;
	m_Sta1475.SetWindowText ( GameDataSetQuery ()->GetStr ( 160108 ) ) ;
	m_Sta1476.SetWindowText ( GameDataSetQuery ()->GetStr ( 160109 ) ) ;
	m_Sta1477.SetWindowText ( GameDataSetQuery ()->GetStr ( 160110 ) ) ;
	m_Sta1478.SetWindowText ( GameDataSetQuery ()->GetStr ( 160235 ) ) ;
	m_Sta1479.SetWindowText ( GameDataSetQuery ()->GetStr ( 160234 ) ) ;
	m_Sta1480.SetWindowText ( GameDataSetQuery ()->GetStr ( 160233 ) ) ;
	m_Sta1481.SetWindowText ( GameDataSetQuery ()->GetStr ( 160232 ) ) ;
	m_Sta1487.SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
	m_Sta1486.SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
	m_Sta1485.SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
	m_Sta1482.SetWindowText ( GameDataSetQuery ()->GetStr ( 160236 ) ) ;
	m_Sta1483.SetWindowText ( GameDataSetQuery ()->GetStr ( 160237 ) ) ;
	m_Sta1484.SetWindowText ( GameDataSetQuery ()->GetStr ( 160238 ) ) ;
}

void CDlgPotencyRank::OnBtnConfirm()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12D, m_dwData ) ;
	EnableWindow ( FALSE ) ;
}

void CDlgPotencyRank::OnBtnClose()
{
	EnableWindow ( FALSE ) ;
}

void CDlgPotencyRank::OnBtnHelp()
{
}

void CDlgPotencyRank::SetData ( DWORD dwData )
{
	m_dwData = dwData ;
	EnableWindow ( TRUE ) ;
}
