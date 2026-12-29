#include "StdAfx.h"
#include "CppUnitTest.h"
#include <stdio.h>
#include <string.h>
#include "ServerSetting.h"
#include "Digest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	void	SettingOutPath(char* szPath, const char* pszName)
	{
		strcpy(szPath, __FILE__);
		char* p = strrchr(szPath, '\\');
		strcpy(p ? p+1 : szPath, "out");
		::CreateDirectoryA(szPath, NULL);
		strcat(szPath, "\\");
		strcat(szPath, pszName);
		::CreateDirectoryA(szPath, NULL);
	}

	void	WriteTestFile(const char* pszName, const void* pData, int nSize)
	{
		FILE* fp = fopen(pszName, "wb");
		Assert::IsNotNull(fp);
		if(nSize)
			fwrite(pData, 1, nSize, fp);
		fclose(fp);
	}

	void	WriteTestText(const char* pszName, const char* pszText)		{ WriteTestFile(pszName, pszText, strlen(pszText)); }

	class CSettingFolder
	{
	public:
		CSettingFolder(const char* pszName)
		{
			::GetCurrentDirectoryA(MAX_PATH, m_szOld);
			char szDir[MAX_PATH];
			SettingOutPath(szDir, pszName);
			::SetCurrentDirectoryA(szDir);
			::DeleteFileA("shell.dat");
			::DeleteFileA("gameserver.cfg");
			::DeleteFileA("port.dat");
		}
		~CSettingFolder()	{ ::SetCurrentDirectoryA(m_szOld); }
	private:
		char	m_szOld[MAX_PATH];
	};

	SERVER_SETTING*	Setting()		{ return (SERVER_SETTING*)GetServerSetting(); }
}

