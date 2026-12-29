#pragma warning(disable:4786)
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <windows.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "HttpClient.h"

static bool s_bExit = false;

CHttpSocket::CHttpSocket ( void )
{
	m_socket		= INVALID_SOCKET ;
	m_nUnknown3C	= 0 ;
	m_bConnect		= false ;
	this->SetTimeout ( 10000, 10000 ) ;
}

CHttpSocket::~CHttpSocket ( void )
{
	this->Close () ;
}

void CHttpSocket::SetTimeout ( DWORD dwRecvTimeout, DWORD dwSendTimeout )
{
	m_dwRecvTimeout = dwRecvTimeout ;
	m_dwSendTimeout = dwSendTimeout ;
}

void CHttpSocket::Close ( void )
{
	if ( m_bConnect )
	{
		closesocket ( m_socket ) ;
		m_socket	= INVALID_SOCKET ;
		m_nPort		= 0 ;
		m_bConnect	= false ;
	}
}

void CHttpSocket::SetConnect ( bool bConnect )
{
	m_bConnect = true ;
}

bool CHttpSocket::Connect ( const UrlInfo& info )
{
	if ( info.strHost.size () == 0 || info.nPort < 1 || info.strHost.size () < 1 )
		return false ;

	if ( m_bConnect )
		this->Close () ;

	m_socket = socket ( AF_INET, SOCK_STREAM, 0 ) ;
	if ( m_socket == INVALID_SOCKET )
		return false ;

	m_strHost	= info.strHost ;
	m_nPort		= info.nPort ;
	m_info		= info ;

	sockaddr_in addr ;
	memset ( &addr, 0, sizeof ( addr ) ) ;
	unsigned long ulAddr = inet_addr ( HTTPNEWS_LOCALHOST ) ;
	if ( ulAddr == INADDR_NONE )
	{
		hostent* pHost = gethostbyname ( HTTPNEWS_LOCALHOST ) ;
		if ( !pHost )
		{
			WSAGetLastError () ;
			return false ;
		}
		memcpy ( &addr.sin_addr, pHost->h_addr_list[0], pHost->h_length ) ;
		addr.sin_family = pHost->h_addrtype ;
	}
	else
	{
		addr.sin_family			= AF_INET ;
		addr.sin_addr.s_addr	= ulAddr ;
	}
	addr.sin_port = htons ( ( u_short )info.nPort ) ;

	u_long ulNonBlock = 1 ;
	if ( ioctlsocket ( m_socket, FIONBIO, &ulNonBlock ) == SOCKET_ERROR )
		return false ;

	connect ( m_socket, ( sockaddr* )&addr, sizeof ( addr ) ) ;
	return true ;
}

int CHttpSocket::Send ( const char* pBuf, int nLen )
{
	if ( m_socket != INVALID_SOCKET && m_bConnect && pBuf )
		return send ( m_socket, pBuf, nLen, 0 ) ;
	return -1 ;
}

int CHttpSocket::Recv ( char* pBuf, int nLen )
{
	if ( m_socket == INVALID_SOCKET || !m_bConnect )
		return -1 ;

	DWORD dwStart = ::GetTickCount () ;
	while ( ::GetTickCount () - dwStart <= m_dwRecvTimeout )
	{
		if ( s_bExit )
			return -1 ;

		fd_set setRead ;
		setRead.fd_array[0]	= m_socket ;
		setRead.fd_count	= 1 ;
		timeval tv ;
		tv.tv_sec	= 0 ;
		tv.tv_usec	= 1000 ;
		int nRet = select ( 0, &setRead, NULL, NULL, &tv ) ;
		if ( nRet > 0 )
		{
			if ( FD_ISSET ( m_socket, &setRead ) )
			{
				int nRecv = recv ( m_socket, pBuf, nLen, 0 ) ;
				if ( nRecv != SOCKET_ERROR )
				{
					if ( nRecv == 0 )
						return -1 ;
					if ( nRecv >= nLen )
						return nRecv ;
					if ( nRecv <= 0 )
						return nRecv ;
					pBuf[nRecv] = 0 ;
					return nRecv ;
				}
				if ( WSAGetLastError () != WSAEWOULDBLOCK )
					return -1 ;
			}
		}
		else if ( nRet < 0 )
		{
			if ( WSAGetLastError () != WSAEINTR )
				return -1 ;
		}
	}
	return -1 ;
}

CHttpDownload::CHttpDownload ( void )
{
	m_bAbort		= 0 ;
	m_nUnknown1044	= 0 ;
	m_nPort			= 80 ;
	memset ( m_szHeader, 0, sizeof ( m_szHeader ) ) ;
	m_nReadPos		= 0 ;
	m_bHeader		= false ;
	m_nHeaderLen	= -1 ;
	m_pBuf			= NULL ;
	m_nSize			= 0 ;
	m_pSocket		= NULL ;
	this->SetTimeout ( 10000, 10000, 10000 ) ;
}

