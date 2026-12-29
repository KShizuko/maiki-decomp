#include "stdafx.h"
#include "MyShell.h"
#include "DlgGmAppeal.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgGmAppeal::IDD == 687, "");
static_assert(std::is_base_of<CMyDialog, CDlgGmAppeal>::value, "");
static_assert(0xE0 + 2 * 0x150 + 0x120 + 7 * 0x2A4 + 4 * 4 == 0x172C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgGmAppealHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgGmAppeal, m_StaNotPop), CMyStatic)
        MK_NEXT(offsetof(CDlgGmAppeal, m_ChkNotPop), CMyCheck)
        MK_NEXT(offsetof(CDlgGmAppeal, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnRetakeCode), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnReport), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnFreeze), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnDelRole), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnCodeLose), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnEquipLose), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgGmAppeal, m_bNotPopToday), BOOL)
        MK_NEXT(offsetof(CDlgGmAppeal, m_nPage), int)
        MK_NEXT(offsetof(CDlgGmAppeal, m_dwErrorTimes), DWORD)
        MK_NEXT(offsetof(CDlgGmAppeal, m_nDayOfMonth), int)
        Assert::IsTrue(sizeof(CDlgGmAppeal) == RoundUp(o, __alignof(CDlgGmAppeal)));
    }

    TEST_METHOD(TheAppealsStayAwayOnTheDayTheyWereShut)
    {
        Assert::IsTrue(GmAppealIsShut(1, TRUE, 28, 28));
        Assert::IsFalse(GmAppealIsShut(1, TRUE, 28, 29));
        Assert::IsFalse(GmAppealIsShut(1, FALSE, 28, 28));
        Assert::IsFalse(GmAppealIsShut(0, TRUE, 28, 28));
    }

    TEST_METHOD(TheSecondWrongPasswordOpensThePage)
    {
        DWORD dwTimes = 0;
        Assert::IsFalse(GmAppealAddError(dwTimes) != 0);
        Assert::IsTrue(GmAppealAddError(dwTimes) != 0);
        Assert::IsTrue(GmAppealAddError(dwTimes) != 0);
        Assert::AreEqual(3ul, dwTimes);
        dwTimes = 0x80000000;
        Assert::IsTrue(GmAppealAddError(dwTimes) != 0);
    }
};
