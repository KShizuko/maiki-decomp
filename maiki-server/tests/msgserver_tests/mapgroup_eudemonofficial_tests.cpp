#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "EudemonOfficial.h"
#include "UserEudPackage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CEudemonOfficialTest : CEudemonOfficial
{
	using CEudemonOfficial::FindEud;
	using CEudemonOfficial::GetOfficialMask;
	using CEudemonOfficial::SetEudRelationship;
	using CEudemonOfficial::UpdateEud;
	using CEudemonOfficial::EraseEud;
	using CEudemonOfficial::FindOfficial2;
	using CEudemonOfficial::EraseOfficial;
	using CEudemonOfficial::AddOfficial;
	using CEudemonOfficial::GetJumpWordSum;
	using CEudemonOfficial::SetOfficialAttr;
	using CEudemonOfficial::ResetOfficialAttr;
	using CEudemonOfficial::m_objAttr;
	using CEudemonOfficial::m_nPart41;
	using CEudemonOfficial::m_nPart42;
	using CEudemonOfficial::m_objJumpData;
	using CEudemonOfficial::m_setEud;
	using CEudemonOfficial::m_setOfficial;
	using CEudemonOfficial::m_pOwner;
};

static EUDOFFICIAL_INFO MakeInfo(OBJID id, DWORD dwRelationship, const char* szName)
{
	EUDOFFICIAL_INFO info;
	memset(&info, 0, sizeof(info));
	info.id				= id;
	info.idType			= 1000 + id;
	info.dwRelationship	= dwRelationship;
	strcpy(info.szName, szName);
	return info;
}

