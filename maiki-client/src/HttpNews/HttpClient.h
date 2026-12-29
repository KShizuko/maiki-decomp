#ifndef _HTTPCLIENT_H_
#define _HTTPCLIENT_H_

#pragma warning(disable:4786)
#include <string>
#include <vector>

#define HTTPNEWS_LOCALHOST	"localhost"

struct UrlInfo
{
	std::string	strFile;
	std::string	strPath;
	std::string	strHost;
	int			nPort;
};

class CHttpSocket
{
public:
	CHttpSocket				( void ) ;
	virtual ~CHttpSocket	( void ) ;

	void	SetTimeout		( DWORD dwRecvTimeout, DWORD dwSendTimeout ) ;
	void	Close			( void ) ;
	void	SetConnect		( bool bConnect ) ;
	bool	Connect			( const UrlInfo& info ) ;
	int		Send			( const char* pBuf, int nLen ) ;
	int		Recv			( char* pBuf, int nLen ) ;

	SOCKET		m_socket;
	UrlInfo		m_info;
	int			m_nUnknown3C;
	bool		m_bConnect;
	DWORD		m_dwRecvTimeout;
	DWORD		m_dwSendTimeout;
	std::string	m_strHost;
	int			m_nPort;
	DWORD		m_dwUnknown60;
};

class CHttpDownload
{
public:
	CHttpDownload				( void ) ;
	virtual ~CHttpDownload		( void ) ;

	void	SetTimeout		( DWORD dwConnectTimeout, DWORD dwRecvTimeout, DWORD dwSendTimeout ) ;
	bool	Connect			( const std::vector<std::string>& setUrl ) ;
	char*	BuildRequestEx	( char* pszBuf, const char* pszHost, const char* pszPath, const char* pszCookie,
								const char* pszReferer, int nFrom, int nTo, int nUnused ) ;
	char*	BuildRequest	( char* pszBuf, const char* pszHost, const char* pszPath, const char* pszCookie,
								const char* pszReferer, int nFrom, int nTo, int nUnused ) ;
	bool	SendRequest		( const char* pszRequest, int nLen ) ;
	bool	RecvHeader		( void ) ;
	int		ReadHeaderLine	( char* pszLine, int nSize ) ;
	int		GetHeaderField	( const char* pszName, char* pszValue, int nSize ) ;
	bool	ParseUrl		( const std::string& strUrl, std::string& strFile, std::string& strPath,
								std::string& strHost, int* pnPort ) ;
	int		Download		( const std::string& strUrl ) ;
	bool	IsXmlFile		( const char* pszPath ) ;
	int		DoDownload		( void ) ;
	void	Abort			( void ) ;
	void	Close			( void ) ;

	std::string		m_strPath;
	std::string		m_strFile;
	char			m_szHeader[0x1000];
	std::string		m_strHost;
	int				m_nPort;
	int				m_nReadPos;
	int				m_nHeaderLen;
	bool			m_bHeader;
	int				m_nUnknown1044;
	CHttpSocket*	m_pSocket;
	char*			m_pBuf;
	int				m_nSize;
	DWORD			m_dwConnectTimeout;
	DWORD			m_dwRecvTimeout;
	DWORD			m_dwSendTimeout;
	int				m_bAbort;
};

#endif
