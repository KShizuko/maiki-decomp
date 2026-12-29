#pragma warning(disable:4786)
#include <winsock2.h>
#include <windows.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include "HttpNewsManager.h"
#include "tinyxml/tinyxml.h"

CHttpNewsManager::CHttpNewsManager ( void )
{
	m_pItems = NULL ;
}

CHttpNewsManager::~CHttpNewsManager ( void )
{
	this->Destroy () ;
}

void CHttpNewsManager::Destroy ( void )
{
	g_pHttpNewsManager = NULL ;
	m_objDownload.Abort () ;
	if ( m_pItems )
	{
		delete [] m_pItems ;
		m_pItems = NULL ;
	}
}

int CHttpNewsManager::Release ( void )
{
	delete this ;
	return 0 ;
}

BOOL CHttpNewsManager::Utf8ToAnsi ( const char* pszUtf8, char* pszAnsi, int nSize )
{
	if ( pszUtf8 && pszAnsi )
	{
		WCHAR wszBuf[1024] = { 0 } ;
		if ( MultiByteToWideChar ( CP_UTF8, 0, pszUtf8, -1, wszBuf, 1024 ) )
		{
			if ( WideCharToMultiByte ( CP_ACP, 0, wszBuf, -1, pszAnsi, nSize, NULL, NULL ) )
				return TRUE ;
		}
		GetLastError () ;
	}
	return FALSE ;
}

BOOL CHttpNewsManager::GetNews ( const char* pszUrl, NewsItem** ppItems, int* pnCount )
{
	if ( !pszUrl || strlen ( pszUrl ) == 0 )
		return FALSE ;

	std::vector<NewsItem> setItem ;
	std::string strUrl = pszUrl ;
	if ( !m_objDownload.Download ( strUrl ) )
	{
		m_objDownload.Close () ;
		return FALSE ;
	}

	char szFile[MAX_PATH] = { 0 } ;
	char szPath[MAX_PATH] = { 0 } ;
	GetTempPathA ( MAX_PATH, szPath ) ;
	sprintf ( szFile, "%s\\tmpxml%d.xml", szPath, ::GetTickCount () ) ;
	FILE* fp = fopen ( szFile, "wb" ) ;
	if ( !fp )
		return FALSE ;
	fwrite ( m_objDownload.m_pBuf, 1, m_objDownload.m_nSize, fp ) ;
	fclose ( fp ) ;

	TiXmlDocument doc ( szFile ) ;
	if ( !doc.LoadFile () )
	{
		DeleteFileA ( szFile ) ;
		return FALSE ;
	}
	TiXmlHandle hDoc ( &doc ) ;
	TiXmlElement* pRss = hDoc.FirstChildElement ( "rss" ).ToElement () ;
	if ( !pRss )
	{
		DeleteFileA ( szFile ) ;
		return FALSE ;
	}
	TiXmlElement* pChannel = pRss->FirstChildElement ( "channel" ) ;
	if ( !pChannel )
	{
		DeleteFileA ( szFile ) ;
		return FALSE ;
	}
	TiXmlElement* pItem = pChannel->FirstChildElement ( "item" ) ;
	if ( !pItem )
	{
		DeleteFileA ( szFile ) ;
		return FALSE ;
	}

	do
	{
		if ( !pItem->FirstChildElement ( "title" ) || !pItem->FirstChildElement ( "link" )
				|| !pItem->FirstChildElement ( "pubDate" ) )
			break ;

		const char* pszTitle	= pItem->FirstChildElement ( "title" )->FirstChild ()->Value () ;
		const char* pszLink		= pItem->FirstChildElement ( "link" )->FirstChild ()->Value () ;
		const char* pszDate		= pItem->FirstChildElement ( "pubDate" )->FirstChild ()->Value () ;

		char szTitle[100] = { 0 } ;
		char szLink[100] = { 0 } ;
		char szDate[100] = { 0 } ;
		this->Utf8ToAnsi ( pszTitle, szTitle, 100 ) ;
		this->Utf8ToAnsi ( pszLink, szLink, 100 ) ;
		this->Utf8ToAnsi ( pszDate, szDate, 100 ) ;

		bool bAnsi = strlen ( szTitle ) * 3 >= strlen ( pszTitle ) * 2 ;

		NewsItem item ;
		strcpy ( item.szTitle, bAnsi ? szTitle : pszTitle ) ;
		strcpy ( item.szLink, bAnsi ? szLink : pszLink ) ;
		strcpy ( item.szDate, bAnsi ? szDate : pszDate ) ;
		setItem.push_back ( item ) ;

		pItem = pItem->NextSiblingElement () ;
	}
	while ( pItem ) ;

	DeleteFileA ( szFile ) ;
	*pnCount = setItem.size () ;
	m_pItems = new ( std::nothrow ) NewsItem[*pnCount] ;
	if ( !m_pItems )
		return FALSE ;
	*ppItems = m_pItems ;
	for ( int i = 0; i < *pnCount; i++ )
		( *ppItems )[i] = setItem[i] ;
	return TRUE ;
}
