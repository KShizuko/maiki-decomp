#include "stdafx.h"
#include "myshell.h"
#include "DlgPortalRequire.h"

#include "ND_Bitmap.h"
#include "SayHello.h"
#include "Item.h"
#include "3DRoleData.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <time.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static long MakeTime32 ( int nYear, int nMonth, int nDay )
{
	struct tm atm = { 0 } ;
	atm.tm_year	= nYear - 1900 ;
	atm.tm_mon	= nMonth - 1 ;
	atm.tm_mday	= nDay ;
	atm.tm_isdst = -1 ;
	return ( long ) _mktime32 ( &atm ) ;
}

CDlgPortalRequire::CDlgPortalRequire(CWnd* pParent )
	: CMyDialog(CDlgPortalRequire::IDD, pParent)
{
	m_nPage = 0 ;
	m_nPageMax = 0 ;
	m_nFontSize = 0 ;
	m_nLineSpace = 0 ;
	m_nLineWidth = 0 ;
	m_nPageLines = 0 ;
}


void CDlgPortalRequire::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3237, m_StaPage);
	DDX_Control(pDX, 3236, m_BtnPageR);
	DDX_Control(pDX, 3235, m_BtnPageL);
	DDX_Control(pDX, 3234, m_StaText);
	DDX_Control(pDX, 3233, m_BtnOk);
}


BEGIN_MESSAGE_MAP(CDlgPortalRequire, CMyDialog)
	ON_BN_CLICKED(3233, OnBtnOk)
	ON_BN_CLICKED(3235, OnBtnPageL)
	ON_BN_CLICKED(3236, OnBtnPageR)
END_MESSAGE_MAP()

BOOL CDlgPortalRequire::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaText.SetWindowText ( "" ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "qieping_close", 0, 0, "NULL", 0 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnPageR.EnableWindow ( false ) ;
	m_BtnPageL.EnableWindow ( false ) ;
	m_strBg = "qieping_di" ;
	m_nPage = 0 ;
	m_nPageMax = 0 ;
	m_nPageLines = atoi ( GameDataSetQuery()->GetStr ( 127508 ) ) ;
	return 3 == sscanf ( GameDataSetQuery()->GetStr ( 127502 ), "%d %d %d", &m_nFontSize, &m_nLineSpace, &m_nLineWidth ) ;
}

BOOL CDlgPortalRequire::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		CRect rect ;
		m_StaText.GetWindowRect ( rect ) ;
		this->ScreenToClient ( rect ) ;
		this->ShowText ( m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
		if ( m_BtnPageL.IsWindowEnabled () )
			m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageR.IsWindowEnabled () )
			m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgPortalRequire::AddLine ( const char* pszText, BYTE ucMet )
{
	PORTAL_REQUIRE_LINE line ;
	line.strText = pszText ;
	line.ucMet = ucMet ;
	m_setLine.push_back ( line ) ;
}

