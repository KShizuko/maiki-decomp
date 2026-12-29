#include "stdafx.h"
#include "LoginData.h"
#include <math.h>
#include <float.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static double LoginNaN ()
{
	static const unsigned __int64 s_nNaN = 0x7FF8000000000000ui64 ;
	return *( const double* ) &s_nNaN ;
}

BOOL ParseLoginNumber ( const char* pszText, double& dValue )
{
	dValue = LoginNaN () ;
	if ( pszText == NULL )
		return false ;
	while ( *pszText == ' ' || *pszText == '\t' || *pszText == '\r' || *pszText == '\n' )
		pszText ++ ;
	int nLen = ( int ) strlen ( pszText ) ;
	while ( nLen > 0 && ( pszText[nLen - 1] == ' ' || pszText[nLen - 1] == '\t' || pszText[nLen - 1] == '\r' || pszText[nLen - 1] == '\n' ) )
		nLen -- ;
	if ( nLen == 0 )
		return false ;
	std::string str ( pszText, nLen ) ;
	if ( nLen > 2 && str[0] == '0' && ( str[1] == 'x' || str[1] == 'X' ) )
	{
		double dHex = 0 ;
		for ( int i = 2; i < nLen; i++ )
		{
			char c = str[i] ;
			int nDigit = -1 ;
			if ( c >= '0' && c <= '9' )
				nDigit = c - '0' ;
			else if ( c >= 'a' && c <= 'f' )
				nDigit = c - 'a' + 10 ;
			else if ( c >= 'A' && c <= 'F' )
				nDigit = c - 'A' + 10 ;
			if ( nDigit < 0 )
				return false ;
			dHex = dHex * 16 + nDigit ;
		}
		dValue = dHex ;
		return true ;
	}
	for ( int i = 0; i < nLen; i++ )
	{
		char c = str[i] ;
		if ( !( ( c >= '0' && c <= '9' ) || c == '.' || c == '-' || c == '+' || c == 'e' || c == 'E' ) )
			return false ;
	}
	char* pszEnd = NULL ;
	double d = strtod ( str.c_str (), &pszEnd ) ;
	if ( pszEnd == NULL || *pszEnd != 0 || pszEnd == str.c_str () )
		return false ;
	dValue = d ;
	return true ;
}

BOOL ParseLoginColor ( const char* pszText, DWORD& dwColor )
{
	double d = 0 ;
	if ( !::ParseLoginNumber ( pszText, d ) )
		return false ;
	if ( _finite ( d ) == 0 )
		return false ;
	__int64 n = ( __int64 ) d ;
	dwColor = ( DWORD ) ( n & 0xFFFFFF ) ;
	return true ;
}

static void GetLoginChars ( const std::string& str, std::vector<int>& setOffset )
{
	setOffset.clear () ;
	int nLen = ( int ) str.size () ;
	int i = 0 ;
	while ( i < nLen )
	{
		setOffset.push_back ( i ) ;
		unsigned char c = ( unsigned char ) str[i] ;
		if ( c >= 0x81 && c <= 0xFE && i + 1 < nLen )
			i += 2 ;
		else
			i += 1 ;
	}
	setOffset.push_back ( nLen ) ;
}

int GetLoginTextLength ( const std::string& str )
{
	std::vector<int> setOffset ;
	::GetLoginChars ( str, setOffset ) ;
	return ( int ) setOffset.size () - 1 ;
}

std::string SubLoginText ( const std::string& str, int nStart, int nEnd )
{
	std::vector<int> setOffset ;
	::GetLoginChars ( str, setOffset ) ;
	int nLen = ( int ) setOffset.size () - 1 ;
	if ( nStart < 0 )
		nStart = 0 ;
	if ( nEnd < 0 )
		nEnd = 0 ;
	if ( nStart > nLen )
		nStart = nLen ;
	if ( nEnd > nLen )
		nEnd = nLen ;
	if ( nStart > nEnd )
	{
		int n = nStart ;
		nStart = nEnd ;
		nEnd = n ;
	}
	return str.substr ( setOffset[nStart], setOffset[nEnd] - setOffset[nStart] ) ;
}

int FindLoginText ( const std::string& str, const char* pszFind, BOOL bLast )
{
	if ( pszFind == NULL )
		return -1 ;
	std::vector<int> setOffset ;
	::GetLoginChars ( str, setOffset ) ;
	int nFind = ( int ) strlen ( pszFind ) ;
	int nFound = -1 ;
	for ( int i = 0; i + 1 < ( int ) setOffset.size (); i++ )
	{
		if ( setOffset[i] + nFind <= ( int ) str.size () && str.compare ( setOffset[i], nFind, pszFind ) == 0 )
		{
			nFound = i ;
			if ( !bLast )
				break ;
		}
	}
	return nFound ;
}

static std::string ClearLoginSpace ( const std::string& str )
{
	std::string strOut ;
	for ( size_t i = 0; i < str.size (); i++ )
	{
		if ( str[i] != ' ' )
			strOut += str[i] ;
	}
	return strOut ;
}

static BOOL ClearLoginLastSpace ( const std::string& str, std::string& strOut )
{
	std::vector<int> setOffset ;
	::GetLoginChars ( str, setOffset ) ;
	for ( int i = ( int ) setOffset.size () - 2; i >= 0; i-- )
	{
		if ( ( unsigned char ) str[setOffset[i]] > 32 )
		{
			strOut = str.substr ( 0, setOffset[i + 1] ) ;
			return true ;
		}
	}
	return false ;
}

static const char* s_pszLoginGlobal = "__global__" ;

CLoginIni::CLoginIni ()
{
	m_bReady = false ;
}

BOOL CLoginIni::Load ( const char* pszFile )
{
	m_setSection.clear () ;
	m_bReady = false ;
	if ( pszFile == NULL )
		return false ;
	FILE* fp = fopen ( pszFile, "rb" ) ;
	if ( fp == NULL )
		return false ;
	std::string strText ;
	char szBuf[4096] ;
	size_t nRead = 0 ;
	while ( ( nRead = fread ( szBuf, 1, sizeof ( szBuf ), fp ) ) > 0 )
		strText.append ( szBuf, nRead ) ;
	fclose ( fp ) ;
	size_t nZero = strText.find ( '\0' ) ;
	if ( nZero != std::string::npos )
		strText.resize ( nZero ) ;
	CLoginIni::Parse ( strText.c_str () ) ;
	return true ;
}

const CLoginIni::LOGININISECTION* CLoginIni::FindSection ( const std::vector<LOGININISECTION>& setSection, const std::string& strName )
{
	for ( size_t i = 0; i < setSection.size (); i++ )
	{
		if ( setSection[i].strName == strName )
			return &setSection[i] ;
	}
	return NULL ;
}

void CLoginIni::Parse ( const char* pszText )
{
	m_setSection.clear () ;
	m_bReady = true ;
	LOGININISECTION infoGlobal ;
	infoGlobal.strName = s_pszLoginGlobal ;
	m_setSection.push_back ( infoGlobal ) ;
	if ( pszText == NULL )
		return ;
	std::string strText = pszText ;
	strText += "\n" ;
	BOOL bModel = ::FindLoginText ( strText, "[", false ) >= 0 ;

	std::vector<std::string> setLine ;
	size_t nStart = 0 ;
	while ( nStart <= strText.size () )
	{
		size_t nEnd = strText.find ( '\n', nStart ) ;
		if ( nEnd == std::string::npos )
			nEnd = strText.size () ;
		std::string strLine = strText.substr ( nStart, nEnd - nStart ) ;
		if ( ::GetLoginTextLength ( strLine ) > 1 )
		{
			static const char* s_pszComment[] = { "//", ";" } ;
			for ( int i = 0; i < 2; i++ )
			{
				int nFind = ::FindLoginText ( strLine, s_pszComment[i], false ) ;
				if ( nFind >= 0 )
				{
					strLine = ::SubLoginText ( strLine, 0, nFind ) ;
					break ;
				}
			}
			if ( ::GetLoginTextLength ( strLine ) > 0 )
				setLine.push_back ( strLine ) ;
		}
		nStart = nEnd + 1 ;
	}

	size_t nSection = 0 ;
	for ( size_t i = 0; i < setLine.size (); i++ )
	{
		const std::string& strLine = setLine[i] ;
		int nOpen = ::FindLoginText ( strLine, "[", false ) ;
		if ( bModel && nOpen >= 0 )
		{
			std::string strName = ::ClearLoginSpace ( ::SubLoginText ( strLine, nOpen + 1, ::FindLoginText ( strLine, "]", true ) ) ) ;
			nSection = m_setSection.size () ;
			for ( size_t j = 0; j < m_setSection.size (); j++ )
			{
				if ( m_setSection[j].strName == strName )
				{
					nSection = j ;
					break ;
				}
			}
			if ( nSection == m_setSection.size () )
			{
				LOGININISECTION info ;
				info.strName = strName ;
				m_setSection.push_back ( info ) ;
			}
			else
			{
				m_setSection[nSection].setKey.clear () ;
				m_setSection[nSection].setValue.clear () ;
			}
			continue ;
		}
		int nEqual = ::FindLoginText ( strLine, "=", false ) ;
		std::string strKey = ::ClearLoginSpace ( ::SubLoginText ( strLine, 0, nEqual ) ) ;
		std::string strValue ;
		BOOL bValue = ::ClearLoginLastSpace ( ::SubLoginText ( strLine, nEqual + 1, ::GetLoginTextLength ( strLine ) ), strValue ) ;
		LOGININISECTION& info = m_setSection[bModel ? nSection : 0] ;
		size_t j = 0 ;
		for ( ; j < info.setKey.size (); j++ )
		{
			if ( info.setKey[j] == strKey )
				break ;
		}
		if ( j < info.setKey.size () )
		{
			if ( bValue )
				info.setValue[j] = strValue ;
			else
			{
				info.setKey.erase ( info.setKey.begin () + j ) ;
				info.setValue.erase ( info.setValue.begin () + j ) ;
			}
		}
		else if ( bValue )
		{
			info.setKey.push_back ( strKey ) ;
			info.setValue.push_back ( strValue ) ;
		}
	}
}