TEST_CLASS(EudemonOfficialTests)
{
public:
	TEST_METHOD(ConstructorClearsEverything)
	{
		CEudemonOfficialTest obj;
		Assert::AreEqual(0, obj.GetPart33());
		Assert::AreEqual(0, obj.GetDamageReduction());
		Assert::AreEqual(0, obj.GetDamageAddition());
		Assert::AreEqual(0, obj.GetPart51());
		Assert::AreEqual(0, obj.GetPart41());
		Assert::AreEqual(0, obj.GetPart42());
		Assert::AreEqual(0, obj.GetJumpWordSum());
		Assert::AreEqual(0, (int)obj.QueryJumpData()->usBusinessJumpCount);
		Assert::IsTrue(obj.m_pOwner == NULL);
		Assert::IsTrue(obj.IsRankEnable(1) == NULL);
	}

	TEST_METHOD(OfficialMaskIsTenHexShiftedByType)
	{
		CEudemonOfficialTest obj;
		for(int n = OFFICIALEUD_TYPE_EXP; n < OFFICIALEUD_TYPE_LAST; n++)
			Assert::AreEqual(0x10 << (n - 1), obj.GetOfficialMask(n));
		Assert::AreEqual(0, obj.GetOfficialMask(0));
		Assert::AreEqual(0, obj.GetOfficialMask(OFFICIALEUD_TYPE_LAST));
		Assert::AreEqual(0, obj.GetOfficialMask(-1));
	}

	TEST_METHOD(OfficialTypeIsTheLowestBit)
	{
		CEudemonOfficialTest obj;
		for(int n = OFFICIALEUD_TYPE_EXP; n < OFFICIALEUD_TYPE_LAST; n++)
			Assert::AreEqual(n, obj.GetOfficialType((DWORD)(0x10 << (n - 1))));
		Assert::AreEqual(0, obj.GetOfficialType(0));
		Assert::AreEqual(0, obj.GetOfficialType(0x0F));
		Assert::AreEqual(0, obj.GetOfficialType(0x8000));
		Assert::AreEqual(3, obj.GetOfficialType(0x4040));
		Assert::AreEqual((int)OFFICIALEUD_TYPE_EXP, obj.GetOfficialType(OFFICIALEUD_MASK_ALL));
		Assert::AreEqual(11, obj.GetOfficialType(0x4000 | 0x0F));
	}

	TEST_METHOD(SetOfficialAttrWritesItsOffsets)
	{
		CEudemonOfficialTest obj;
		obj.SetOfficialAttr(1, 11, 12, 13, 14);
		Assert::AreEqual(11, obj.GetPart33());	Assert::AreEqual(12, obj.GetPart16());	Assert::AreEqual(13, obj.GetPart45());	Assert::AreEqual(14, obj.GetPart46());
		obj.SetOfficialAttr(3, 3, 9, 9, 9);
		obj.SetOfficialAttr(4, 40, 9, 9, 9);
		obj.SetOfficialAttr(5, 500, 9, 9, 9);
		Assert::AreEqual(543, obj.GetJumpWordSum());
		obj.SetOfficialAttr(6, 60, 9, 9, 9);	Assert::AreEqual(60, obj.GetDamageReduction());
		obj.SetOfficialAttr(7, 70, 9, 9, 9);	Assert::AreEqual(70, obj.GetDamageAddition());
		obj.SetOfficialAttr(8, 80, 9, 9, 9);	Assert::AreEqual(80, obj.GetPart21());
		obj.SetOfficialAttr(9, 90, 9, 9, 9);	Assert::AreEqual(90, obj.GetPart3());
		obj.SetOfficialAttr(10, 101, 102, 103, 104);
		Assert::AreEqual(101, obj.GetPart14());	Assert::AreEqual(102, obj.GetPart47());	Assert::AreEqual(103, obj.GetPart48());	Assert::AreEqual(104, obj.GetPart39());
		obj.SetOfficialAttr(11, 111, 112, 113, 114);
		Assert::AreEqual(111, obj.GetPart51());	Assert::AreEqual(112, obj.GetPart49());	Assert::AreEqual(112, obj.GetPart50());
		Assert::AreEqual(114, obj.GetPart52());	Assert::AreEqual(113, obj.GetPart41());	Assert::AreEqual(114, obj.GetPart42());
		obj.SetOfficialAttr(2, 1, 1, 1, 1);
		obj.SetOfficialAttr(12, 1, 1, 1, 1);
		Assert::AreEqual(11, obj.GetPart33());
		Assert::AreEqual(0, (int)obj.QueryJumpData()->usType);
		obj.ResetOfficialAttr(11);
		Assert::AreEqual(0, obj.GetPart51());	Assert::AreEqual(0, obj.GetPart50());	Assert::AreEqual(0, obj.GetPart41());	Assert::AreEqual(0, obj.GetPart42());
		Assert::AreEqual(101, obj.GetPart14());
	}

	TEST_METHOD(ResetOfficialAttrTypeTwoKeepsTheBusinessCount)
	{
		CEudemonOfficialTest obj;
		OFFICIALEUD_JUMPDATA* p = obj.QueryJumpData();
		p->usType = 21; p->usData0 = 2; p->usBusinessMax = 3; p->usRegionMax = 4; p->usBusinessJumpCount = 5; p->usRegionJumpCount = 6;
		obj.ResetOfficialAttr(2);
		Assert::AreEqual(0, (int)p->usType);	Assert::AreEqual(0, (int)p->usData0);	Assert::AreEqual(0, (int)p->usBusinessMax);
		Assert::AreEqual(0, (int)p->usRegionMax);	Assert::AreEqual(0, (int)p->usRegionJumpCount);
		Assert::AreEqual(5, (int)p->usBusinessJumpCount);
	}

	TEST_METHOD(RankEnableFindsTheFirstOfficialOfTheType)
	{
		CEudemonOfficialTest obj;
		obj.m_setOfficial.push_back(MakeInfo(7, 0x20, "a"));
		obj.m_setOfficial.push_back(MakeInfo(8, 0x4000 | 0x40, "b"));
		obj.m_setOfficial.push_back(MakeInfo(9, 0x4000, "c"));
		Assert::IsTrue(obj.IsRankEnable(11) == &obj.m_setOfficial[1]);
		Assert::IsTrue(obj.IsRankEnable(3) == &obj.m_setOfficial[1]);
		Assert::IsTrue(obj.IsRankEnable(2) == &obj.m_setOfficial[0]);
		Assert::IsTrue(obj.IsRankEnable(10) == NULL);
		Assert::IsTrue(obj.IsRankEnable(0) == NULL);
		Assert::IsTrue(obj.IsRankEnable(12) == NULL);
		Assert::IsTrue(obj.IsOfficialRank(11));
		Assert::IsFalse(obj.IsOfficialRank(1));
		Assert::AreEqual(2, obj.GetOfficialCount());
	}

	TEST_METHOD(FindsAndErases)
	{
		CEudemonOfficialTest obj;
		obj.m_setEud.push_back(MakeInfo(1, 0, "one"));
		obj.m_setEud.push_back(MakeInfo(2, 0, "two"));
		obj.m_setEud.push_back(MakeInfo(3, 0, "three"));
		Assert::IsTrue(obj.FindEud(2) == &obj.m_setEud[1]);
		Assert::IsTrue(obj.FindEud(4) == NULL);
		Assert::AreEqual((DWORD)2, (DWORD)obj.EraseEud(2));
		Assert::AreEqual((DWORD)0, (DWORD)obj.EraseEud(2));
		Assert::AreEqual(2, (int)obj.m_setEud.size());
		Assert::AreEqual((DWORD)3, (DWORD)obj.m_setEud[1].id);

		EUDOFFICIAL_INFO info = MakeInfo(1, 0x10, "renamed");
		obj.UpdateEud(info);
		Assert::AreEqual(2, (int)obj.m_setEud.size());
		Assert::AreEqual((DWORD)3, (DWORD)obj.m_setEud[0].id);
		Assert::AreEqual("renamed", obj.m_setEud[1].szName);

		obj.SetEudRelationship(3, 0x800);
		Assert::AreEqual((DWORD)0x800, obj.m_setEud[0].dwRelationship);

		obj.m_setOfficial.push_back(MakeInfo(5, 0x10, "five"));
		Assert::IsTrue(obj.FindOfficial(5) == &obj.m_setOfficial[0]);
		Assert::IsTrue(obj.FindOfficial2(5) == &obj.m_setOfficial[0]);
		Assert::IsTrue(obj.FindOfficial(0) == NULL);
		Assert::IsTrue(obj.FindOfficial2(0) == NULL);
		EUDOFFICIAL_INFO dup = MakeInfo(5, 0x20, "dup");
		obj.AddOfficial(&dup);
		obj.AddOfficial(NULL);
		Assert::AreEqual(1, (int)obj.m_setOfficial.size());
		Assert::AreEqual("five", obj.m_setOfficial[0].szName);
		obj.EraseOfficial(5);
		Assert::AreEqual(0, (int)obj.m_setOfficial.size());
	}

	TEST_METHOD(NameAndPackageReachBothLists)
	{
		CEudemonOfficialTest obj;
		obj.m_setEud.push_back(MakeInfo(4, 0x10, "old"));
		obj.m_setOfficial.push_back(MakeInfo(4, 0x10, "old"));
		obj.SetEudName(4, "a name of 15 ch");
		Assert::AreEqual("a name of 15 ch", obj.m_setEud[0].szName);
		Assert::AreEqual("a name of 15 ch", obj.m_setOfficial[0].szName);
		obj.SetEudName(4, NULL);
		Assert::AreEqual("a name of 15 ch", obj.m_setEud[0].szName);

	}
};

TEST_CLASS(EudemonPackageTests)
{
public:
	TEST_METHOD(EmptyPackage)
	{
		CEudemonPackage* pPackage = new CEudemonPackage;
		Assert::AreEqual(0, pPackage->Size());
		Assert::IsFalse(pPackage->IsFull());
		Assert::AreEqual(12, EUDEMONPACKAGE_SIZE);
		delete pPackage;
	}
};
