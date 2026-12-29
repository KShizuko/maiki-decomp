#include "stdafx.h"
#include "RoleRegistData.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD ParseRegistColor ( const char* pszColor, DWORD dwDefault )
{
	if ( pszColor == NULL || pszColor[0] == 0 )
		return dwDefault ;
	char* pszEnd = NULL ;
	DWORD dwColor = strtoul ( pszColor, &pszEnd, 16 ) ;
	if ( pszEnd == pszColor )
		return dwDefault ;
	return dwColor & 0xFFFFFF ;
}

static void ReadRegistString ( const char* pszFile, const char* pszSection, const char* pszKey, char* pszValue, int nSize )
{
	::GetPrivateProfileString ( pszSection, pszKey, "", pszValue, nSize, pszFile ) ;
}

static void ReadRegistFont ( const char* pszFile, const char* pszSection, const char* pszPrefix, BOOL bLeading, CRegistFont& font )
{
	char szKey[32] = "" ;
	char szValue[64] = "" ;
	sprintf ( szKey, "%scolor", pszPrefix ) ;
	ReadRegistString ( pszFile, pszSection, szKey, szValue, sizeof ( szValue ) ) ;
	font.dwColor = ::ParseRegistColor ( szValue, 0xFFFFFF ) ;
	sprintf ( szKey, "%sfont", pszPrefix ) ;
	ReadRegistString ( pszFile, pszSection, szKey, font.szFont, sizeof ( font.szFont ) ) ;
	sprintf ( szKey, "%ssize", pszPrefix ) ;
	font.nSize = ::GetPrivateProfileInt ( pszSection, szKey, 12, pszFile ) ;
	font.nLeading = 0 ;
	if ( bLeading )
	{
		sprintf ( szKey, "%sleading", pszPrefix ) ;
		font.nLeading = ::GetPrivateProfileInt ( pszSection, szKey, 0, pszFile ) ;
	}
}

static void ClearRegistFont ( CRegistFont& font )
{
	font.dwColor = 0xFFFFFF ;
	font.szFont[0] = 0 ;
	font.nSize = 12 ;
	font.nLeading = 0 ;
}

CSelectPlayIni::CSelectPlayIni ()
{
	memset ( m_szMetierIntro, 0, sizeof ( m_szMetierIntro ) ) ;
	ClearRegistFont ( m_fontIntro ) ;
	ClearRegistFont ( m_fontInfo ) ;
	ClearRegistFont ( m_fontName ) ;
	ClearRegistFont ( m_fontAffirm ) ;
	ClearRegistFont ( m_fontAffirmInfo ) ;
	ClearRegistFont ( m_fontError ) ;
	ClearRegistFont ( m_fontExit ) ;
	ClearRegistFont ( m_fontReady ) ;
	m_szAffirmTitle[0] = 0 ;
	m_szExitText[0] = 0 ;
	m_szReadyText[0] = 0 ;
	memset ( m_szSound, 0, sizeof ( m_szSound ) ) ;
	memset ( m_szChar, 0, sizeof ( m_szChar ) ) ;
	memset ( m_szCharID, 0, sizeof ( m_szCharID ) ) ;
	memset ( m_szPList, 0, sizeof ( m_szPList ) ) ;
	memset ( m_szIndex, 0, sizeof ( m_szIndex ) ) ;
}

const char* CSelectPlayIni::GetSoundKey ( int nSound )
{
	static const char* s_pszKey[SOUND_AMOUNT] =
	{
		"RollOver", "PressBut", "propertyPl", "propertyRi", "errorPlus", "exitPlus", "readyPlus",
		"LRBntRO", "LRBntPB", "ReBntRO", "ReBntPB", "CrBntRO", "CrBntPB",
		"ExOKBntRO", "ExOKBntPB", "ExNOBntRO", "ExNOBntPB",
		"ReadyOKP", "ReadyOKR", "ReadyNOP", "ReadyNOR",
	} ;
	if ( nSound < 0 || nSound >= SOUND_AMOUNT )
		return NULL ;
	return s_pszKey[nSound] ;
}

