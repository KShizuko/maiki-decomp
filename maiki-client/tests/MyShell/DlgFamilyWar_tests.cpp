#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyWar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyWar>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyWar>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::Show), BOOL (CDlgFamilyWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::SetWarInfo), void (CDlgFamilyWar::*)(DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::Refresh), void (CDlgFamilyWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::ShowAvoidWar), void (CDlgFamilyWar::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::IsEntryOpen), BOOL (CDlgFamilyWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::IsOutsideWarTime), BOOL (*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWar::GetOccupyMap), DWORD (CDlgFamilyWar::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyWarProbe
{
    static_assert(CDlgFamilyWar::IDD == 501, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyWar, m_dwMode), DWORD)
        MK_NEXT(offsetof(CDlgFamilyWar, m_dwChallenge), DWORD)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaAvoidWar), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnAvoidWar), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaEnterTip), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnAbandon), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaGainDays), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_ImgGain), CMyImage)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaGainTip), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnGain), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_ImgPrize), CMyImage)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaPrize), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaApplied), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaOccupier), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaOccupy), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaFee), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_StaFeeLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWar, m_BtnChallenge), CMyButton)
    }
};

TEST_CLASS(ClientDlgFamilyWarHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyWarProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyWar) == RoundUp(o, __alignof(CDlgFamilyWar)));
    }
    TEST_METHOD(TheVc6SizesSumToTheObject)
    {
        Assert::IsTrue(0xE0 + 2 * 4 + 14 * 0x150 + 8 * 0x2A4 + 2 * 0x19C == 0x2BA0);
    }
};
