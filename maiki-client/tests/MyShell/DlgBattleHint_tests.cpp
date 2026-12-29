#include "stdafx.h"
#include "MyShell.h"
#include "DlgBattleHint.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBattleHint>::value, "");
static_assert(std::is_polymorphic<CDlgBattleHint>::value, "");
static_assert(std::is_same<decltype(&CDlgBattleHint::Show), BOOL (CDlgBattleHint::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBattleHint::Refresh), void (CDlgBattleHint::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgBattleHintHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        static_assert(CDlgBattleHint::IDD == 636, "");
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgBattleHint, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgBattleHint, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgBattleHint, m_StaPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgBattleHint, m_PrgTime), CMyProgress)
        Assert::IsTrue(sizeof(CDlgBattleHint) == RoundUp(o, __alignof(CDlgBattleHint)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgBattleHint, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgBattleHint, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