BOOL CSelectPlayIni::Load ( const char* pszFile )
{
	if ( pszFile == NULL )
		return false ;
	char szKey[32] = "" ;
	for ( int i = 0; i < 3; i++ )
	{
		sprintf ( szKey, "metierIntro%d", i + 1 ) ;
		ReadRegistString ( pszFile, "metierPanel", szKey, m_szMetierIntro[i], sizeof ( m_szMetierIntro[i] ) ) ;
	}
	ReadRegistFont ( pszFile, "metierPanel", "HP", true, m_fontIntro ) ;
	ReadRegistFont ( pszFile, "metierPanel", "BP", false, m_fontInfo ) ;
	ReadRegistFont ( pszFile, "metierPanel", "IP", false, m_fontName ) ;
	ReadRegistFont ( pszFile, "affirmPanel", "AT", false, m_fontAffirm ) ;
	ReadRegistString ( pszFile, "affirmPanel", "BTitle", m_szAffirmTitle, sizeof ( m_szAffirmTitle ) ) ;
	ReadRegistFont ( pszFile, "affirmPanel", "BT", false, m_fontAffirmInfo ) ;
	ReadRegistFont ( pszFile, "errorPanel", "ER", false, m_fontError ) ;
	ReadRegistString ( pszFile, "exitPanel", "exitText", m_szExitText, sizeof ( m_szExitText ) ) ;
	ReadRegistFont ( pszFile, "exitPanel", "ET", false, m_fontExit ) ;
	ReadRegistString ( pszFile, "readyPanel", "readyText", m_szReadyText, sizeof ( m_szReadyText ) ) ;
	ReadRegistFont ( pszFile, "readyPanel", "RT", false, m_fontReady ) ;
	for ( int i = 0; i < SOUND_AMOUNT; i++ )
		ReadRegistString ( pszFile, "soundSet", GetSoundKey ( i ), m_szSound[i], sizeof ( m_szSound[i] ) ) ;
	for ( int i = 0; i < 6; i++ )
	{
		sprintf ( szKey, "Char%d", i + 1 ) ;
		ReadRegistString ( pszFile, "portrait", szKey, m_szChar[i], sizeof ( m_szChar[i] ) ) ;
		sprintf ( szKey, "Char%dID", i + 1 ) ;
		ReadRegistString ( pszFile, "portrait", szKey, m_szCharID[i], sizeof ( m_szCharID[i] ) ) ;
	}
	for ( int i = 0; i < 2; i++ )
	{
		sprintf ( szKey, "PList%d", i + 1 ) ;
		ReadRegistString ( pszFile, "portrait", szKey, m_szPList[i], sizeof ( m_szPList[i] ) ) ;
		sprintf ( szKey, "Index%d", i + 1 ) ;
		ReadRegistString ( pszFile, "portrait", szKey, m_szIndex[i], sizeof ( m_szIndex[i] ) ) ;
	}
	char szSections[64] = "" ;
	return ::GetPrivateProfileString ( "portrait", NULL, "", szSections, sizeof ( szSections ), pszFile ) > 0 ;
}

static const int s_nLayoutID[CRoleRegistLayout::LAYOUT_AMOUNT] =
{
	1113, 1114, 1115, 1116, 1127, 1128, 1129, 1222, 1466, 1467, 1609,
	1610, 1611, 1612, 1613, 1614, 1685, 1686,
} ;

CRoleRegistLayout::CRoleRegistLayout ()
{
	memset ( m_rect, 0, sizeof ( m_rect ) ) ;
	memset ( m_bFound, 0, sizeof ( m_bFound ) ) ;
}

int CRoleRegistLayout::GetID ( int nIndex )
{
	if ( nIndex < 0 || nIndex >= LAYOUT_AMOUNT )
		return 0 ;
	return s_nLayoutID[nIndex] ;
}

int CRoleRegistLayout::Load ( const char* pszGuiIni )
{
	int nFound = 0 ;
	for ( int i = 0; i < LAYOUT_AMOUNT; i++ )
	{
		m_bFound[i] = false ;
		memset ( &m_rect[i], 0, sizeof ( RECT ) ) ;
		if ( pszGuiIni == NULL )
			continue ;
		char szSection[32] = "" ;
		sprintf ( szSection, "%d-%d", 151, s_nLayoutID[i] ) ;
		char szKeys[16] = "" ;
		if ( ::GetPrivateProfileString ( szSection, NULL, "", szKeys, sizeof ( szKeys ), pszGuiIni ) == 0 )
			continue ;
		int x = ::GetPrivateProfileInt ( szSection, "x", 0, pszGuiIni ) ;
		int y = ::GetPrivateProfileInt ( szSection, "y", 0, pszGuiIni ) ;
		int w = ::GetPrivateProfileInt ( szSection, "w", 0, pszGuiIni ) ;
		int h = ::GetPrivateProfileInt ( szSection, "h", 0, pszGuiIni ) ;
		::SetRect ( &m_rect[i], x, y, x + w, y + h ) ;
		m_bFound[i] = true ;
		nFound ++ ;
	}
	return nFound ;
}

