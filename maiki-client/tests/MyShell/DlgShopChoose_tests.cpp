#include "stdafx.h"
#include "MyShell.h"
#include "DlgShopChoose.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgShopChoose>::value, "");
static_assert(std::is_polymorphic<CDlgShopChoose>::value, "");
static_assert(std::is_same<decltype(&CDlgShopChoose::Show), BOOL (CDlgShopChoose::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgShopChooseProbe
{
    static_assert(CDlgShopChoose::IDD == 513, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgShopChoose, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgShopChoose, m_BtnHairstyle), CMyButton)
        MK_NEXT(offsetof(CDlgShopChoose, m_BtnHead), CMyButton)
        MK_NEXT(offsetof(CDlgShopChoose, m_dwData8CC), DWORD)
    }
};

TEST_CLASS(ClientDlgShopChooseHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgShopChooseProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgShopChoose) == RoundUp(o, __alignof(CDlgShopChoose)));
    }
};