const char* CLoginIni::GetData ( const char* pszTitle, const char* pszName ) const
{
	if ( !m_bReady || pszTitle == NULL || pszName == NULL )
		return NULL ;
	const LOGININISECTION* pSection = CLoginIni::FindSection ( m_setSection, pszTitle ) ;
	if ( pSection == NULL )
		return NULL ;
	for ( size_t i = 0; i < pSection->setKey.size (); i++ )
	{
		if ( pSection->setKey[i] == pszName )
			return pSection->setValue[i].c_str () ;
	}
	return NULL ;
}

const char* CLoginIni::GetValue ( const char* pszName ) const
{
	if ( !m_bReady || pszName == NULL )
		return NULL ;
	if ( strcmp ( pszName, s_pszLoginGlobal ) != 0 && CLoginIni::FindSection ( m_setSection, pszName ) != NULL )
		return NULL ;
	return CLoginIni::GetData ( s_pszLoginGlobal, pszName ) ;
}

static std::string LoginIniString ( const CLoginIni& ini, const char* pszTitle, const char* pszName )
{
	const char* psz = ini.GetData ( pszTitle, pszName ) ;
	return ( psz != NULL ) ? psz : "error" ;
}

CServerStateIni::CServerStateIni ()
{
	m_bLoaded = false ;
}

BOOL CServerStateIni::GetSoundKey ( int nSound, const char*& pszSection, const char*& pszKey, const char*& pszFolder )
{
	static const char* s_pszKey[SOUND_AMOUNT][2] =
	{
		{ "Sound", "backGround" },
		{ "ServerMusic", "serverPop" }, { "ServerMusic", "error" }, { "ServerMusic", "serverRollOver" },
		{ "ServerMusic", "serverPress" }, { "ServerMusic", "serverRelease" }, { "ServerMusic", "returnRollOver" },
		{ "ServerMusic", "returnPress" }, { "ServerMusic", "returnRelease" }, { "ServerMusic", "exitRollOver" },
		{ "ServerMusic", "exitPress" }, { "ServerMusic", "exitRelease" }, { "ServerMusic", "pageRollOver" },
		{ "ServerMusic", "pagePress" }, { "ServerMusic", "pageRelease" },
		{ "areaMusic", "areaRollOver" }, { "areaMusic", "areaPress" }, { "areaMusic", "areaRelease" },
		{ "areaMusic", "returnRollOver" }, { "areaMusic", "returnPress" }, { "areaMusic", "returnRelease" },
		{ "areaMusic", "exitRollOver" }, { "areaMusic", "exitPress" }, { "areaMusic", "exitRelease" },
		{ "enterMusic", "deleteRollOver" }, { "enterMusic", "deletePress" }, { "enterMusic", "deleteRelease" },
		{ "enterMusic", "popMenuRollOver" }, { "enterMusic", "popMenuPress" }, { "enterMusic", "popMenuRelease" },
		{ "enterMusic", "saveRollOver" }, { "enterMusic", "savePress" }, { "enterMusic", "saveRelease" },
		{ "enterMusic", "enterRollOver" }, { "enterMusic", "enterPress" }, { "enterMusic", "enterRelease" },
		{ "enterMusic", "cancelRollOver" }, { "enterMusic", "cancelPress" }, { "enterMusic", "cancelRelease" },
		{ "enterMusic", "returnRollOver" }, { "enterMusic", "returnPress" }, { "enterMusic", "returnRelease" },
		{ "enterMusic", "exitRollOver" }, { "enterMusic", "exitPress" }, { "enterMusic", "exitRelease" },
		{ "enterMusic", "error" },
		{ "messageBoxMusic", "okRollOver" }, { "messageBoxMusic", "okPress" }, { "messageBoxMusic", "okRelease" },
		{ "messageBoxMusic", "cancelRollOver" }, { "messageBoxMusic", "cancelPress" }, { "messageBoxMusic", "cancelRelease" },
	} ;
	if ( nSound < 0 || nSound >= SOUND_AMOUNT )
		return false ;
	pszSection = s_pszKey[nSound][0] ;
	pszKey = s_pszKey[nSound][1] ;
	pszFolder = "sound" ;
	return true ;
}

BOOL CServerStateIni::GetSoundFile ( int nSound, char* pszFile, int nSize ) const
{
	const char* pszSection = NULL ;
	const char* pszKey = NULL ;
	const char* pszFolder = NULL ;
	if ( pszFile == NULL || nSize <= 0 || !m_bLoaded || !CServerStateIni::GetSoundKey ( nSound, pszSection, pszKey, pszFolder ) )
		return false ;
	pszFile[0] = 0 ;
	if ( m_strSound[nSound] == "error" || m_strSound[nSound].empty () )
		return false ;
	_snprintf ( pszFile, nSize - 1, "%s/%s", pszFolder, m_strSound[nSound].c_str () ) ;
	pszFile[nSize - 1] = 0 ;
	return true ;
}

void CServerStateIni::Load ( const CLoginIni& ini )
{
	m_bLoaded = ini.IsReady () ;
	m_setState.clear () ;
	if ( !m_bLoaded )
		return ;
	double dAmount = 0 ;
	if ( ::ParseLoginNumber ( ini.GetValue ( "howState" ), dAmount ) )
	{
		char szSection[32] = "" ;
		for ( int i = 1; i <= dAmount && i <= 1000; i++ )
		{
			sprintf ( szSection, "state%d", i ) ;
			LOGINSTATE info ;
			info.strColor = ::LoginIniString ( ini, szSection, "stateColor" ) ;
			info.strPer = ::LoginIniString ( ini, szSection, "statePer" ) ;
			info.strText = ::LoginIniString ( ini, szSection, "stateText" ) ;
			m_setState.push_back ( info ) ;
		}
	}
	m_strFontColor = ::LoginIniString ( ini, "FONT", "fontColor" ) ;
	m_strFontFont = ::LoginIniString ( ini, "FONT", "fontFont" ) ;
	m_strFontSize = ::LoginIniString ( ini, "FONT", "fontSize" ) ;
	m_strServerColor[0] = ::LoginIniString ( ini, "ServerFont", "Color" ) ;
	m_strServerColor[1] = ::LoginIniString ( ini, "ServerFont", "ColorIn" ) ;
	m_strServerColor[2] = ::LoginIniString ( ini, "ServerFont", "ColorDown" ) ;
	m_strServerColor[3] = ::LoginIniString ( ini, "ServerFont", "Enabled" ) ;
	m_strServerFont = ::LoginIniString ( ini, "ServerFont", "Font" ) ;
	m_strServerSize = ::LoginIniString ( ini, "ServerFont", "Size" ) ;
	m_strUpButton = ::LoginIniString ( ini, "pageFont", "upButton" ) ;
	m_strMiButton = ::LoginIniString ( ini, "pageFont", "miButton" ) ;
	m_strDoButton = ::LoginIniString ( ini, "pageFont", "doButton" ) ;
	m_strDelRecordTip = ::LoginIniString ( ini, "pageFont", "delRecordNickButtonTip" ) ;
	m_strRecordMenuTip = ::LoginIniString ( ini, "pageFont", "recordNickMenuButtonTip" ) ;
	m_strVersionX = ::LoginIniString ( ini, "versionText", "xPos" ) ;
	m_strVersionY = ::LoginIniString ( ini, "versionText", "yPos" ) ;
	m_strVersionFont = ::LoginIniString ( ini, "versionText", "font" ) ;
	m_strVersionSize = ::LoginIniString ( ini, "versionText", "size" ) ;
	m_strVersionColor = ::LoginIniString ( ini, "versionText", "color" ) ;
	for ( int i = 0; i < SOUND_AMOUNT; i++ )
	{
		const char* pszSection = NULL ;
		const char* pszKey = NULL ;
		const char* pszFolder = NULL ;
		CServerStateIni::GetSoundKey ( i, pszSection, pszKey, pszFolder ) ;
		m_strSound[i] = ::LoginIniString ( ini, pszSection, pszKey ) ;
	}
}

static void SplitLoginText ( const std::string& str, const char* pszSeparator, std::vector<std::string>& setPart ) ;

CLoginServerList::CLoginServerList ()
{
	m_dMaxRegion = 0 ;
}

void CLoginServerList::SplitNames ( const char* pszText, double& dAmount, std::vector<LOGINNAME>& setName )
{
	setName.clear () ;
	std::vector<std::string> setPart ;
	::SplitLoginText ( pszText != NULL ? pszText : "", "#", setPart ) ;
	dAmount = LoginNaN () ;
	::ParseLoginNumber ( setPart[0].c_str (), dAmount ) ;
	std::vector<std::string> setText ;
	if ( setPart.size () >= 2 )
		::SplitLoginText ( setPart[1], "|", setText ) ;
	for ( int i = 0; i < dAmount && i < 1000; i++ )
	{
		LOGINNAME info ;
		info.bDefined = ( i < ( int ) setText.size () ) ;
		info.strName = info.bDefined ? setText[i] : std::string () ;
		setName.push_back ( info ) ;
	}
}

void CLoginServerList::SetArea ( const char* pszText )
{
	std::vector<LOGINNAME> setName ;
	CLoginServerList::SplitNames ( pszText, m_dMaxRegion, setName ) ;
	m_setGroup.insert ( m_setGroup.end (), setName.begin (), setName.end () ) ;
	m_setServer.clear () ;
	m_setServer.push_back ( std::vector<LOGINNAME> () ) ;
}

void CLoginServerList::AddServers ( const char* pszText )
{
	double dAmount = 0 ;
	std::vector<LOGINNAME> setName ;
	CLoginServerList::SplitNames ( pszText, dAmount, setName ) ;
	m_setServer.push_back ( setName ) ;
}