BOOL CRoleRegistLayout::GetRect ( int nID, RECT& rect ) const
{
	for ( int i = 0; i < LAYOUT_AMOUNT; i++ )
	{
		if ( s_nLayoutID[i] == nID && m_bFound[i] )
		{
			rect = m_rect[i] ;
			return true ;
		}
	}
	::SetRectEmpty ( &rect ) ;
	return false ;
}

void CRoleRegistLayout::GetPanelRect ( int nPanel, RECT& rect )
{
	switch ( nPanel )
	{
	case RRS_PANEL_READY:	::SetRect ( &rect, 367, 300, 657, 440 ) ;	break ;
	case RRS_PANEL_EXIT:	::SetRect ( &rect, 367, 310, 657, 450 ) ;	break ;
	case RRS_PANEL_ERROR:	::SetRect ( &rect, 367, 334, 657, 484 ) ;	break ;
	case RRS_PANEL_AFFIRM:	::SetRect ( &rect, 280, 180, 557, 552 ) ;	break ;
	default:				::SetRectEmpty ( &rect ) ;					break ;
	}
}

void CRoleRegistLayout::GetPanelButtonRect ( int nPanel, int nButton, RECT& rect )
{
	::SetRectEmpty ( &rect ) ;
	int x = 0, y = 0 ;
	switch ( nPanel )
	{
	case RRS_PANEL_READY:
		if ( nButton == 0 )	{ x = 408 ; y = 384 ; }
		else if ( nButton == 1 )	{ x = 498 ; y = 384 ; }
		else return ;
		break ;
	case RRS_PANEL_EXIT:
		if ( nButton == 0 )	{ x = 409 ; y = 391 ; }
		else if ( nButton == 1 )	{ x = 499 ; y = 391 ; }
		else return ;
		break ;
	case RRS_PANEL_ERROR:
		if ( nButton == 0 )	{ x = 455 ; y = 429 ; }
		else return ;
		break ;
	default:
		return ;
	}
	::SetRect ( &rect, x, y, x + 89, y + 36 ) ;
}

int GetRegistCharIndex ( int nRoleType )
{
	static const int s_nChar[6] = { 1, 4, 3, 6, 2, 5 } ;
	if ( nRoleType < 1 || nRoleType > 6 )
		return 0 ;
	return s_nChar[nRoleType - 1] ;
}

int GetRegistSex ( int nRoleType )
{
	if ( nRoleType < 1 || nRoleType > 6 )
		return 0 ;
	return ( nRoleType % 2 == 1 ) ? 1 : 2 ;
}

int GetRegistMetier ( int nRoleType )
{
	if ( nRoleType < 1 || nRoleType > 6 )
		return 0 ;
	return ( nRoleType + 1 ) / 2 ;
}

const char* GetRegistClassText ( int nRoleType )
{
	switch ( GetRegistMetier ( nRoleType ) )
	{
	case 1:		return "Mage" ;
	case 2:		return "Warrior" ;
	case 3:		return "Paladin" ;
	default:	return "" ;
	}
}

const char* GetRegistSexText ( int nRoleType )
{
	switch ( GetRegistSex ( nRoleType ) )
	{
	case 1:		return "Male" ;
	case 2:		return "Female" ;
	default:	return "" ;
	}
}

const char* GetRegistClassPanel ( int nRoleType )
{
	switch ( GetRegistMetier ( nRoleType ) )
	{
	case 1:		return "Image24" ;
	case 2:		return "Image25" ;
	case 3:		return "Image26" ;
	default:	return NULL ;
	}
}

static void SplitRegistList ( const char* pszList, std::vector<std::string>& setPiece )
{
	std::string str ;
	for ( const char* p = pszList; ; p++ )
	{
		if ( *p == '|' || *p == 0 )
		{
			setPiece.push_back ( str ) ;
			str.erase () ;
			if ( *p == 0 )
				break ;
		}
		else
			str += *p ;
	}
}

