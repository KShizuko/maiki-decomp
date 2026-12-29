#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAffiche.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsAffiche>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsAffiche>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsAffiche::Show), BOOL (CDlgCorpsAffiche::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsAffiche::Refresh), void (CDlgCorpsAffiche::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsAfficheProbe
{
    static_assert(CDlgCorpsAffiche::IDD == 618, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_StaWriter), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_EdtAffiche), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_BtnAmend), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_bEditing), bool)
        MK_NEXT(offsetof(CDlgCorpsAffiche, m_nMode), int)
    }
};

TEST_CLASS(ClientDlgCorpsAfficheHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsAfficheProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsAffiche) == RoundUp(o, __alignof(CDlgCorpsAffiche)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsAffiche, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsAffiche, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsAffiche, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCorpsAffiche, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