BOOL CLoginServerList::IsListComplete () const
{
	return !( ( double ) m_setServer.size () < m_dMaxRegion ) && m_dMaxRegion > 0 ;
}

const char* CLoginServerList::GetGroupName ( int nGroup ) const
{
	if ( nGroup < 1 || nGroup > ( int ) m_setGroup.size () || !m_setGroup[nGroup - 1].bDefined )
		return NULL ;
	return m_setGroup[nGroup - 1].strName.c_str () ;
}

const char* CLoginServerList::GetServerName ( int nGroup, int nServer ) const
{
	if ( nGroup < 0 || nGroup >= ( int ) m_setServer.size () )
		return NULL ;
	const std::vector<LOGINNAME>& setServer = m_setServer[nGroup] ;
	if ( nServer < 1 || nServer > ( int ) setServer.size () || !setServer[nServer - 1].bDefined )
		return NULL ;
	return setServer[nServer - 1].strName.c_str () ;
}

BOOL IsLoginNameOpen ( const char* pszName )
{
	return pszName != NULL && strcmp ( pszName, "error" ) != 0 ;
}

static void SplitLoginText ( const std::string& str, const char* pszSeparator, std::vector<std::string>& setPart )
{
	setPart.clear () ;
	std::string strRest = str ;
	while ( true )
	{
		int nFind = ::FindLoginText ( strRest, pszSeparator, false ) ;
		if ( nFind < 0 )
		{
			setPart.push_back ( strRest ) ;
			return ;
		}
		setPart.push_back ( ::SubLoginText ( strRest, 0, nFind ) ) ;
		strRest = ::SubLoginText ( strRest, nFind + ( int ) strlen ( pszSeparator ), ::GetLoginTextLength ( strRest ) ) ;
	}
}

static double LoginRound ( double d )
{
	if ( _isnan ( d ) || _finite ( d ) == 0 )
		return d ;
	return floor ( d + 0.5 ) ;
}

int ParseLoginStatus ( const char* pszLine, std::vector<CLoginServerStatus>& setStatus )
{
	setStatus.clear () ;
	if ( pszLine == NULL )
		return 0 ;
	std::vector<std::string> setPart ;
	::SplitLoginText ( pszLine, "#", setPart ) ;
	double dGroup = 0 ;
	::ParseLoginNumber ( setPart[0].c_str (), dGroup ) ;
	if ( setPart.size () >= 2 )
	{
		std::vector<std::string> setServer ;
		::SplitLoginText ( setPart[1], "|", setServer ) ;
		for ( size_t i = 0; i < setServer.size (); i++ )
		{
			std::vector<std::string> setWord ;
			::SplitLoginText ( setServer[i], "_", setWord ) ;
			double dID = 0 ;
			if ( !::ParseLoginNumber ( setWord[0].c_str (), dID ) )
				continue ;
			double dIndex = dID - 1 ;
			if ( dIndex < 0 || dIndex > 1000 || dIndex != floor ( dIndex ) )
				continue ;
			double dOnline = LoginNaN (), dMax = LoginNaN (), dOpen = LoginNaN () ;
			if ( setWord.size () > 1 )
				::ParseLoginNumber ( setWord[1].c_str (), dOnline ) ;
			if ( setWord.size () > 2 )
				::ParseLoginNumber ( setWord[2].c_str (), dMax ) ;
			if ( setWord.size () > 3 )
				::ParseLoginNumber ( setWord[3].c_str (), dOpen ) ;
			CLoginServerStatus info ;
			info.bSet = true ;
			info.dPercent = ::LoginRound ( dOnline / dMax * 100 ) ;
			if ( info.dPercent < 50 )
				info.dPercent += 20 ;
			else if ( info.dPercent < 60 )
				info.dPercent += 15 ;
			else if ( info.dPercent < 70 )
				info.dPercent += 10 ;
			else if ( info.dPercent < 80 )
				info.dPercent += 5 ;
			info.dOpen = dOpen ;
			int nIndex = ( int ) dIndex ;
			if ( nIndex >= ( int ) setStatus.size () )
			{
				CLoginServerStatus infoNone ;
				infoNone.bSet = false ;
				infoNone.dPercent = LoginNaN () ;
				infoNone.dOpen = LoginNaN () ;
				setStatus.resize ( nIndex + 1, infoNone ) ;
			}
			setStatus[nIndex] = info ;
		}
	}
	if ( _isnan ( dGroup ) || dGroup < 1 || dGroup > 1000 || dGroup != floor ( dGroup ) )
		return 0 ;
	return ( int ) dGroup ;
}

std::string FormatLoginNumber ( double dValue )
{
	if ( _isnan ( dValue ) )
		return "NaN" ;
	if ( _finite ( dValue ) == 0 )
		return ( dValue > 0 ) ? "Infinity" : "-Infinity" ;
	char szText[64] = "" ;
	if ( dValue == floor ( dValue ) && fabs ( dValue ) < 1e15 )
		sprintf ( szText, "%.0f", dValue == 0 ? 0.0 : dValue ) ;
	else
		sprintf ( szText, "%.15g", dValue ) ;
	return szText ;
}

static void LoginChangeColor ( CLoginServerState& state, const std::string* pstrColor )
{
	DWORD dwColor = 0 ;
	state.bFill = ( pstrColor != NULL && ::ParseLoginColor ( pstrColor->c_str (), dwColor ) ) ;
	state.dwColor = state.bFill ? dwColor : 0 ;
}

void GetLoginServerState ( const CServerStateIni& ini, BOOL bServer, const CLoginServerStatus* pStatus, CLoginServerState& state )
{
	state.bEnabled = true ;
	state.strTip = "服务器状态不详" ;
	state.bFill = false ;
	state.dwColor = 0 ;
	state.dWidth = 100 ;
	if ( !bServer )
	{
		state.bEnabled = false ;
		return ;
	}
	double dPercent = ( pStatus != NULL && pStatus->bSet ) ? pStatus->dPercent : LoginNaN () ;
	double dOpen = ( pStatus != NULL && pStatus->bSet ) ? pStatus->dOpen : LoginNaN () ;
	int nState = ( int ) ini.m_setState.size () ;
	if ( dPercent == 0 || dOpen == 0 )
	{
		state.strTip = ( nState > 0 ) ? ini.m_setState[0].strText : "undefined" ;
		::LoginChangeColor ( state, ( nState > 0 ) ? &ini.m_setState[0].strColor : NULL ) ;
		return ;
	}
	if ( !( dOpen == 1 ) )
	{
		state.bEnabled = false ;
		return ;
	}
	for ( int r4 = nState; r4 > 0; r4-- )
	{
		double dPer = LoginNaN () ;
		if ( r4 < nState )
			::ParseLoginNumber ( ini.m_setState[r4].strPer.c_str (), dPer ) ;
		if ( dPercent > dPer )
			continue ;
		if ( _isnan ( dPercent ) )
		{
			state.bEnabled = false ;
			continue ;
		}
		state.strTip = ( ( r4 < nState ) ? ini.m_setState[r4].strText : std::string ( "undefined" ) ) + " " + ::FormatLoginNumber ( dPercent ) + "%" ;
		::LoginChangeColor ( state, ( r4 < nState ) ? &ini.m_setState[r4].strColor : NULL ) ;
		state.dWidth = dPercent ;
	}
}

int SplitLoginAccounts ( const char* pszRecord, std::vector<std::string>& setAccount )
{
	::SplitLoginText ( pszRecord != NULL ? pszRecord : "", "|", setAccount ) ;
	return ( int ) setAccount.size () ;
}

int GetLoginMenuLines ( int nAmount )
{
	if ( nAmount > 10 )
		return 0 ;
	return nAmount < 0 ? 0 : nAmount ;
}

void FormatLoginVersion ( const char* pszText, char* pszVersion, int nSize, UINT uCodePage )
{
	if ( pszVersion == NULL || nSize <= 0 )
		return ;
	std::string strVersion ;
	if ( pszText == NULL )
		strVersion = "Version Error" ;
	else
	{
		std::string strName ;
		const char* p = pszText ;
		while ( *p != 0 && *p != '=' && *p != '&' )
		{
			unsigned char c = ( unsigned char ) ( *p == '+' ? ' ' : *p ) ;
			if ( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) )
				strName += ( char ) c ;
			else
				break ;
			p++ ;
		}
		if ( pszText[0] == 0 )
			strName = "onLoad" ;
		char szPrefix[32] = "" ;
		if ( ::WideCharToMultiByte ( uCodePage, 0, L"Version\xFF1A", -1, szPrefix, sizeof ( szPrefix ), NULL, NULL ) == 0 )
			strcpy ( szPrefix, "Version:" ) ;
		strVersion = std::string ( szPrefix ) + strName ;
	}
	strncpy ( pszVersion, strVersion.c_str (), nSize - 1 ) ;
	pszVersion[nSize - 1] = 0 ;
}

int GetLoginPageAmount ( int nGroups )
{
	if ( !( nGroups > 16 ) )
		return 0 ;
	int nNum = nGroups / 16 ;
	if ( nGroups / 16.0 > nNum )
		nNum ++ ;
	return nNum ;
}

const char* GetLoginMsgLine ( int nMsg, int nLine )
{
	static const char* s_pszDelete[] = { "Are you sure you would", "like to delete the", "account from the list?", NULL } ;
	static const char* s_pszSave[] = { "Remember your account?", "If you're using a", "public computer to", "access the game, it is",
									   "not recommended.", NULL } ;
	static const char* s_pszExit[] = { "Exit Eudemons Online?", NULL } ;
	const char* const* ppszLine = NULL ;
	int nLines = 0 ;
	switch ( nMsg )
	{
	case LGN_MSG_DELETE:	ppszLine = s_pszDelete ;	nLines = 3 ;	break ;
	case LGN_MSG_SAVE:		ppszLine = s_pszSave ;		nLines = 5 ;	break ;
	case LGN_MSG_EXIT:		ppszLine = s_pszExit ;		nLines = 1 ;	break ;
	default:				return NULL ;
	}
	return ( nLine >= 0 && nLine < nLines ) ? ppszLine[nLine] : NULL ;
}

