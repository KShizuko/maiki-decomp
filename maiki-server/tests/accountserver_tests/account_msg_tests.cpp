#include "StdAfx.h"
#include "CppUnitTest.h"
#include <stddef.h>
#include <stdlib.h>
#include "MsgAccount.h"
#include "MsgConnect.h"
#include "MsgLogin.h"
#include "MsgFee.h"
#include "MsgAccountSeed.h"
#include "RC5_321216.h"
#include "typedef.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(CMsgAccount::MSG_Info) == 52, "");
static_assert(offsetof(CMsgAccount::MSG_Info, szAccount) == 0x04 && offsetof(CMsgAccount::MSG_Info, szPassword) == 0x14
			&& offsetof(CMsgAccount::MSG_Info, szServer) == 0x24, "");
static_assert(sizeof(CMsgConnect::MSG_Info) == 28, "");
static_assert(offsetof(CMsgConnect::MSG_Info, idAccount) == 0x04 && offsetof(CMsgConnect::MSG_Info, dwData) == 0x08
			&& offsetof(CMsgConnect::MSG_Info, szInfo) == 0x0C, "");
static_assert(sizeof(CMsgLogin::MSG_Info) == 32, "");
static_assert(offsetof(CMsgLogin::MSG_Info, dwCheckData) == 0x08 && offsetof(CMsgLogin::MSG_Info, usVersion) == 0x0C
			&& offsetof(CMsgLogin::MSG_Info, szUserName) == 0x0E, "");
static_assert(sizeof(CMsgFee::MSG_Info) == 12, "");
static_assert(offsetof(CMsgFee::MSG_Info, ucType) == 0x08, "");
static_assert(sizeof(CMsgAccountSeed::MSG_Info) == 8, "");
static_assert(offsetof(CMsgAccountSeed::MSG_Info, dwSeed) == 0x04, "");
static_assert(_MSG_ACCOUNTSEED == 1059 && _MSG_GAMESERVER == 1099 && _MSG_ACCOUNT == 1051 && _MSG_CONNECT == 1052
			&& _MSG_LOGIN == 1002 && _MSG_FEE == 1200 && _MSG_QUERYFEE == 1201, "");

namespace
{
	struct CLcg
	{
		unsigned long	m_ulState;
		explicit CLcg(unsigned long ulSeed) : m_ulState(ulSeed) {}
		int		Next()		{ m_ulState = m_ulState * 214013ul + 2531011ul; return (int)((m_ulState >> 16) & 0x7FFF); }
	};
}

TEST_CLASS(AccountMsgTests)
{
public:
	TEST_METHOD(AccountBuildsAndParses)
	{
		CMsgAccount msg;
		Assert::IsTrue(msg.Create("alpha", "pw1", "maiki_it") != FALSE);
		Assert::AreEqual((int)_MSG_ACCOUNT, (int)msg.GetType());
		Assert::AreEqual(52, (int)msg.GetSize());
		CMsgAccount back;
		Assert::IsTrue(back.Create(msg.GetBuf(), msg.GetSize()) != FALSE);
		Assert::AreEqual("alpha", back.m_pInfo->szAccount);
		Assert::AreEqual("maiki_it", back.m_pInfo->szServer);
	}
	TEST_METHOD(GameServerLoginIsTaken)
	{
		char buf[56];
		memset(buf, 0, sizeof(buf));
		*(unsigned short*)(buf + 0) = 56;
		*(unsigned short*)(buf + 2) = 1099;
		strcpy(buf + 0x04, "maiki_gate");
		strcpy(buf + 0x14, "maiki_pw");
		strcpy(buf + 0x24, "maiki_it");
		*(unsigned long*)(buf + 0x34) = 5816;
		CMsgAccount msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) != FALSE);
		Assert::AreEqual("maiki_gate", msg.m_pInfo->szAccount);
		Assert::AreEqual("maiki_pw", msg.m_pInfo->szPassword);
		Assert::AreEqual("maiki_it", msg.m_pInfo->szServer);
		*(unsigned short*)(buf + 2) = 1098;
		CMsgAccount bad;
		Assert::IsFalse(bad.Create(buf, sizeof(buf)) != FALSE);
		*(unsigned short*)(buf + 2) = 1099;
		*(unsigned short*)(buf + 0) = 50;
		Assert::IsFalse(bad.Create(buf, sizeof(buf)) != FALSE);
	}
	TEST_METHOD(ConnectAllowAndRefuse)
	{
		CMsgConnect msg;
		Assert::IsTrue(msg.Create(1007, 123456, (char*)"127.0.0.1") != FALSE);
		Assert::AreEqual(28, (int)msg.GetSize());
		Assert::AreEqual((int)_MSG_CONNECT, (int)msg.GetType());
		Assert::AreEqual(1007u, (unsigned)msg.m_pInfo->idAccount);
		Assert::AreEqual(123456ul, (unsigned long)msg.m_pInfo->dwData);
		Assert::AreEqual("127.0.0.1", msg.m_pInfo->szInfo);
		CMsgConnect refuse;
		Assert::IsTrue(refuse.Create(0, 1, (char*)"x") != FALSE);
		Assert::AreEqual(0u, (unsigned)refuse.m_pInfo->idAccount);
		char sz16[17] = "0123456789abcdef";
		Assert::IsFalse(refuse.Create(0, 1, sz16) != FALSE);
	}
	TEST_METHOD(LoginBuildsAndParses)
	{
		CMsgLogin msg;
		Assert::IsTrue(msg.Create(1, 0, (char*)"", 0xC213) != FALSE);
		Assert::AreEqual(32, (int)msg.GetSize());
		CMsgLogin back;
		Assert::IsTrue(back.Create(msg.GetBuf(), msg.GetSize()) != FALSE);
		Assert::AreEqual((int)0xC213, (int)back.m_pInfo->usVersion);
	}
	TEST_METHOD(FeeBuildsAndParses)
	{
		CMsgFee msg;
		Assert::IsTrue(msg.Create(7, 2) != FALSE);
		Assert::AreEqual(12, (int)msg.GetSize());
		CMsgFee back;
		Assert::IsTrue(back.Create(msg.GetBuf(), msg.GetSize()) != FALSE);
		Assert::AreEqual(2, (int)back.m_pInfo->ucType);
	}
	TEST_METHOD(SeedBuildsAndParses)
	{
		CMsgAccountSeed msg;
		Assert::IsTrue(msg.Create(0x12345678) != FALSE);
		Assert::AreEqual(8, (int)msg.GetSize());
		Assert::AreEqual(1059, (int)msg.GetType());
		Assert::AreEqual(0x12345678ul, *(unsigned long*)(msg.GetBuf() + 4));
		CMsgAccountSeed back;
		Assert::IsTrue(back.Create(msg.GetBuf(), msg.GetSize()) != FALSE);
		Assert::AreEqual(0x12345678ul, (unsigned long)back.m_pInfo->dwSeed);
	}
};

