#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "AINpc.h"
#include "ItemData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MonsterNameTypeTests)
{
public:
	TEST_METHOD(BandsByLevelDifference)
	{
		Assert::AreEqual((int)NAME_GREEN, CMonster::GetNameType(13, 10));
		Assert::AreEqual((int)NAME_GREEN, CMonster::GetNameType(100, 1));
		Assert::AreEqual((int)NAME_WHITE, CMonster::GetNameType(12, 10));
		Assert::AreEqual((int)NAME_WHITE, CMonster::GetNameType(10, 10));
		Assert::AreEqual((int)NAME_RED, CMonster::GetNameType(9, 10));
		Assert::AreEqual((int)NAME_RED, CMonster::GetNameType(5, 10));
		Assert::AreEqual((int)NAME_BLACK, CMonster::GetNameType(4, 10));
		Assert::AreEqual((int)NAME_BLACK, CMonster::GetNameType(1, 120));
	}
};

TEST_CLASS(MonsterEquipTableTests)
{
public:
	TEST_METHOD(SixPositionsInOrder)
	{
		static char block[sizeof(CMonster) + 16];
		memset(block, 0, sizeof(block));
		CMonster* pMonster = (CMonster*)block;
		CItem** pp1 = pMonster->GetEquipPtr(ITEMPOSITION_HELMET);
		Assert::IsNotNull(pp1);
		Assert::IsTrue(pMonster->GetEquipPtr(ITEMPOSITION_NECKLACE) == pp1 + 1);
		Assert::IsTrue(pMonster->GetEquipPtr(ITEMPOSITION_ARMOR) == pp1 + 2);
		Assert::IsTrue(pMonster->GetEquipPtr(ITEMPOSITION_WEAPONR) == pp1 + 3);
		Assert::IsTrue(pMonster->GetEquipPtr(ITEMPOSITION_RINGL) == pp1 + 4);
		Assert::IsTrue(pMonster->GetEquipPtr(ITEMPOSITION_SHOES) == pp1 + 5);
		Assert::IsNull(pMonster->GetEquipPtr(0));
		Assert::IsNull(pMonster->GetEquipPtr(ITEMPOSITION_WEAPONL));
		Assert::IsNull(pMonster->GetEquipPtr(ITEMPOSITION_RINGR));
		Assert::IsNull(pMonster->GetEquipPtr(ITEMPOSITION_MOUNT));
		Assert::IsNull(pMonster->GetEquipPtr(12));
		Assert::IsNull(pMonster->CMonster::GetEquipItemByPos(ITEMPOSITION_HELMET));
		Assert::IsNull(pMonster->CMonster::GetEquipItemByPos(ITEMPOSITION_WEAPONL));
	}

	struct WornItem : public CItem
	{
		int		m_nWorn;
		WornItem(int nType) : m_nWorn(nType)	{}
		virtual int	GetInt(ITEMDATA idx)	{ return idx == ITEMDATA_TYPE ? m_nWorn : 0; }
	};
	TEST_METHOD(TheWornItemComesBeforeTheType)
	{
		static char block[sizeof(CMonster) + 16];
		memset(block, 0, sizeof(block));
		CMonster* pMonster = (CMonster*)block;
		WornItem	helmet(110003), armor(130003), weapon(420003);
		*pMonster->GetEquipPtr(ITEMPOSITION_HELMET)		= &helmet;
		*pMonster->GetEquipPtr(ITEMPOSITION_ARMOR)		= &armor;
		*pMonster->GetEquipPtr(ITEMPOSITION_WEAPONR)	= &weapon;
		Assert::AreEqual(110003, pMonster->CMonster::GetHelmetTypeID());
		Assert::AreEqual(130003, pMonster->CMonster::GetArmorTypeID());
		Assert::AreEqual(420003, pMonster->CMonster::GetWeaponRTypeID());
	}
};
