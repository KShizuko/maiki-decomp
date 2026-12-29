#include "stdafx.h"
#include "MyShell.h"
#include "DlgBillboardAdd.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBillboardAdd>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBillboardAddProbe
{
    static size_t Focus() { return offsetof(CDlgBillboardAdd, m_bEditFocus); }
};

TEST_CLASS(ClientDlgBillboardAddHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgBillboardAdd::IDD == 460);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgBillboardAdd, m_StaEditPos), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_EdtAd), CMyEdit)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_StaTitle), CMyStatic)
        MK_NEXT(DlgBillboardAddProbe::Focus(), BOOL)
        MK_NEXT(offsetof(CDlgBillboardAdd, m_wBoardIndex), WORD)
        Assert::IsTrue(sizeof(CDlgBillboardAdd) == RoundUp(o, __alignof(CDlgBillboardAdd)));
    }
};