CHttpDownload::~CHttpDownload ( void )
{
	if ( m_pSocket )
	{
		delete m_pSocket ;
		m_pSocket = NULL ;
	}
	if ( m_pBuf )
	{
		delete [] m_pBuf ;
		m_pBuf = NULL ;
	}
}

void CHttpDownload::SetTimeout ( DWORD dwConnectTimeout, DWORD dwRecvTimeout, DWORD dwSendTimeout )
{
	m_dwConnectTimeout	= dwConnectTimeout ;
	m_dwRecvTimeout		= dwRecvTimeout ;
	m_dwSendTimeout		= dwSendTimeout ;
}

bool CHttpDownload::Connect ( const std::vector<std::string>& setUrl )
{
	WSADATA wsaData ;
	WSAStartup ( 0x101, &wsaData ) ;

	std::vector<UrlInfo> setInfo ;
	UINT i ;
	for ( i = 0; i < setUrl.size (); i++ )
	{
		UrlInfo info ;
		if ( this->ParseUrl ( setUrl[i], info.strFile, info.strPath, info.strHost, &info.nPort ) )
			setInfo.push_back ( info ) ;
	}
	if ( setInfo.size () == 0 )
		return false ;

	std::vector<CHttpSocket*> setSocket ;
	for ( i = 0; i < setInfo.size (); i++ )
	{
		CHttpSocket* pSocket = new ( std::nothrow ) CHttpSocket ;
		pSocket->Connect ( setInfo[i] ) ;
		setSocket.push_back ( pSocket ) ;
	}

	int nRet = 0 ;
	DWORD dwStart = ::GetTickCount () ;
	while ( ::GetTickCount () - dwStart <= m_dwConnectTimeout )
	{
		if ( s_bExit )
			break ;

		fd_set setWrite ;
		FD_ZERO ( &setWrite ) ;
		std::vector<CHttpSocket*>::iterator it ;
		for ( it = setSocket.begin (); it != setSocket.end (); it++ )
			FD_SET ( ( *it )->m_socket, &setWrite ) ;

		timeval tv ;
		tv.tv_sec	= 0 ;
		tv.tv_usec	= 500 ;
		nRet = select ( 0, NULL, &setWrite, NULL, &tv ) ;
		if ( nRet != 0 )
		{
			bool bConnect = false ;
			for ( it = setSocket.begin (); it != setSocket.end (); )
			{
				if ( FD_ISSET ( ( *it )->m_socket, &setWrite ) )
				{
					( *it )->SetConnect ( true ) ;
					if ( bConnect )
					{
						( *it )->Close () ;
						delete *it ;
					}
					else
					{
						for ( i = 0; i < setInfo.size (); i++ )
						{
							if ( setInfo[i].strHost == ( *it )->m_info.strHost
									&& setInfo[i].nPort == ( *it )->m_info.nPort )
							{
								m_strFile = ( *it )->m_info.strFile ;
								m_strPath = ( *it )->m_info.strPath ;
								break ;
							}
						}
						m_pSocket = *it ;
						m_pSocket->SetTimeout ( m_dwRecvTimeout, m_dwSendTimeout ) ;
						bConnect = true ;
					}
				}
				else
				{
					delete *it ;
				}
				it = setSocket.erase ( it ) ;
			}
			break ;
		}
	}
	return nRet > 0 ;
}

char* CHttpDownload::BuildRequestEx ( char* pszBuf, const char* pszHost, const char* pszPath, const char* pszCookie,
										const char* pszReferer, int nFrom, int nTo, int nUnused )
{
	if ( pszBuf && pszHost && pszPath && pszReferer )
	{
		sprintf ( pszBuf, "GET /%s HTTP/1.1\r\nHost: %s\r\nAccept: */*\r\nReferer: %s\r\nUser-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nPragma: no-cache\r\nCache-Control: no-cache\r\nConnection: close\r\n\r\n",
					pszPath, pszHost, pszReferer ) ;
		return pszBuf ;
	}
	return NULL ;
}

