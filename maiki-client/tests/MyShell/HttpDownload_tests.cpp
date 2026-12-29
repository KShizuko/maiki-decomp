#pragma warning(disable:4786)
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <cstddef>
#include "CppUnitTest.h"
#include "HttpDownload.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert ( sizeof ( void* ) == 4, "");

static const size_t VC6_STRING = 0x10 ;
static const size_t STRING_DELTA = sizeof ( std::string ) - VC6_STRING ;
static_assert ( sizeof ( UrlInfo ) == 0x34 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( UrlInfo, nPort ) == 0x30 + 3 * STRING_DELTA, "");
static_assert ( sizeof ( CHttpSocket ) == 0x64 + 4 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_socket ) == 4, "");
static_assert ( offsetof ( CHttpSocket, m_info ) == 8, "");
static_assert ( offsetof ( CHttpSocket, m_nUnknown3C ) == 0x3C + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_bConnect ) == 0x40 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_dwRecvTimeout ) == 0x44 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_dwSendTimeout ) == 0x48 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_strHost ) == 0x4C + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_nPort ) == 0x5C + 4 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpSocket, m_dwUnknown60 ) == 0x60 + 4 * STRING_DELTA, "");
static_assert ( sizeof ( CHttpDownload ) == 0x1060 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_strPath ) == 4, "");
static_assert ( offsetof ( CHttpDownload, m_strFile ) == 0x14 + STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_szHeader ) == 0x24 + 2 * STRING_DELTA, "");
static_assert ( sizeof ( ( ( CHttpDownload* )0 )->m_szHeader ) == 0x1000, "");
static_assert ( offsetof ( CHttpDownload, m_strHost ) == 0x1024 + 2 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_nPort ) == 0x1034 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_nReadPos ) == 0x1038 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_nHeaderLen ) == 0x103C + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_bHeader ) == 0x1040 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_nUnknown1044 ) == 0x1044 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_pSocket ) == 0x1048 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_pBuf ) == 0x104C + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_nSize ) == 0x1050 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_dwConnectTimeout ) == 0x1054 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_dwRecvTimeout ) == 0x1058 + 3 * STRING_DELTA, "");
static_assert ( offsetof ( CHttpDownload, m_dwSendTimeout ) == 0x105C + 3 * STRING_DELTA, "");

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

TEST_CLASS(ExeHttpSocketTests)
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
		Assert::AreEqual ( "localhost", HTTPDOWNLOAD_LOCALHOST ) ;
	}
};

