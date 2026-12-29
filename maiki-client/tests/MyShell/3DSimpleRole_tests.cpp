#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "3DSimpleRole.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct SimpleRoleProbe
{
    static size_t Index() { return offsetof(C3DSimpleRole, m_nIndex); }
    static size_t Look() { return offsetof(C3DSimpleRole, m_nLook); }
    static size_t Begin() { return offsetof(C3DSimpleRole, m_dwBegin); }
    static size_t FlashDelay() { return offsetof(C3DSimpleRole, m_dwFlashDelayTime); }
    static size_t SimpleObjId() { return offsetof(C3DSimpleRole, m_idSimpleObj); }
    static size_t Zoom() { return offsetof(C3DSimpleRole, m_nZoomPercent); }
    static size_t XPos() { return offsetof(C3DSimpleRole, m_XPos); }
    static size_t YPos() { return offsetof(C3DSimpleRole, m_YPos); }
    static size_t SetFlash() { return offsetof(C3DSimpleRole, m_bSetFlash); }
    static size_t StandBy() { return offsetof(C3DSimpleRole, m_idMotionStandBy); }
    static size_t BlazeId() { return offsetof(C3DSimpleRole, m_idMotionBlaze); }
    static size_t Blaze() { return offsetof(C3DSimpleRole, m_bBlaze); }
    static size_t Salute() { return offsetof(C3DSimpleRole, m_bSalute); }
    static size_t Sound() { return offsetof(C3DSimpleRole, m_pSound); }
    static size_t SimpleObj() { return offsetof(C3DSimpleRole, m_obj3DSimpleObj); }
    static size_t EffectF() { return offsetof(C3DSimpleRole, m_objEffectF); }
    static size_t EffectB() { return offsetof(C3DSimpleRole, m_objEffectB); }
    static size_t Role() { return offsetof(C3DSimpleRole, m_obj3DRole); }
    static size_t FrameAmount() { return offsetof(C3DSimpleRole, m_dwFrameAmount); }
    static size_t Action() { return offsetof(C3DSimpleRole, m_nSimpRoleAction); }
    static size_t ResetSalute() { return offsetof(C3DSimpleRole, m_bResetSalute); }
    static size_t Pos() { return offsetof(C3DSimpleRole, m_SimpleRolePos); }
};

static_assert(std::is_polymorphic<C3DSimpleRole>::value, "");
static_assert(sizeof(CRoleEffect) == 0x14, "");
static_assert(std::is_same<decltype(&C3DSimpleRole::ShowPet), BOOL (C3DSimpleRole::*)(int, CMyPos, int, int, int, float)>::value, "");
static_assert(std::is_same<decltype(&C3DSimpleRole::ShowNpc), BOOL (C3DSimpleRole::*)(int, CMyPos, int, int, int, float)>::value, "");
static_assert(std::is_same<decltype(&C3DSimpleRole::SetFlashEffect), void (C3DSimpleRole::*)()>::value, "");

TEST_CLASS(ClientSimpleRoleHeader)
{
public:
    TEST_METHOD(TheScalarsPrecedeTheSimpleObject)
    {
        Assert::IsTrue(SimpleRoleProbe::Index() == 0x4);
        Assert::IsTrue(SimpleRoleProbe::Look() == 0x8);
        Assert::IsTrue(SimpleRoleProbe::Begin() == 0xC);
        Assert::IsTrue(SimpleRoleProbe::FlashDelay() == 0x10);
        Assert::IsTrue(SimpleRoleProbe::SimpleObjId() == 0x14);
        Assert::IsTrue(SimpleRoleProbe::Zoom() == 0x18);
        Assert::IsTrue(SimpleRoleProbe::XPos() == 0x1C);
        Assert::IsTrue(SimpleRoleProbe::YPos() == 0x20);
        Assert::IsTrue(SimpleRoleProbe::SetFlash() == 0x24);
        Assert::IsTrue(SimpleRoleProbe::StandBy() == 0x28);
        Assert::IsTrue(SimpleRoleProbe::BlazeId() == 0x2C);
        Assert::IsTrue(SimpleRoleProbe::Blaze() == 0x30);
        Assert::IsTrue(SimpleRoleProbe::Salute() == 0x34);
        Assert::IsTrue(SimpleRoleProbe::Sound() == 0x38);
    }
    TEST_METHOD(TheObjectsAndTheTailFollow)
    {
        Assert::IsTrue(SimpleRoleProbe::SimpleObj() == 0x3C);
        Assert::IsTrue(SimpleRoleProbe::EffectF() == 0x40);
        Assert::IsTrue(SimpleRoleProbe::EffectB() == 0x54);
        Assert::IsTrue(SimpleRoleProbe::Role() == 0x68);
        Assert::IsTrue(SimpleRoleProbe::FrameAmount() == 0x6C);
        Assert::IsTrue(SimpleRoleProbe::Action() == 0x70);
        Assert::IsTrue(SimpleRoleProbe::ResetSalute() == 0x7C);
        Assert::IsTrue(SimpleRoleProbe::Pos() == 0x80);
        Assert::IsTrue(sizeof(C3DSimpleRole) == 0x88);
    }
};
