#include "stdafx.h"
#include "MyShell.h"
#include "DlgTotemCue.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTotemCue>::value, "");
static_assert(std::is_polymorphic<CDlgTotemCue>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemCue::Show), BOOL (CDlgTotemCue::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTotemCueProbe
{
    static_assert(CDlgTotemCue::IDD == 505, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTotemCue, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgTotemCue, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemCue, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTotemCue, m_BtnAgree), CMyButton)
    }
};

TEST_CLASS(ClientDlgTotemCueHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTotemCueProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTotemCue) == RoundUp(o, __alignof(CDlgTotemCue)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTotemCue, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTotemCue, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTotemCue, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