TEST_CLASS(AccountRc5AndKeyTests)
{
public:
	TEST_METHOD(RuntimeRandIsTheMicrosoftLcg)
	{
		const unsigned long aSeed[] = { 0, 1, 12345, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x2A3B4C5D };
		for(int s = 0; s < (int)(sizeof(aSeed)/sizeof(aSeed[0])); s++)
		{
			::srand(aSeed[s]);
			CLcg lcg(aSeed[s]);
			for(int i = 0; i < 64; i++)
				Assert::AreEqual(lcg.Next(), ::rand());
		}
	}
	TEST_METHOD(SeedKeyIsTheClients)
	{
		const unsigned long aSeed[] = { 0, 1, 0x7FFFFFFF, 0xFFFFFFFF, 0x5EED1059 };
		for(int s = 0; s < (int)(sizeof(aSeed)/sizeof(aSeed[0])); s++)
		{
			unsigned char key[ACCOUNTSEED_KEYSIZE];
			CMsgAccountSeed::MakeKey(aSeed[s], key);
			CLcg lcg(aSeed[s]);
			for(int i = 0; i < ACCOUNTSEED_KEYSIZE; i++)
				Assert::AreEqual(lcg.Next() & 0xFF, (int)key[i]);
		}
	}
	TEST_METHOD(Rc5PublishedVectors)
	{
		struct { unsigned char key[16]; unsigned char pt[8]; unsigned char ct[8]; } v[] = {
			{ { 0 }, { 0 }, { 0x21,0xA5,0xDB,0xEE, 0x15,0x4B,0x8F,0x6D } },
			{ { 0x91,0x5F,0x46,0x19,0xBE,0x41,0xB2,0x51,0x63,0x55,0xA5,0x01,0x10,0xA9,0xCE,0x91 },
			  { 0x21,0xA5,0xDB,0xEE, 0x15,0x4B,0x8F,0x6D }, { 0xF7,0xC0,0x13,0xAC, 0x5B,0x2B,0x89,0x52 } },
			{ { 0x78,0x33,0x48,0xE7,0x5A,0xEB,0x0F,0x2F,0xD7,0xB1,0x69,0xBB,0x8D,0xC1,0x67,0x87 },
			  { 0xF7,0xC0,0x13,0xAC, 0x5B,0x2B,0x89,0x52 }, { 0x2F,0x42,0xB3,0xB7, 0x03,0x69,0xFC,0x92 } },
		};
		for(int i = 0; i < 3; i++)
		{
			CRc5_321216 rc5;
			rc5.Rc5InitKey(v[i].key);
			unsigned char buf[8];
			memcpy(buf, v[i].pt, 8);
			rc5.Rc5Encrypt(buf, 8);
			Assert::AreEqual(0, memcmp(buf, v[i].ct, 8));
			rc5.Rc5Decrypt(buf, 8);
			Assert::AreEqual(0, memcmp(buf, v[i].pt, 8));
		}
	}
	TEST_METHOD(PasswordRoundTripUnderTheSeedsKey)
	{
		unsigned char key[ACCOUNTSEED_KEYSIZE];
		CMsgAccountSeed::MakeKey(0x5EED1059, key);
		char szPsw[16];
		memset(szPsw, 0, sizeof(szPsw));
		strcpy(szPsw, "secret_pw");
		CRc5_321216 client;
		client.Rc5InitKey(key);
		client.Rc5Encrypt(szPsw, 16);
		Assert::AreNotEqual(0, strncmp(szPsw, "secret_pw", 9));
		char szWire[16];
		memcpy(szWire, szPsw, 16);
		CRc5_321216 server;
		server.Rc5InitKey(key);
		server.Rc5Decrypt(szPsw, 16);
		Assert::AreEqual("secret_pw", szPsw);
		unsigned char keyOther[ACCOUNTSEED_KEYSIZE];
		CMsgAccountSeed::MakeKey(0x5EED105A, keyOther);
		CRc5_321216 wrong;
		wrong.Rc5InitKey(keyOther);
		wrong.Rc5Decrypt(szWire, 16);
		Assert::AreNotEqual(0, strncmp(szWire, "secret_pw", 9));
	}
	TEST_METHOD(ReferenceKeyIsTheImagesInitialBytes)
	{
		const unsigned char image[16] = { 0x3C,0xDC,0xFE,0xE8,0xC4,0x54,0xD6,0x7E,0x16,0xA6,0xF8,0x1A,0xE8,0xD0,0x38,0xBE };
		Assert::AreEqual(0, memcmp(image, RC5PASSWORD_KEY, 16));
	}
};
