#include "stdafx.h"
#include "MyShell.h"
#include "DlgExitConfirm.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgExitConfirm>::value, "");
static_assert(std::is_polymorphic<CDlgExitConfirm>::value, "");
static_assert(std::is_same<decltype(&CDlgExitConfirm::Show), BOOL (CDlgExitConfirm::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExitConfirm::SetType), void (CDlgExitConfirm::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgExitConfirmProbe
{
    static_assert(CDlgExitConfirm::IDD == 497, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgExitConfirm, m_StaTip4), CMyStatic)
        MK_NEXT(offsetof(CDlgExitConfirm, m_ImgEgg), CMyImage)
        MK_NEXT(offsetof(CDlgExitConfirm, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgExitConfirm, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgExitConfirm, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgExitConfirm, m_BtnSpecial), CMyButton)
        MK_NEXT(offsetof(CDlgExitConfirm, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgExitConfirm, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgExitConfirm, m_nType), int)
    }
};

TEST_CLASS(ClientDlgExitConfirmHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgExitConfirmProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgExitConfirm) == RoundUp(o, __alignof(CDlgExitConfirm)));
    }
};