static const double s_dPanelX = 94.55 ;
static const double s_dPanelY = 80 ;

static void SetLoginRect ( RECT& rect, double x, double y, double w, double h )
{
	rect.left = ( LONG ) floor ( x + 0.5 ) ;
	rect.top = ( LONG ) floor ( y + 0.5 ) ;
	rect.right = ( LONG ) floor ( x + w + 0.5 ) ;
	rect.bottom = ( LONG ) floor ( y + h + 0.5 ) ;
}

static void GetLoginGroupOrigin ( int nSlot, double& x, double& y )
{
	x = s_dPanelX + 309 ;
	y = s_dPanelY + 3 + 0.5 + nSlot * 32.92 ;
}

static void GetLoginServerOrigin ( int nSlot, double& x, double& y )
{
	x = s_dPanelX + 243 - 1 ;
	y = s_dPanelY + 65 + nSlot * 33 ;
}

static const double s_dAccountX = 94.55 + 257.85 ;
static const double s_dAccountY = 80 + 270.3 ;
static const double s_dMenuX = s_dAccountX + 84 ;
static const double s_dMenuY = s_dAccountY - 7 ;
static const double s_dMenuWidth = 159.3 ;

static void GetLoginMsgOrigin ( int nMsg, double& x, double& y )
{
	if ( nMsg == LGN_MSG_ERROR )
	{
		x = 361 ;
		y = 281 ;
	}
	else
	{
		x = s_dPanelX + 262 ;
		y = s_dPanelY + 210 ;
	}
}

BOOL CLoginLayout::GetRect ( int nCtrl, RECT& rect )
{
	::SetRectEmpty ( &rect ) ;
	double x = 0, y = 0 ;
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
	{
		::GetLoginGroupOrigin ( nCtrl - LGN_CTRL_GROUP, x, y ) ;
		::SetLoginRect ( rect, x + 3, y + 2, 249.05 * 0.8031, 31 ) ;
		return true ;
	}
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
	{
		::GetLoginServerOrigin ( nCtrl - LGN_CTRL_SERVER, x, y ) ;
		::SetLoginRect ( rect, x + 1, y + 0.5, 340.6, 24 ) ;
		return true ;
	}
	if ( nCtrl >= LGN_CTRL_BAR && nCtrl < LGN_CTRL_BAR + LGN_SERVER_SLOTS )
		return CLoginLayout::GetBarRect ( nCtrl - LGN_CTRL_BAR, rect ) ;
	if ( nCtrl >= LGN_CTRL_MENU_ITEM && nCtrl < LGN_CTRL_MENU_ITEM + LGN_MENU_LINES )
	{
		::SetLoginRect ( rect, s_dMenuX - 12, s_dMenuY + 25 + ( nCtrl - LGN_CTRL_MENU_ITEM ) * 20, s_dMenuWidth, 20 ) ;
		return true ;
	}
	switch ( nCtrl )
	{
	case LGN_CTRL_PAGE_LEFT:	::SetLoginRect ( rect, s_dPanelX + 366 + 32 - 34 * 0.7059, s_dPanelY + 552, 34 * 0.7059, 28 ) ;	break ;
	case LGN_CTRL_PAGE_RIGHT:	::SetLoginRect ( rect, s_dPanelX + 366 + 66.3, s_dPanelY + 552, 34 * 0.7059, 28 ) ;	break ;
	case LGN_CTRL_GROUP_RETURN:	::SetLoginRect ( rect, s_dPanelX + 312, s_dPanelY + 550, 68, 34 ) ;	break ;
	case LGN_CTRL_GROUP_EXIT:	::SetLoginRect ( rect, s_dPanelX + 456, s_dPanelY + 550, 68, 34 ) ;	break ;
	case LGN_CTRL_SERVER_RETURN:	::SetLoginRect ( rect, s_dPanelX + 265, s_dPanelY + 572.1, 68, 34 ) ;	break ;
	case LGN_CTRL_SERVER_EXIT:	::SetLoginRect ( rect, s_dPanelX + 500, s_dPanelY + 572.1, 68, 34 ) ;	break ;
	case LGN_CTRL_ACCOUNT:		::SetLoginRect ( rect, s_dMenuX, s_dMenuY + 2, s_dMenuWidth - 20, 19.6 ) ;	break ;
	case LGN_CTRL_PASSWORD:		::SetLoginRect ( rect, s_dAccountX + 81 - 2, s_dAccountY + 33.3 - 2, 143.05, 20 ) ;	break ;
	case LGN_CTRL_MENU:			::SetLoginRect ( rect, s_dMenuX + s_dMenuWidth - 20, s_dMenuY - 2.2, 30, 28 ) ;	break ;
	case LGN_CTRL_DELETE:		::SetLoginRect ( rect, s_dAccountX + 259, s_dAccountY - 10, 27, 28 ) ;	break ;
	case LGN_CTRL_SAVE:			::SetLoginRect ( rect, s_dAccountX + 43, s_dAccountY + 60.5, 94, 30 ) ;	break ;
	case LGN_CTRL_ENTER:		::SetLoginRect ( rect, s_dAccountX + 168.1, s_dAccountY + 58.5, 68, 34 ) ;	break ;
	case LGN_CTRL_RETURN:		::SetLoginRect ( rect, s_dAccountX + 5.85, s_dAccountY + 102, 68, 34 ) ;	break ;
	case LGN_CTRL_EXIT:			::SetLoginRect ( rect, s_dAccountX + 213.85, s_dAccountY + 102, 68, 34 ) ;	break ;
	default:					return false ;
	}
	return true ;
}

BOOL CLoginLayout::GetArtRect ( int nCtrl, RECT& rect )
{
	double x = 0, y = 0 ;
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
	{
		::GetLoginGroupOrigin ( nCtrl - LGN_CTRL_GROUP, x, y ) ;
		::SetLoginRect ( rect, x, y + 0.5, 207, 36 ) ;
		return true ;
	}
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
	{
		::GetLoginServerOrigin ( nCtrl - LGN_CTRL_SERVER, x, y ) ;
		::SetLoginRect ( rect, x + 0.05, y - 4.5, 345, 36 ) ;
		return true ;
	}
	return CLoginLayout::GetRect ( nCtrl, rect ) ;
}

BOOL CLoginLayout::GetTextRect ( int nCtrl, RECT& rect )
{
	double x = 0, y = 0 ;
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
	{
		::GetLoginGroupOrigin ( nCtrl - LGN_CTRL_GROUP, x, y ) ;
		::SetLoginRect ( rect, x + 10.6 - 2 * 1.0009, y + 11 - 2, 190.85 * 1.0009, 18 ) ;
		return true ;
	}
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
	{
		::GetLoginServerOrigin ( nCtrl - LGN_CTRL_SERVER, x, y ) ;
		::SetLoginRect ( rect, x + 83.95 - 2, y + 3.25 - 2, 169, 18 ) ;
		return true ;
	}
	if ( nCtrl >= LGN_CTRL_MENU_ITEM && nCtrl < LGN_CTRL_MENU_ITEM + LGN_MENU_LINES )
	{
		CLoginLayout::GetRect ( nCtrl, rect ) ;
		rect.left += 10 ;
		rect.top += 2 ;
		return true ;
	}
	return CLoginLayout::GetRect ( nCtrl, rect ) ;
}

BOOL CLoginLayout::GetBarRect ( int nSlot, RECT& rect )
{
	::SetRectEmpty ( &rect ) ;
	if ( nSlot < 0 || nSlot >= LGN_SERVER_SLOTS )
		return false ;
	double x = 0, y = 0 ;
	::GetLoginServerOrigin ( nSlot, x, y ) ;
	::SetLoginRect ( rect, x + 5, y + 22, 330, 6.5 ) ;
	return true ;
}

void CLoginLayout::GetPanelRect ( int nPanel, RECT& rect )
{
	switch ( nPanel )
	{
	case LGN_PANEL_GROUP:	::SetRect ( &rect, 395, 80, 623, 666 ) ;	break ;
	case LGN_PANEL_SERVER:	::SetRect ( &rect, 331, 100, 689, 693 ) ;	break ;
	case LGN_PANEL_ACCOUNT:	::SetRect ( &rect, 334, 276, 648, 489 ) ;	break ;
	default:				::SetRectEmpty ( &rect ) ;	break ;
	}
}

void CLoginLayout::GetMsgRect ( int nMsg, RECT& rect )
{
	double x = 0, y = 0 ;
	::GetLoginMsgOrigin ( nMsg, x, y ) ;
	::SetLoginRect ( rect, x + 132.5 - 151.5, y, 301, 157 ) ;
}

void CLoginLayout::GetMsgTextRect ( int nMsg, RECT& rect )
{
	double x = 0, y = 0 ;
	::GetLoginMsgOrigin ( nMsg, x, y ) ;
	switch ( nMsg )
	{
	case LGN_MSG_DELETE:	::SetLoginRect ( rect, x + 9, y + 27.95, 274.75, 90.25 ) ;	break ;
	case LGN_MSG_SAVE:		::SetLoginRect ( rect, x + 7, y + 12, 245.5, 135.25 ) ;	break ;
	case LGN_MSG_EXIT:		::SetLoginRect ( rect, x + 26.95, y + 48.95, 234.3, 22.75 ) ;	break ;
	case LGN_MSG_ERROR:		::SetLoginRect ( rect, x - 6 - 2, y + 41.95 - 2, 279, 61.05 ) ;	break ;
	default:				::SetRectEmpty ( &rect ) ;	break ;
	}
}

