#include "stdafx.h"
#include "DlgLogin.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CDlgLogin::ClampSelect ( int& nPos, int nLength )
{
	int n = nPos < 0 ? 0 : nPos ;
	nPos = n < nLength ? n : nLength ;
}

void CDlgLogin::XorText ( char* pszText, int nLength, const char* pszKey )
{
	int nKeyLength = strlen ( pszKey ) ;
	for ( int i = 0 ; i < nLength ; i++ )
		pszText[i] ^= pszKey[i % nKeyLength] ;
}

BOOL CDlgLogin::CipherAccount ( char* pszText, DWORD dwSize, BOOL bEncode )
{
	if ( pszText == NULL )
		return false ;
	char szKey2[] = "盗号者请从魔域滚出去!" ;
	char szKey1[] = "Tqdigital" ;
	if ( bEncode )
	{
		int nLength = strlen ( pszText ) ;
		DWORD dwHex = nLength + nLength ;
		if ( dwHex >= dwSize )
			return false ;
		char* pszHex = new char[dwHex + 1] ;
		memset ( pszHex, 0, dwHex + 1 ) ;
		for ( int i = 0 ; i < nLength ; i++ )
		{
			char c = szKey1[(DWORD) i % strlen ( szKey1 )] ^ szKey2[(DWORD) i % strlen ( szKey2 )] ;
			c ^= ( char ) ( i * i ) ;
			c ^= ( char ) ( i * 0xDA ) ;
			pszText[i] ^= c ;
			BYTE b = ( BYTE ) pszText[i] ;
			if ( (int) ( b & 0xF0 ) > 0x90 )
				pszHex[i * 2] = ( char ) ( ( b >> 4 ) + 0x37 ) ;
			else
				pszHex[i * 2] = ( char ) ( ( b >> 4 ) + 0x30 ) ;
			b = ( BYTE ) pszText[i] ;
			if ( ( b & 0x0F ) > 9 )
				pszHex[i * 2 + 1] = ( char ) ( ( b & 0x0F ) + 0x37 ) ;
			else
				pszHex[i * 2 + 1] = ( char ) ( ( b & 0x0F ) + 0x30 ) ;
		}
		memcpy ( pszText, pszHex, dwHex ) ;
		delete [] pszHex ;
		return true ;
	}
	else
	{
		int nLength = strlen ( pszText ) ;
		int nBytes = nLength / 2 ;
		if ( ( DWORD ) nBytes >= dwSize )
			return false ;
		char* pszPlain = new char[nBytes + 1] ;
		memset ( pszPlain, 0, nBytes + 1 ) ;
		for ( int i = 0 ; i < nBytes ; i++ )
		{
			BYTE c = ( BYTE ) pszText[i * 2] ;
			BYTE b = ( BYTE ) ( ( c > '9' ? c - 0x37 : c - 0x30 ) << 4 ) ;
			c = ( BYTE ) pszText[i * 2 + 1] ;
			b = ( BYTE ) ( b + ( c > '9' ? c - 0x37 : c - 0x30 ) ) ;
			char k = szKey1[(DWORD) i % strlen ( szKey1 )] ^ szKey2[(DWORD) i % strlen ( szKey2 )] ;
			k ^= ( char ) ( i * i ) ;
			k ^= ( char ) ( i * 0xDA ) ;
			pszPlain[i] = k ^ ( char ) b ;
		}
		memcpy ( pszText, pszPlain, nBytes ) ;
		pszText[nBytes] = 0 ;
		delete [] pszPlain ;
		return true ;
	}
}

BOOL CDlgLogin::RemoveAccount ( std::deque<std::string>& setAccount, const char* pszAccount )
{
	int nAmount = setAccount.size () ;
	int i ;
	for ( i = 0 ; i < nAmount ; i++ )
	{
		if ( strcmp ( setAccount[i].c_str (), pszAccount ) == 0 )
		{
			setAccount.erase ( setAccount.begin () + i ) ;
			break ;
		}
	}
	return i != nAmount ;
}

void CDlgLogin::RecordAccount ( std::deque<std::string>& setAccount, const char* pszAccount )
{
	CDlgLogin::RemoveAccount ( setAccount, pszAccount ) ;
	while ( setAccount.size () >= 10 )
		setAccount.pop_front () ;
	setAccount.push_back ( std::string ( pszAccount ) ) ;
}

int CDlgLogin::JoinAccount ( const std::deque<std::string>& setAccount, char* pszRecord )
{
	int nAmount = setAccount.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( i == 0 )
			strcpy ( pszRecord, setAccount[i].c_str () ) ;
		else
		{
			strcat ( pszRecord, "|" ) ;
			strcat ( pszRecord, setAccount[i].c_str () ) ;
		}
	}
	return nAmount ;
}

void CDlgLogin::FormatServerStatus ( char* pszStatus, int nGroup, LOGINGROUPINFO& infoGroup, std::deque<ONLINESTATUSINFO>& setOnlineStatus )
{
	int nServerAmount = infoGroup.setServer.size () ;
	sprintf ( pszStatus, "%d", nGroup ) ;
	for ( int j = 0 ; j < nServerAmount ; j++ )
	{
		int nStatusAmount = setOnlineStatus.size () ;
		char szName[64] = "" ;
		strcpy ( szName, infoGroup.setServer[j].szName ) ;
		char szTemp[64] = "" ;
		if ( j == 0 )
			sprintf ( szTemp, "#%d", 1 ) ;
		else
			sprintf ( szTemp, "|%d", j + 1 ) ;
		strcat ( pszStatus, szTemp ) ;

		for ( int k = 0 ; k < nStatusAmount ; k++ )
		{
			if ( strcmp ( szName, setOnlineStatus[k].szServerName ) == 0 )
			{
				sprintf ( szTemp, "_%s_%s_%s", setOnlineStatus[k].szOnline,
						  setOnlineStatus[k].szData50, setOnlineStatus[k].szData60 ) ;
				strcat ( pszStatus, szTemp ) ;
				break ;
			}
		}
	}
}
