#include "stdafx.h"
#include "myshell.h"
#include "DlgBoothReckon.h"

#include "Hero.h"
#include "BoothRecord.h"
#include "Item.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgBoothReckon::CDlgBoothReckon(CWnd* pParent )
	: CMyDialog(CDlgBoothReckon::IDD, pParent)
{
	m_pStaMoney[2] = &m_StaMoney3 ;
	m_pStaMoney[3] = &m_StaMoney4 ;
	m_nState = 1 ;
	m_pStaMoney[0] = &m_StaMoney1 ;
	m_pStaMoney[1] = &m_StaMoney2 ;
	m_pStaMoney[4] = &m_StaMoney5 ;
	m_pStaMoney[5] = &m_StaMoney6 ;
	m_pStaMoney[6] = &m_StaMoney7 ;
	m_pStaMoney[7] = &m_StaMoney8 ;
	m_pStaMoney[8] = &m_StaMoney9 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaName[5] = &m_StaName6 ;
	m_pStaName[6] = &m_StaName7 ;
	m_pStaName[7] = &m_StaName8 ;
	m_pStaName[8] = &m_StaName9 ;
	m_pStaEmoney[0] = &m_StaEmoney1 ;
	m_pStaEmoney[1] = &m_StaEmoney2 ;
	m_pStaEmoney[2] = &m_StaEmoney3 ;
	m_pStaEmoney[3] = &m_StaEmoney4 ;
	m_pStaEmoney[4] = &m_StaEmoney5 ;
	m_pStaEmoney[5] = &m_StaEmoney6 ;
	m_pStaEmoney[6] = &m_StaEmoney7 ;
	m_pStaEmoney[7] = &m_StaEmoney8 ;
	m_pStaEmoney[8] = &m_StaEmoney9 ;
	m_nRows = 9 ;
	m_nPage = 0 ;
	m_nLastPage = 0 ;
	m_pRecord = BoothRecordQuery () ;
}

CDlgBoothReckon::~CDlgBoothReckon()
{
	m_pRecord->Release () ;
}


void CDlgBoothReckon::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2271, m_StaRemoteMoney);
	DDX_Control(pDX, 2268, m_StaRemoteMoneyLabel);
	DDX_Control(pDX, 2270, m_StaRemoteEmoney);
	DDX_Control(pDX, 2269, m_StaRemoteEmoneyLabel);
	DDX_Control(pDX, 2279, m_StaRemoteView);
	DDX_Control(pDX, 2278, m_StaRemoteViewLabel);
	DDX_Control(pDX, 2273, m_StaLocalView);
	DDX_Control(pDX, 2272, m_StaLocalViewLabel);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2267, m_StaSoldLabel);
	DDX_Control(pDX, 1477, m_BtnPageUp);
	DDX_Control(pDX, 1478, m_BtnPageDown);
	DDX_Control(pDX, 2252, m_StaMoney1);
	DDX_Control(pDX, 2253, m_StaMoney2);
	DDX_Control(pDX, 2254, m_StaMoney3);
	DDX_Control(pDX, 2255, m_StaMoney4);
	DDX_Control(pDX, 2256, m_StaMoney5);
	DDX_Control(pDX, 2257, m_StaMoney6);
	DDX_Control(pDX, 2258, m_StaMoney7);
	DDX_Control(pDX, 2259, m_StaMoney8);
	DDX_Control(pDX, 2260, m_StaMoney9);
	DDX_Control(pDX, 2233, m_StaName1);
	DDX_Control(pDX, 2235, m_StaName2);
	DDX_Control(pDX, 2236, m_StaName3);
	DDX_Control(pDX, 2237, m_StaName4);
	DDX_Control(pDX, 2238, m_StaName5);
	DDX_Control(pDX, 2239, m_StaName6);
	DDX_Control(pDX, 2240, m_StaName7);
	DDX_Control(pDX, 2241, m_StaName8);
	DDX_Control(pDX, 2242, m_StaName9);
	DDX_Control(pDX, 2243, m_StaEmoney1);
	DDX_Control(pDX, 2244, m_StaEmoney2);
	DDX_Control(pDX, 2245, m_StaEmoney3);
	DDX_Control(pDX, 2246, m_StaEmoney4);
	DDX_Control(pDX, 2247, m_StaEmoney5);
	DDX_Control(pDX, 2248, m_StaEmoney6);
	DDX_Control(pDX, 2249, m_StaEmoney7);
	DDX_Control(pDX, 2250, m_StaEmoney8);
	DDX_Control(pDX, 2251, m_StaEmoney9);
	DDX_Control(pDX, 2266, m_StaTime);
	DDX_Control(pDX, 2265, m_StaTimeLabel);
	DDX_Control(pDX, 2264, m_StaMoneySum);
	DDX_Control(pDX, 2261, m_StaMoneySumLabel);
	DDX_Control(pDX, 2263, m_StaEmoneySum);
	DDX_Control(pDX, 2262, m_StaEmoneySumLabel);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2232, m_StaMoneyTitle);
	DDX_Control(pDX, 2230, m_StaNameTitle);
	DDX_Control(pDX, 2231, m_StaEmoneyTitle);
	DDX_Control(pDX, 2502, m_BtnSold);
	DDX_Control(pDX, 2503, m_BtnSelling);
	DDX_Control(pDX, 2234, m_BtnConfirm);
}