BOOL CLoginLayout::GetMsgButtonRect ( int nMsg, int nCtrl, RECT& rect )
{
	::SetRectEmpty ( &rect ) ;
	if ( nMsg == LGN_MSG_NONE )
		return false ;
	double x = 0, y = 0 ;
	::GetLoginMsgOrigin ( nMsg, x, y ) ;
	double dTop = ( nMsg == LGN_MSG_SAVE ) ? 112.05 : 110.05 ;
	if ( nMsg == LGN_MSG_ERROR )
	{
		if ( nCtrl != LGN_CTRL_MSG_OK )
			return false ;
		::SetLoginRect ( rect, x + 101.9, y + 113.05 + 2, 64, 34 ) ;
		return true ;
	}
	if ( nCtrl == LGN_CTRL_MSG_OK )
		::SetLoginRect ( rect, x + 43.9, y + dTop + 2, 64, 34 ) ;
	else if ( nCtrl == LGN_CTRL_MSG_CANCEL )
		::SetLoginRect ( rect, x + 154.95, y + dTop, 68, 34 ) ;
	else
		return false ;
	return true ;
}

void CLoginLayout::GetTitleRect ( int nPanel, RECT& rect )
{
	if ( nPanel == LGN_PANEL_SERVER )
		::SetLoginRect ( rect, s_dPanelX + 344 - 2, s_dPanelY + 34 - 2, 245, 20 ) ;
	else if ( nPanel == LGN_PANEL_ACCOUNT )
		::SetLoginRect ( rect, s_dAccountX + 8 - 2, s_dAccountY - 57 - 2, 274.95, 17 ) ;
	else
		::SetRectEmpty ( &rect ) ;
}

void CLoginLayout::GetPageTextRect ( RECT& rect )
{
	::SetLoginRect ( rect, s_dPanelX + 366 + 32 - 2, s_dPanelY + 552 + 3 - 2, 37, 26.35 ) ;
}

int CLoginLayout::HitTest ( int nPanel, int nMsg, int nMenuLines, BOOL bPages, POINT pt, BOOL bBars )
{
	RECT rect ;
	if ( nMsg != LGN_MSG_NONE )
	{
		if ( CLoginLayout::GetMsgButtonRect ( nMsg, LGN_CTRL_MSG_OK, rect ) && ::PtInRect ( &rect, pt ) )
			return LGN_CTRL_MSG_OK ;
		if ( CLoginLayout::GetMsgButtonRect ( nMsg, LGN_CTRL_MSG_CANCEL, rect ) && ::PtInRect ( &rect, pt ) )
			return LGN_CTRL_MSG_CANCEL ;
		return LGN_CTRL_MSG_MASK ;
	}
	switch ( nPanel )
	{
	case LGN_PANEL_GROUP:
		{
			for ( int i = 0; i < LGN_GROUP_SLOTS; i++ )
			{
				if ( CLoginLayout::GetRect ( LGN_CTRL_GROUP + i, rect ) && ::PtInRect ( &rect, pt ) )
					return LGN_CTRL_GROUP + i ;
			}
			static const int s_nCtrl[] = { LGN_CTRL_PAGE_LEFT, LGN_CTRL_PAGE_RIGHT, LGN_CTRL_GROUP_EXIT, LGN_CTRL_GROUP_RETURN } ;
			for ( int i = 0; i < sizeof ( s_nCtrl ) / sizeof ( s_nCtrl[0] ); i++ )
			{
				if ( !bPages && ( s_nCtrl[i] == LGN_CTRL_PAGE_LEFT || s_nCtrl[i] == LGN_CTRL_PAGE_RIGHT ) )
					continue ;
				if ( CLoginLayout::GetRect ( s_nCtrl[i], rect ) && ::PtInRect ( &rect, pt ) )
					return s_nCtrl[i] ;
			}
		}
		break ;
	case LGN_PANEL_SERVER:
		{
			for ( int i = 0; bBars && i < LGN_SERVER_SLOTS; i++ )
			{
				if ( CLoginLayout::GetBarRect ( i, rect ) && ::PtInRect ( &rect, pt ) )
					return LGN_CTRL_BAR + i ;
			}
			for ( int i = 0; i < LGN_SERVER_SLOTS; i++ )
			{
				if ( CLoginLayout::GetRect ( LGN_CTRL_SERVER + i, rect ) && ::PtInRect ( &rect, pt ) )
					return LGN_CTRL_SERVER + i ;
			}
			if ( CLoginLayout::GetRect ( LGN_CTRL_SERVER_EXIT, rect ) && ::PtInRect ( &rect, pt ) )
				return LGN_CTRL_SERVER_EXIT ;
			if ( CLoginLayout::GetRect ( LGN_CTRL_SERVER_RETURN, rect ) && ::PtInRect ( &rect, pt ) )
				return LGN_CTRL_SERVER_RETURN ;
		}
		break ;
	case LGN_PANEL_ACCOUNT:
		{
			for ( int i = 0; i < nMenuLines && i < LGN_MENU_LINES; i++ )
			{
				if ( CLoginLayout::GetRect ( LGN_CTRL_MENU_ITEM + i, rect ) && ::PtInRect ( &rect, pt ) )
					return LGN_CTRL_MENU_ITEM + i ;
			}
			static const int s_nCtrl[] =
			{
				LGN_CTRL_DELETE, LGN_CTRL_MENU, LGN_CTRL_ACCOUNT, LGN_CTRL_RETURN, LGN_CTRL_EXIT, LGN_CTRL_PASSWORD, LGN_CTRL_SAVE,
				LGN_CTRL_ENTER,
			} ;
			for ( int i = 0; i < sizeof ( s_nCtrl ) / sizeof ( s_nCtrl[0] ); i++ )
			{
				if ( CLoginLayout::GetRect ( s_nCtrl[i], rect ) && ::PtInRect ( &rect, pt ) )
					return s_nCtrl[i] ;
			}
		}
		break ;
	default:
		break ;
	}
	return LGN_CTRL_NONE ;
}

int GetLoginArt ( int nCtrl, int nState )
{
	if ( nState < LGN_ART_UP || nState > LGN_ART_DISABLED )
		return 0 ;
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
		return LGN_ART_PLATE ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
		return LGN_ART_PLATE ;
	static const int s_nReturn[4] = { 214, 216, 218, 214 } ;
	static const int s_nExit[4] = { 221, 223, 225, 221 } ;
	static const int s_nSave[4] = { 236, 238, 240, 236 } ;
	static const int s_nEnter[4] = { 229, 231, 233, 229 } ;
	static const int s_nNo[4] = { 66, 68, 70, 66 } ;
	static const int s_nYes[4] = { 59, 61, 63, 59 } ;
	static const int s_nPage[4] = { 183, 185, 187, 189 } ;
	static const int s_nMenu[4] = { 201, 203, 205, 201 } ;
	static const int s_nDelete[4] = { 194, 196, 198, 194 } ;
	switch ( nCtrl )
	{
	case LGN_CTRL_GROUP_RETURN: case LGN_CTRL_SERVER_RETURN: case LGN_CTRL_RETURN:	return s_nReturn[nState] ;
	case LGN_CTRL_GROUP_EXIT: case LGN_CTRL_SERVER_EXIT: case LGN_CTRL_EXIT:		return s_nExit[nState] ;
	case LGN_CTRL_SAVE:					return s_nSave[nState] ;
	case LGN_CTRL_ENTER:				return s_nEnter[nState] ;
	case LGN_CTRL_MSG_CANCEL:			return s_nNo[nState] ;
	case LGN_CTRL_MSG_OK:				return s_nYes[nState] ;
	case LGN_CTRL_PAGE_LEFT: case LGN_CTRL_PAGE_RIGHT:	return s_nPage[nState] ;
	case LGN_CTRL_MENU:					return s_nMenu[nState] ;
	case LGN_CTRL_DELETE:				return s_nDelete[nState] ;
	default:							return 0 ;
	}
}

int GetLoginArtTop ( int nArt )
{
	return ( nArt == 194 || nArt == 198 ) ? 1 : 0 ;
}

static void SetLoginPart ( CLoginArtPart& part, int nArt, double x, double y, int nLeft, int nTop, int nRight, int nBottom )
{
	part.nArt = nArt ;
	part.pt.x = ( LONG ) floor ( x + 0.5 ) ;
	part.pt.y = ( LONG ) floor ( y + 0.5 ) ;
	::SetRect ( &part.rcSrc, nLeft, nTop, nRight, nBottom ) ;
}

int GetLoginPanelArt ( int nPanel, CLoginArtPart* pPart, int nMax )
{
	CLoginArtPart setPart[2] ;
	int nPart = 0 ;
	switch ( nPanel )
	{
	case LGN_PANEL_GROUP:
		::SetLoginPart ( setPart[nPart++], 250, s_dPanelX + 154 + 260 - 114, s_dPanelY - 3.5 + 296 - 293, 0, 0, 0, 0 ) ;
		break ;
	case LGN_PANEL_SERVER:
		::SetLoginPart ( setPart[nPart++], 254, s_dPanelX + 236 + 179 - 176.05, s_dPanelY + 53.1 + 204.5 - 237.65, 0, 0, 0, 0 ) ;
		::SetLoginPart ( setPart[nPart++], 253, s_dPanelX + 236 + 179 - 179, s_dPanelY + 53.1 + 204.5 - 200.6, 0, 44, 358, 600 ) ;
		break ;
	case LGN_PANEL_ACCOUNT:
		::SetLoginPart ( setPart[nPart++], 257, s_dPanelX + 198 + 205.2 - 164, s_dPanelY + 237 + 79.9 - 120.5, 0, 0, 314, 133 ) ;
		::SetLoginPart ( setPart[nPart++], 257, s_dPanelX + 198 + 205.2 - 164, s_dPanelY + 237 + 79.9 + 12.1, 0, 162, 314, 242 ) ;
		break ;
	default:
		return 0 ;
	}
	for ( int i = 0; i < nPart && i < nMax && pPart != NULL; i++ )
		pPart[i] = setPart[i] ;
	return nPart < nMax ? nPart : nMax ;
}

