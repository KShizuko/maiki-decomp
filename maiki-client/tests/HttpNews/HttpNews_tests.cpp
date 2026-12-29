#pragma warning(disable:4786)
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"
#include "IHttpNewsManager.h"
#include "HttpClient.h"
#include "HttpNewsManager.h"
#include "tinyxml/tinyxml.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

IHttpNewsManager* g_pHttpNewsManager = NULL;

static_assert ( sizeof ( void* ) == 4, "");
static_assert ( sizeof ( NewsItem ) == 0x12C, "");
static_assert ( offsetof ( NewsItem, szLink ) == 0x64, "");
static_assert ( offsetof ( NewsItem, szDate ) == 0xC8, "");

namespace
{
	void SetHeader ( CHttpDownload& obj, const char* pszHeader )
	{
		memset ( obj.m_szHeader, 0, sizeof ( obj.m_szHeader ) ) ;
		strcpy ( obj.m_szHeader, pszHeader ) ;
		obj.m_nHeaderLen	= ( int )strlen ( pszHeader ) ;
		obj.m_nReadPos		= 0 ;
		obj.m_bHeader		= true ;
	}
}

TEST_CLASS(HttpSocketTests)
{
public:
	TEST_METHOD(ConstructorState)
	{
		CHttpSocket sock ;
		Assert::IsTrue ( sock.m_socket == INVALID_SOCKET ) ;
		Assert::IsFalse ( sock.m_bConnect ) ;
		Assert::AreEqual ( 0, sock.m_nUnknown3C ) ;
		Assert::AreEqual ( ( DWORD )10000, sock.m_dwRecvTimeout ) ;
		Assert::AreEqual ( ( DWORD )10000, sock.m_dwSendTimeout ) ;
	}

	TEST_METHOD(NotConnectedRefuses)
	{
		CHttpSocket sock ;
		char szBuf[8] ;
		Assert::AreEqual ( -1, sock.Send ( "x", 1 ) ) ;
		Assert::AreEqual ( -1, sock.Recv ( szBuf, 8 ) ) ;
		sock.m_socket = ( SOCKET )1234 ;
		Assert::AreEqual ( -1, sock.Send ( "x", 1 ) ) ;
		Assert::AreEqual ( -1, sock.Recv ( szBuf, 8 ) ) ;
		sock.Close () ;
		Assert::IsTrue ( sock.m_socket == ( SOCKET )1234 ) ;
		sock.m_socket = INVALID_SOCKET ;
	}

	TEST_METHOD(SetConnectIgnoresItsArgument)
	{
		CHttpSocket sock ;
		sock.SetConnect ( false ) ;
		Assert::IsTrue ( sock.m_bConnect ) ;
		sock.m_bConnect = false ;
	}

	TEST_METHOD(ConnectRefusesBadAddressBeforeAnySocket)
	{
		CHttpSocket sock ;
		UrlInfo info ;
		info.strHost = "" ;
		info.nPort = 80 ;
		Assert::IsFalse ( sock.Connect ( info ) ) ;
		info.strHost = "example" ;
		info.nPort = 0 ;
		Assert::IsFalse ( sock.Connect ( info ) ) ;
		Assert::IsTrue ( sock.m_socket == INVALID_SOCKET ) ;
	}

	TEST_METHOD(LocalHostIsTheOnlyHost)
	{
		Assert::AreEqual ( "localhost", HTTPNEWS_LOCALHOST ) ;
	}
};