BEGIN_MESSAGE_MAP(CDlgBoothReckon, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnConfirm)
	ON_BN_CLICKED(2503, OnBtnSelling)
	ON_BN_CLICKED(2502, OnBtnSold)
	ON_BN_CLICKED(1478, OnBtnPageDown)
	ON_BN_CLICKED(1477, OnBtnPageUp)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

void CDlgBoothReckon::OnBtnConfirm()
{
	EnableWindow ( false ) ;
}

void CDlgBoothReckon::OnBtnClose()
{
	EnableWindow ( false ) ;
}

LRESULT CDlgBoothReckon::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 && m_nState == 2 )
		m_pRecord->Clear () ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgBoothReckon::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 1, "Booth_BoothReckoningTitle", "NULL", 0 ) ;
	m_StaNameTitle.Init ( rect.left, rect.top, 1, "Booth_GoodsNameTitle", "NULL", 0 ) ;
	m_StaEmoneyTitle.Init ( rect.left, rect.top, 1, "Booth_EmoneyTitle", "NULL", 0 ) ;
	m_StaMoneyTitle.Init ( rect.left, rect.top, 1, "Booth_MoneyTitle", "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_StaTimeLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMoneySum.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMoneySumLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEmoneySum.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEmoneySumLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteMoney.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteMoneyLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteEmoney.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteEmoneyLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteView.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRemoteViewLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLocalView.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLocalViewLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSoldLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSoldLabel.SetFontType ( 2 ) ;
	m_StaTimeLabel.SetFontColor ( 0xC69608 ) ;
	m_StaMoneySumLabel.SetFontColor ( 0xC69608 ) ;
	m_StaEmoneySumLabel.SetFontColor ( 0xC69608 ) ;
	m_StaSoldLabel.SetFontColor ( 0xC69608 ) ;
	m_StaRemoteMoneyLabel.SetFontColor ( 0xC69608 ) ;
	m_StaRemoteEmoneyLabel.SetFontColor ( 0xC69608 ) ;
	m_StaRemoteViewLabel.SetFontColor ( 0xC69608 ) ;
	m_StaLocalViewLabel.SetFontColor ( 0xC69608 ) ;
	m_StaTime.SetStaticPosType ( 2 ) ;
	m_StaMoneySum.SetStaticPosType ( 2 ) ;
	m_StaEmoneySum.SetStaticPosType ( 2 ) ;
	m_StaLocalView.SetStaticPosType ( 2 ) ;
	m_StaRemoteView.SetStaticPosType ( 2 ) ;
	m_StaRemoteEmoney.SetStaticPosType ( 2 ) ;
	m_StaRemoteMoney.SetStaticPosType ( 2 ) ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaTime.SetWindowText ( NULL ) ;
	m_StaMoneySum.SetWindowText ( NULL ) ;
	m_StaEmoneySum.SetWindowText ( NULL ) ;
	m_StaRemoteMoney.SetWindowText ( NULL ) ;
	m_StaRemoteEmoney.SetWindowText ( NULL ) ;
	m_StaRemoteView.SetWindowText ( NULL ) ;
	m_StaLocalView.SetWindowText ( NULL ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnSold.Init ( rect.left, rect.top, "Booth_SoldGoodsBtn", 0, 0, "NULL", 0 ) ;
	m_BtnSelling.Init ( rect.left, rect.top, "Booth_SellingGoodsBtn", 0, 0, "NULL", 0 ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageU", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	for ( int i = 0; i < 9; i++ )
	{
		m_pStaMoney[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaEmoney[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMoney[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaEmoney[i]->SetWindowText ( NULL ) ;
	}
	m_StaTimeLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143383 ) ) ;
	m_StaMoneySumLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143386 ) ) ;
	m_StaEmoneySumLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143385 ) ) ;
	m_StaSoldLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143387 ) ) ;
	m_StaRemoteMoneyLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143389 ) ) ;
	m_StaRemoteEmoneyLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143388 ) ) ;
	m_StaRemoteViewLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143390 ) ) ;
	m_StaLocalViewLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143391 ) ) ;
	return TRUE ;
}