BOOL GetRegistPortraits ( const CSelectPlayIni& ini, int nRoleType, std::vector<std::string>& setFile, std::vector<std::string>& setID )
{
	setFile.clear () ;
	setID.clear () ;
	int nChar = ::GetRegistCharIndex ( nRoleType ) ;
	int nSex = ::GetRegistSex ( nRoleType ) ;
	if ( nChar == 0 || nSex == 0 )
		return false ;
	std::string strFile = std::string ( ini.m_szChar[nChar - 1] ) + "|" + ini.m_szPList[nSex - 1] ;
	std::string strID = std::string ( ini.m_szCharID[nChar - 1] ) + "|" + ini.m_szIndex[nSex - 1] ;
	SplitRegistList ( strFile.c_str (), setFile ) ;
	SplitRegistList ( strID.c_str (), setID ) ;
	return true ;
}

int PageRegistPortrait ( int nItem, int nAmount, BOOL bRight )
{
	if ( nAmount <= 0 )
		return 0 ;
	if ( bRight )
		return ( nItem == nAmount - 1 ) ? 0 : nItem + 1 ;
	return ( nItem == 0 ) ? nAmount - 1 : nItem - 1 ;
}

const char* GetRegistLook ( const std::vector<std::string>& setID, int nItem )
{
	if ( nItem < 0 || nItem >= ( int ) setID.size () )
		return "" ;
	return setID[nItem].c_str () ;
}

BOOL GetRegistFaceTitle ( const char* pszFile, char* pszTitle, int nSize )
{
	if ( pszTitle == NULL || nSize <= 0 )
		return false ;
	pszTitle[0] = 0 ;
	if ( pszFile == NULL || pszFile[0] == 0 )
		return false ;
	int nStem = 0 ;
	while ( pszFile[nStem] != 0 && pszFile[nStem] != '.' )
		nStem ++ ;
	if ( nStem == 0 || 4 + nStem + 1 > nSize )
		return false ;
	strcpy ( pszTitle, "Face" ) ;
	strncat ( pszTitle, pszFile, nStem ) ;
	return true ;
}

int ClipRegistName ( char* pszName )
{
	if ( pszName == NULL )
		return 0 ;
	int n = 0 ;
	while ( pszName[n] != 0 )
	{
		int nChar = ( ( unsigned char ) pszName[n] > 0x7F && pszName[n + 1] != 0 ) ? 2 : 1 ;
		if ( n + nChar > RRS_NAME_LIMIT )
			break ;
		n += nChar ;
	}
	pszName[n] = 0 ;
	return n ;
}

int SplitRegistField ( const char* pszText, int nLineBytes, int nMaxLine, std::vector<std::string>& setLine )
{
	setLine.clear () ;
	if ( pszText == NULL || pszText[0] == 0 || nLineBytes <= 0 )
		return 0 ;
	std::string str ;
	BOOL bFull = false ;
	for ( const char* p = pszText; ( int ) setLine.size () < nMaxLine; )
	{
		if ( *p == '\n' || *p == '\r' || *p == 0 )
		{
			setLine.push_back ( str ) ;
			str.erase () ;
			bFull = false ;
			if ( *p == 0 )
				break ;
			p += ( p[0] == '\r' && p[1] == '\n' ) ? 2 : 1 ;
			continue ;
		}
		int nChar = ( ( unsigned char ) p[0] > 0x7F && p[1] != 0 ) ? 2 : 1 ;
		if ( !bFull && ( int ) str.size () + nChar <= nLineBytes )
			str.append ( p, nChar ) ;
		else
			bFull = true ;
		p += nChar ;
	}
	return ( int ) setLine.size () ;
}

