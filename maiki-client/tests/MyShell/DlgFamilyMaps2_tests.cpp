#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyMaps2.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyMaps2>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyMaps2>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyMaps2::Show), BOOL (CDlgFamilyMaps2::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyMaps2::Refresh), void (CDlgFamilyMaps2::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyMaps2Probe
{
    static_assert(CDlgFamilyMaps2::IDD == 502, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState10), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState9), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState8), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState7), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState6), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState5), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState4), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState3), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState2), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState1), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaState0), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter10), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter9), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter8), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter7), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter6), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter5), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter4), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter3), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter2), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter1), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnEnter0), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnHortation), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2514), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2527), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2526), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2525), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2524), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2523), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2522), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2521), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2520), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2519), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2518), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2517), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2516), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2533), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2532), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2531), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2530), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2529), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2528), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2507), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2515), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2509), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2508), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2506), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2505), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2504), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2503), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2502), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2501), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2499), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2513), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2512), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2511), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2510), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_Sta2498), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_ChkOccupy), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_ChkLucre), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_ChkCircs), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_pStaMap4), CMyStatic*[3][5])
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_pStaMap5), CMyStatic*[3][6])
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_pStaState), CMyStatic*[11])
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_pBtnEnter), CMyButton*[11])
        MK_NEXT(offsetof(CDlgFamilyMaps2, m_pChkTab), CMyCheck*[3])
    }
};

TEST_CLASS(ClientDlgFamilyMaps2Header)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyMaps2Probe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyMaps2) == RoundUp(o, __alignof(CDlgFamilyMaps2)));
    }
};
