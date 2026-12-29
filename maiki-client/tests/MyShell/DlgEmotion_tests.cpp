#include "stdafx.h"
#include "MyShell.h"
#include "DlgEmotion.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEmotion>::value, "");
static_assert(std::is_polymorphic<CDlgEmotion>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEmotionProbe
{
    static int Idd() { return CDlgEmotion::IDD; }
    static size_t CurSel() { return offsetof(CDlgEmotion, m_nCurSelEmotion); }
};

TEST_CLASS(ClientDlgEmotionHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgEmotionProbe::Idd() == 365);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgEmotion, m_rcDlg), CRect)
        MK_NEXT(offsetof(CDlgEmotion, m_nTarget), int)
        MK_NEXT(DlgEmotionProbe::CurSel(), int)
        Assert::IsTrue(sizeof(CDlgEmotion) == RoundUp(o, __alignof(CDlgEmotion)));
    }
    TEST_METHOD(ARowMoreForAnUnfinishedOne)
    {
        Assert::AreEqual(0, CDlgEmotion::GetRowAmount(0, 10));
        Assert::AreEqual(1, CDlgEmotion::GetRowAmount(10, 10));
        Assert::AreEqual(8, CDlgEmotion::GetRowAmount(71, 10));
    }
};