int CDlgBoothReckon::GetRowAmount( int nState )
{
	return nState ? 6 : 9 ;
}

const char* CDlgBoothReckon::GetBgName( int nState )
{
	return nState ? "Booth_SoldBG" : "Booth_SellingBG" ;
}

BOOL CDlgBoothReckon::Show()
{
	if ( !m_bShow )
		return false ;
	m_strBg = this->GetBgName ( m_nState ) ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni != NULL )
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaEmoneyTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNameTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMoneyTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaEmoneySumLabel.IsWindowEnabled () )	m_StaEmoneySumLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaEmoneySum.IsWindowEnabled () )		m_StaEmoneySum.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMoneySumLabel.IsWindowEnabled () )	m_StaMoneySumLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMoneySum.IsWindowEnabled () )			m_StaMoneySum.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTimeLabel.IsWindowEnabled () )		m_StaTimeLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTime.IsWindowEnabled () )				m_StaTime.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteMoney.IsWindowEnabled () )		m_StaRemoteMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteMoneyLabel.IsWindowEnabled () )	m_StaRemoteMoneyLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteEmoney.IsWindowEnabled () )		m_StaRemoteEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteEmoneyLabel.IsWindowEnabled () )	m_StaRemoteEmoneyLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteView.IsWindowEnabled () )		m_StaRemoteView.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaRemoteViewLabel.IsWindowEnabled () )	m_StaRemoteViewLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaLocalView.IsWindowEnabled () )		m_StaLocalView.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaLocalViewLabel.IsWindowEnabled () )	m_StaLocalViewLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaSoldLabel.IsWindowEnabled () )		m_StaSoldLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnSold.IsWindowEnabled () )				m_BtnSold.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnSelling.IsWindowEnabled () )			m_BtnSelling.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < 9; i++ )
	{
		if ( m_pStaMoney[i]->IsWindowEnabled () )	m_pStaMoney[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaName[i]->IsWindowEnabled () )	m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaEmoney[i]->IsWindowEnabled () )	m_pStaEmoney[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	char szTime[256] ;
	DWORD dwOpenTime = g_objHero.m_objBoothManager.GetOpenTime () ;
	sprintf ( szTime, GameDataSetQuery()->GetStr ( 143384 ), dwOpenTime / 1000 / 60 ) ;
	m_StaTime.SetWindowText ( szTime ) ;
	int nAmount = m_pRecord->GetAmount ( m_nState != 0 ) ;
	CMySize sizeFont ;
	for ( int nRow = 0, nIndex = m_nPage * m_nRows; nIndex < nAmount && nRow < m_nRows; nIndex++, nRow++ )
	{
		CRect rcName ;
		::GetWindowRect ( m_pStaName[nRow]->m_hWnd, rcName ) ;
		this->ScreenToClient ( rcName ) ;
		int nPosX = rcName.left + m_Pnt.x ;
		int nPosY = rcName.top + m_Pnt.y ;
		const char* pszName = m_Line[nRow].strName.c_str () ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		CMyBitmap::ShowString ( nPosX, nPosY, m_Line[nRow].dwColor, pszName, NULL, 0, 0 ) ;
		CMyBitmap::ShowString ( ( int )strlen ( pszName ) * sizeFont.iWidth + nPosX + 2, nPosY, 0xF600FF,
			m_Line[nRow].strAddition.c_str (), NULL, 0, 0 ) ;
	}
	return true ;
}

