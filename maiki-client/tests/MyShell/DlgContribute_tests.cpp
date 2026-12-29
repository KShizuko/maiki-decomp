#include "stdafx.h"
#include "MyShell.h"
#include "DlgContribute.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgContribute>::value, "");
static_assert(std::is_polymorphic<CDlgContribute>::value, "");
static_assert(std::is_same<decltype(&CDlgContribute::Show), BOOL (CDlgContribute::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgContribute::SetMode), void (CDlgContribute::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgContributeProbe
{
    static_assert(CDlgContribute::IDD == 604, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgContribute, m_StaData8), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle8), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail8), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail6), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail7), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_StaData7), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle7), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaData6), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle6), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgContribute, m_StaData1), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle1), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaData2), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle2), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaData4), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle4), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaData3), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle3), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaData5), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle5), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgContribute, m_nMode), int)
        MK_NEXT(offsetof(CDlgContribute, m_nType), int)
    }
};

TEST_CLASS(ClientDlgContributeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgContributeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgContribute) == RoundUp(o, __alignof(CDlgContribute)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgContribute, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgContribute, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgContribute, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgContribute, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