void CDlgPortalRequire::ShowText ( int nPosX, int nPosY )
{
	DWORD dwColorMet = strtol ( GameDataSetQuery()->GetStr ( 127504 ), NULL, 16 ) ;
	DWORD dwColorNot = strtol ( GameDataSetQuery()->GetStr ( 127505 ), NULL, 16 ) ;
	int nBegin = m_nPage * m_nPageLines + 1 ;
	int nLine = 0 ;
	std::string str = GameDataSetQuery()->GetStr ( 127506 ) ;
	if ( str.size () > 0 )
		str += "\n" ;
	str += GameDataSetQuery()->GetStr ( 127507 ) ;
	std::vector<std::string> setLine ;
	CutText ( str, m_nLineWidth, &setLine ) ;
	for ( std::vector<std::string>::iterator it = setLine.begin () ; it != setLine.end () ; it++ )
	{
		nLine++ ;
		if ( nLine >= nBegin && nLine < nBegin + m_nPageLines )
		{
			CMyBitmap::ShowString ( nPosX, nPosY, dwColorMet, it->c_str (), GameDataSetQuery()->GetStr ( 127503 ), m_nFontSize, false ) ;
			nPosY += m_nFontSize + m_nLineSpace ;
		}
		else if ( nLine >= nBegin + m_nPageLines )
			return ;
	}
	for ( std::vector<PORTAL_REQUIRE_LINE>::iterator itLine = m_setLine.begin () ; itLine != m_setLine.end () ; itLine++ )
	{
		DWORD dwColor = dwColorMet ;
		if ( itLine->ucMet == 0 )
			dwColor = dwColorNot ;
		std::vector<std::string> setText ;
		CutText ( itLine->strText, m_nLineWidth, &setText ) ;
		for ( std::vector<std::string>::iterator it = setText.begin () ; it != setText.end () ; it++ )
		{
			nLine++ ;
			if ( nLine >= nBegin && nLine < nBegin + m_nPageLines )
			{
				CMyBitmap::ShowString ( nPosX, nPosY, dwColor, it->c_str (), GameDataSetQuery()->GetStr ( 127503 ), m_nFontSize, false ) ;
				nPosY += m_nFontSize + m_nLineSpace ;
			}
			else if ( nLine >= nBegin + m_nPageLines )
				return ;
		}
	}
}

LRESULT CDlgPortalRequire::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
			m_setLine.clear () ;
		else
			this->ResetPage () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgPortalRequire::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		m_BtnPageR.EnableWindow ( true ) ;
		char szPage[256] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageMax + 1 ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		if ( m_nPage <= 0 )
			m_BtnPageL.EnableWindow ( false ) ;
	}
}

void CDlgPortalRequire::OnBtnPageR()
{
	if ( m_nPage < m_nPageMax )
	{
		m_nPage++ ;
		m_BtnPageL.EnableWindow ( true ) ;
		char szPage[256] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageMax + 1 ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		if ( m_nPage >= m_nPageMax )
			m_BtnPageR.EnableWindow ( false ) ;
	}
}

void CDlgPortalRequire::ResetPage ()
{
	m_nPage = 0 ;
	std::string str = GameDataSetQuery()->GetStr ( 127506 ) ;
	if ( str.size () > 0 )
		str += "\n" ;
	str += GameDataSetQuery()->GetStr ( 127507 ) ;
	std::vector<std::string> setLine ;
	CutText ( str, m_nLineWidth, &setLine ) ;
	int nLines = setLine.size () ;
	for ( std::vector<PORTAL_REQUIRE_LINE>::iterator itLine = m_setLine.begin () ; itLine != m_setLine.end () ; itLine++ )
	{
		std::vector<std::string> setText ;
		CutText ( itLine->strText, m_nLineWidth, &setText ) ;
		nLines += setText.size () ;
	}
	if ( nLines == 0 )
		m_nPageMax = 0 ;
	else
		m_nPageMax = ( nLines - 1 ) / m_nPageLines ;
	m_BtnPageL.EnableWindow ( false ) ;
	m_BtnPageR.EnableWindow ( m_nPage < m_nPageMax ) ;
	char szPage[256] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageMax + 1 ) ;
	m_StaPage.SetWindowText ( szPage ) ;
}

