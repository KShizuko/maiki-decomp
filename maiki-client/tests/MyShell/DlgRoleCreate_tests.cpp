#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleCreate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgRoleCreate>::value, "");
static_assert(std::is_polymorphic<CDlgRoleCreate>::value, "");
static_assert(CDlgRoleCreate::IDD == 151, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

struct DlgRoleCreateProbe
{
    static size_t MoveDir() { return offsetof(CDlgRoleCreate, m_nMoveDir); }
    static size_t MoveTime() { return offsetof(CDlgRoleCreate, m_dwMoveTime); }
    static size_t PosX() { return offsetof(CDlgRoleCreate, m_nPosX); }
    static size_t StartX() { return offsetof(CDlgRoleCreate, m_nStartX); }
    static size_t MoveRate() { return offsetof(CDlgRoleCreate, m_nMoveRate); }
    static size_t FocusRole() { return offsetof(CDlgRoleCreate, m_nFocusRole); }
    static size_t SelRole() { return offsetof(CDlgRoleCreate, m_nSelRole); }
    static size_t RoleOver() { return offsetof(CDlgRoleCreate, m_bRoleOver); }
    static size_t RoleTime() { return offsetof(CDlgRoleCreate, m_dwRoleTime); }
    static size_t RcReturn() { return offsetof(CDlgRoleCreate, m_rcReturn); }
    static size_t SceneTime() { return offsetof(CDlgRoleCreate, m_dwSceneTime); }
    static size_t DlgRoleRegist() { return offsetof(CDlgRoleCreate, m_pDlgRoleRegist); }
    static size_t Music() { return offsetof(CDlgRoleCreate, m_setMusic); }
    static size_t SpaceTime() { return offsetof(CDlgRoleCreate, m_dwSpaceTime); }
    static size_t MusicTime() { return offsetof(CDlgRoleCreate, m_dwMusicTime); }
    static size_t PlayCount() { return offsetof(CDlgRoleCreate, m_nPlayCount); }
    static size_t MusicIndex() { return offsetof(CDlgRoleCreate, m_uMusicIndex); }
    static size_t PlayTimes() { return offsetof(CDlgRoleCreate, m_nPlayTimes); }
    static size_t Repeat() { return offsetof(CDlgRoleCreate, m_nRepeat); }
    static size_t SoundVolume() { return offsetof(CDlgRoleCreate, m_nSoundVolume); }
    static size_t MusicVolume() { return offsetof(CDlgRoleCreate, m_nMusicVolume); }
};

TEST_CLASS(ClientDlgRoleCreateHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = DlgRoleCreateProbe::MoveDir();
        Assert::IsTrue(b == sizeof(CMyDialog));
        Assert::IsTrue(DlgRoleCreateProbe::MoveTime() == b + 0x04);
        Assert::IsTrue(DlgRoleCreateProbe::PosX() == b + 0x08);
        Assert::IsTrue(DlgRoleCreateProbe::StartX() == b + 0x0C);
        Assert::IsTrue(DlgRoleCreateProbe::MoveRate() == b + 0x10);
        Assert::IsTrue(DlgRoleCreateProbe::FocusRole() == b + 0x14);
        Assert::IsTrue(DlgRoleCreateProbe::SelRole() == b + 0x18);
        Assert::IsTrue(DlgRoleCreateProbe::RoleOver() == b + 0x1C);
        Assert::IsTrue(DlgRoleCreateProbe::RoleTime() == b + 0x20);
        Assert::IsTrue(DlgRoleCreateProbe::RcReturn() == b + 0x24);
        Assert::IsTrue(DlgRoleCreateProbe::SceneTime() == b + 0x34);
        Assert::IsTrue(DlgRoleCreateProbe::DlgRoleRegist() == b + 0x38);
        Assert::IsTrue(DlgRoleCreateProbe::Music() == b + 0x3C);
        Assert::IsTrue(DlgRoleCreateProbe::SpaceTime() > DlgRoleCreateProbe::Music());
        Assert::IsTrue(DlgRoleCreateProbe::MusicTime() == DlgRoleCreateProbe::SpaceTime() + 0x04);
        Assert::IsTrue(DlgRoleCreateProbe::PlayCount() == DlgRoleCreateProbe::SpaceTime() + 0x08);
        Assert::IsTrue(DlgRoleCreateProbe::MusicIndex() == DlgRoleCreateProbe::SpaceTime() + 0x0C);
        Assert::IsTrue(DlgRoleCreateProbe::PlayTimes() == DlgRoleCreateProbe::SpaceTime() + 0x10);
        Assert::IsTrue(DlgRoleCreateProbe::Repeat() == DlgRoleCreateProbe::SpaceTime() + 0x14);
        Assert::IsTrue(DlgRoleCreateProbe::SoundVolume() == DlgRoleCreateProbe::SpaceTime() + 0x18);
        Assert::IsTrue(DlgRoleCreateProbe::MusicVolume() == DlgRoleCreateProbe::SpaceTime() + 0x1C);
        const size_t btn = RoundUp(sizeof(CMyButton), __alignof(CMyButton));
        const size_t ret = RoundUp(DlgRoleCreateProbe::MusicVolume() + 4, __alignof(CMyButton));
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_RoleCreateReturnBtn) == ret);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnWarriorMale) == ret + 1 * btn);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnWarriorFemale) == ret + 2 * btn);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnMagicMale) == ret + 3 * btn);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnFormaMale) == ret + 4 * btn);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnFormaFemale) == ret + 5 * btn);
        Assert::IsTrue(offsetof(CDlgRoleCreate, m_BtnMagicFemale) == ret + 6 * btn);
        const size_t end = ret + 7 * btn;
        Assert::IsTrue(sizeof(CDlgRoleCreate) == RoundUp(end, __alignof(CDlgRoleCreate)));
    }
};
