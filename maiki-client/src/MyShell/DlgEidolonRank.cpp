#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonRank.h"

#include "Hero.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	ERK_CLOSE	= 0xE1 ;
const int	ERK_QUERY	= 0x168 ;

static BYTE	s_btRankStaAmount	= EIDOLONRANK_STA_AMOUNT ;

CDlgEidolonRank::CDlgEidolonRank(CWnd* pParent )
	: CMyDialog(CDlgEidolonRank::IDD, pParent)
{
	m_pBtnQuery[0] = &m_Btn2299 ;
	m_pBtnQuery[1] = &m_Btn2237 ;
	m_pBtnQuery[2] = &m_Btn2238 ;
	m_pBtnQuery[3] = &m_Btn2269 ;
	m_pBtnQuery[4] = &m_Btn2270 ;
	m_pBtnQuery[5] = &m_Btn2271 ;
	m_pBtnQuery[6] = &m_Btn2272 ;
	m_pBtnQuery[7] = &m_Btn2273 ;
	m_pBtnQuery[8] = &m_Btn2274 ;
	m_pBtnQuery[9] = &m_Btn2275 ;
	m_pBtnQuery[10] = &m_Btn2276 ;
	m_pBtnQuery[11] = &m_Btn2277 ;
	m_pBtnQuery[12] = &m_Btn2278 ;
	m_pBtnQuery[13] = &m_Btn2279 ;
	m_pBtnQuery[14] = &m_Btn2280 ;
	m_pBtnQuery[15] = &m_Btn2281 ;
	m_setQuery.clear () ;
	m_nIndex = 0 ;
	m_nList = -1 ;
}


void CDlgEidolonRank::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2278, m_Btn2278);
	DDX_Control(pDX, 2276, m_Btn2276);
	DDX_Control(pDX, 2280, m_Btn2280);
	DDX_Control(pDX, 2272, m_Btn2272);
	DDX_Control(pDX, 2270, m_Btn2270);
	DDX_Control(pDX, 2274, m_Btn2274);
	DDX_Control(pDX, 2281, m_Btn2281);
	DDX_Control(pDX, 2273, m_Btn2273);
	DDX_Control(pDX, 2277, m_Btn2277);
	DDX_Control(pDX, 2275, m_Btn2275);
	DDX_Control(pDX, 2279, m_Btn2279);
	DDX_Control(pDX, 2271, m_Btn2271);
	DDX_Control(pDX, 2269, m_Btn2269);
	DDX_Control(pDX, 2238, m_Btn2238);
	DDX_Control(pDX, 2237, m_Btn2237);
	DDX_Control(pDX, 2299, m_Btn2299);
	DDX_Control(pDX, 2256, m_Sta2256);
	DDX_Control(pDX, 2254, m_Sta2254);
	DDX_Control(pDX, 2252, m_Sta2252);
	DDX_Control(pDX, 2250, m_Sta2250);
	DDX_Control(pDX, 2248, m_Sta2248);
	DDX_Control(pDX, 2246, m_Sta2246);
	DDX_Control(pDX, 2244, m_Sta2244);
	DDX_Control(pDX, 2242, m_Sta2242);
	DDX_Control(pDX, 2268, m_Sta2268);
	DDX_Control(pDX, 2266, m_Sta2266);
	DDX_Control(pDX, 2264, m_Sta2264);
	DDX_Control(pDX, 2262, m_Sta2262);
	DDX_Control(pDX, 2260, m_Sta2260);
	DDX_Control(pDX, 2258, m_Sta2258);
	DDX_Control(pDX, 2240, m_Sta2240);
	DDX_Control(pDX, 2255, m_Sta2255);
	DDX_Control(pDX, 2253, m_Sta2253);
	DDX_Control(pDX, 2251, m_Sta2251);
	DDX_Control(pDX, 2249, m_Sta2249);
	DDX_Control(pDX, 2247, m_Sta2247);
	DDX_Control(pDX, 2245, m_Sta2245);
	DDX_Control(pDX, 2243, m_Sta2243);
	DDX_Control(pDX, 2241, m_Sta2241);
	DDX_Control(pDX, 2267, m_Sta2267);
	DDX_Control(pDX, 2265, m_Sta2265);
	DDX_Control(pDX, 2263, m_Sta2263);
	DDX_Control(pDX, 2261, m_Sta2261);
	DDX_Control(pDX, 2259, m_Sta2259);
	DDX_Control(pDX, 2257, m_Sta2257);
	DDX_Control(pDX, 2239, m_Sta2239);
	DDX_Control(pDX, 2230, m_StaTypeText);
	DDX_Control(pDX, 2229, m_StaType);
	DDX_Control(pDX, 2234, m_Sta2234);
	DDX_Control(pDX, 2233, m_Sta2233);
	DDX_Control(pDX, 2228, m_StaNameText);
	DDX_Control(pDX, 2227, m_StaName);
	DDX_Control(pDX, 2232, m_Sta2232);
	DDX_Control(pDX, 2231, m_Sta2231);
	DDX_Control(pDX, 2225, m_StaTitle);
	DDX_Control(pDX, 2226, m_BtnHelp);
	DDX_Control(pDX, 2224, m_BtnClose);
	DDX_Control(pDX, 2236, m_BtnOk);
}

