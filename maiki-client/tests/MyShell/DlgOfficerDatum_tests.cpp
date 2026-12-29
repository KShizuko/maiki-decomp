#include "stdafx.h"
#include "MyShell.h"
#include "DlgOfficerDatum.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgOfficerDatum>::value, "");
static_assert(std::is_polymorphic<CDlgOfficerDatum>::value, "");
static_assert(std::is_same<decltype(&CDlgOfficerDatum::Show), BOOL (CDlgOfficerDatum::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgOfficerDatum::Refresh), void (CDlgOfficerDatum::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgOfficerDatumProbe
{
    static_assert(CDlgOfficerDatum::IDD == 523, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaLevelTip), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaHeadShare), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaHeadName), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName10), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare9), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare8), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare7), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare6), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare10), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaShare1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaHeadNote), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaHeadNum), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum9), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum8), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum7), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum6), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum10), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_StaNum1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach9), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach8), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach7), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach6), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach5), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach4), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach3), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach2), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach10), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnReach1), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnMoreInfo), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest9), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest8), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest7), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest6), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest5), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest4), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest3), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest2), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest10), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnRequest1), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant9), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant8), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant7), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant6), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant5), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant4), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant3), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant2), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant10), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_BtnVacant1), CMyButton)
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pStaName), CMyStatic*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pStaNum), CMyStatic*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pStaShare), CMyStatic*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pBtnReach), CMyButton*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pBtnVacant), CMyButton*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_pBtnRequest), CMyButton*[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_strReachTip), std::string[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_strVacantTip), std::string[10])
        MK_NEXT(offsetof(CDlgOfficerDatum, m_strRequestTip), std::string[10])
    }
};

TEST_CLASS(ClientDlgOfficerDatumHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgOfficerDatumProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgOfficerDatum) == RoundUp(o, __alignof(CDlgOfficerDatum)));
    }
};