void CDlgBoothReckon::Refresh()
{
	if ( !m_bShow )
		return ;
	int nAmount = m_pRecord->GetAmount ( m_nState != 0 ) ;
	m_nRows = this->GetRowAmount ( m_nState ) ;
	m_nLastPage = nAmount ? ( nAmount - 1 ) / m_nRows : 0 ;
	int nRow = 0 ;
	for ( int nIndex = m_nPage * m_nRows; nIndex < nAmount; nIndex++, nRow++ )
	{
		if ( nRow >= m_nRows )
			break ;
		BOOTH_RECORD* pRecord = m_pRecord->GetRecord ( nIndex, m_nState != 0 ) ;
		if ( !pRecord )
			break ;
		char szName[64] = "" ;
		ItemTypeInfo infoType ;
		if ( !CItem::s_ItemData.GetItemTypeInfo ( pRecord->dwType, infoType ) )
			continue ;
		sprintf ( szName, "%s", infoType.szName.GetString () ) ;
		m_Line[nRow].dwColor = 0xFFFFFF ;
		m_Line[nRow].strName = "" ;
		m_Line[nRow].strAddition = "" ;
		if ( CItem::IsEquipmentSort ( CItem::ItemGetSort ( pRecord->dwType ) ) )
		{
			DWORD dwQuality[5][2] = { { 0, 0 }, { 0xFF00, 10130 }, { 0x80FF, 10131 }, { 0xFF0000, 10132 }, { 0xFF8040, 10133 } } ;
			int nQuality = pRecord->dwType % 10 ;
			if ( nQuality >= 1 && nQuality <= 4 )
			{
				m_Line[nRow].strName = GameDataSetQuery()->GetStr ( dwQuality[nQuality][1] ) ;
				m_Line[nRow].dwColor = dwQuality[nQuality][0] ;
			}
			if ( pRecord->dwAddition > 0 )
			{
				char szAddition[256] = "" ;
				sprintf ( szAddition, GameDataSetQuery()->GetStr ( 10122 ), pRecord->dwAddition ) ;
				m_Line[nRow].strAddition = szAddition ;
			}
		}
		m_Line[nRow].strName += szName ;
		m_pStaMoney[nRow]->EnableWindow ( true ) ;
		m_pStaEmoney[nRow]->EnableWindow ( true ) ;
		m_pStaMoney[nRow]->SetWindowText ( NULL ) ;
		m_pStaEmoney[nRow]->SetWindowText ( NULL ) ;
		char szPrice[100] ;
		_ltoa ( ( long )pRecord->dwPrice, szPrice, 10 ) ;
		InsertComma ( szPrice ) ;
		if ( pRecord->dwMoney )
			m_pStaMoney[nRow]->SetWindowText ( szPrice ) ;
		else
			m_pStaEmoney[nRow]->SetWindowText ( szPrice ) ;
	}
	for ( int k = nRow; k < 9; k++ )
	{
		m_pStaMoney[k]->EnableWindow ( false ) ;
		m_pStaEmoney[k]->EnableWindow ( false ) ;
		m_pStaMoney[k]->SetWindowText ( NULL ) ;
		m_pStaEmoney[k]->SetWindowText ( NULL ) ;
	}
	if ( m_nState == 0 )
		return ;
	char szSum[100] ;
	_i64toa ( m_pRecord->GetSum ( 1, 1 ), szSum, 10 ) ;
	InsertComma ( szSum ) ;
	m_StaMoneySum.SetWindowText ( szSum ) ;
	_i64toa ( m_pRecord->GetSum ( 0, 1 ), szSum, 10 ) ;
	InsertComma ( szSum ) ;
	m_StaEmoneySum.SetWindowText ( szSum ) ;
	_i64toa ( m_pRecord->GetSum ( 1, 0 ), szSum, 10 ) ;
	InsertComma ( szSum ) ;
	m_StaRemoteMoney.SetWindowText ( szSum ) ;
	_i64toa ( m_pRecord->GetSum ( 0, 0 ), szSum, 10 ) ;
	InsertComma ( szSum ) ;
	m_StaRemoteEmoney.SetWindowText ( szSum ) ;
	char szCount[100] ;
	_itoa ( ( int )m_pRecord->GetCount ( 1 ), szCount, 10 ) ;
	m_StaLocalView.SetWindowText ( szCount ) ;
	_itoa ( ( int )m_pRecord->GetCount ( 0 ), szCount, 10 ) ;
	m_StaRemoteView.SetWindowText ( szCount ) ;
}

