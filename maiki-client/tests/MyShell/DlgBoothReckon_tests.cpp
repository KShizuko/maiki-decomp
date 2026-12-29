#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothReckon.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothReckon>::value, "");
static_assert(std::is_polymorphic<CDlgBoothReckon>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothReckon::Show), BOOL (CDlgBoothReckon::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothReckon::Open), void (CDlgBoothReckon::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothReckon::Refresh), void (CDlgBoothReckon::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothReckon::RefreshCount), void (CDlgBoothReckon::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothReckonProbe
{
    static_assert(CDlgBoothReckon::IDD == 597, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgBoothReckon, m_nState), int)
        MK_NEXT(offsetof(CDlgBoothReckon, m_nRows), int)
        MK_NEXT(offsetof(CDlgBoothReckon, m_nPage), int)
        MK_NEXT(offsetof(CDlgBoothReckon, m_nLastPage), int)
        MK_NEXT(offsetof(CDlgBoothReckon, m_pStaMoney), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgBoothReckon, m_pStaName), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgBoothReckon, m_pStaEmoney), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgBoothReckon, m_pRecord), CBoothRecord*)
        MK_NEXT(offsetof(CDlgBoothReckon, m_Line), BOOTH_RECKON_LINE[9])
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteMoneyLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteEmoneyLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteView), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaRemoteViewLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaLocalView), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaLocalViewLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaSoldLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney6), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney7), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney8), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoney9), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney6), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney7), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney8), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoney9), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaTimeLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoneySum), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoneySumLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoneySum), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoneySumLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaMoneyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaNameTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_StaEmoneyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnSold), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnSelling), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgBoothReckon, m_dwData5180), DWORD)
    }
};

TEST_CLASS(ClientDlgBoothReckonHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgBoothReckonProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgBoothReckon) == RoundUp(o, __alignof(CDlgBoothReckon)));
    }
};