TEST_CLASS(ExeHttpDownloadTests)
{
public:
	TEST_METHOD(ConstructorState)
	{
		CHttpDownload obj ;
		Assert::AreEqual ( 80, obj.m_nPort ) ;
		Assert::AreEqual ( -1, obj.m_nHeaderLen ) ;
		Assert::AreEqual ( 0, obj.m_nReadPos ) ;
		Assert::AreEqual ( 0, obj.m_nUnknown1044 ) ;
		Assert::IsFalse ( obj.m_bHeader ) ;
		Assert::IsNull ( obj.m_pSocket ) ;
		Assert::IsNull ( obj.m_pBuf ) ;
		Assert::AreEqual ( 0, obj.m_nSize ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwConnectTimeout ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwRecvTimeout ) ;
		Assert::AreEqual ( ( DWORD )10000, obj.m_dwSendTimeout ) ;
		Assert::AreEqual ( 0, ( int )obj.m_szHeader[0] ) ;
		Assert::AreEqual ( 0, ( int )obj.m_szHeader[0xFFF] ) ;
	}

	TEST_METHOD(ParseUrlStatusAddress)
	{
		CHttpDownload obj ;
		std::string strFile, strPath, strHost ;
		int nPort = -5 ;
		Assert::IsTrue ( obj.ParseUrl ( "http://localhost:9527/OnlineStatus.txt", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "OnlineStatus.txt", strFile.c_str () ) ;
		Assert::AreEqual ( "OnlineStatus.txt", strPath.c_str () ) ;
		Assert::AreEqual ( "localhost", strHost.c_str () ) ;
		Assert::AreEqual ( 9527, nPort ) ;
	}

	TEST_METHOD(ParseUrlDefaultPortAndLongPath)
	{
		CHttpDownload obj ;
		std::string strFile, strPath, strHost ;
		int nPort = -5 ;
		Assert::IsTrue ( obj.ParseUrl ( "http://list.example/a/b/server.dat", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "server.dat", strFile.c_str () ) ;
		Assert::AreEqual ( "a/b/server.dat", strPath.c_str () ) ;
		Assert::AreEqual ( "list.example", strHost.c_str () ) ;
		Assert::AreEqual ( 80, nPort ) ;
	}

	TEST_METHOD(ParseUrlRefusals)
	{
		CHttpDownload obj ;
		std::string strFile = "kept", strPath, strHost ;
		int nPort = 7 ;
		Assert::IsFalse ( obj.ParseUrl ( "localhost/x.txt", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://localhost", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://localhost:81", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http:///x.txt", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://localhost/", strFile, strPath, strHost, &nPort ) ) ;
		Assert::IsFalse ( obj.ParseUrl ( "http://localhost:-1/x.txt", strFile, strPath, strHost, &nPort ) ) ;
		Assert::AreEqual ( "kept", strFile.c_str () ) ;
		Assert::AreEqual ( 7, nPort ) ;
	}

	TEST_METHOD(BuildRequestPlain)
	{
		CHttpDownload obj ;
		char szBuf[1024] ;
		Assert::IsTrue ( szBuf == obj.BuildRequest ( szBuf, "", "OnlineStatus.txt", NULL, NULL, 0, 0, 0 ) ) ;
		Assert::AreEqual ( "GET /OnlineStatus.txt HTTP/1.1\r\nHost: \r\nAccept: */*\r\n"
			"User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nConnection: close\r\n\r\n", szBuf ) ;
	}

	TEST_METHOD(BuildRequestEveryPart)
	{
		CHttpDownload obj ;
		char szBuf[1024] ;
		obj.BuildRequest ( szBuf, "h", "p", "c", "r", 10, 20, 0 ) ;
		Assert::AreEqual ( "GET /p HTTP/1.1\r\nHost: h\r\nReferer:r\r\nAccept: */*\r\n"
			"User-Agent: Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)\r\nConnection: close\r\nSet Cookie:0c\r\n"
			"Range: bytes=10-20\r\n\r\n", szBuf ) ;
		obj.BuildRequest ( szBuf, "h", "p", NULL, NULL, 10, 5, 0 ) ;
		Assert::IsNotNull ( strstr ( szBuf, "Range: bytes=10-\r\n\r\n" ) ) ;
	}

	TEST_METHOD(ReadHeaderLine)
	{
		CHttpDownload obj ;
		char szLine[256] ;
		obj.m_pSocket = ( CHttpSocket* )1 ;
		SetHeader ( obj, "HTTP/1.1 200 OK\r\nA: b\r\n\r\n" ) ;
		Assert::AreEqual ( 17, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( "HTTP/1.1 200 OK\r", szLine ) ;
		Assert::AreEqual ( 6, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( 2, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( -1, obj.ReadHeaderLine ( szLine, 256 ) ) ;
		Assert::AreEqual ( 0, obj.m_nReadPos ) ;
		Assert::AreEqual ( 0, obj.ReadHeaderLine ( NULL, 256 ) ) ;
		obj.m_pSocket = NULL ;
	}

	TEST_METHOD(GetHeaderField)
	{
		CHttpDownload obj ;
		char szValue[30] ;
		Assert::AreEqual ( -1, obj.GetHeaderField ( "Content-Length", szValue, 30 ) ) ;
		SetHeader ( obj, "HTTP/1.1 200 OK\r\nContent-Length: 1234\r\n\r\n" ) ;
		Assert::AreEqual ( 4, obj.GetHeaderField ( "Content-Length", szValue, 30 ) ) ;
		Assert::AreEqual ( "1234", szValue ) ;
		Assert::AreEqual ( -1, obj.GetHeaderField ( "Server", szValue, 30 ) ) ;
		Assert::AreEqual ( "", szValue ) ;
		Assert::AreEqual ( 0, obj.GetHeaderField ( NULL, szValue, 30 ) ) ;
	}

	TEST_METHOD(RefusalsBeforeAnySocket)
	{
		CHttpDownload obj ;
		Assert::AreEqual ( 0, obj.DoDownload () ) ;
		Assert::IsFalse ( obj.SendRequest ( "x", 1 ) ) ;
		Assert::IsFalse ( obj.RecvHeader () ) ;
		std::vector<std::string> setUrl ;
		Assert::IsFalse ( obj.Connect ( setUrl ) ) ;
		setUrl.push_back ( "not an address" ) ;
		Assert::AreEqual ( 0, obj.Download ( setUrl ) ) ;
		Assert::IsNull ( obj.m_pSocket ) ;
	}
};