void CDlgBoothReckon::RefreshCount()
{
	if ( m_nState != 0 && this->GetSafeHwnd () )
	{
		char szCount[100] ;
		_itoa ( ( int )m_pRecord->GetCount ( 1 ), szCount, 10 ) ;
		m_StaLocalView.SetWindowText ( szCount ) ;
		_itoa ( ( int )m_pRecord->GetCount ( 0 ), szCount, 10 ) ;
		m_StaRemoteView.SetWindowText ( szCount ) ;
	}
}

void CDlgBoothReckon::OnBtnPageDown()
{
	m_nPage++ ;
	if ( m_nPage > m_nLastPage )
		m_nPage = 0 ;
	this->Refresh () ;
}

void CDlgBoothReckon::OnBtnPageUp()
{
	m_nPage-- ;
	if ( m_nPage < 0 )
		m_nPage = m_nLastPage ;
	this->Refresh () ;
}

void CDlgBoothReckon::OnBtnSelling()
{
	m_nState = 0 ;
	m_nPage = 0 ;
	this->ShowState () ;
	this->Refresh () ;
}

void CDlgBoothReckon::OnBtnSold()
{
	m_nState = 1 ;
	m_nPage = 0 ;
	this->ShowState () ;
	this->Refresh () ;
}

void CDlgBoothReckon::ShowState()
{
	BOOL bEnable = ( m_nState != 0 ) ;
	m_StaEmoneySumLabel.EnableWindow ( bEnable ) ;
	m_StaEmoneySum.EnableWindow ( bEnable ) ;
	m_StaMoneySumLabel.EnableWindow ( bEnable ) ;
	m_StaMoneySum.EnableWindow ( bEnable ) ;
	m_StaTimeLabel.EnableWindow ( bEnable ) ;
	m_StaTime.EnableWindow ( bEnable ) ;
	m_StaSoldLabel.EnableWindow ( bEnable ) ;
	m_StaRemoteMoney.EnableWindow ( bEnable ) ;
	m_StaRemoteMoneyLabel.EnableWindow ( bEnable ) ;
	m_StaRemoteEmoney.EnableWindow ( bEnable ) ;
	m_StaRemoteEmoneyLabel.EnableWindow ( bEnable ) ;
	m_StaRemoteView.EnableWindow ( bEnable ) ;
	m_StaRemoteViewLabel.EnableWindow ( bEnable ) ;
	m_StaLocalView.EnableWindow ( bEnable ) ;
	m_StaLocalViewLabel.EnableWindow ( bEnable ) ;
	m_BtnSold.EnableWindow ( m_nState != 2 ) ;
	m_BtnSelling.EnableWindow ( m_nState != 2 ) ;
}

void CDlgBoothReckon::Open( int nState )
{
	EnableWindow ( true ) ;
	m_nState = nState ;
	this->ShowState () ;
	this->Refresh () ;
}