BEGIN_MESSAGE_MAP(CDlgEidolonRank, CMyDialog)
	ON_BN_CLICKED(2224, OnBtnClose)
	ON_BN_CLICKED(2236, OnBtnOk)
	ON_BN_CLICKED(2238, OnBtn2238)
	ON_BN_CLICKED(2278, OnBtn2278)
	ON_BN_CLICKED(2276, OnBtn2276)
	ON_BN_CLICKED(2280, OnBtn2280)
	ON_BN_CLICKED(2272, OnBtn2272)
	ON_BN_CLICKED(2270, OnBtn2270)
	ON_BN_CLICKED(2274, OnBtn2274)
	ON_BN_CLICKED(2237, OnBtn2237)
	ON_BN_CLICKED(2277, OnBtn2277)
	ON_BN_CLICKED(2275, OnBtn2275)
	ON_BN_CLICKED(2279, OnBtn2279)
	ON_BN_CLICKED(2271, OnBtn2271)
	ON_BN_CLICKED(2269, OnBtn2269)
	ON_BN_CLICKED(2273, OnBtn2273)
	ON_BN_CLICKED(2299, OnBtn2299)
	ON_BN_CLICKED(2281, OnBtn2281)
END_MESSAGE_MAP()

LRESULT CDlgEidolonRank::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			CMyDialog::ArrangeTop () ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
		{
			this->OnBtnClose () ;
			return true ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEidolonRank::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_StaType.Init ( rect.left, rect.top, 3 ) ;
	m_StaType.SetWindowText ( GameDataSetQuery()->GetStr ( 120175 ) ) ;
	m_StaTypeText.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_StaName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.SetWindowText ( GameDataSetQuery()->GetStr ( 120174 ) ) ;
	m_StaNameText.Init ( rect.left, rect.top, 3 ) ;

	m_pStaRank[0] = &m_Sta2231 ;
	m_pStaRank[1] = &m_Sta2232 ;
	m_pStaRank[2] = &m_Sta2233 ;
	m_pStaRank[3] = &m_Sta2234 ;
	m_pStaRank[4] = &m_Sta2239 ;
	m_pStaRank[5] = &m_Sta2240 ;
	m_pStaRank[6] = &m_Sta2241 ;
	m_pStaRank[7] = &m_Sta2242 ;
	m_pStaRank[8] = &m_Sta2243 ;
	m_pStaRank[9] = &m_Sta2244 ;
	m_pStaRank[10] = &m_Sta2245 ;
	m_pStaRank[11] = &m_Sta2246 ;
	m_pStaRank[12] = &m_Sta2247 ;
	m_pStaRank[13] = &m_Sta2248 ;
	m_pStaRank[14] = &m_Sta2249 ;
	m_pStaRank[15] = &m_Sta2250 ;
	m_pStaRank[16] = &m_Sta2251 ;
	m_pStaRank[17] = &m_Sta2252 ;
	m_pStaRank[18] = &m_Sta2253 ;
	m_pStaRank[19] = &m_Sta2254 ;
	m_pStaRank[20] = &m_Sta2255 ;
	m_pStaRank[21] = &m_Sta2256 ;
	m_pStaRank[22] = &m_Sta2257 ;
	m_pStaRank[23] = &m_Sta2258 ;
	m_pStaRank[24] = &m_Sta2259 ;
	m_pStaRank[25] = &m_Sta2260 ;
	m_pStaRank[26] = &m_Sta2261 ;
	m_pStaRank[27] = &m_Sta2262 ;
	m_pStaRank[28] = &m_Sta2263 ;
	m_pStaRank[29] = &m_Sta2264 ;
	m_pStaRank[30] = &m_Sta2265 ;
	m_pStaRank[31] = &m_Sta2266 ;
	m_pStaRank[32] = &m_Sta2267 ;
	m_pStaRank[33] = &m_Sta2268 ;
	for ( int i = 0; i < s_btRankStaAmount; i++ )
		m_pStaRank[i]->Init ( rect.left, rect.top, 3 ) ;

	m_Btn2299.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2237.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2238.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2269.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2270.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2271.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2272.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2273.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2274.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2275.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2276.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2277.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2278.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2279.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2280.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_Btn2281.Init ( rect.left, rect.top, "Pub_query" ) ;
	m_strBg = "eud_echelonBG" ;

	return TRUE;
}

