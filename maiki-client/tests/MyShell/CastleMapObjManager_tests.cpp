#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "CastleMapObjManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CastleMapObjManagerProbe : CCastleMapObjManager
{
    static size_t Obj() { return offsetof(CastleMapObjManagerProbe, m_setObj); }
    static size_t MouseObj() { return offsetof(CastleMapObjManagerProbe, m_pMouseObj); }
    static size_t Rect() { return offsetof(CastleMapObjManagerProbe, m_setRect); }
};

typedef CASTLEMAPOBJ_INFO Info;
#define VS sizeof(std::vector<int>)
#define SS sizeof(std::string)
static_assert(offsetof(Info, strAniFile) == 0, "");
static_assert(offsetof(Info, strAniTitle) == SS, "");
static_assert(offsetof(Info, nDir) == 2 * SS, "");
static_assert(offsetof(Info, idType) == 2 * SS + 0x4, "");
static_assert(offsetof(Info, id) == 2 * SS + 0x8, "");
static_assert(offsetof(Info, nPosX) == 2 * SS + 0xC, "");
static_assert(offsetof(Info, nPosY) == 2 * SS + 0x10, "");
static_assert(offsetof(Info, nRangeX) == 2 * SS + 0x14, "");
static_assert(offsetof(Info, nRangeY) == 2 * SS + 0x18, "");
static_assert(offsetof(Info, nScopeX) == 2 * SS + 0x1C, "");
static_assert(offsetof(Info, nScopeY) == 2 * SS + 0x20, "");
static_assert(offsetof(Info, pSetForbidTerrain) == 2 * SS + 0x24, "");
static_assert(offsetof(Info, nKind) == 2 * SS + 0x28, "");
static_assert(offsetof(Info, pObj) == 2 * SS + 0x2C, "");
static_assert(sizeof(Info) == 2 * SS + 0x30, "");
static_assert(!std::is_polymorphic<CCastleMapObjManager>::value, "");
static_assert(std::is_same<decltype(&CCastleMapObjManager::AddMapObj), BOOL (CCastleMapObjManager::*)(OBJID, int, OBJID, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CCastleMapObjManager::AddRole), BOOL (CCastleMapObjManager::*)(CRole*, OBJID, OBJID, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CCastleMapObjManager::SetPos), void (CCastleMapObjManager::*)(OBJID, int, int)>::value, "");

TEST_CLASS(ClientCastleMapObjManagerHeader)
{
public:
    TEST_METHOD(MembersInOrder)
    {
        Assert::IsTrue(CastleMapObjManagerProbe::Obj() == 0);
        Assert::IsTrue(CastleMapObjManagerProbe::MouseObj() == VS);
        Assert::IsTrue(CastleMapObjManagerProbe::Rect() == VS + 4);
        Assert::IsTrue(sizeof(CCastleMapObjManager) == 2 * VS + 4);
    }
};
