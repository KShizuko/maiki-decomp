#include "stdafx.h"
#include "MyShell.h"
#include "DlgLay.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgLay>::value, "");
static_assert(std::is_polymorphic<CDlgLay>::value, "");
static_assert(std::is_same<decltype(&CDlgLay::Show), BOOL (CDlgLay::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgLay::CloseDlg), void (CDlgLay::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgLayProbe
{
    static_assert(CDlgLay::IDD == 242, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgLay, m_nDir), int)
        MK_NEXT(offsetof(CDlgLay, m_StaTurnRight), CMyStatic)
        MK_NEXT(offsetof(CDlgLay, m_StaTurnLeft), CMyStatic)
        MK_NEXT(offsetof(CDlgLay, m_LayRight), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_LayLeft), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_LayCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_LayBtnCloseS), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgLay, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgLayHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgLayProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgLay) == RoundUp(o, __alignof(CDlgLay)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgLay, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgLay, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
