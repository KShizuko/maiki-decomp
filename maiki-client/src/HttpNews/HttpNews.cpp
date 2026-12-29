#pragma warning(disable:4786)
#include <winsock2.h>
#include <windows.h>
#include <new>
#include "HttpNewsManager.h"

IHttpNewsManager* g_pHttpNewsManager = NULL;

BOOL APIENTRY DllMain ( HINSTANCE hModule, DWORD dwReason, LPVOID lpReserved )
{
	return TRUE ;
}

extern "C" HTTPNEWS_API IHttpNewsManager* CreateHttpNewsManager ( void )
{
	g_pHttpNewsManager = new ( std::nothrow ) CHttpNewsManager ;
	return g_pHttpNewsManager ;
}

extern "C" HTTPNEWS_API IHttpNewsManager* QueryHttpNewsManager ( void )
{
	if ( !g_pHttpNewsManager )
		g_pHttpNewsManager = new ( std::nothrow ) CHttpNewsManager ;
	return g_pHttpNewsManager ;
}
