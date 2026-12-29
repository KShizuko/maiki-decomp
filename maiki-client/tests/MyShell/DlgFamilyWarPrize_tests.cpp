#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyWarPrize.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyWarPrize>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyWarPrize>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWarPrize::Show), BOOL (CDlgFamilyWarPrize::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWarPrize::Refresh), void (CDlgFamilyWarPrize::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyWarPrizeProbe
{
    static_assert(CDlgFamilyWarPrize::IDD == 503, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_BtnHortation), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2515), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2498), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2483), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2473), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2477), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2476), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2475), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2474), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2471), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_Sta2466), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_ChkOccupy), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_ChkLucre), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_ChkCircs), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_pStaPrize), CMyStatic*[2][5])
        MK_NEXT(offsetof(CDlgFamilyWarPrize, m_pChkTab), CMyCheck*[3])
    }
};

TEST_CLASS(ClientDlgFamilyWarPrizeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyWarPrizeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyWarPrize) == RoundUp(o, __alignof(CDlgFamilyWarPrize)));
    }
};
