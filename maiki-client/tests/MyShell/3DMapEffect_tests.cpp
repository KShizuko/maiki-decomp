#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "3DMapEffectNew.h"
#include "3DMapEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapEffectProbe : C3DMapEffect
{
    static size_t World() { return offsetof(MapEffectProbe, m_posWorld); }
    static size_t Effect() { return offsetof(MapEffectProbe, m_pEffect); }
    static size_t DelSelf() { return offsetof(MapEffectProbe, m_bDelSelf); }
    static size_t Die() { return offsetof(MapEffectProbe, m_bDie); }
    static size_t OffsetY() { return offsetof(MapEffectProbe, m_nOffsetY); }
    static size_t Save() { return offsetof(MapEffectProbe, m_bSave); }
    static size_t Index() { return offsetof(MapEffectProbe, m_szIndex); }
    static size_t Horizontal() { return offsetof(MapEffectProbe, m_fHorizontal); }
    static size_t Vertical() { return offsetof(MapEffectProbe, m_fVertical); }
    static size_t Over() { return offsetof(MapEffectProbe, m_bOver); }
    static size_t AlwaysShow() { return offsetof(MapEffectProbe, m_bAlwaysShow); }
    static size_t Delay() { return offsetof(MapEffectProbe, m_nDelay); }
    static size_t SimpleObj() { return offsetof(MapEffectProbe, m_bSimpleObj); }
    static size_t FrameIndex() { return offsetof(MapEffectProbe, m_dwFrameIndex); }
    static size_t Simple() { return offsetof(MapEffectProbe, m_objSimple); }
    static size_t Follow() { return offsetof(MapEffectProbe, m_idFollow); }
};

struct MapEffectNewProbe
{
    static size_t ScaleX() { return offsetof(C3DMapEffectNew, m_fScaleX); }
    static size_t ScaleY() { return offsetof(C3DMapEffectNew, m_fScaleY); }
    static size_t ScaleZ() { return offsetof(C3DMapEffectNew, m_fScaleZ); }
};

static_assert(sizeof(C3DMapEffect) == 0x94, "");
static_assert(sizeof(C3DMapEffectNew) == 0xA0, "");
static_assert(std::is_same<decltype(&C3DMapEffect::SetFollowId), void (C3DMapEffect::*)(OBJID)>::value, "");
static_assert(MAP_3DEFFECT == 10, "");
static_assert(MAP_3DEFFECTNEW == 19, "");
static_assert(MAP_3DEFFECTNEW == 19, "");
static_assert(sizeof(C3DMapEffectNew) == sizeof(C3DMapEffect) + 0xC, "");
static_assert(std::is_base_of<C3DMapObj, C3DMapEffect>::value, "");
static_assert(std::is_polymorphic<C3DMapEffect>::value, "");
static_assert(MAP_3DEFFECT == 10, "");
static_assert(std::is_same<decltype(&C3DMapEffect::s_bStroke), BOOL*>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::CreateNew), C3DMapEffect* (*)(CMyPos, char*, BOOL, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::Create), BOOL (C3DMapEffect::*)(CMyPos, char*, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::SetRotate), void (C3DMapEffect::*)(float, float)>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::SetWorldPos), void (C3DMapEffect::*)(CMyPos)>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::LoadDataObj), void (C3DMapEffect::*)(FILE*)>::value, "");
static_assert(std::is_same<decltype(&C3DMapEffect::SetDir), void (C3DMapEffect::*)(int)>::value, "");

TEST_CLASS(Client3DMapEffectHeader)
{
public:
    TEST_METHOD(TheWorldPosFollowsTheBaseAndTheEffectComesLast)
    {
        Assert::IsTrue(MapEffectProbe::World() == 0x14);
        Assert::IsTrue(MapEffectProbe::Simple() == 0x88);
        Assert::IsTrue(MapEffectProbe::Effect() == 0x8C);
        Assert::IsTrue(MapEffectProbe::Follow() == 0x90);
    }
    TEST_METHOD(TheTailKeepsItsOffsets)
    {
        Assert::IsTrue(MapEffectProbe::DelSelf() == 0x1C);
        Assert::IsTrue(MapEffectProbe::Die() == 0x20);
        Assert::IsTrue(MapEffectProbe::AlwaysShow() == 0x24);
        Assert::IsTrue(MapEffectProbe::Delay() == 0x28);
        Assert::IsTrue(MapEffectProbe::OffsetY() == 0x2C);
        Assert::IsTrue(MapEffectProbe::Save() == 0x30);
        Assert::IsTrue(MapEffectProbe::Index() == 0x34);
        Assert::IsTrue(MapEffectProbe::Horizontal() == 0x74);
        Assert::IsTrue(MapEffectProbe::Vertical() == 0x78);
        Assert::IsTrue(MapEffectProbe::Over() == 0x7C);
        Assert::IsTrue(MapEffectProbe::SimpleObj() == 0x80);
        Assert::IsTrue(MapEffectProbe::FrameIndex() == 0x84);
    }
};

TEST_CLASS(Client3DMapEffectNewHeader)
{
public:
    TEST_METHOD(TheScalesFollowTheBase)
    {
        Assert::IsTrue(MapEffectNewProbe::ScaleX() == sizeof(C3DMapEffect));
        Assert::IsTrue(MapEffectNewProbe::ScaleY() == sizeof(C3DMapEffect) + 4);
        Assert::IsTrue(MapEffectNewProbe::ScaleZ() == sizeof(C3DMapEffect) + 8);
    }
};