void CDlgEidolonRank::OnBtnClose()
{
	CDlgEidolonRank::GetParent ()->PostMessage ( WM_MY_MESSAGE, ERK_CLOSE, m_nList ) ;
	EnableWindow ( false ) ;
}

void CDlgEidolonRank::OnBtnOk()
{
	this->OnBtnClose () ;
}

void CDlgEidolonRank::ClearInfo()
{
	for ( int i = 0; i < s_btRankStaAmount; i++ )
		m_pStaRank[i]->SetWindowText ( "" ) ;
	for ( int i = 0; i < EIDOLONRANK_BTN_AMOUNT; i++ )
		m_pBtnQuery[i]->EnableWindow ( false ) ;
	m_nIndex = 0 ;
	m_nList = -1 ;
	m_setQuery.clear () ;
}

void CDlgEidolonRank::GetRankName(int idRank, char* pszName, int nSize)
{
	DynamicRankInfo* pInfo = RoleDataQuery()->GetDynamicRankInfo ( idRank ) ;
	if ( pInfo == NULL )
	{
		strcpy ( pszName, "NULL" ) ;
		return ;
	}
	strncpy ( pszName, pInfo->setStr[3].c_str (), nSize ) ;
	size_t nLen = pInfo->setStr[3].length () ;
	pszName[ nLen < ( size_t )nSize ? nLen : ( size_t )nSize ] = 0 ;
}

void CDlgEidolonRank::SetRankRow(char* szText, int nRow, int idRank, CItem* pItem, unsigned short (CItem::*pfnGetPlace)(), CMyButton* pBtn,
								 int idQueryName, DWORD dwType)
{
	CDlgEidolonRank::GetRankName ( idRank, szText, 256 ) ;
	m_pStaRank[nRow * 2]->SetWindowText ( szText ) ;

	strcpy ( szText, GameDataSetQuery()->GetStr ( 120180 ) ) ;
	if ( (pItem->*pfnGetPlace)() > 100 )
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 120178 ) ) ;
		if ( pBtn )
			pBtn->EnableWindow ( true ) ;
	}
	else if ( (pItem->*pfnGetPlace)() != 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 120179 ), (pItem->*pfnGetPlace)() ) ;
		if ( pBtn )
			pBtn->EnableWindow ( true ) ;
	}
	m_pStaRank[nRow * 2 + 1]->SetWindowText ( szText ) ;

	if ( pBtn == NULL )
		return ;
	EIDOLON_RANK_QUERY info ;
	memset ( &info, 0, sizeof ( info ) ) ;
	info.nPlace = (pItem->*pfnGetPlace)() ;
	strcpy ( info.szName, GameDataSetQuery()->GetStr ( idQueryName ) ) ;
	info.dwType = dwType ;
	m_setQuery.push_back ( info ) ;
}