int WrapRegistText ( const char* pszText, int nLineBytes, std::vector<std::string>& setLine )
{
	setLine.clear () ;
	if ( pszText == NULL || nLineBytes <= 0 )
		return 0 ;
	std::vector<std::string> setPiece ;
	std::string str ;
	for ( const char* p = pszText; ; p++ )
	{
		if ( *p == '$' || *p == 0 )
		{
			setPiece.push_back ( str ) ;
			str.erase () ;
			if ( *p == 0 )
				break ;
		}
		else
			str += *p ;
	}
	for ( size_t i = 0; i < setPiece.size (); i++ )
	{
		const std::string& piece = setPiece[i] ;
		if ( piece.empty () )
			continue ;
		size_t nStart = 0 ;
		while ( nStart < piece.size () )
		{
			while ( nStart < piece.size () && piece[nStart] == ' ' )
				nStart ++ ;
			if ( nStart >= piece.size () )
				break ;
			size_t nEnd = nStart ;
			size_t nBreak = std::string::npos ;
			while ( nEnd < piece.size () )
			{
				size_t nChar = ( ( unsigned char ) piece[nEnd] > 0x7F && nEnd + 1 < piece.size () ) ? 2 : 1 ;
				if ( nEnd - nStart + nChar > ( size_t ) nLineBytes )
					break ;
				if ( piece[nEnd] == ' ' )
					nBreak = nEnd ;
				nEnd += nChar ;
			}
			if ( nEnd < piece.size () && nBreak != std::string::npos && nBreak > nStart )
				nEnd = nBreak ;
			size_t nLast = nEnd ;
			while ( nLast > nStart && piece[nLast - 1] == ' ' )
				nLast -- ;
			setLine.push_back ( piece.substr ( nStart, nLast - nStart ) ) ;
			nStart = nEnd ;
		}
	}
	return ( int ) setLine.size () ;
}

BOOL GetStretchArtExtent ( const char* pszTitle, int& nWidth, int& nHeight )
{
	static const struct { const char* pszTitle ; int nWidth ; int nHeight ; } s_setArt[] =
	{
		{ "PublicBG01", 284, 425 },
		{ "PublicBG02", 260, 215 },
		{ "PublicInfoBG03", 311, 155 },
		{ "PublicInfoBG02", 214, 155 },
		{ "PublicSashName", 109, 20 },
		{ "PublicConfirm", 53, 19 },
		{ "PublicCancel", 53, 19 },
		{ "ExitLoginBtn", 66, 19 },
		{ "PublicPushBtn", 12, 14 },
		{ "Progress600", 121, 6 },
		{ "PublicBtnPageD", 23, 16 },
		{ "PublicBtnClose", 18, 18 },
	} ;
	nWidth = nHeight = 0 ;
	if ( pszTitle == NULL )
		return false ;
	for ( int i = 0; i < sizeof ( s_setArt ) / sizeof ( s_setArt[0] ); i++ )
	{
		if ( strcmp ( s_setArt[i].pszTitle, pszTitle ) == 0 )
		{
			nWidth = s_setArt[i].nWidth ;
			nHeight = s_setArt[i].nHeight ;
			return true ;
		}
	}
	return false ;
}

static int RoundRegistPx ( double d )
{
	return ( int ) floor ( d + 0.5 ) ;
}

struct CRegistShape
{
	double	fx, fy ;
	double	x0, y0, x1, y1 ;
} ;

static void SetRegistArt ( CRegistArt& art, const char* pszTitle, double sx, double sy, const CRegistShape& shape )
{
	strncpy ( art.szTitle, pszTitle, sizeof ( art.szTitle ) - 1 ) ;
	art.szTitle[sizeof ( art.szTitle ) - 1] = 0 ;
	int px = RoundRegistPx ( sx + shape.fx ), py = RoundRegistPx ( sy + shape.fy ) ;
	art.x = RoundRegistPx ( sx + shape.x0 ) ;
	art.y = RoundRegistPx ( sy + shape.y0 ) ;
	if ( art.x < px )
		art.x = px ;
	if ( art.y < py )
		art.y = py ;
	::SetRect ( &art.rcSrc, art.x - px, art.y - py, RoundRegistPx ( sx + shape.x1 ) - px, RoundRegistPx ( sy + shape.y1 ) - py ) ;
}