TEST_CLASS(HttpDownloadTests)
{
public:
	TEST_METHOD(ConstructorState)
	{
		CHttpDownload obj ;
		Assert::AreEqual ( 80, obj.m_nPort ) ;
		Assert::AreEqual ( -1, obj.m_nHeaderLen ) ;
		Assert::AreEqual ( 0, obj.m_nReadPos ) ;
		Assert::IsFalse ( obj.m_bHeader ) ;
		Assert::IsNull ( obj.m_pSocket ) ;
		Assert::IsNull ( obj.m_pBuf ) ;
		Assert::AreEqual ( 0, obj.m_bAbort ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwConnectTimeout ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwRecvTimeout ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwSendTimeout ) ;
		Assert::AreEqual ( 0, ( int )obj.m_szHeader[0] ) ;
	}

	TEST_METHOD(ParseUrlPlain)
	{
		CHttpDownload obj ;
		std::string strFile, strPath, strHost ;
		int nPort = -5 ;
		Assert::IsTrue ( obj.ParseUrl ( "http://news.example.com/rss/news.xml", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "news.xml", strFile.c_str () ) ;
		Assert::AreEqual ( "rss/news.xml", strPath.c_str () ) ;
		Assert::AreEqual ( "news.example.com", strHost.c_str () ) ;
		Assert::AreEqual ( 80, nPort ) ;
	}

	TEST_METHOD(ParseUrlPortAndShortPath)
	{
		CHttpDownload obj ;
		std::string strFile, strPath, strHost ;
		int nPort = 0 ;
		Assert::IsTrue ( obj.ParseUrl ( "http://127.0.0.1:8080/a.xml", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "a.xml", strFile.c_str () ) ;
		Assert::AreEqual ( "a.xml", strPath.c_str () ) ;
		Assert::AreEqual ( "127.0.0.1", strHost.c_str () ) ;
		Assert::AreEqual ( 8080, nPort ) ;
		Assert::IsTrue ( obj.ParseUrl ( "ftp://h:x/d/f", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( 0, nPort ) ;
		Assert::AreEqual ( "f", strFile.c_str () ) ;
		Assert::AreEqual ( "d/f", strPath.c_str () ) ;
	}

	TEST_METHOD(ParseUrlRefusals)
	{
		CHttpDownload obj ;
		std::string strFile = "keep", strPath = "keep", strHost = "keep" ;
		int nPort = 7 ;
		Assert::IsFalse ( obj.ParseUrl ( "news.example.com/a.xml", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://news.example.com", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://host:81", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://host/", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://host/dir/", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http:///a.xml", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://h:-1/a.xml", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "keep", strFile.c_str () ) ;
		Assert::AreEqual ( "keep", strHost.c_str () ) ;
		Assert::AreEqual ( 7, nPort ) ;
	}

	TEST_METHOD(IsXmlFile)
	{
		CHttpDownload obj ;
		Assert::IsTrue ( obj.IsXmlFile ( "rss/news.xml" ) ) ;
		Assert::IsTrue ( obj.IsXmlFile ( "a.XmL" ) ) ;
		Assert::IsFalse ( obj.IsXmlFile ( ".xml" ) ) ;
		Assert::IsFalse ( obj.IsXmlFile ( "news.xmlx" ) ) ;
		Assert::IsFalse ( obj.IsXmlFile ( "news.htm" ) ) ;
		Assert::IsFalse ( obj.IsXmlFile ( NULL ) ) ;
	}

	TEST_METHOD(BuildRequestPlain)
	{
		CHttpDownload obj ;
		char szBuf[1024] ;
		Assert::IsTrue ( szBuf == obj.BuildRequest ( szBuf, "h", "p/q", NULL, NULL, 0, 0, 0 ) ) ;
		Assert::AreEqual ( "GET /p/q HTTP/1.1\r\nHost: h\r\nAccept: */*\r\n"
			"User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nConnection: close\r\n\r\n", szBuf ) ;
	}

	TEST_METHOD(BuildRequestEveryPart)
	{
		CHttpDownload obj ;
		char szBuf[1024] ;
		obj.BuildRequest ( szBuf, "h", "p", "c=1", "http://r", 100, 200, 0 ) ;
		Assert::AreEqual ( "GET /p HTTP/1.1\r\nHost: h\r\nReferer:http://r\r\nAccept: */*\r\n"
			"User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nConnection: close\r\n"
			"Set Cookie:0c=1\r\nRange: bytes=100-200\r\n\r\n", szBuf ) ;
		obj.BuildRequest ( szBuf, "h", "p", NULL, NULL, 100, 50, 0 ) ;
		Assert::IsNotNull ( strstr ( szBuf, "Range: bytes=100-\r\n\r\n" ) ) ;
	}

	TEST_METHOD(BuildRequestEx)
	{
		CHttpDownload obj ;
		char szBuf[1024] ;
		Assert::IsTrue ( szBuf == obj.BuildRequestEx ( szBuf, "h", "a/b.xml", NULL, "http://h/a", 0, 0, 0 ) ) ;
		Assert::AreEqual ( "GET /a/b.xml HTTP/1.1\r\nHost: h\r\nAccept: */*\r\nReferer: http://h/a\r\n"
			"User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nPragma: no-cache\r\nCache-Control: no-cache\r\n"
			"Connection: close\r\n\r\n", szBuf ) ;
		Assert::IsNull ( obj.BuildRequestEx ( szBuf, "h", "p", NULL, NULL, 0, 0, 0 ) ) ;
		Assert::IsNull ( obj.BuildRequestEx ( szBuf, NULL, "p", NULL, "r", 0, 0, 0 ) ) ;
		Assert::IsNull ( obj.BuildRequestEx ( NULL, "h", "p", NULL, "r", 0, 0, 0 ) ) ;
	}

	TEST_METHOD(ReadHeaderLine)
	{
		CHttpDownload obj ;
		char szLine[256] ;
		Assert::AreEqual ( 0, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		obj.m_pSocket = new CHttpSocket ;
		SetHeader ( obj, "HTTP/1.1 200 OK\r\nA: b\r\n\r\n" ) ;
		Assert::AreEqual ( 17, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( "HTTP/1.1 200 OK\r", szLine ) ;
		Assert::AreEqual ( 6, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( "A: b\r", szLine ) ;
		Assert::AreEqual ( 2, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( "\r", szLine ) ;
		Assert::AreEqual ( -1, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( 0, obj.m_nReadPos ) ;
		Assert::AreEqual ( 4, obj.ReadHeaderLine ( szLine, 4 ) ) ;
		Assert::AreEqual ( "HTT", szLine ) ;
	}

	TEST_METHOD(GetHeaderField)
	{
		CHttpDownload obj ;
		char szValue[30] ;
		Assert::AreEqual ( -1, obj.GetHeaderField ( "Content-Length", szValue, 30 ) ) ;
		Assert::AreEqual ( 0, obj.GetHeaderField ( NULL, szValue, 30 ) ) ;
		SetHeader ( obj, "HTTP/1.1 200 OK\r\nContent-Length: 1234\r\nX: y\r\n\r\n" ) ;
		Assert::AreEqual ( 4, obj.GetHeaderField ( "Content-Length", szValue, 30 ) ) ;
		Assert::AreEqual ( "1234", szValue ) ;
		Assert::AreEqual ( -1, obj.GetHeaderField ( "Missing", szValue, 30 ) ) ;
		Assert::AreEqual ( "", szValue ) ;
		Assert::AreEqual ( 1, obj.GetHeaderField ( "X", szValue, 30 ) ) ;
		Assert::AreEqual ( "y", szValue ) ;
		SetHeader ( obj, "" ) ;
		Assert::AreEqual ( -1, obj.GetHeaderField ( "X", szValue, 30 ) ) ;
	}

	TEST_METHOD(NoConnectionRefuses)
	{
		CHttpDownload obj ;
		Assert::IsFalse ( obj.SendRequest ( "GET / HTTP/1.1\r\n\r\n", 18 ) ) ;
		Assert::IsFalse ( obj.RecvHeader () ) ;
		Assert::AreEqual ( 0, obj.DoDownload () ) ;
		obj.m_pSocket = new CHttpSocket ;
		Assert::IsFalse ( obj.SendRequest ( "GET / HTTP/1.1\r\n\r\n", 18 ) ) ;
	}

	TEST_METHOD(AbortAndClose)
	{
		CHttpDownload obj ;
		obj.Abort () ;
		Assert::AreEqual ( 1, obj.m_bAbort ) ;
		obj.m_pSocket = new CHttpSocket ;
		obj.m_pBuf = new char[8] ;
		SetHeader ( obj, "x" ) ;
		obj.m_nReadPos = 1 ;
		obj.Close () ;
		Assert::IsNull ( obj.m_pSocket ) ;
		Assert::IsNull ( obj.m_pBuf ) ;
		Assert::IsFalse ( obj.m_bHeader ) ;
		Assert::AreEqual ( 0, obj.m_nReadPos ) ;
	}
};

TEST_CLASS(HttpNewsManagerTests)
{
public:
	TEST_METHOD(Utf8ToAnsi)
	{
		CHttpNewsManager* pManager = new CHttpNewsManager ;
		char szBuf[100] ;
		Assert::IsTrue ( pManager->Utf8ToAnsi ( "Plain text", szBuf, 100 ) != FALSE ) ;
		Assert::AreEqual ( "Plain text", szBuf ) ;
		Assert::IsFalse ( pManager->Utf8ToAnsi ( NULL, szBuf, 100 ) != FALSE ) ;
		Assert::IsFalse ( pManager->Utf8ToAnsi ( "x", NULL, 100 ) != FALSE ) ;
		Assert::IsFalse ( pManager->Utf8ToAnsi ( "too long", szBuf, 4 ) != FALSE ) ;
		g_pHttpNewsManager = pManager ;
		pManager->Release () ;
		Assert::IsNull ( g_pHttpNewsManager ) ;
	}

	TEST_METHOD(GetNewsRefusesNoAddress)
	{
		CHttpNewsManager* pManager = new CHttpNewsManager ;
		NewsItem* pItems = NULL ;
		int nCount = -1 ;
		Assert::IsFalse ( pManager->GetNews ( NULL, &pItems, &nCount ) != FALSE ) ;
		Assert::IsFalse ( pManager->GetNews ( "", &pItems, &nCount ) != FALSE ) ;
		Assert::IsNull ( pItems ) ;
		Assert::AreEqual ( -1, nCount ) ;
		pManager->Release () ;
	}

	TEST_METHOD(DestroyFreesTheAnswer)
	{
		CHttpNewsManager* pManager = new CHttpNewsManager ;
		Assert::IsNull ( pManager->m_pItems ) ;
		pManager->m_pItems = new NewsItem[2] ;
		g_pHttpNewsManager = pManager ;
		pManager->Destroy () ;
		Assert::IsNull ( pManager->m_pItems ) ;
		Assert::IsNull ( g_pHttpNewsManager ) ;
		Assert::AreEqual ( 1, pManager->m_objDownload.m_bAbort ) ;
		pManager->Release () ;
	}

	TEST_METHOD(Exports)
	{
		IHttpNewsManager* p1 = QueryHttpNewsManager () ;
		Assert::IsNotNull ( p1 ) ;
		Assert::IsTrue ( p1 == QueryHttpNewsManager () ) ;
		IHttpNewsManager* p2 = CreateHttpNewsManager () ;
		Assert::IsNotNull ( p2 ) ;
		Assert::IsTrue ( p1 != p2 ) ;
		Assert::IsTrue ( p2 == QueryHttpNewsManager () ) ;
		NewsItem* pItems = NULL ;
		int nCount = 0 ;
		Assert::IsFalse ( p2->GetNews ( "", &pItems, &nCount ) != FALSE ) ;
		p2->Destroy () ;
		IHttpNewsManager* p3 = QueryHttpNewsManager () ;
		Assert::IsTrue ( p3 != NULL ) ;
		Assert::AreEqual ( 0, p1->Release () ) ;
		Assert::AreEqual ( 0, p2->Release () ) ;
		p3->Destroy () ;
		Assert::AreEqual ( 0, p3->Release () ) ;
	}
};

static bool ParseXml ( TiXmlDocument& doc, const char* pszXml )
{
	doc.Parse ( pszXml, 0, TIXML_ENCODING_UNKNOWN ) ;
	return !doc.Error () ;
}

TEST_CLASS(TinyXmlTests)
{
public:
	TEST_METHOD(RssDocument)
	{
		const char* pszXml =
			"\xEF\xBB\xBF<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"
			"<!DOCTYPE rss>\r\n"
			"<rss version=\"2.0\">\r\n"
			" <channel>\r\n"
			"  <title>Feed</title>\r\n"
			"  <item>\r\n"
			"   <title>  First \r\n  item  </title>\r\n"
			"   <link>http://localhost/1?a=1&amp;b=2</link>\r\n"
			"   <pubDate>Mon, 01 Dec 2008</pubDate>\r\n"
			"  </item>\r\n"
			"  <item><title><![CDATA[ <b>Second</b> ]]></title><link>l2</link><pubDate>d2</pubDate></item>\r\n"
			" </channel>\r\n"
			"</rss>\r\n" ;
		TiXmlDocument doc ;
		Assert::IsTrue ( ParseXml ( doc, pszXml ) ) ;
		TiXmlHandle hDoc ( &doc ) ;
		TiXmlElement* pRss = hDoc.FirstChildElement ( "rss" ).ToElement () ;
		Assert::IsNotNull ( pRss ) ;
		TiXmlElement* pChannel = pRss->FirstChildElement ( "channel" ) ;
		Assert::IsNotNull ( pChannel ) ;
		TiXmlElement* pItem = pChannel->FirstChildElement ( "item" ) ;
		Assert::IsNotNull ( pItem ) ;
		Assert::AreEqual ( "First item", pItem->FirstChildElement ( "title" )->FirstChild ()->Value () ) ;
		Assert::AreEqual ( "http://localhost/1?a=1&b=2", pItem->FirstChildElement ( "link" )->FirstChild ()->Value () ) ;
		Assert::AreEqual ( "Mon, 01 Dec 2008", pItem->FirstChildElement ( "pubDate" )->FirstChild ()->Value () ) ;
		pItem = pItem->NextSiblingElement () ;
		Assert::IsNotNull ( pItem ) ;
		Assert::AreEqual ( " <b>Second</b> ", pItem->FirstChildElement ( "title" )->FirstChild ()->Value () ) ;
		Assert::IsNull ( pItem->NextSiblingElement () ) ;
		Assert::IsNull ( pChannel->FirstChildElement ( "missing" ) ) ;
		Assert::IsNull ( TiXmlHandle ( NULL ).FirstChildElement ( "rss" ).ToElement () ) ;
		Assert::IsNull ( hDoc.FirstChildElement ( "channel" ).ToElement () ) ;
	}

	TEST_METHOD(Entities)
	{
		TiXmlDocument doc ;
		Assert::IsTrue ( ParseXml ( doc, "<a>&lt;&gt;&quot;&apos;&amp;&#65;&#x42;&#x4E2D;&bogus; x</a>" ) ) ;
		Assert::AreEqual ( "<>\"'&AB-bogus; x", doc.FirstChildElement ( "a" )->FirstChild ()->Value () ) ;
		TiXmlDocument docUtf8 ;
		Assert::IsTrue ( ParseXml ( docUtf8, "<?xml version=\"1.0\" encoding=\"UTF-8\"?><a>&#x4E2D;</a>" ) ) ;
		Assert::AreEqual ( "\xE4\xB8\xAD", docUtf8.FirstChildElement ( "a" )->FirstChild ()->Value () ) ;
		TiXmlDocument docLegacy ;
		Assert::IsTrue ( ParseXml ( docLegacy, "<?xml version=\"1.0\" encoding=\"GB2312\"?><a>&#x41;&#xE9;</a>" ) ) ;
		Assert::AreEqual ( "A\xE9", docLegacy.FirstChildElement ( "a" )->FirstChild ()->Value () ) ;
	}

	TEST_METHOD(ChildrenAsTinyXmlKeepsThem)
	{
		TiXmlDocument doc ;
		Assert::IsTrue ( ParseXml ( doc, "<a><!-- note -->text<b/><c x='1>' y=\"2\"></c>   </a>" ) ) ;
		TiXmlElement* pA = doc.FirstChildElement ( "a" ) ;
		TiXmlNode* pNode = pA->FirstChild () ;
		Assert::AreEqual ( ( int )TiXmlNode::COMMENT, pNode->Type () ) ;
		Assert::AreEqual ( " note ", pNode->Value () ) ;
		pNode = pNode->NextSibling () ;
		Assert::AreEqual ( ( int )TiXmlNode::TEXT, pNode->Type () ) ;
		Assert::AreEqual ( "text", pNode->Value () ) ;
		Assert::IsNotNull ( pA->FirstChildElement ( "b" ) ) ;
		TiXmlElement* pC = pA->FirstChildElement ( "c" ) ;
		Assert::IsNotNull ( pC ) ;
		Assert::IsNull ( pC->FirstChild () ) ;
		Assert::IsNull ( pC->NextSiblingElement () ) ;
		TiXmlDocument docBlank ;
		Assert::IsTrue ( ParseXml ( docBlank, "<a>  \r\n </a>" ) ) ;
		Assert::IsNull ( docBlank.FirstChildElement ( "a" )->FirstChild () ) ;
	}

	TEST_METHOD(Errors)
	{
		static const char* s_pszBad[] =
		{
			"",
			"text only",
			"<a>",
			"<a><b></a>",
			"<a></a >",
			"<a x></a>",
		} ;
		for ( int i = 0; i < sizeof ( s_pszBad ) / sizeof ( s_pszBad[0] ); i++ )
		{
			TiXmlDocument docBad ;
			Assert::IsFalse ( ParseXml ( docBad, s_pszBad[i] ) ) ;
		}
		TiXmlDocument docDeclaration ;
		Assert::IsTrue ( ParseXml ( docDeclaration, "<?xml version=\"1.0\"?>" ) ) ;
		Assert::IsNull ( docDeclaration.FirstChildElement () ) ;
		TiXmlDocument doc ;
		Assert::IsTrue ( ParseXml ( doc, "<a/>trailing text <b/>" ) ) ;
		Assert::IsFalse ( doc.Error () ) ;
		Assert::IsNull ( doc.FirstChildElement ( "b" ) ) ;
	}

	TEST_METHOD(LoadFileMissing)
	{
		TiXmlDocument doc ( "tests\\HttpNews\\fixtures\\no such file.xml" ) ;
		Assert::IsFalse ( doc.LoadFile () ) ;
		Assert::IsTrue ( doc.Error () ) ;
	}
};
