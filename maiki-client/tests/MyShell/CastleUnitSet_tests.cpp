#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "CastleUnitSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CastleUnit) == 0x28, "");
static_assert(offsetof(CastleUnit, pszName) == 0x00 && offsetof(CastleUnit, pszKind) == 0x04, "");
static_assert(offsetof(CastleUnit, idType) == 0x08 && offsetof(CastleUnit, id) == 0x0C && offsetof(CastleUnit, dwData) == 0x10, "");
static_assert(offsetof(CastleUnit, dwData14) == 0x14 && offsetof(CastleUnit, nPosX) == 0x18 && offsetof(CastleUnit, nPosY) == 0x1C, "");
static_assert(offsetof(CastleUnit, dwData20) == 0x20 && offsetof(CastleUnit, dwData24) == 0x24, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::Add), void (CCastleUnitSet::*)(OBJID, OBJID, DWORD, const CMyPos&)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::Update), void (CCastleUnitSet::*)(OBJID, OBJID, DWORD, WORD, WORD)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::Del), void (CCastleUnitSet::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::GetTypeIdByIndex), OBJID (CCastleUnitSet::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::GetUnitByData), CastleUnit* (CCastleUnitSet::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::GetUnit), CastleUnit* (CCastleUnitSet::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CCastleUnitSet::GetTypeName), const char* (*)(OBJID)>::value, "");

TEST_CLASS(ClientCastleUnitSetHeader)
{
public:
    TEST_METHOD(RecordIsZeroInitialisable)
    {
        CastleUnit unit = {};
        Assert::IsNull(unit.pszName);
        Assert::AreEqual((DWORD)0, (DWORD)unit.id);
        Assert::AreEqual(0, unit.nPosY);
    }
};
