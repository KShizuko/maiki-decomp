#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsDonate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsDonate>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsDonate>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDonate::Show), BOOL (CDlgCorpsDonate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDonate::AfterCreate), void (CDlgCorpsDonate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDonate::IsCaptureKey), BOOL (CDlgCorpsDonate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDonate::OpenDonate), void (CDlgCorpsDonate::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsDonateProbe
{
    static_assert(CDlgCorpsDonate::IDD == 615, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsDonate, m_StaDescEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_ImgEmoney), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_EdtEmoney), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_EdtMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_StaDesc), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_ImgMoney), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_nChange), int)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_nAmount), int)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_nChangeEmoney), int)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_nChangeMoney), int)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_bMoney), BOOL)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_bResetEmoney), BOOL)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_bResetMoney), BOOL)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgCorpsDonate, m_ptEffect), CPoint)
    }
};

TEST_CLASS(ClientDlgCorpsDonateHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsDonateProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsDonate) == RoundUp(o, __alignof(CDlgCorpsDonate)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsDonate, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsDonate, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsDonate, m_strBg) == offsetof(CMyDialog, m_strBg));
    }

    TEST_METHOD(AnAmountsColourFollowsItsSize)
    {
        Assert::AreEqual(0xFFFFFFFFul, CorpsDonateColor(0));
        Assert::AreEqual(0xFFFFFFFFul, CorpsDonateColor(100));
        Assert::AreEqual(0xFF00F0FFul, CorpsDonateColor(101));
        Assert::AreEqual(0xFF00F0FFul, CorpsDonateColor(1000));
        Assert::AreEqual(0xFFFFCC00ul, CorpsDonateColor(10000));
        Assert::AreEqual(0xFFFF2626ul, CorpsDonateColor(10001));
        Assert::AreEqual(0xFFFFFFFFul, CorpsDonateColor(-1));
    }
};
