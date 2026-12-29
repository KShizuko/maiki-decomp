#include "stdafx.h"
#include "MyShell.h"
#include "DlgIdentify.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgIdentify>::value, "");
static_assert(std::is_same<decltype(&CDlgIdentify::Show), BOOL (CDlgIdentify::*)()>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgIdentifyProbe
{
    static_assert(CDlgIdentify::IDD == 284, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgIdentify, m_nPickUpItemID), int)
        MK_NEXT(offsetof(CDlgIdentify, m_nType), int)
        MK_NEXT(offsetof(CDlgIdentify, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgIdentify, m_ImgSword), CMyImage)
        MK_NEXT(offsetof(CDlgIdentify, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgIdentify, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgIdentify, m_ImgGood), CMyImage)
        MK_NEXT(offsetof(CDlgIdentify, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgIdentify, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgIdentify, m_StaIdentMoney), CMyStatic)
    }
};

TEST_CLASS(ClientDlgIdentifyHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgIdentifyProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgIdentify) == RoundUp(o, __alignof(CDlgIdentify)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgIdentify, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgIdentify, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