void CDlgEidolonRank::SetInfo(int nIndex, int nList)
{
	m_nIndex = nIndex ;
	m_nList = nList ;
	CItem* pItem = g_objHero.GetListItem ( m_nIndex, nList ) ;
	if ( pItem == NULL )
		return ;

	char szText[256] = "" ;
	m_StaTypeText.SetWindowText ( pItem->GetName () ) ;
	m_StaNameText.SetWindowText ( pItem->GetMonsterName () ) ;

	int nRankBase = ( ( pItem->GetTypeID () % 1000 ) / 10 + 2100 ) * 1000 ;

	DynamicRankInfo* pInfo = RoleDataQuery()->GetDynamicRankInfo ( nRankBase + 40 ) ;
	if ( pInfo )
		sprintf ( szText, GameDataSetQuery()->GetStr ( 120176 ), pInfo->setStr[0].c_str () ) ;
	else
		sprintf ( szText, GameDataSetQuery()->GetStr ( 120177 ) ) ;
	m_StaTitle.SetWindowText ( szText ) ;

	SetRankRow ( szText, 0, nRankBase + 40, pItem, &CItem::GetWord0, NULL, 0, 0 ) ;
	SetRankRow ( szText, 1, nRankBase + 40, pItem, &CItem::GetWord1, &m_Btn2299, 160201, 0x28 ) ;
	SetRankRow ( szText, 2, nRankBase + 26, pItem, &CItem::GetWord2, &m_Btn2237, 160202, 0x1A ) ;
	SetRankRow ( szText, 3, nRankBase + 16, pItem, &CItem::GetWord3, &m_Btn2238, 160203, 0x10 ) ;
	SetRankRow ( szText, 4, nRankBase + 20, pItem, &CItem::GetWord4, &m_Btn2269, 160204, 0x14 ) ;
	SetRankRow ( szText, 5, nRankBase + 10, pItem, &CItem::GetWord5, &m_Btn2270, 160205, 0x0A ) ;
	SetRankRow ( szText, 6, nRankBase + 21, pItem, &CItem::GetWord6, &m_Btn2271, 160206, 0x15 ) ;
	SetRankRow ( szText, 7, nRankBase + 11, pItem, &CItem::GetWord7, &m_Btn2272, 160207, 0x0B ) ;
	SetRankRow ( szText, 8, nRankBase + 24, pItem, &CItem::GetWord8, &m_Btn2273, 160208, 0x18 ) ;
	SetRankRow ( szText, 9, nRankBase + 14, pItem, &CItem::GetWord9, &m_Btn2274, 160209, 0x0E ) ;
	SetRankRow ( szText, 10, nRankBase + 22, pItem, &CItem::GetWord10, &m_Btn2275, 160210, 0x16 ) ;
	SetRankRow ( szText, 11, nRankBase + 12, pItem, &CItem::GetWord11, &m_Btn2276, 160211, 0x0C ) ;
	SetRankRow ( szText, 12, nRankBase + 23, pItem, &CItem::GetWord12, &m_Btn2277, 160212, 0x17 ) ;
	SetRankRow ( szText, 13, nRankBase + 13, pItem, &CItem::GetWord13, &m_Btn2278, 160213, 0x0D ) ;
	SetRankRow ( szText, 14, nRankBase + 25, pItem, &CItem::GetWord14, &m_Btn2279, 160214, 0x19 ) ;
	SetRankRow ( szText, 15, nRankBase + 15, pItem, &CItem::GetWord15, &m_Btn2280, 160215, 0x0F ) ;

	EIDOLON_RANK_QUERY info ;
	memset ( &info, 0, sizeof ( info ) ) ;
	CDlgEidolonRank::GetRankName ( pItem->GetData7EIndex () * 100 + 6000060, szText, 256 ) ;
	strcpy ( info.szName, GameDataSetQuery()->GetStr ( 146047 + pItem->GetData7EIndex () ) ) ;
	if ( _stricmp ( szText, "NULL" ) == 0 )
		m_pStaRank[32]->SetWindowText ( GameDataSetQuery()->GetStr ( 146047 ) ) ;
	else
		m_pStaRank[32]->SetWindowText ( szText ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 120180 ) ) ;
	if ( pItem->GetWord17 () > 100 )
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 120178 ) ) ;
		m_Btn2281.EnableWindow ( true ) ;
	}
	else if ( pItem->GetWord17 () != 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 120179 ), pItem->GetWord17 () ) ;
		m_Btn2281.EnableWindow ( true ) ;
	}
	m_pStaRank[33]->SetWindowText ( szText ) ;
	strcpy ( info.szText, GameDataSetQuery()->GetStr ( 160201 ) ) ;
	info.nPlace = pItem->GetWord17 () ;
	info.dwType = 0x3C ;
	m_setQuery.push_back ( info ) ;
	if ( nList != 0 )
	{
		for ( int i = 0; i < EIDOLONRANK_BTN_AMOUNT; i++ )
			m_pBtnQuery[i]->EnableWindow ( false ) ;
	}
}

