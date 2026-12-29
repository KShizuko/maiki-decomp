#ifndef _HTTPNEWSMANAGER_H_
#define _HTTPNEWSMANAGER_H_

#include "IHttpNewsManager.h"
#include "HttpClient.h"

extern IHttpNewsManager* g_pHttpNewsManager;

class CHttpNewsManager : public IHttpNewsManager
{
public:
	CHttpNewsManager			( void ) ;
	virtual ~CHttpNewsManager	( void ) ;

	virtual void	Destroy		( void ) ;
	virtual int		Release		( void ) ;
	virtual BOOL	GetNews		( const char* pszUrl, NewsItem** ppItems, int* pnCount ) ;

	BOOL	Utf8ToAnsi		( const char* pszUtf8, char* pszAnsi, int nSize ) ;

	CHttpDownload	m_objDownload;
	NewsItem*		m_pItems;
};

#endif
