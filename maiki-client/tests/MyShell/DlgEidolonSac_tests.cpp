#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonSac.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEidolonSac>::value, "");
static_assert(std::is_polymorphic<CDlgEidolonSac>::value, "");
static_assert(CDlgEidolonSac::IDD == 378, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEidolonSacProbe
{
    static size_t BroodAmount() { return offsetof(CDlgEidolonSac, m_nBroodAmount); }
};

TEST_CLASS(ClientDlgEidolonSacHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgEidolonSacProbe::BroodAmount(), int)
        MK_NEXT(offsetof(CDlgEidolonSac, m_BtnBatchHatch), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonSac, m_StaTitle1), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonSac, m_StaTitle2), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonSac, m_GriEggs), CMyGrid)
        MK_NEXT(offsetof(CDlgEidolonSac, m_GriBrood), CMyGrid)
        Assert::IsTrue(sizeof(CDlgEidolonSac) == RoundUp(o, __alignof(CDlgEidolonSac)));
    }
};
