#include "stdafx.h"
#include "MyShell.h"
#include "DlgMercenaryMission.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMercenaryMission>::value, "");
static_assert(std::is_same<decltype(&CDlgMercenaryMission::Show), BOOL (CMyDialog::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgMercenaryMission>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMercenaryMissionProbe
{
    static_assert(CDlgMercenaryMission::IDD == 404, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMercenaryMission, m_ptMouse), CPoint)
        Assert::IsTrue(offsetof(CDlgMercenaryMission, m_szMouse) == o);
        o += sizeof(((CDlgMercenaryMission*)0)->m_szMouse);
        MK_NEXT(offsetof(CDlgMercenaryMission, m_nMissionHeight), int)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_nScrollLine), int)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_nCurMission), int)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_Slider), CMySlider)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMercenaryMission, m_StaTitle), CMyStatic)
        Assert::IsTrue(offsetof(CDlgMercenaryMission, m_setMission) >= o);
    }
};

TEST_CLASS(ClientDlgMercenaryMissionHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMercenaryMissionProbe::Check(o);
        Assert::IsTrue(offsetof(CDlgMercenaryMission, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMercenaryMission, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
    TEST_METHOD(TheMissionRecordStartsWithItsCounts)
    {
        Assert::IsTrue(offsetof(MISSION_INFO, nTextLine) == 0);
        Assert::IsTrue(offsetof(MISSION_INFO, nAwardLine) == 4);
        Assert::IsTrue(offsetof(MISSION_INFO, strName) == 8);
    }
};
