#include "stdafx.h"
#include "MyShell.h"
#include "DlgHelp.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgHelp>::value, "");
static_assert(std::is_polymorphic<CDlgHelp>::value, "");
static_assert(CDlgHelp::IDD == 215, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgHelpHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgHelp, m_Web), CWebBrowser)
        MK_NEXT(offsetof(CDlgHelp, m_Hbr), HBRUSH)
        MK_NEXT(offsetof(CDlgHelp, m_HelpMore), CButton)
        MK_NEXT(offsetof(CDlgHelp, m_HelpClose), CMyButton)
        MK_NEXT(offsetof(CDlgHelp, m_hBmpBk), HBITMAP)
        MK_NEXT(offsetof(CDlgHelp, m_hBmpClose), HBITMAP)
        MK_NEXT(offsetof(CDlgHelp, m_hBmpMore), HBITMAP)
        Assert::IsTrue(sizeof(CDlgHelp) == RoundUp(o, __alignof(CDlgHelp)));
    }
};