int GetLoginSlotParts ( int nCtrl, CLoginArtPart* pPart, int nMax )
{
	RECT rc ;
	if ( pPart == NULL || nMax < 1 || !CLoginLayout::GetArtRect ( nCtrl, rc ) )
		return 0 ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
	{
		::SetLoginPart ( pPart[0], LGN_ART_PLATE, rc.left, rc.top, 0, 0, 0, 0 ) ;
		return 1 ;
	}
	if ( nCtrl < LGN_CTRL_GROUP || nCtrl >= LGN_CTRL_GROUP + LGN_GROUP_SLOTS || nMax < 2 )
		return 0 ;
	::SetLoginPart ( pPart[0], LGN_ART_PLATE, rc.left, rc.top, 0, 0, 155, 36 ) ;
	::SetLoginPart ( pPart[1], LGN_ART_PLATE, rc.left + 155, rc.top, 293, 0, 345, 36 ) ;
	return 2 ;
}

int GetLoginSlotSprite ( int nCtrl )
{
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
		return 91 ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
		return 86 ;
	return 0 ;
}

int GetLoginSlotFrame ( BOOL bOver, DWORD dwElapsed )
{
	DWORD dwFrame = dwElapsed * 24 / 1000 ;
	if ( bOver )
		return 2 + ( int ) ( dwFrame < 8 ? dwFrame : 8 ) ;
	return 11 + ( int ) ( dwFrame < 14 ? dwFrame : 14 ) ;
}

int GetLoginSlotPlate ( int nFrame, int& nAlpha )
{
	static const int s_nOut[14] = { 239, 222, 205, 188, 171, 154, 137, 119, 102, 85, 68, 51, 34, 17 } ;
	nAlpha = 0 ;
	if ( nFrame >= 2 && nFrame <= 9 )
	{
		nAlpha = 255 ;
		return LGN_SLOT_COMPUTED ;
	}
	if ( nFrame == 10 )
	{
		nAlpha = 255 ;
		return LGN_SLOT_ALPHA ;
	}
	if ( nFrame >= 11 && nFrame <= 24 )
	{
		nAlpha = 255 * s_nOut[nFrame - 11] / 256 ;
		return LGN_SLOT_ALPHA ;
	}
	return LGN_SLOT_NONE ;
}

DWORD GetLoginSlotNameColor ( int nFrame, DWORD dwColor )
{
	static const int s_nTerm[23][2] =
	{
		{ 228, 28 }, { 199, 57 }, { 171, 85 }, { 142, 113 }, { 114, 142 }, { 85, 170 }, { 57, 198 }, { 28, 227 },
		{ 0, 255 },
		{ 17, 238 }, { 34, 221 }, { 51, 204 }, { 68, 187 }, { 85, 170 }, { 102, 153 }, { 119, 136 }, { 137, 119 }, { 154, 102 },
		{ 171, 85 }, { 188, 68 }, { 205, 51 }, { 222, 34 }, { 239, 17 },
	} ;
	if ( nFrame < 2 || nFrame > 24 )
		return dwColor ;
	const int* p = s_nTerm[nFrame - 2] ;
	int r = ( int ) ( ( dwColor >> 16 ) & 0xFF ) * p[0] / 256 + p[1] ;
	int g = ( int ) ( ( dwColor >> 8 ) & 0xFF ) * p[0] / 256 + p[1] ;
	int b = ( int ) ( dwColor & 0xFF ) * p[0] / 256 + p[1] ;
	r = r > 255 ? 255 : r ;
	g = g > 255 ? 255 : g ;
	b = b > 255 ? 255 : b ;
	return ( DWORD ) ( ( r << 16 ) | ( g << 8 ) | b ) ;
}

BOOL GetLoginBarTrackPart ( int nPart, RECT& rcDest, RECT& rcSrc )
{
	static const int s_nPart[4][8] =
	{
		{ 0, 0, 330, 1,		1, 1, 185, 2 },
		{ 0, 5, 330, 6,		1, 6, 185, 7 },
		{ 0, 1, 2, 5,		1, 2, 2, 6 },
		{ 326, 1, 330, 5,	183, 2, 185, 6 },
	} ;
	if ( nPart < 0 || nPart >= 4 )
		return false ;
	const int* p = s_nPart[nPart] ;
	::SetRect ( &rcDest, p[0], p[1], p[2], p[3] ) ;
	::SetRect ( &rcSrc, p[4], p[5], p[6], p[7] ) ;
	return true ;
}

BOOL IsLoginArtTurned ( int nCtrl )
{
	return nCtrl == LGN_CTRL_PAGE_LEFT ;
}

BOOL GetLoginArtSize ( int nArt, int& nWidth, int& nHeight )
{
	switch ( nArt )
	{
	case LGN_ART_BAR:	nWidth = 186 ;	nHeight = 8 ;	return true ;
	case LGN_ART_MENU:	nWidth = 155 ;	nHeight = 153 ;	return true ;
	case LGN_ART_PLATE:	nWidth = 345 ;	nHeight = 36 ;	return true ;
	case 183: case 185: case 187: case 189:	nWidth = 34 ;	nHeight = 28 ;	return true ;
	case 17: case 23:	nWidth = 47 ;	nHeight = 46 ;	return true ;
	default:			return false ;
	}
}

static const double s_dKbUnitSize = 35 ;
static const double s_dKbMaxUnitInLine = 5 ;
static const double s_dKbEdhMaxUnitInLine = 4 ;
static const double s_dKbUnitTween = 3 ;
static const DWORD s_dwKbFirstColor = 0x86A78C ;
static const DWORD s_dwKbSecondColor = 0xFF6600 ;
static const char* s_pszKbEdhData = "ZYXWVUTSRQPONMLKJIHGFEDCBA" ;
static const char* s_pszKbOtherData[LGN_KB_OTHERS] = { ".", "_", "-", "0", "9", "8", "7", "6", "5", "4", "3", "2", "1" } ;
static const double s_dKbTopHeight = 35 ;
static const double s_dKbDragLeft = -150, s_dKbDragTop = -250, s_dKbDragRight = 550, s_dKbDragBottom = -60 ;
static const double s_dKbHitLeft = -0.45 + 0.6 * 0.7646, s_dKbHitRight = -0.45 + 41.8 * 0.7646, s_dKbHitBottom = 31.5 ;

static double LoginKbClamp ( double d, double dMin, double dMax )
{
	return ( d < dMin ) ? dMin : ( d > dMax ) ? dMax : d ;
}

static BOOL IsLoginKbLetter ( int nPart )	{ return nPart >= LGN_KB_LETTER && nPart < LGN_KB_LETTER + LGN_KB_LETTERS ; }
static BOOL IsLoginKbOther ( int nPart )	{ return nPart >= LGN_KB_OTHER && nPart < LGN_KB_OTHER + LGN_KB_OTHERS ; }
static BOOL IsLoginKbKey ( int nPart )		{ return IsLoginKbLetter ( nPart ) || IsLoginKbOther ( nPart ) ; }
static BOOL IsLoginKbHandle ( int nPart )	{ return nPart == LGN_KB_LETTER_BG || nPart == LGN_KB_OTHER_BG || nPart == LGN_KB_TOP_BG ; }

std::string GetLoginLetterKey ( int nLetter, BOOL bLock )
{
	if ( nLetter < 0 || nLetter >= LGN_KB_LETTERS )
		return std::string () ;
	char c = s_pszKbEdhData[nLetter] ;
	if ( !bLock )
		c = ( char ) ( c - 'A' + 'a' ) ;
	return std::string ( 1, c ) ;
}

std::vector<std::string> MixLoginKeyData ( std::vector<std::string>& setData, LGN_RANDOM pfnRandom )
{
	std::vector<std::string> setMix ;
	while ( setData.size () > 0 )
	{
		int nIndex = ( int ) floor ( pfnRandom () * ( double ) setData.size () ) ;
		if ( nIndex < 0 || nIndex >= ( int ) setData.size () )
			nIndex = ( int ) setData.size () - 1 ;
		setMix.push_back ( setData[nIndex] ) ;
		setData.erase ( setData.begin () + nIndex ) ;
	}
	return setMix ;
}

static int GetLoginCharCode ( const char* psz, double dIndex )
{
	int nLen = ( psz != NULL ) ? ( int ) strlen ( psz ) : 0 ;
	double d = _isnan ( dIndex ) ? 0 : ( dIndex < 0 ? ceil ( dIndex ) : floor ( dIndex ) ) ;
	if ( d < 0 || d >= nLen )
		return -1 ;
	return ( unsigned char ) psz[( int ) d] ;
}

std::string GetLoginKeyboardString ( const char* pszKey, double dFocus, const char* pszAccount, double dStartToVC )
{
	std::string strKey = ( pszKey != NULL ) ? pszKey : "" ;
	if ( dFocus == 1 )
		return strKey ;
	if ( pszAccount == NULL || pszAccount[0] == 0 )
		return strKey ;
	double dLength = ( double ) strlen ( pszAccount ) ;
	double dIndex = 0 ;
	if ( dLength > dStartToVC )
		dIndex = dStartToVC ;
	else
		dIndex = fmod ( dStartToVC, dLength ) ;
	int nKey = GetLoginCharCode ( strKey.c_str (), 0 ) ;
	int nChar = GetLoginCharCode ( pszAccount, dIndex ) ;
	int nCode = ( ( nKey < 0 ) ? 0 : nKey ) ^ ( ( nChar < 0 ) ? 0 : nChar ) ;
	if ( nCode == 0 )
		return std::string ( "zero" ) ;
	return std::string ( 1, ( char ) nCode ) ;
}

CLoginSoftKeyboard::CLoginSoftKeyboard ()
{
	CLoginSoftKeyboard::Create () ;
}