char* CHttpDownload::BuildRequest ( char* pszBuf, const char* pszHost, const char* pszPath, const char* pszCookie,
									const char* pszReferer, int nFrom, int nTo, int nUnused )
{
	sprintf ( pszBuf, "GET /%s HTTP/1.1\r\nHost: %s\r\n", pszPath, pszHost ) ;
	if ( pszReferer )
	{
		strcat ( pszBuf, "Referer:" ) ;
		strcat ( pszBuf, pszReferer ) ;
		strcat ( pszBuf, "\r\n" ) ;
	}
	strcat ( pszBuf, "Accept: */*\r\n" ) ;
	strcat ( pszBuf, "User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\n" ) ;
	strcat ( pszBuf, "Connection: close\r\n" ) ;
	if ( pszCookie )
	{
		strcat ( pszBuf, "Set Cookie:0" ) ;
		strcat ( pszBuf, pszCookie ) ;
		strcat ( pszBuf, "\r\n" ) ;
	}
	if ( nFrom > 0 )
	{
		char szNum[20] ;
		strcat ( pszBuf, "Range: bytes=" ) ;
		_itoa ( nFrom, szNum, 10 ) ;
		strcat ( pszBuf, szNum ) ;
		strcat ( pszBuf, "-" ) ;
		if ( nTo > nFrom )
		{
			_itoa ( nTo, szNum, 10 ) ;
			strcat ( pszBuf, szNum ) ;
		}
		strcat ( pszBuf, "\r\n" ) ;
	}
	strcat ( pszBuf, "\r\n" ) ;
	return pszBuf ;
}

bool CHttpDownload::SendRequest ( const char* pszRequest, int nLen )
{
	if ( m_pSocket && m_pSocket->m_bConnect )
	{
		if ( m_pSocket->Send ( pszRequest, nLen ) >= 0 )
			return this->RecvHeader () ;
	}
	return false ;
}

bool CHttpDownload::RecvHeader ( void )
{
	if ( !m_pSocket )
		return false ;

	memset ( m_szHeader, 0, sizeof ( m_szHeader ) ) ;
	if ( !m_bHeader )
	{
		char c = 0 ;
		int nLen = 0 ;
		while ( !s_bExit )
		{
			if ( m_pSocket->Recv ( &c, 1 ) < 1 )
			{
				memset ( m_szHeader, 0, sizeof ( m_szHeader ) ) ;
				return false ;
			}
			m_szHeader[nLen] = c ;
			nLen++ ;
			if ( nLen >= 4 && m_szHeader[nLen - 4] == '\r' && m_szHeader[nLen - 3] == '\n'
					&& m_szHeader[nLen - 2] == '\r' && m_szHeader[nLen - 1] == '\n' )
				break ;
			if ( nLen >= 0x1000 )
				break ;
		}
		m_nHeaderLen	= nLen ;
		m_bHeader		= true ;
	}
	return true ;
}

int CHttpDownload::ReadHeaderLine ( char* pszLine, int nSize )
{
	if ( !m_pSocket || !pszLine )
		return 0 ;
	if ( m_nReadPos >= m_nHeaderLen )
	{
		m_nReadPos = 0 ;
		return -1 ;
	}

	int nLen = 0 ;
	do
	{
		char c = m_szHeader[m_nReadPos++] ;
		pszLine[nLen++] = c ;
		if ( c == '\n' || m_nReadPos >= m_nHeaderLen )
			break ;
	}
	while ( nLen < nSize ) ;
	pszLine[nLen - 1] = 0 ;
	return nLen ;
}

int CHttpDownload::GetHeaderField ( const char* pszName, char* pszValue, int nSize )
{
	if ( !pszName || !pszValue )
		return 0 ;

	memset ( pszValue, 0, nSize ) ;
	if ( !m_bHeader )
		return -1 ;

	std::string strHeader = m_szHeader ;
	if ( strHeader == "" )
		return -1 ;

	std::string::size_type nPos = strHeader.find ( pszName ) ;
	if ( nPos == std::string::npos )
		return -1 ;

	int nStart = strlen ( pszName ) + 2 + nPos ;
	int nEnd = strHeader.find ( "\r\n", nStart ) ;
	if ( nEnd < 0 )
		return -1 ;

	strcpy ( pszValue, strHeader.substr ( nStart, nEnd - nStart ).c_str () ) ;
	return nEnd - nStart ;
}

bool CHttpDownload::ParseUrl ( const std::string& strUrl, std::string& strFile, std::string& strPath,
								std::string& strHost, int* pnPort )
{
	std::string::size_type nPos = strUrl.find ( "://" ) ;
	if ( nPos == std::string::npos )
		return false ;

	std::string strRest = strUrl.substr ( nPos + 3, strUrl.size () - ( nPos + 3 ) ) ;
	nPos = strRest.find ( ":" ) ;
	int nPort = 80 ;
	std::string strHostName ;
	if ( nPos != std::string::npos )
	{
		strHostName = strRest.substr ( 0, nPos ) ;
		strRest = strRest.substr ( nPos + 1, strRest.size () ) ;
		nPos = strRest.find ( "/" ) ;
		if ( nPos == std::string::npos )
			return false ;
		nPort = atoi ( strRest.substr ( 0, nPos ).c_str () ) ;
	}
	else
	{
		nPos = strRest.find ( "/" ) ;
		if ( nPos == std::string::npos )
			return false ;
		strHostName = strRest.substr ( 0, nPos ) ;
	}
	strRest = strRest.substr ( nPos + 1, strRest.size () - nPos ) ;

	nPos = strRest.rfind ( "/" ) ;
	std::string strDir = strRest ;
	std::string strName ;
	if ( nPos == std::string::npos )
		strName = strRest ;
	else
		strName = strRest.substr ( nPos + 1, strRest.size () - 1 ) ;

	if ( strHostName != "" && nPort >= 0 && strDir != "" && strName != "" )
	{
		strFile = strName.c_str () ;
		strPath = strDir ;
		strHost = strHostName ;
		*pnPort = nPort ;
		return true ;
	}
	return false ;
}

