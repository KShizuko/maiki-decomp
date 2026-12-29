#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Realm.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(RealmRecord, idType) == 0x4 && offsetof(RealmRecord, dwLook) == 0x8 && offsetof(RealmRecord, nKind) == 0x10
	&& offsetof(RealmRecord, dwData14) == 0x14 && sizeof(RealmRecord) == 0x18, "");
static_assert(offsetof(CRealmEffect, m_nPosX) == 0x0 && offsetof(CRealmEffect, m_nPosY) == 0x4 && offsetof(CRealmEffect, m_pEffect) == 0x8
	&& sizeof(CRealmEffect) == 0xC, "");
static_assert(std::is_abstract<IRealmObserver>::value && !std::has_virtual_destructor<IRealmObserver>::value, "");
static_assert(std::has_virtual_destructor<CRealmSet>::value && !std::has_virtual_destructor<CRealm>::value, "");
static_assert(std::is_same<decltype(&CRealmSet::AddRealm), CRealm* (CRealmSet::*)(OBJID, int, int, int, int, const char*, OBJID, DWORD,
	OBJID, const char*, const RealmRecord*, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CRealmSet::AddRealmNoCell), CRealm* (CRealmSet::*)(OBJID, int, int, const char*, OBJID, DWORD,
	OBJID, const char*, const RealmRecord*, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CRealmSet::DelRealm), void (CRealmSet::*)(OBJID, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CRealmSet::GetByIndex), CRealm* (CRealmSet::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CRealmSet::GetEffectValue), int (CRealmSet::*)(void)>::value, "");

namespace MyShellTests
{
	TEST_CLASS(RealmTests)
	{
	public:
		TEST_METHOD(TheFieldRecordsMembersLieWhereTheReadersReadThem)
		{
			unsigned char buf[sizeof(RealmRecord)];
			memset(buf, 0, sizeof(buf));
			buf[0x4] = 0x2A;
			buf[0x8] = 0x10; buf[0x9] = 0x27;
			buf[0x10] = 0x03;
			RealmRecord rec;
			memcpy(&rec, buf, sizeof(rec));
			Assert::AreEqual((unsigned long)42, (unsigned long)rec.idType);
			Assert::AreEqual((unsigned long)10000, (unsigned long)rec.dwLook);
			Assert::AreEqual(3, rec.nKind);
		}
	};
}