BOOL CDlgPortalRequire::GetRequireText ( int nType, const char* pszRequire, int nData, std::string* pStr, BYTE* pMet )
{
	if ( nType < 0 )
		return false ;
	*pStr = "" ;
	*pMet = 0 ;
	char szText[256] = "" ;
	int nMin = 0 ;
	int nMax = 0 ;
	switch ( nType )
	{
	case 1:
		{
			if ( 2 != sscanf ( pszRequire, "%d,%d", &nMin, &nMax ) )
				return false ;
			long timeOpen = MakeTime32 ( nData / 10000 + 2000, nData % 10000 / 100, nData % 100 ) ;
			struct tm* pTm = ::ServerTime () ;
			long timeNow = MakeTime32 ( pTm->tm_year + 1900, pTm->tm_mon + 1, pTm->tm_mday ) ;
			int nDays = ( timeNow - timeOpen ) / ( 24 * 3600 ) ;
			if ( ( nMin <= nDays || nMin == 0 ) && ( nDays <= nMax || nMax == 0 ) )
				*pMet = 1 ;
			char szMin[256] = "" ;
			char szMax[256] = "" ;
			if ( nMin != 0 )
				sprintf ( szMin, GameDataSetQuery()->GetStr ( 127500 ), nMin ) ;
			if ( nMax != 0 )
				sprintf ( szMax, GameDataSetQuery()->GetStr ( 127501 ), nMax ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127490 ), szMin, szMax, nDays ) ;
			*pStr = szText ;
			return true ;
		}
	case 2:
	case 3:
		{
			int idMonster ;
			if ( 2 != sscanf ( pszRequire, "%d,%d", &idMonster, &nMin ) )
				return false ;
			if ( nMin <= nData )
				*pMet = 1 ;
			char szMin[256] = "" ;
			if ( nMin != 0 )
				sprintf ( szMin, GameDataSetQuery()->GetStr ( 127500 ), nMin ) ;
			const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType ( idMonster ) ;
			if ( pInfo == NULL )
				return false ;
			if ( nType == 2 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127491 ), pInfo->szMonster, szMin, nData ) ;
			else if ( nType == 3 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127492 ), pInfo->szMonster, szMin, nData ) ;
			*pStr = szText ;
			return true ;
		}
	case 4:
	case 5:
		{
			int nLevel = 0 ;
			int nAmount = 0 ;
			if ( 2 != sscanf ( pszRequire, "%d,%d", &nLevel, &nAmount ) )
				return false ;
			if ( nAmount <= nData )
				*pMet = 1 ;
			if ( nType == 4 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127493 ), nLevel, nAmount, nData ) ;
			else if ( nType == 5 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127494 ), nLevel, nAmount, nData ) ;
			*pStr = szText ;
			return true ;
		}
	case 6:
	case 7:
		{
			int idType ;
			int nRating ;
			if ( 3 != sscanf ( pszRequire, "%d,%d,%d", &idType, &nRating, &nMin ) )
				return false ;
			if ( nMin <= nData )
				*pMet = 1 ;
			ItemTypeInfo info ;
			if ( !CItem::s_ItemData.GetItemTypeInfo ( idType, info ) )
				return false ;
			if ( nType == 6 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = info.szName.GetString () ;
				sprintf ( szText, pDataSet->GetStr ( 127495 ), pszName, nRating, nMin, nData ) ;
			}
			else if ( nType == 7 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = info.szName.GetString () ;
				sprintf ( szText, pDataSet->GetStr ( 127496 ), pszName, nRating, nMin, nData ) ;
			}
			*pStr = szText ;
			return true ;
		}
	case 8:
		{
			int idType ;
			if ( 3 != sscanf ( pszRequire, "%d,%d,%d", &idType, &nMin, &nMax ) )
				return false ;
			if ( ( nMin <= nData || nMin == 0 ) && ( nData <= nMax || nMax == 0 ) )
				*pMet = 1 ;
			char szMin[256] = "" ;
			char szMax[256] = "" ;
			if ( nMin != 0 )
				sprintf ( szMin, GameDataSetQuery()->GetStr ( 127500 ), nMin ) ;
			if ( nMax != 0 )
				sprintf ( szMax, GameDataSetQuery()->GetStr ( 127501 ), nMax ) ;
			ItemTypeInfo info ;
			if ( !CItem::s_ItemData.GetItemTypeInfo ( idType, info ) )
				return false ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			const char* pszName = info.szName.GetString () ;
			sprintf ( szText, pDataSet->GetStr ( 127497 ), pszName, szMin, szMax, nData ) ;
			*pStr = szText ;
			return true ;
		}
	}
	return false ;
}

void CDlgPortalRequire::ClearLines ()
{
	m_setLine.clear () ;
}

void CDlgPortalRequire::OnBtnOk()
{
	EnableWindow ( false ) ;
}