void CLoginSoftKeyboard::Create ()
{
	m_bLock = false ;
	m_setOtherData.clear () ;
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
		m_setOtherData.push_back ( s_pszKbOtherData[i] ) ;
	m_dMaxSize = 0 ;
	m_dInitX = 0 ;
	m_dInitY = 0 ;
	m_dX = 0 ;
	m_dY = 0 ;
	for ( int i = 0; i < LGN_KB_PARTS; i++ )
	{
		m_dKeyX[i] = 0 ;
		m_dKeyY[i] = 0 ;
		m_nFrame[i] = 1 ;
		m_bSecondColor[i] = false ;
	}
	for ( int i = 0; i < LGN_KB_LETTERS; i++ )
	{
		m_dKeyX[LGN_KB_LETTER + i] = 5 + 40 * ( i % 4 ) ;
		m_dKeyY[LGN_KB_LETTER + i] = 2 + 40 * ( i / 4 ) ;
	}
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
	{
		m_dKeyX[LGN_KB_OTHER + i] = 5 + 40 * ( i % 5 ) ;
		m_dKeyY[LGN_KB_OTHER + i] = 311 + 40 * ( i / 5 ) ;
	}
	m_dKeyX[LGN_KB_LOCK] = 121.85 ;		m_dKeyY[LGN_KB_LOCK] = 243 ;
	m_dKeyX[LGN_KB_BACKSPACE] = 79 ;	m_dKeyY[LGN_KB_BACKSPACE] = 243 ;
	m_dKeyX[LGN_KB_ENTER] = 136.85 ;	m_dKeyY[LGN_KB_ENTER] = 393.85 ;
	m_dLetterBgX = 3.35 ;	m_dLetterBgY = 0 ;		m_dLetterBgWidth = 208.9 ;	m_dLetterBgHeight = 379.9 ;
	m_dOtherBgX = 3.35 ;	m_dOtherBgY = 379.9 ;	m_dOtherBgWidth = 208.9 ;	m_dOtherBgHeight = 379.9 ;
	m_dTopX = 3.35 ;		m_dTopY = -43.15 ;		m_dImageWidth = 222 ;
	m_dExitX = 163.35 ;
	m_bDrag = false ;
	m_dDragX = 0 ;
	m_dDragY = 0 ;
	m_bVisible = true ;
	CLoginSoftKeyboard::InitKeyboard () ;
	CLoginSoftKeyboard::Close () ;
}

void CLoginSoftKeyboard::InitKeyboard ()
{
	for ( int i = 0; i < LGN_KB_LETTERS; i++ )
		m_bSecondColor[LGN_KB_LETTER + i] = false ;
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
		m_bSecondColor[LGN_KB_OTHER + i] = false ;
}

void CLoginSoftKeyboard::SetInitPos ( double dX, double dY )
{
	m_dInitX = dX ;
	m_dInitY = dY ;
}

void CLoginSoftKeyboard::Show ( LGN_RANDOM pfnRandom )
{
	m_setOtherData = ::MixLoginKeyData ( m_setOtherData, pfnRandom ) ;
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
		m_bSecondColor[LGN_KB_OTHER + i] = false ;
	CLoginSoftKeyboard::InitPos ( pfnRandom ) ;
	m_bVisible = true ;
}

void CLoginSoftKeyboard::Close ()
{
	m_bVisible = false ;
}

void CLoginSoftKeyboard::ReleaseDrag ()
{
	m_bDrag = false ;
}

void CLoginSoftKeyboard::InitPos ( LGN_RANDOM pfnRandom )
{
	double r8 = s_dKbUnitSize * s_dKbMaxUnitInLine ;
	double r16 = r8 + ( s_dKbMaxUnitInLine - 1 ) * s_dKbUnitTween * s_dKbMaxUnitInLine ;
	m_dMaxSize = floor ( pfnRandom () * ( r16 - r8 ) + r8 ) ;
	double r5 = m_dMaxSize / s_dKbEdhMaxUnitInLine ;
	for ( int i = 0; i < LGN_KB_LETTERS; i++ )
	{
		double r4 = floor ( i / s_dKbEdhMaxUnitInLine ) ;
		double r3 = fmod ( ( double ) i, s_dKbEdhMaxUnitInLine ) ;
		m_dKeyX[LGN_KB_LETTER + i] = r3 * r5 + 5 ;
		m_dKeyY[LGN_KB_LETTER + i] = r4 * r5 ;
	}
	m_dLetterBgWidth = m_dKeyX[LGN_KB_LETTER + ( int ) s_dKbEdhMaxUnitInLine - 1] + 58 ;
	m_dLetterBgHeight = m_dKeyY[LGN_KB_LETTER + LGN_KB_LETTERS - 1] + 58 ;
	m_dLetterBgX = -10 ;
	m_dLetterBgY = -10 ;
	m_dOtherBgWidth = m_dLetterBgWidth ;
	m_dOtherBgX = -10 ;
	m_dOtherBgY = m_dLetterBgY + m_dLetterBgHeight + 1 ;
	double r6 = m_dMaxSize / s_dKbMaxUnitInLine ;
	double r7 = m_dOtherBgY + 10 ;
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
	{
		double r4 = floor ( i / s_dKbMaxUnitInLine ) ;
		double r3 = fmod ( ( double ) i, s_dKbMaxUnitInLine ) ;
		m_dKeyX[LGN_KB_OTHER + i] = r3 * r6 ;
		m_dKeyY[LGN_KB_OTHER + i] = r4 * r6 + r7 ;
	}
	m_dOtherBgHeight = m_dKeyY[LGN_KB_OTHER + LGN_KB_OTHERS - 1] - m_dLetterBgHeight + 58 ;
	m_dKeyX[LGN_KB_LOCK] = m_dKeyX[LGN_KB_LETTER + 22] ;
	m_dKeyY[LGN_KB_LOCK] = m_dKeyY[LGN_KB_LETTER + 25] ;
	m_dKeyX[LGN_KB_BACKSPACE] = m_dKeyX[LGN_KB_LETTER + 23] ;
	m_dKeyY[LGN_KB_BACKSPACE] = m_dKeyY[LGN_KB_LETTER + 25] ;
	m_dKeyX[LGN_KB_ENTER] = m_dKeyX[LGN_KB_OTHER + 9] - 30 ;
	m_dKeyY[LGN_KB_ENTER] = m_dKeyY[LGN_KB_OTHER + 12] - 2 ;
	m_dTopX = m_dLetterBgX ;
	m_dTopY = m_dLetterBgY - s_dKbTopHeight - 2 ;
	m_dImageWidth = m_dLetterBgWidth ;
	m_dExitX = m_dLetterBgWidth - 28 - 5 ;
	m_dX = m_dInitX + pfnRandom () * 100 ;
	m_dY = m_dInitY ;
}

void CLoginSoftKeyboard::ChangeLock ()
{
	m_nFrame[LGN_KB_LOCK] = m_bLock ? 2 : 1 ;
	CLoginSoftKeyboard::InitKeyboard () ;
}

void CLoginSoftKeyboard::RollOver ( int nPart )
{
	if ( IsLoginKbKey ( nPart ) )
		m_bSecondColor[nPart] = true ;
	else if ( nPart == LGN_KB_LOCK )
	{
		if ( !m_bLock )
			m_nFrame[nPart] = 2 ;
	}
	else if ( nPart == LGN_KB_BACKSPACE || nPart == LGN_KB_ENTER || nPart == LGN_KB_EXIT )
		m_nFrame[nPart] = 2 ;
}

void CLoginSoftKeyboard::RollOut ( int nPart )
{
	if ( IsLoginKbKey ( nPart ) )
		m_bSecondColor[nPart] = false ;
	else if ( nPart == LGN_KB_LOCK )
		m_nFrame[nPart] = m_bLock ? 2 : 1 ;
	else if ( nPart == LGN_KB_BACKSPACE || nPart == LGN_KB_ENTER || nPart == LGN_KB_EXIT )
		m_nFrame[nPart] = 1 ;
}

void CLoginSoftKeyboard::Press ( int nPart, double dMouseX, double dMouseY )
{
	if ( IsLoginKbKey ( nPart ) )
		m_nFrame[nPart] = 2 ;
	else if ( nPart == LGN_KB_LOCK || nPart == LGN_KB_BACKSPACE || nPart == LGN_KB_ENTER || nPart == LGN_KB_EXIT )
		m_nFrame[nPart] = 3 ;
	else if ( IsLoginKbHandle ( nPart ) )
	{
		double dLocalX = dMouseX - ( s_dAccountX ) ;
		double dLocalY = dMouseY - ( s_dAccountY ) ;
		m_bDrag = true ;
		m_dDragX = dLocalX - m_dX ;
		m_dDragY = dLocalY - m_dY ;
		CLoginSoftKeyboard::Drag ( dMouseX, dMouseY ) ;
	}
}

void CLoginSoftKeyboard::Drag ( double dMouseX, double dMouseY )
{
	if ( !m_bDrag )
		return ;
	m_dX = LoginKbClamp ( dMouseX - s_dAccountX - m_dDragX, s_dKbDragLeft, s_dKbDragRight ) ;
	m_dY = LoginKbClamp ( dMouseY - s_dAccountY - m_dDragY, s_dKbDragTop, s_dKbDragBottom ) ;
}

int CLoginSoftKeyboard::Release ( int nPart, std::string& strKey )
{
	strKey.erase () ;
	if ( IsLoginKbLetter ( nPart ) )
	{
		m_nFrame[nPart] = 1 ;
		strKey = ::GetLoginLetterKey ( nPart - LGN_KB_LETTER, m_bLock ) ;
		return LGN_KB_DO_CLICK ;
	}
	if ( IsLoginKbOther ( nPart ) )
	{
		m_nFrame[nPart] = 1 ;
		strKey = m_setOtherData[nPart - LGN_KB_OTHER] ;
		return LGN_KB_DO_CLICK ;
	}
	switch ( nPart )
	{
	case LGN_KB_LOCK:
		m_bLock = !m_bLock ;
		CLoginSoftKeyboard::ChangeLock () ;
		return LGN_KB_DO_NONE ;
	case LGN_KB_BACKSPACE:
	case LGN_KB_ENTER:
		m_nFrame[nPart] = 1 ;
		strKey = ( nPart == LGN_KB_BACKSPACE ) ? "backspace" : "enter" ;
		return LGN_KB_DO_CLICK ;
	case LGN_KB_EXIT:
		m_nFrame[nPart] = 2 ;
		return LGN_KB_DO_CLOSE ;
	case LGN_KB_LETTER_BG:
	case LGN_KB_OTHER_BG:
	case LGN_KB_TOP_BG:
		m_bDrag = false ;
		return LGN_KB_DO_DRAG_OVER ;
	default:
		return LGN_KB_DO_NONE ;
	}
}