BOOL GetRegistPanelArt ( int nArt, CRegistArt& art )
{
	static const struct { const char* pszTitle ; double sx, sy ; CRegistShape shape ; } s_setArt[RRS_ART_AMOUNT] =
	{
		{ "RoleRegist30", 70 + 2.1, 160 + 0.55, { -3.15, -4, -0.65, 0, 260.9, 402.35 } },
		{ "RoleRegist28", 70 + 270.85, 160 + 0.4, { -3, -5, 0, 0, 222, 403 } },
		{ "RoleRegist79", 0, 0, { 357, 197, 357, 197, 647, 496 } },
		{ "RoleRegist14", 280 + 6.05, 180.5 - 8.55, { -11.5, 6.95, -8.25, 8, 264.5, 371.9 } },
		{ "RoleRegist50", 512, 384, { -140, -154.2, -140, -154.2, 150, 144.8 } },
		{ "RoleRegist2", 0, 0, { 352.5, 195, 352.5, 195, 642.5, 494 } },
	} ;
	if ( nArt < 0 || nArt >= RRS_ART_AMOUNT )
		return false ;
	SetRegistArt ( art, s_setArt[nArt].pszTitle, s_setArt[nArt].sx, s_setArt[nArt].sy, s_setArt[nArt].shape ) ;
	return true ;
}

static const CRegistShape s_shape25 = { 5, 11.35, 5, 11.35, 125, 46.35 } ;
static const CRegistShape s_shape33 = { 0, 0, 1, 0.75, 120, 34 } ;
static const CRegistShape s_shapeArrow = { 0, 0, 0, 0, 25, 26 } ;
static const CRegistShape s_shape5 = { 0, 4, 0, 4, 89, 40 } ;
static const CRegistShape s_shape8 = { 2, 4, 2, 4, 91, 40 } ;

static const struct
{
	double				bx, by ;
	double				rx[3], ry[3] ;
	const CRegistShape*	pShape ;
	const char*			pszTitle[3] ;
} s_setRegistButton[RRS_BTN_AMOUNT] =
{
	{ 70 + 621.65, 160 + 496.1, { -0.7, -0.7, -0.45 }, { -0.25, -0.25, 0.5 }, &s_shape25,
		{ "RoleRegist24", "RoleRegist24_32over", "RoleRegist24" } },
	{ 70 + 755.1, 160 + 498.7, { 3.85, 3.85, 4.35 }, { 8.9, 8.9, 9.4 }, &s_shape33,
		{ "RoleRegist26", "RoleRegist26_34over", "RoleRegist26" } },
	{ 70 + 325.5, 160 + 218.2, { 0, -2, 0 }, { 0, 0, 0 }, &s_shapeArrow, { "RoleRegist46", "RoleRegist46", "RoleRegist46" } },
	{ 70 + 408.7, 160 + 218.15, { 0, 2, 0 }, { 0, 0, 0 }, &s_shapeArrow, { "RoleRegist43", "RoleRegist43", "RoleRegist43" } },
	{ 407.7, 383.5, { 0, 0, 0 }, { 0, 0, 0 }, &s_shape5, { "RoleRegist4", "RoleRegist4_6over", "RoleRegist4_6down" } },
	{ 498.2, 383.5, { 0, 0, 0 }, { 0, 0, 0 }, &s_shape8, { "RoleRegist7", "RoleRegist7_9over", "RoleRegist7_9down" } },
	{ 512 - 57, 384 + 44.95, { 0, 0, 0 }, { -11.35, -11.35, -11.35 }, &s_shape25,
		{ "RoleRegist24", "RoleRegist24_52over", "RoleRegist24_52down" } },
	{ 408.85, 391.35, { 0, 0, 0 }, { 0, 0, 0 }, &s_shape5, { "RoleRegist4", "RoleRegist4_6over", "RoleRegist4_6down" } },
	{ 499.35, 391.35, { 0, 0, 0 }, { 0, 0, 0 }, &s_shape8, { "RoleRegist7", "RoleRegist7_9over", "RoleRegist7_9down" } },
} ;

BOOL GetRegistButtonArt ( int nButton, int nState, CRegistArt& art )
{
	if ( nButton < 0 || nButton >= RRS_BTN_AMOUNT || nState < RRS_STATE_UP || nState > RRS_STATE_DOWN )
		return false ;
	SetRegistArt ( art, s_setRegistButton[nButton].pszTitle[nState], s_setRegistButton[nButton].bx + s_setRegistButton[nButton].rx[nState],
					s_setRegistButton[nButton].by + s_setRegistButton[nButton].ry[nState], *s_setRegistButton[nButton].pShape ) ;
	return true ;
}

