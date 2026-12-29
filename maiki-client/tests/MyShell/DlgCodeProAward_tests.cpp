#include "stdafx.h"
#include "MyShell.h"
#include "DlgCodeProAward.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCodeProAward>::value, "");
static_assert(std::is_polymorphic<CDlgCodeProAward>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeProAward::Show), BOOL (CDlgCodeProAward::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeProAward::Refresh), void (CDlgCodeProAward::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCodeProAwardProbe
{
    static_assert(CDlgCodeProAward::IDD == 509, "");
    static_assert(sizeof(((CDlgCodeProAward*)0)->m_szBtnRegister) == 128 && sizeof(((CDlgCodeProAward*)0)->m_szBtnClaim) == 128, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCodeProAward, m_BtnRefresh), CMyButton)
        MK_NEXT(offsetof(CDlgCodeProAward, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeProAward, m_StaPwdTip), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeProAward, m_StaPwdInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeProAward, m_StaPhoneTip), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeProAward, m_StaPhoneInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeProAward, m_ImgPhonePrize), CMyImage)
        MK_NEXT(offsetof(CDlgCodeProAward, m_ImgPwdPrize), CMyImage)
        MK_NEXT(offsetof(CDlgCodeProAward, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCodeProAward, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCodeProAward, m_BtnApply), CMyButton)
        MK_NEXT(offsetof(CDlgCodeProAward, m_BtnApply2), CMyButton)
        MK_NEXT(offsetof(CDlgCodeProAward, m_nState), int)
        MK_NEXT(offsetof(CDlgCodeProAward, m_dwData17E0), DWORD)
        MK_NEXT(offsetof(CDlgCodeProAward, m_szBtnRegister), char[128])
        MK_NEXT(offsetof(CDlgCodeProAward, m_szBtnClaim), char[128])
    }
};

TEST_CLASS(ClientDlgCodeProAwardHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCodeProAwardProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCodeProAward) == RoundUp(o, __alignof(CDlgCodeProAward)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCodeProAward, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCodeProAward, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCodeProAward, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCodeProAward, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