void CLoginSoftKeyboard::DragOut ( int nPart )
{
	if ( IsLoginKbKey ( nPart ) )
	{
		m_nFrame[nPart] = 1 ;
		m_bSecondColor[nPart] = false ;
	}
	else if ( nPart == LGN_KB_LOCK || nPart == LGN_KB_BACKSPACE || nPart == LGN_KB_ENTER || nPart == LGN_KB_EXIT )
		CLoginSoftKeyboard::RollOut ( nPart ) ;
}

void CLoginSoftKeyboard::GetKeyPos ( int nPart, double& dX, double& dY ) const
{
	dX = ( nPart >= 0 && nPart < LGN_KB_PARTS ) ? m_dKeyX[nPart] : 0 ;
	dY = ( nPart >= 0 && nPart < LGN_KB_PARTS ) ? m_dKeyY[nPart] : 0 ;
}

void CLoginSoftKeyboard::GetPartOrigin ( int nPart, double& dX, double& dY ) const
{
	switch ( nPart )
	{
	case LGN_KB_LETTER_BG:	dX = m_dLetterBgX ;	dY = m_dLetterBgY ;	return ;
	case LGN_KB_OTHER_BG:	dX = m_dOtherBgX ;	dY = m_dOtherBgY ;	return ;
	case LGN_KB_TOP_BG:		dX = m_dTopX ;		dY = m_dTopY + 1 ;	return ;
	case LGN_KB_EXIT:		dX = m_dTopX + m_dExitX ;	dY = m_dTopY + 4 ;	return ;
	default:
		dX = -5 + m_dKeyX[nPart] ;
		dY = -2 + m_dKeyY[nPart] ;
		return ;
	}
}

BOOL CLoginSoftKeyboard::GetPartRect ( int nPart, RECT& rect ) const
{
	if ( nPart < 0 || nPart >= LGN_KB_PARTS )
		return false ;
	double x = 0, y = 0, w = 0, h = 0 ;
	CLoginSoftKeyboard::GetPartOrigin ( nPart, x, y ) ;
	switch ( nPart )
	{
	case LGN_KB_LETTER_BG:	w = m_dLetterBgWidth ;	h = m_dLetterBgHeight ;	break ;
	case LGN_KB_OTHER_BG:	w = m_dOtherBgWidth ;	h = m_dOtherBgHeight ;	break ;
	case LGN_KB_TOP_BG:		w = m_dImageWidth ;		h = 35 ;				break ;
	case LGN_KB_EXIT:		w = 28 ;	h = 30 ;	break ;
	case LGN_KB_LOCK:
	case LGN_KB_BACKSPACE:	w = 54 ;	h = 46 ;	break ;
	case LGN_KB_ENTER:		w = 77 ;	h = 49 ;	break ;
	default:				w = 47 ;	h = 46 ;	break ;
	}
	SetLoginRect ( rect, s_dAccountX + m_dX + x, s_dAccountY + m_dY + y, w, h ) ;
	return true ;
}

BOOL CLoginSoftKeyboard::GetHitRect ( int nPart, RECT& rect ) const
{
	if ( nPart < 0 || nPart >= LGN_KB_PARTS )
		return false ;
	if ( IsLoginKbHandle ( nPart ) || nPart == LGN_KB_EXIT )
		return CLoginSoftKeyboard::GetPartRect ( nPart, rect ) ;
	double x = 0, y = 0 ;
	CLoginSoftKeyboard::GetPartOrigin ( nPart, x, y ) ;
	x += s_dAccountX + m_dX ;
	y += s_dAccountY + m_dY ;
	if ( nPart == LGN_KB_LOCK || nPart == LGN_KB_BACKSPACE )
		SetLoginRect ( rect, x + 4.25 + 1.4444 * s_dKbHitLeft, y + 4.25, 1.4444 * ( s_dKbHitRight - s_dKbHitLeft ), s_dKbHitBottom ) ;
	else if ( nPart == LGN_KB_ENTER )
		SetLoginRect ( rect, x + 4.25 + 1.4444 * 0.6, y + 4.25, 1.4444 * ( 41.8 - 0.6 ), s_dKbHitBottom ) ;
	else
		SetLoginRect ( rect, x + 5 + s_dKbHitLeft, y + 1.3, s_dKbHitRight - s_dKbHitLeft, s_dKbHitBottom ) ;
	return true ;
}

BOOL CLoginSoftKeyboard::GetTextRect ( int nPart, RECT& rect ) const
{
	double x = 0, y = 0 ;
	if ( IsLoginKbKey ( nPart ) )
	{
		CLoginSoftKeyboard::GetPartOrigin ( nPart, x, y ) ;
		SetLoginRect ( rect, s_dAccountX + m_dX + x + 6, s_dAccountY + m_dY + y + 6.25 - 2, 31, 31.95 ) ;
		return true ;
	}
	if ( nPart == LGN_KB_TOP_BG )
	{
		SetLoginRect ( rect, s_dAccountX + m_dX + m_dTopX + 2 - 5.5, s_dAccountY + m_dY + m_dTopY + 10.35 - 2, 63, 20.25 ) ;
		return true ;
	}
	if ( nPart == LGN_KB_LOCK )
	{
		SetLoginRect ( rect, s_dAccountX + m_dX + m_dTopX - 4.9 + 66.9, s_dAccountY + m_dY + m_dTopY + 9.95 - 2, 62, 18 ) ;
		return true ;
	}
	return false ;
}

int CLoginSoftKeyboard::HitTest ( POINT pt ) const
{
	if ( !m_bVisible )
		return LGN_KB_NONE ;
	int setOrder[LGN_KB_PARTS] ;
	int n = 0 ;
	setOrder[n++] = LGN_KB_ENTER ;
	setOrder[n++] = LGN_KB_BACKSPACE ;
	for ( int i = LGN_KB_OTHERS - 1; i >= 0; i-- )
		setOrder[n++] = LGN_KB_OTHER + i ;
	setOrder[n++] = LGN_KB_LOCK ;
	for ( int i = LGN_KB_LETTERS - 1; i >= 0; i-- )
		setOrder[n++] = LGN_KB_LETTER + i ;
	setOrder[n++] = LGN_KB_EXIT ;
	setOrder[n++] = LGN_KB_TOP_BG ;
	setOrder[n++] = LGN_KB_OTHER_BG ;
	setOrder[n++] = LGN_KB_LETTER_BG ;
	for ( int i = 0; i < n; i++ )
	{
		RECT rc ;
		if ( CLoginSoftKeyboard::GetHitRect ( setOrder[i], rc ) && ::PtInRect ( &rc, pt ) )
			return setOrder[i] ;
	}
	return LGN_KB_NONE ;
}

int CLoginSoftKeyboard::GetFrame ( int nPart ) const
{
	return ( nPart >= 0 && nPart < LGN_KB_PARTS ) ? m_nFrame[nPart] : 1 ;
}

int CLoginSoftKeyboard::GetArt ( int nPart ) const
{
	int nFrame = CLoginSoftKeyboard::GetFrame ( nPart ) ;
	if ( IsLoginKbKey ( nPart ) )
		return ( nFrame == 2 ) ? 23 : 17 ;
	switch ( nPart )
	{
	case LGN_KB_LOCK:		return ( nFrame == 3 ) ? 31 : ( nFrame == 2 ) ? 29 : 26 ;
	case LGN_KB_BACKSPACE:	return ( nFrame == 3 ) ? 23 : 17 ;
	case LGN_KB_ENTER:		return ( nFrame == 3 ) ? 44 : ( nFrame == 2 ) ? 42 : 39 ;
	case LGN_KB_EXIT:		return ( nFrame == 3 ) ? 12 : ( nFrame == 2 ) ? 10 : 8 ;
	default:				return 0 ;
	}
}

DWORD CLoginSoftKeyboard::GetArrowColor () const
{
	return ( m_nFrame[LGN_KB_BACKSPACE] == 2 ) ? 0xDD4D0F : 0x86A78C ;
}

std::string CLoginSoftKeyboard::GetKeyText ( int nPart ) const
{
	if ( IsLoginKbLetter ( nPart ) )
		return ::GetLoginLetterKey ( nPart - LGN_KB_LETTER, m_bLock ) ;
	if ( IsLoginKbOther ( nPart ) )
		return m_setOtherData[nPart - LGN_KB_OTHER] ;
	return std::string () ;
}

DWORD CLoginSoftKeyboard::GetKeyColor ( int nPart ) const
{
	return ( nPart >= 0 && nPart < LGN_KB_PARTS && m_bSecondColor[nPart] ) ? s_dwKbSecondColor : s_dwKbFirstColor ;
}

const char* CLoginSoftKeyboard::GetCaseText () const
{
	return m_bLock ? "[大写]" : "[小写]" ;
}

void CLoginSoftKeyboard::GetBorder ( RECT& rect ) const
{
	double r10 = m_dTopX - 3, r9 = m_dTopY - 2 ;
	double r11 = m_dLetterBgX + m_dLetterBgWidth + 2, r12 = m_dOtherBgY + m_dOtherBgHeight + 2 ;
	SetLoginRect ( rect, s_dAccountX + m_dX + r10, s_dAccountY + m_dY + r9, r11 - r10, r12 - r9 ) ;
}