BOOL CDlgEidolonRank::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return FALSE ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaType.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTypeText.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 2; i < s_btRankStaAmount; i++ )
			m_pStaRank[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < EIDOLONRANK_BTN_AMOUNT; i++ )
		{
			if ( m_pBtnQuery[i]->IsWindowEnabled () )
				m_pBtnQuery[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgEidolonRank::OnBtnQuery(int nIndex)
{
	if ( nIndex < 0 || nIndex >= EIDOLONRANK_BTN_AMOUNT )
		return ;
	if ( g_objHero.GetMoney () < 10000 )
	{
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160231 ) ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
		return ;
	}
	CItem* pItem = g_objHero.GetListItem ( m_nIndex, m_nList ) ;
	if ( pItem == NULL )
		return ;
	memset ( &m_infoQuery, 0, sizeof ( m_infoQuery ) ) ;
	m_infoQuery.nPlace = m_setQuery[nIndex].nPlace ;
	m_infoQuery.dwType = m_setQuery[nIndex].dwType ;
	strcpy ( m_infoQuery.szName, m_setQuery[nIndex].szName ) ;
	strcpy ( m_infoQuery.szText, m_setQuery[nIndex].szText ) ;
	CDlgEidolonRank::GetParent ()->PostMessage ( WM_MY_MESSAGE, ERK_QUERY, 0 ) ;
}

void CDlgEidolonRank::GetQueryInfo(int* pPlace, DWORD* pType, std::string& strName, std::string& strText)
{
	*pPlace = m_infoQuery.nPlace ;
	*pType = m_infoQuery.dwType ;
	strName = m_infoQuery.szName ;
	strText = m_infoQuery.szText ;
}

void CDlgEidolonRank::OnBtn2299()	{ this->OnBtnQuery ( 0 ) ; }
void CDlgEidolonRank::OnBtn2237()	{ this->OnBtnQuery ( 1 ) ; }
void CDlgEidolonRank::OnBtn2238()	{ this->OnBtnQuery ( 2 ) ; }
void CDlgEidolonRank::OnBtn2278()	{ this->OnBtnQuery ( 12 ) ; }
void CDlgEidolonRank::OnBtn2276()	{ this->OnBtnQuery ( 10 ) ; }
void CDlgEidolonRank::OnBtn2280()	{ this->OnBtnQuery ( 14 ) ; }
void CDlgEidolonRank::OnBtn2272()	{ this->OnBtnQuery ( 6 ) ; }
void CDlgEidolonRank::OnBtn2270()	{ this->OnBtnQuery ( 4 ) ; }
void CDlgEidolonRank::OnBtn2274()	{ this->OnBtnQuery ( 8 ) ; }
void CDlgEidolonRank::OnBtn2277()	{ this->OnBtnQuery ( 11 ) ; }
void CDlgEidolonRank::OnBtn2275()	{ this->OnBtnQuery ( 9 ) ; }
void CDlgEidolonRank::OnBtn2279()	{ this->OnBtnQuery ( 13 ) ; }
void CDlgEidolonRank::OnBtn2271()	{ this->OnBtnQuery ( 5 ) ; }
void CDlgEidolonRank::OnBtn2269()	{ this->OnBtnQuery ( 3 ) ; }
void CDlgEidolonRank::OnBtn2273()	{ this->OnBtnQuery ( 7 ) ; }
void CDlgEidolonRank::OnBtn2281()	{ this->OnBtnQuery ( 15 ) ; }
