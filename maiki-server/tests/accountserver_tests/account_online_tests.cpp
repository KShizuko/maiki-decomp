#include "AllHeads.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(AccountGlobalTests)
{
public:
	TEST_METHOD(SafeCopyBounds)
	{
		char buf[8];
		Assert::IsTrue(SafeCopy(buf, "abc", sizeof(buf)));
		Assert::AreEqual("abc", buf);
		Assert::IsFalse(SafeCopy(buf, "abcdefghij", sizeof(buf)));
		Assert::AreEqual("abcdefg", buf);
	}
	TEST_METHOD(FormatStrCutsTrailingSpaces)
	{
		char buf[16] = "alpha   ";
		FormatStr(buf, sizeof(buf));
		Assert::AreEqual("alpha", buf);
		char full[16];
		memset(full, 'x', sizeof(full));
		FormatStr(full, sizeof(full));
		Assert::AreEqual(15, (int)strlen(full));
	}
	TEST_METHOD(MaskPasswordKeepsLength)
	{
		char mask[17];
		Assert::AreEqual("******", MaskPassword("secret", mask, sizeof(mask)));
		Assert::AreEqual("", MaskPassword("", mask, sizeof(mask)));
		Assert::AreEqual("", MaskPassword(NULL, mask, sizeof(mask)));
		char field[16];
		memset(field, 'p', sizeof(field));
		Assert::AreEqual(16, (int)strlen(MaskPassword(field, mask, sizeof(mask))));
	}
	TEST_METHOD(NewAuthenIdIsNotZero)
	{
		for(int i = 0; i < 100; i++)
			Assert::IsTrue(NewAuthenID(0x0100007F + i) != 0);
	}
};

TEST_CLASS(AccountOnlineTableTests)
{
public:
	TEST_METHOD(AddFeeAndEnd)
	{
		ONLINETABLESIZE = 16;
		POINTFEEINTERVALSECS = 180;
		COnlineTable table(16);
		Assert::IsTrue(table.AddNew(7, 123456, "127.0.0.1", "alpha", "pw1", 6, "maiki_it", 7, "alpha"));
		Assert::AreEqual(1, table.GetPlayerCount());
		Assert::AreEqual(1, table.GetPlayerCount("maiki_it"));
		OBJID idAccount = 0, idFee = 0;
		DWORD nAuthen = 0;
		char szPsw[64], szServer[64], szFee[64], szIP[64];
		Assert::IsTrue(table.GetAttr("alpha", idAccount, szPsw, nAuthen, szServer, szFee, idFee, szIP));
		Assert::AreEqual(7u, (unsigned)idAccount);
		Assert::AreEqual(123456ul, (unsigned long)nAuthen);
		Assert::AreEqual("maiki_it", szServer);
		Assert::IsTrue(table.IsOnline(7));
		Assert::IsTrue(table.StartFee(7, "other_server") < 0);
		Assert::IsTrue(table.StartFee(7, "maiki_it") >= 0);
		Assert::IsTrue(table.PointFee(7, "maiki_it") >= 0);
		Assert::IsTrue(table.EndFee(7, "maiki_it", false) >= 0);
		Assert::IsFalse(table.IsOnline(7));
		Assert::AreEqual(0, table.GetPlayerCount());
	}
	TEST_METHOD(UnknownAccount)
	{
		ONLINETABLESIZE = 16;
		COnlineTable table(16);
		OBJID idAccount = 0, idFee = 0;
		DWORD nAuthen = 0;
		char szPsw[64], szServer[64], szFee[64], szIP[64];
		Assert::IsFalse(table.GetAttr("nobody", idAccount, szPsw, nAuthen, szServer, szFee, idFee, szIP));
		Assert::IsFalse(table.IsOnline(9));
		Assert::AreEqual(-1, table.StartFee(9, "maiki_it"));
		Assert::AreEqual(-1, table.PointFee(9, "maiki_it"));
		Assert::AreEqual(-1, table.EndFee(9, "maiki_it", false));
	}
};