TEST_CLASS(ServerSettingTests)
{
public:
	TEST_METHOD(GetServerSettingIsOneBlock)
	{
		Assert::IsTrue(GetServerSetting() == GetServerSetting());
		Assert::IsNotNull(GetServerSetting());
	}

	TEST_METHOD(GetSettingKeyIsSignedModulo)
	{
		const unsigned char* p = (const unsigned char*)GetSettingKey(0);
		Assert::AreEqual(0xB0, (int)p[0]);
		Assert::AreEqual(0xB5, (int)p[1]);
		Assert::AreEqual(0x7B, (int)p[2]);
		Assert::AreEqual(0xE3, (int)p[3]);
		Assert::IsTrue(GetSettingKey(256) == GetSettingKey(0));
		Assert::IsTrue(GetSettingKey(257) == GetSettingKey(1));
		Assert::IsTrue(GetSettingKey(-1) == GetSettingKey(0) - 1);
	}

	TEST_METHOD(ReadsGameServerCfgAndPortWithoutShellDat)
	{
		CSettingFolder folder("setting_cfg");
		WriteTestText("gameserver.cfg", "801 802 803 804 805 806 800 7 \nlocalhost dbuser dbpass dbname\n");
		WriteTestText("port.dat", "5830");
		Assert::IsTrue(LoadServerSetting());
		for(int i = 1; i <= 6; i++)
			Assert::AreEqual((DWORD)(800 + i), Setting()->setMaxPlayer[i]);
		Assert::AreEqual((DWORD)800, Setting()->setMaxPlayer[0]);
		Assert::AreEqual("localhost", Setting()->szDbServer);
		Assert::AreEqual("dbuser", Setting()->szDbUser);
		Assert::AreEqual("dbpass", Setting()->szDbPassword);
		Assert::AreEqual("dbname", Setting()->szDbName);
		Assert::AreEqual(5830, Setting()->nListenPort);
	}

	TEST_METHOD(ListenPortIsBounded)
	{
		CSettingFolder folder("setting_port");
		const char* setIn[]		= { "5820", "5840", "5819", "5841", "0" };
		const int	setOut[]	= { 5820, 5840, 5816, 5816, 5816 };
		for(int i = 0; i < 5; i++)
		{
			WriteTestText("port.dat", setIn[i]);
			Assert::IsTrue(LoadServerSetting());
			Assert::AreEqual(setOut[i], Setting()->nListenPort);
		}
		::DeleteFileA("port.dat");
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual(5816, Setting()->nListenPort);
	}

	TEST_METHOD(ShortGameServerCfgFails)
	{
		CSettingFolder folder("setting_short");
		WriteTestText("port.dat", "5825");
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual(5825, Setting()->nListenPort);

		WriteTestText("port.dat", "5835");
		WriteTestText("gameserver.cfg", "1 2 3 4 5 6 7\n");
		Assert::IsFalse(LoadServerSetting());
		Assert::AreEqual(5825, Setting()->nListenPort);

		WriteTestText("gameserver.cfg", "1 2 3 4 5 6 7 8 \nhost user pass\n");
		Assert::IsFalse(LoadServerSetting());
		Assert::AreEqual(5825, Setting()->nListenPort);
	}

	TEST_METHOD(ShellDatFillsItsPart)
	{
		CSettingFolder folder("setting_shelldat");
		WriteTestText("gameserver.cfg", "1 2 3 4 5 6 7 8 \nhost user pass name\n");
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual((DWORD)7, Setting()->setMaxPlayer[0]);
		::DeleteFileA("gameserver.cfg");

		unsigned char buf[0x48];
		memset(buf, 0, sizeof(buf));
		strcpy((char*)buf + 0x00, "127.0.0.1");
		strcpy((char*)buf + 0x10, "TestServer");
		strcpy((char*)buf + 0x20, "login");
		strcpy((char*)buf + 0x30, "secret");
		*(int*)(buf + 0x40) = 9958;
		*(int*)(buf + 0x44) = 0x11111111;
		unsigned char key[16];
		memcpy(key, GetSettingKey(0), sizeof(key));
		EncryptBlocks(key, buf, 9);
		Assert::AreNotEqual(0, memcmp(buf, "127.0.0.1", 10));
		WriteTestFile("shell.dat", buf, sizeof(buf));
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual("127.0.0.1", Setting()->szAccountIP);
		Assert::AreEqual("TestServer", Setting()->szServerName);
		Assert::AreEqual("login", Setting()->szLoginName);
		Assert::AreEqual("secret", Setting()->szPassword);
		Assert::AreEqual(9958, Setting()->nAccountPort);
		Assert::AreEqual((char)0, Setting()->szDbServer[0]);
		Assert::AreEqual((DWORD)0, Setting()->setMaxPlayer[0]);
		Assert::IsTrue(Setting()->bShellDat);
		Assert::AreEqual(5816, Setting()->nListenPort);

		WriteTestFile("shell.dat", buf, 0);
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual((char)0, Setting()->szServerName[0]);
		Assert::IsFalse(Setting()->bShellDat);
		::DeleteFileA("shell.dat");
	}

	TEST_METHOD(ShellIniStandsInForShellDat)
	{
		CSettingFolder folder("setting_shellini");
		WriteTestText("shell.ini", "; a comment\r\n[Database]\r\nDB_PW=other\r\n[AccountServer]\r\nACCOUNT_IP=127.100.200.255\r\nACCOUNT_PORT=9865\r\nSERVERNAME=Plain\r\nLOGINNAME=plainlogin\r\nPASSWORD=plainpw\r\n");
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual("127.100.200.255", Setting()->szAccountIP);
		Assert::AreEqual("Plain", Setting()->szServerName);
		Assert::AreEqual("plainlogin", Setting()->szLoginName);
		Assert::AreEqual("plainpw", Setting()->szPassword);
		Assert::AreEqual(9865, Setting()->nAccountPort);

		unsigned char buf[0x48];
		memset(buf, 0, sizeof(buf));
		strcpy((char*)buf + 0x00, "127.0.0.1");
		strcpy((char*)buf + 0x10, "FromDat");
		*(int*)(buf + 0x40) = 9958;
		unsigned char key[16];
		memcpy(key, GetSettingKey(0), sizeof(key));
		EncryptBlocks(key, buf, 9);
		WriteTestFile("shell.dat", buf, sizeof(buf));
		Assert::IsTrue(LoadServerSetting());
		Assert::AreEqual("127.0.0.1", Setting()->szAccountIP);
		Assert::AreEqual("FromDat", Setting()->szServerName);
		Assert::AreEqual(9958, Setting()->nAccountPort);
		::DeleteFileA("shell.dat");
		::DeleteFileA("shell.ini");
	}
};
