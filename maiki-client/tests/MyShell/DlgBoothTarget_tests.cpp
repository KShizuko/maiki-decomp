#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothTarget.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <string>
#include <vector>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothTarget>::value, "");
static_assert(std::is_polymorphic<CDlgBoothTarget>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothTarget::Show), BOOL (CDlgBoothTarget::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothTarget::Refresh), void (CDlgBoothTarget::*)()>::value, "");
static_assert(sizeof(BOOTH_TARGET) == 8, "");
static_assert(offsetof(BOOTH_TARGET, pInfo) == 4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothTargetProbe
{
    static_assert(CDlgBoothTarget::IDD == 606, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgBoothTarget, m_dwDataE0), DWORD)
        MK_NEXT(offsetof(CDlgBoothTarget, m_strDataE4), std::string)
        MK_NEXT(offsetof(CDlgBoothTarget, m_dwDataF4), DWORD)
        MK_NEXT(offsetof(CDlgBoothTarget, m_dwDataF8), DWORD)
        MK_NEXT(offsetof(CDlgBoothTarget, m_nPosX), int)
        MK_NEXT(offsetof(CDlgBoothTarget, m_nPosY), int)
        MK_NEXT(offsetof(CDlgBoothTarget, m_strName), std::string)
        MK_NEXT(offsetof(CDlgBoothTarget, m_setTarget), std::vector<BOOTH_TARGET>)
        MK_NEXT(offsetof(CDlgBoothTarget, m_nPage), int)
        MK_NEXT(offsetof(CDlgBoothTarget, m_nLastPage), int)
        MK_NEXT(offsetof(CDlgBoothTarget, m_dwData12C), DWORD)
        MK_NEXT(offsetof(CDlgBoothTarget, m_bPressed), BOOL)
        MK_NEXT(offsetof(CDlgBoothTarget, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgBoothTarget, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgBoothTarget, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothTarget, m_ImgList), CMyImage)
        MK_NEXT(offsetof(CDlgBoothTarget, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothTarget, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgBoothTargetHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgBoothTargetProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgBoothTarget) == RoundUp(o, __alignof(CDlgBoothTarget)));
    }
    TEST_METHOD(TheDrawnPointShownFlagBackgroundAndSlideAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgBoothTarget, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgBoothTarget, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgBoothTarget, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgBoothTarget, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
    }
};
