#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothInfo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothInfo>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothInfoProbe
{
    static size_t Data6C() { return offsetof(CDlgBoothInfo, m_nData6C); }
};

TEST_CLASS(ClientDlgBoothInfoHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgBoothInfo::IDD == 455);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgBoothInfoProbe::Data6C(), int)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaText5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaText4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnUserInvest), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnFactionInvest), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnDrop), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_BtnBuy), CMyButton)
        MK_NEXT(offsetof(CDlgBoothInfo, m_pBtnShown), decltype(CDlgBoothInfo::m_pBtnShown))
        Assert::IsTrue(sizeof(CDlgBoothInfo) == RoundUp(o, __alignof(CDlgBoothInfo)));
    }

    TEST_METHOD(TheButtonsStandInACentredRow)
    {
        Assert::AreEqual(74, BoothInfoFirstX(100, 440, 3));
        Assert::AreEqual(41, BoothInfoFirstX(100, 440, 4));
        Assert::AreEqual(-28, BoothInfoFirstX(0, 201, 4));
        Assert::AreEqual(174, BoothInfoNextX(100, 60, 4, 0));
        Assert::AreEqual(166, BoothInfoNextX(100, 60, 4, 1));
        Assert::AreEqual(166, BoothInfoNextX(100, 60, 3, 0));
    }
};
