#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyMaps.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyMaps>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyMaps>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyMaps::Show), BOOL (CDlgFamilyMaps::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyMaps::Refresh), void (CDlgFamilyMaps::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyMapsProbe
{
    static_assert(CDlgFamilyMaps::IDD == 498, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter8), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter7), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter6), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter5), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter4), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter3), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter2), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter1), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnEnter0), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState8), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState7), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState6), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState5), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState4), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState3), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState2), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState1), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaState0), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnHortation), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_ChkCircs), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_ChkOccupy), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_ChkLucre), CMyCheck)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2483), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2473), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2466), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2491), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2490), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2489), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2488), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2487), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2486), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2485), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2484), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2494), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2495), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2493), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2492), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2479), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2478), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2477), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2476), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2475), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2474), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2482), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2481), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2480), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2471), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2468), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2470), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2467), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2472), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_Sta2469), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pBtnEnter), CMyButton*[9])
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pStaState), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pStaMap1), CMyStatic*[3][2])
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pStaMap2), CMyStatic*[3][3])
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pStaMap3), CMyStatic*[3][4])
        MK_NEXT(offsetof(CDlgFamilyMaps, m_pChkTab), CMyCheck*[3])
    }
};

TEST_CLASS(ClientDlgFamilyMapsHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyMapsProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyMaps) == RoundUp(o, __alignof(CDlgFamilyMaps)));
    }
};
