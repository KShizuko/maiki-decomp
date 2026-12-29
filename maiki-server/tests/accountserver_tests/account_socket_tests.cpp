#include "StdAfx.h"
#include "CppUnitTest.h"
#include "logfile.h"
#include "typedef.h"
#include "AllHeads.h"
#include "ServerSocket.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	void Fill(unsigned char* p, int n)		{ for(int i = 0; i < n; i++) p[i] = (unsigned char)(i * 37 + 11); }
	void Frame(unsigned char* p, unsigned short nSize, unsigned short nType)	{ Fill(p, nSize); *(unsigned short*)p = nSize; *(unsigned short*)(p + 2) = nType; }
}

TEST_CLASS(AccountSocketTests)
{
public:
	TEST_METHOD(PointKeysAreMsgServersClassA)
	{
		CLinkCipher* pOurs = CLinkCipher::CreateNew(POINT_KEY1, POINT_KEY2);
		CLinkCipher* pTheirs = CLinkCipher::CreateNew(0xEA, 0xFD, 0x59, 0x07, 0x35, 0x0C, 0x0D, 0xC1);
		unsigned char a[600], b[600], plain[600];
		Fill(plain, 600);
		memcpy(a, plain, 600);
		memcpy(b, plain, 600);
		pOurs->Encrypt(a, 600);
		pTheirs->Encrypt(b, 600);
		Assert::AreEqual(0, memcmp(a, b, 600));
		Assert::AreNotEqual(0, memcmp(a, plain, 600));
		CLinkCipher* pTheirsRecv = CLinkCipher::CreateNew(0xEA, 0xFD, 0x59, 0x07, 0x35, 0x0C, 0x0D, 0xC1);
		pTheirsRecv->Decrypt(a, 600);
		Assert::AreEqual(0, memcmp(a, plain, 600));
		pOurs->Release(); pTheirs->Release(); pTheirsRecv->Release();
	}
	TEST_METHOD(AccountKeysAreTheClientsClassB)
	{
		CLinkCipher* pOurs = CLinkCipher::CreateNew(ACCOUNT_KEY1, ACCOUNT_KEY2);
		CLinkCipher* pClient = CLinkCipher::CreateNew(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E);
		unsigned char a[600], b[600];
		Fill(a, 600);
		memcpy(b, a, 600);
		pOurs->Encrypt(a, 600);
		pClient->Encrypt(b, 600);
		Assert::AreEqual(0, memcmp(a, b, 600));
		pOurs->Release(); pClient->Release();
		Assert::AreEqual(0x896035F4ul, (unsigned long)ACCOUNT_KEY1);
		Assert::AreEqual(0x8E82D1BDul, (unsigned long)ACCOUNT_KEY2);
	}
	TEST_METHOD(PeekOnACloneDoesNotMoveTheCounter)
	{
		CLinkCipher* pClient = CLinkCipher::CreateNew(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E);
		CLinkCipher* pRecv = CLinkCipher::CreateNew(ACCOUNT_KEY1, ACCOUNT_KEY2);
		unsigned char m1[52], m2[28], w1[52], w2[28];
		Frame(m1, 52, 1051);
		Frame(m2, 28, 1052);
		memcpy(w1, m1, 52);
		memcpy(w2, m2, 28);
		pClient->Encrypt(w1, 52);
		pClient->Encrypt(w2, 28);
		for(int k = 0; k < 2; k++)
		{
			unsigned char* w = k ? w2 : w1;
			unsigned char* m = k ? m2 : m1;
			int n = k ? 28 : 52;
			unsigned short nSize = *(unsigned short*)w;
			CLinkCipher* pPeek = pRecv->Clone();
			pPeek->Decrypt((unsigned char*)&nSize, 2);
			pPeek->Release();
			Assert::AreEqual(n, (int)nSize);
			pRecv->Decrypt(w, nSize);
			Assert::AreEqual(0, memcmp(w, m, n));
		}
		pClient->Release(); pRecv->Release();
	}
	TEST_METHOD(BothSocketsInstantiate)
	{
		CServerSocket<ACCOUNT_KEY1, ACCOUNT_KEY2> sockClient;
		CServerSocket<POINT_KEY1, POINT_KEY2> sockPoint;
		Assert::IsFalse(sockClient.IsOpen());
		Assert::IsFalse(sockPoint.IsOpen());
		Assert::IsTrue(sockClient.Socket() == INVALID_SOCKET);
	}
};
