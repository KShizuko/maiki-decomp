#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <assert.h>
#include <string.h>
#include "CppUnitTest.h"
#include "define.h"
#include "LinkCipher.h"
#include "SSocket.h"
#include "NetConnect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
class CCipher
{
public:
	explicit CCipher(CLinkCipher* p) : m_p(p)	{ Assert::IsNotNull(p); }
	~CCipher()	{ m_p->Release(); }
	CLinkCipher* operator->()	{ return m_p; }
private:
	CCipher(const CCipher&);
	CLinkCipher*	m_p;
};
CLinkCipher* ServerCipher()	{ return CLinkCipher::CreateNew(LOGIN_KEY1, LOGIN_KEY2); }
CLinkCipher* PeerCipher()	{ return CLinkCipher::CreateNew(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E); }

void Table(unsigned char fst, unsigned char a, unsigned char b, unsigned char c, unsigned char* pTable)
{
	unsigned char n = fst;
	for(int i = 0; i < 256; i++)
	{
		pTable[i] = n;
		n = (unsigned char)((a*n*n + b*n + c) & 0xFF);
	}
}

void ClientStream(unsigned char* pOut, int nLen)
{
	unsigned char t1[256], t2[256];
	Table(0x9A, 0x2A, 0xCD, 0x37, t1);
	Table(0x7E, 0x63, 0x2F, 0x30, t2);
	for(int i = 0; i < nLen; i++)
	{
		int lo = i & 0xFF, hi = (i >> 8) & 0xFF;
		unsigned char b = 0;
		b ^= t1[lo];
		b = (unsigned char)(b + (t1[lo] ^ t2[lo]));
		b ^= t2[hi];
		b = (unsigned char)(b + (t1[hi] & t2[hi]));
		pOut[i] = (unsigned char)((b >> 4) | (b << 4));
	}
}

const int	STREAM_LEN	= 256*3 + 17;

class CFakeSocket : public IServerSocket
{
public:
	CFakeSocket(DWORD dwIP) : m_dwIP(dwIP), m_pId(NULL), m_nReleased(0) {}
	virtual DWORD	GetPeerIP	()					{ return m_dwIP; }
	virtual void	SetIDPtr	(short* pIdSocket)	{ m_pId = pIdSocket; }
	virtual void	Release		()					{ m_nReleased++; }
	DWORD	m_dwIP;
	short*	m_pId;
	int		m_nReleased;
};
}

TEST_CLASS(ServerSocketCipherTests)
{
public:
	TEST_METHOD(ServerStreamIsTheClients)
	{
		unsigned char expect[STREAM_LEN], buf[STREAM_LEN];
		ClientStream(expect, STREAM_LEN);
		memset(buf, 0, sizeof(buf));
		CCipher cServer(ServerCipher());
		cServer->Encrypt(buf, STREAM_LEN);
		Assert::AreEqual(0, memcmp(expect, buf, STREAM_LEN));
	}

	TEST_METHOD(PeerStreamIsTheServers)
	{
		unsigned char a[STREAM_LEN], b[STREAM_LEN];
		memset(a, 0, sizeof(a));
		memset(b, 0, sizeof(b));
		CCipher cServer(ServerCipher());
		CCipher cPeer(PeerCipher());
		cServer->Encrypt(a, STREAM_LEN);
		cPeer->Encrypt(b, STREAM_LEN);
		Assert::AreEqual(0, memcmp(a, b, STREAM_LEN));
	}

	TEST_METHOD(RoundTripInPieces)
	{
		unsigned char plain[STREAM_LEN], buf[STREAM_LEN];
		for(int i = 0; i < STREAM_LEN; i++)
			plain[i] = (unsigned char)(i*7 + 3);
		memcpy(buf, plain, sizeof(buf));
		CCipher cSend(PeerCipher());
		cSend->Encrypt(buf, STREAM_LEN);
		Assert::AreNotEqual(0, memcmp(plain, buf, STREAM_LEN));
		CCipher cRecv(ServerCipher());
		int nDone = 0, nPiece = 1;
		while(nDone < STREAM_LEN)
		{
			int n = min(nPiece, STREAM_LEN - nDone);
			cRecv->Decrypt(buf + nDone, n);
			nDone += n;
			nPiece = nPiece*3 + 1;
		}
		Assert::AreEqual(0, memcmp(plain, buf, STREAM_LEN));
	}

	TEST_METHOD(ServerToPeer)
	{
		unsigned char plain[600], buf[600];
		for(int i = 0; i < 600; i++)
			plain[i] = (unsigned char)(i*13 + 1);
		memcpy(buf, plain, sizeof(buf));
		CCipher cSend(ServerCipher());
		cSend->Encrypt(buf, 300);
		cSend->Encrypt(buf + 300, 300);
		CCipher cRecv(PeerCipher());
		cRecv->Decrypt(buf, 600);
		Assert::AreEqual(0, memcmp(plain, buf, 600));
	}

	TEST_METHOD(ChangeCodeAtBothEnds)
	{
		const DWORD dwKey = 0x12345678;
		unsigned char plain[600], buf[600], first[600];
		for(int i = 0; i < 600; i++)
			plain[i] = (unsigned char)(i ^ 0x5A);
		memcpy(first, plain, sizeof(first));
		CCipher cFirst(PeerCipher());
		cFirst->Encrypt(first, 600);
		memcpy(buf, plain, sizeof(buf));
		CCipher cSend(PeerCipher());
		cSend->ChangeCode(dwKey);
		cSend->Encrypt(buf, 600);
		Assert::AreNotEqual(0, memcmp(first, buf, 600));
		CCipher cRecv(ServerCipher());
		cRecv->ChangeCode(dwKey);
		cRecv->Decrypt(buf, 600);
		Assert::AreEqual(0, memcmp(plain, buf, 600));
	}
};

