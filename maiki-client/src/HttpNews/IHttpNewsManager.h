#ifndef _IHTTPNEWSMANAGER_H_
#define _IHTTPNEWSMANAGER_H_

#ifdef	HTTPNEWS_EXPORTS
#define HTTPNEWS_API __declspec ( dllexport )
#else
#define HTTPNEWS_API __declspec ( dllimport )
#endif

struct NewsItem
{
	char	szTitle	[ 100 ] ;
	char	szLink	[ 100 ] ;
	char	szDate	[ 100 ] ;
};

class IHttpNewsManager
{
public:
	virtual void	Destroy		( void ) = 0;
	virtual int		Release		( void ) = 0;
	virtual BOOL	GetNews		( const char* pszUrl, NewsItem** ppItems, int* pnCount ) = 0;
};

extern "C" HTTPNEWS_API IHttpNewsManager*	CreateHttpNewsManager	( void );
extern "C" HTTPNEWS_API IHttpNewsManager*	QueryHttpNewsManager	( void );

typedef IHttpNewsManager* ( *QUERYHTTPNEWSMANAGER ) ( void ) ;

#endif