int CHttpDownload::Download ( const std::string& strUrl )
{
	if ( s_bExit )
		return 0 ;

	m_bHeader	= false ;
	m_nReadPos	= 0 ;
	std::vector<std::string> setUrl ;
	setUrl.push_back ( strUrl ) ;
	if ( !this->Connect ( setUrl ) )
		return 0 ;
	return this->DoDownload () ;
}

bool CHttpDownload::IsXmlFile ( const char* pszPath )
{
	if ( !pszPath )
		return false ;
	if ( strlen ( pszPath ) <= 4 )
		return false ;
	const char* p = pszPath + strlen ( pszPath ) - 4 ;
	if ( p[0] == '.' && ( p[1] == 'x' || p[1] == 'X' ) && ( p[2] == 'm' || p[2] == 'M' ) && ( p[3] == 'l' || p[3] == 'L' ) )
		return true ;
	return false ;
}

int CHttpDownload::DoDownload ( void )
{
	char szCode[4] ;
	char szLen[30] ;
	char szReferer[500] ;
	char szLine[256] ;
	char szRequest[4096] ;

	m_bAbort = 0 ;
	if ( !m_pSocket )
		return 0 ;

	const char* pszPath = m_strPath.c_str () ;
	if ( this->IsXmlFile ( pszPath ) )
	{
		memset ( szReferer, 0, sizeof ( szReferer ) ) ;
		const char* pszHost = m_pSocket->m_strHost.c_str () ;
		sprintf ( szReferer, "http://%s/%s", pszHost, pszPath ) ;
		char* p = strrchr ( szReferer, '/' ) ;
		if ( !p )
			return 0 ;
		*p = 0 ;
		this->BuildRequestEx ( szRequest, pszHost, pszPath, NULL, szReferer, 0, 0, 0 ) ;
	}
	else
	{
		this->BuildRequest ( szRequest, m_strHost.c_str (), m_strPath.c_str (), NULL, NULL, 0, 0, 0 ) ;
	}

	if ( !this->SendRequest ( szRequest, strlen ( szRequest ) ) )
		return 0 ;

	this->ReadHeaderLine ( szLine, 256 ) ;
	char* p = strchr ( szLine, ' ' ) ;
	if ( !p )
		return 0 ;
	strncpy ( szCode, p + 1, 3 ) ;
	szCode[3] = 0 ;
	if ( strcmp ( szCode, "416" ) == 0
			|| ( strcmp ( szCode, "200" ) != 0 && strcmp ( szCode, "206" ) != 0 ) )
	{
		m_pSocket->Close () ;
		return 0 ;
	}

	this->GetHeaderField ( "Content-Length", szLen, 30 ) ;
	int nLen = atoi ( szLen ) ;
	if ( nLen > 1 )
	{
		if ( m_pBuf )
		{
			delete [] m_pBuf ;
			m_pBuf = NULL ;
		}
		m_pBuf = new ( std::nothrow ) char[nLen + 1] ;
		m_nSize = nLen ;
		if ( !m_pBuf )
			return 0 ;

		int nRecv = 0 ;
		while ( !s_bExit && nRecv < nLen )
		{
			if ( m_bAbort )
			{
				m_bAbort = 0 ;
				this->Close () ;
				return 0 ;
			}
			int nRet = m_pSocket->Recv ( m_pBuf + nRecv, nLen - nRecv ) ;
			if ( nRet <= 0 )
				return 0 ;
			nRecv += nRet ;
		}
		m_pBuf[nLen] = 0 ;
	}
	m_pSocket->Close () ;
	return 1 ;
}

void CHttpDownload::Abort ( void )
{
	m_bAbort = 1 ;
}

void CHttpDownload::Close ( void )
{
	if ( m_pSocket )
	{
		if ( m_pSocket->m_socket != INVALID_SOCKET )
		{
			closesocket ( m_pSocket->m_socket ) ;
			m_pSocket->m_socket = INVALID_SOCKET ;
		}
		delete m_pSocket ;
		m_pSocket = NULL ;
	}
	if ( m_pBuf )
	{
		delete [] m_pBuf ;
		m_pBuf = NULL ;
	}
	m_bHeader	= false ;
	m_nReadPos	= 0 ;
}