TEST_CLASS(NetConnectTests)
{
public:
	TEST_METHOD(AddFindRemove)
	{
		CFakeSocket s1(0x0100007F), s2(0x0200007F), s3(0x0300007F);
		{
			CNetConnect cTable;
			Assert::IsTrue(cTable.Init(3));
			Assert::AreEqual(0, cTable.GetCount());
			Assert::AreEqual((int)0, (int)cTable.Add(&s1, MSGPORT_WORLD));
			Assert::AreEqual((int)1, (int)cTable.Add(&s2, MSGPORT_WORLD));
			Assert::AreEqual(2, cTable.GetCount());
			CONNECT* p = cTable.Find(1);
			Assert::IsNotNull(p);
			Assert::IsTrue(p->pSocket == &s2);
			Assert::AreEqual((DWORD)MSGPORT_WORLD, (DWORD)p->idProcess);
			Assert::AreEqual((DWORD)0x0200007F, p->dwPeerIP);
			Assert::AreEqual((int)1, (int)p->idSocket);
			Assert::IsFalse(p->bNetBreak);
			Assert::IsTrue(s2.m_pId == &p->idSocket);
			Assert::IsNull(cTable.Find(2));
			Assert::IsNull(cTable.GetSocket(2));

			cTable.Remove(0);
			Assert::AreEqual(1, s1.m_nReleased);
			p = cTable.Find(0);
			Assert::IsNull((void*)p->pSocket);
			Assert::AreEqual((int)SOCKET_NONE, (int)p->idSocket);
			Assert::AreEqual((DWORD)PROCESS_NONE, (DWORD)p->idProcess);
			Assert::AreEqual(0, cTable.FindFree());
			Assert::AreEqual((int)0, (int)cTable.Add(&s3, MSGPORT_WORLD));
			Assert::AreEqual(2, cTable.GetCount());
		}
		Assert::AreEqual(1, s2.m_nReleased);
		Assert::AreEqual(1, s3.m_nReleased);
	}

	TEST_METHOD(NetBreakFlag)
	{
		CFakeSocket s1(1);
		CNetConnect cTable;
		Assert::IsTrue(cTable.Init(2));
		Assert::AreEqual((int)0, (int)cTable.Add(&s1, MSGPORT_WORLD));
		Assert::IsFalse(cTable.IsNetBreakFlag(0));
		cTable.SetNetBreakFlag(0);
		Assert::IsTrue(cTable.IsNetBreakFlag(0));
		Assert::IsTrue(cTable.IsNetBreakFlag(1));
		cTable.Remove(0);
		Assert::IsTrue(cTable.IsNetBreakFlag(0));
		cTable.SetNetBreakFlag(0);
		Assert::IsFalse(cTable.Find(0)->bNetBreak);
	}
};
