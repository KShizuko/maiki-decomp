#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsTotem.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsTotem>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsTotem>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotem::Show), BOOL (CDlgCorpsTotem::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotem::Open), void (CDlgCorpsTotem::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotem::Refresh), void (CDlgCorpsTotem::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotem::Highlight), void (CDlgCorpsTotem::*)(OBJID)>::value, "");
static_assert(sizeof(TOTEM_COLUMN) == 0x80, "");
static_assert(offsetof(TOTEM_COLUMN, idEntry) == 0x4C && offsetof(TOTEM_COLUMN, nWidth) == 0x68 && offsetof(TOTEM_COLUMN, dwFlashEnd) == 0x7C, "");
static_assert(!std::is_polymorphic<TOTEM_PILLAR>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsTotemProbe
{
    static_assert(CDlgCorpsTotem::IDD == 610, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnSecret), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_Slider), CMySlider)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnWarrior), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnCity), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnSpecial), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnMage), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnQuery), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnRegister), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnRanking), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_idHighlight), OBJID)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_bHighlight), bool)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_nData22E0), int)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_objEffect), CRoleEffect[3])
        MK_NEXT(offsetof(CDlgCorpsTotem, m_setEudEffect), std::vector<CRoleEffect*>)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_setPillar), std::vector<TOTEM_PILLAR*>)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_pLayout), TOTEM_LAYOUT*)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_szType), char[128])
        MK_NEXT(offsetof(CDlgCorpsTotem, m_rcLeft), RECT)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_rcRight), RECT)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_nType), int)
        MK_NEXT(offsetof(CDlgCorpsTotem, m_nMode), int)
    }
};

static DWORD FloatBits(float f) { DWORD dw; memcpy(&dw, &f, sizeof(dw)); return dw; }

TEST_CLASS(ClientDlgCorpsTotemHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsTotemProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsTotem) == RoundUp(o, __alignof(CDlgCorpsTotem)));
    }
    TEST_METHOD(ThePillarRecordIs364h)
    {
        Assert::IsTrue(offsetof(TOTEM_PILLAR, objEffect) == 0x88);
        Assert::IsTrue(offsetof(TOTEM_PILLAR, setLevel) == 0xB0);
        Assert::IsTrue(offsetof(TOTEM_PILLAR, objSayHello) == 0x13C);
        Assert::IsTrue(sizeof(TOTEM_PILLAR) == 0x364);
    }
    TEST_METHOD(TheFadeConstantsAreRight)
    {
        Assert::IsTrue(FloatBits(0.00066666666f) == 0x3A2EC33E);
        Assert::IsTrue(FloatBits(0.17f) == 0x3E2E147B);
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsTotem, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsTotem, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsTotem, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCorpsTotem, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
