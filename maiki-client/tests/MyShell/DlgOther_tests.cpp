#include "stdafx.h"
#include "MyShell.h"
#include "DlgOther.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgOther>::value, "");
static_assert(std::is_polymorphic<CDlgOther>::value, "");
static_assert(std::is_same<decltype(&CDlgOther::Show), BOOL (CDlgOther::*)()>::value, "");
static_assert(IDC_OTHER_BTN_LAY == 1373 && IDC_BTN_CLOSEB == 1374 && IDC_BTN_CLOSE == 1180, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgOtherProbe
{
    static int Idd() { return CDlgOther::IDD; }
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgOther, m_OtherBtnLay), CMyButton)
        MK_NEXT(offsetof(CDlgOther, m_OtherBtnDel), CMyButton)
        MK_NEXT(offsetof(CDlgOther, m_BtnCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgOther, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgOther, m_BtnHelp), CMyButton)
        Assert::IsTrue(sizeof(CDlgOther) == RoundUp(o, __alignof(CDlgOther)));
    }
};

TEST_CLASS(ClientDlgOtherHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgOtherProbe::Idd() == 255);
        DlgOtherProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgOther, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgOther, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
