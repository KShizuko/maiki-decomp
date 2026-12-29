#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "CastleObjSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CastleObj) == 0x40, "");
static_assert(offsetof(CastleObj, pszStr1) == 0x04 && offsetof(CastleObj, pszStr2) == 0x08 && offsetof(CastleObj, pszStr3) == 0x0C, "");
static_assert(offsetof(CastleObj, nPosX) == 0x10 && offsetof(CastleObj, nPosY) == 0x14, "");
static_assert(offsetof(CastleObj, idType) == 0x18 && offsetof(CastleObj, id) == 0x1C && offsetof(CastleObj, dwData20) == 0x20, "");
static_assert(offsetof(CastleObj, dwData24) == 0x24 && offsetof(CastleObj, ucData28) == 0x28 && offsetof(CastleObj, ucData2C) == 0x2C, "");
static_assert(offsetof(CastleObj, dwData30) == 0x30 && offsetof(CastleObj, dwData3C) == 0x3C, "");
static_assert(std::is_same<decltype(&CCastleObjSet::Add), void (CCastleObjSet::*)(OBJID, OBJID, DWORD, const CMyPos*)>::value, "");
static_assert(std::is_same<decltype(&CCastleObjSet::Update), void (CCastleObjSet::*)(OBJID, OBJID, DWORD, WORD, WORD)>::value, "");
static_assert(std::is_same<decltype(&CCastleObjSet::GetObjByIndex), CastleObj* (CCastleObjSet::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CCastleObjSet::GetObj), CastleObj* (CCastleObjSet::*)(OBJID)>::value, "");
static_assert(CASTLEOBJ_KIND_POS == 2 && CASTLEOBJ_KIND_FIX == 6, "");

TEST_CLASS(ClientCastleObjSetHeader)
{
public:
    TEST_METHOD(RecordIsZeroInitialisable)
    {
        CastleObj obj = {};
        Assert::IsNull(obj.pszStr0);
        Assert::AreEqual((DWORD)0, (DWORD)obj.id);
        Assert::AreEqual(0, obj.nPosX);
    }
};