BOOL GetRegistButtonRect ( int nButton, RECT& rect )
{
	::SetRectEmpty ( &rect ) ;
	if ( nButton < 0 || nButton >= RRS_BTN_AMOUNT )
		return false ;
	const CRegistShape& shape = *s_setRegistButton[nButton].pShape ;
	double x = s_setRegistButton[nButton].bx + s_setRegistButton[nButton].rx[RRS_STATE_DOWN] ;
	double y = s_setRegistButton[nButton].by + s_setRegistButton[nButton].ry[RRS_STATE_DOWN] ;
	::SetRect ( &rect, RoundRegistPx ( x + shape.x0 ), RoundRegistPx ( y + shape.y0 ), RoundRegistPx ( x + shape.x1 ), RoundRegistPx ( y + shape.y1 ) ) ;
	return true ;
}

int GetRegistStill ( int nRoleType )
{
	static const int s_nStill[6] = { 76, 64, 72, 56, 68, 60 } ;
	if ( nRoleType < 1 || nRoleType > 6 )
		return 0 ;
	return s_nStill[nRoleType - 1] ;
}

BOOL GetRegistTextRect ( int nText, RECT& rect, BOOL& bCentred )
{
	static const struct { double x, y, w, h ; BOOL bCentred ; } s_setText[RRS_TEXT_AMOUNT] =
	{
		{ 70 + 41.5, 160 + 65.9, 181.05, 283.75, false },
		{ 70 + 333.5, 160 + 254.2, 102, 18.4, true },
		{ 70 + 333.5, 160 + 284.25, 102, 18.4, true },
		{ 70 + 345.5, 160 + 222.3, 72, 18.95, true },
		{ 70 + 338.25, 160 + 322.85, 115.25, 18.4, false },
		{ 410.35, 326.05, 180.8, 58.05, true },
		{ 410.5, 335.9, 180.15, 52.7, true },
		{ 512 - 83.45, 384 - 20.65, 180.95, 51.2, true },
		{ 280 + 45.9, 180.5 + 65.55, 186.25, 39.25, false },
		{ 280 + 72.1, 180.5 + 222.55, 130.75, 18.4, true },
		{ 280 + 79.9, 180.5 + 247.8, 44.95, 18.4, false },
		{ 280 + 113.1, 180.5 + 247.8, 83.25, 18.4, true },
		{ 280 + 79.9, 180.5 + 273.05, 43.2, 18.4, false },
		{ 280 + 113.1, 180.5 + 273.05, 83.25, 18.4, true },
	} ;
	::SetRectEmpty ( &rect ) ;
	bCentred = false ;
	if ( nText < 0 || nText >= RRS_TEXT_AMOUNT )
		return false ;
	double x = s_setText[nText].x, y = s_setText[nText].y ;
	::SetRect ( &rect, RoundRegistPx ( x ), RoundRegistPx ( y ), RoundRegistPx ( x + s_setText[nText].w - 4 ),
				RoundRegistPx ( y + s_setText[nText].h - 4 ) ) ;
	bCentred = s_setText[nText].bCentred ;
	return true ;
}

void GetRegistFaceRect ( BOOL bAffirm, RECT& rcFace, RECT& rcShown )
{
	double fx = 70 + 312.5, fy = 160 + 64.5, fs = 137 ;
	double hx = 70 + 270.85, hy = 160 + 0.4 ;
	double h0 = 43, h1 = 65.15, h2 = 177.25, h3 = 200.85 ;
	if ( bAffirm )
	{
		fx = 280 + 82 ; fy = 180.5 + 105.5 ; fs = 106 ;
		hx = 280 + 6.05 ; hy = 180.5 - 8.55 ;
		h0 = 75.8 ; h1 = 113.95 ; h2 = 180.75 ; h3 = 218.15 ;
	}
	::SetRect ( &rcFace, RoundRegistPx ( fx ), RoundRegistPx ( fy ), RoundRegistPx ( fx + fs ), RoundRegistPx ( fy + fs ) ) ;
	RECT rcHole ;
	::SetRect ( &rcHole, RoundRegistPx ( hx + h0 ), RoundRegistPx ( hy + h1 ), RoundRegistPx ( hx + h2 ), RoundRegistPx ( hy + h3 ) ) ;
	if ( !::IntersectRect ( &rcShown, &rcFace, &rcHole ) )
		::SetRectEmpty ( &rcShown ) ;
}
