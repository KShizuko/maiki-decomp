#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "CppUnitTest.h"

#include "VariableSet.h"
#include "AdNpcSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(VariableSetTests)
{
public:
	TEST_METHOD(AnAbsentPairReadsZero)
	{
		CVariableSet set;
		Assert::AreEqual(0, set.GetCoolDown(1001, 9));
	}
	TEST_METHOD(SetReplacesAndInserts)
	{
		CVariableSet set;
		Assert::IsTrue(set.SetCoolDown(1001, 9, 5));
		Assert::IsTrue(set.SetCoolDown(1001, 9, -3));
		Assert::AreEqual(-3, set.GetCoolDown(1001, 9));
		Assert::AreEqual(0, set.GetCoolDown(1001, 8));
		Assert::AreEqual(0, set.GetCoolDown(1002, 9));
	}
	TEST_METHOD(AddRaisesOrInserts)
	{
		CVariableSet set;
		Assert::IsTrue(set.AddCoolDown(1001, 3, 1));
		Assert::IsTrue(set.AddCoolDown(1001, 3, 1));
		Assert::IsTrue(set.AddCoolDown(1001, 3, 5));
		Assert::AreEqual(7, set.GetCoolDown(1001, 3));
	}
	TEST_METHOD(KeysCompareUnsigned)
	{
		CVariableSet set;
		set.SetCoolDown(1001, 0xFFFFFFFF, 11);
		set.SetCoolDown(1001, 0, 22);
		Assert::AreEqual(11, set.GetCoolDown(1001, 0xFFFFFFFF));
		Assert::AreEqual(22, set.GetCoolDown(1001, 0));
	}
};

TEST_CLASS(AdNpcSetTests)
{
public:
	TEST_METHOD(GetByIndexIsBounded)
	{
		CAdNpcSet set;
		Assert::AreEqual((OBJID)ID_NONE, set.GetByIndex(0));
		set.AddNpc(50001);
		set.AddNpc(50002);
		Assert::AreEqual(2, set.GetAmount());
		Assert::AreEqual((OBJID)50001, set.GetByIndex(0));
		Assert::AreEqual((OBJID)50002, set.GetByIndex(1));
		Assert::AreEqual((OBJID)ID_NONE, set.GetByIndex(2));
		Assert::AreEqual((OBJID)ID_NONE, set.GetByIndex(-1));
	}
	TEST_METHOD(AddNpcKeepsOneOfEach)
	{
		CAdNpcSet set;
		set.AddNpc(50001);
		set.AddNpc(50002);
		set.AddNpc(50001);
		Assert::AreEqual(2, set.GetAmount());
		Assert::AreEqual((OBJID)50002, set.GetByIndex(1));
	}
};
