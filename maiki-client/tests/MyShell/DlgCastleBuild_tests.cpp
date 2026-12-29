#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleBuild.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleBuild>::value, "");
static_assert(std::is_polymorphic<CDlgCastleBuild>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuild::Show), BOOL (CDlgCastleBuild::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuild::Refresh), void (CDlgCastleBuild::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleBuildProbe
{
    static_assert(CDlgCastleBuild::IDD == 624, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaCastleName), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_ImgRes3), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuild, m_ImgRes1), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuild, m_ImgRes2), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuild, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaRes3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaRes2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_StaRes1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuild, m_EditName), CMyEdit)
        MK_NEXT(offsetof(CDlgCastleBuild, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuild, m_i64CostMoney), __int64)
        MK_NEXT(offsetof(CDlgCastleBuild, m_dwCostEmoney), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuild, m_dwCostData664C), DWORD)
    }
};

TEST_CLASS(ClientDlgCastleBuildHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleBuildProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleBuild) == RoundUp(o, __alignof(CDlgCastleBuild)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleBuild, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleBuild, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleBuild, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCastleBuild, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
