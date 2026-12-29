#include "stdafx.h"
#include "MyShell.h"
#include "DlgNobilityDonate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNobilityDonate>::value, "");
static_assert(std::is_polymorphic<CDlgNobilityDonate>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityDonate::Show), BOOL (CDlgNobilityDonate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityDonate::Refresh), void (CDlgNobilityDonate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityDonate::GetDonation), void (CDlgNobilityDonate::*)(__int64*, DWORD*)>::value, "");
static_assert(NOBILITYDONATE_TITLES == 6, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNobilityDonateProbe
{
    static_assert(CDlgNobilityDonate::IDD == 510, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgNobilityDonate, m_nChange), int)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnChatEffect), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaUnused), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule6), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule5), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule4), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule3), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule2), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaRule1), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkViscount), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkBaron), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkKing), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkMarquis), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkDuke), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_ChkEarl), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_EditDonation), CMyEdit)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnList), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_BtnDonate), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_nTitle), int)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_infoRule), NOBILITY_RULE[6])
        MK_NEXT(offsetof(CDlgNobilityDonate, m_pStaRule), CMyStatic*[6])
        MK_NEXT(offsetof(CDlgNobilityDonate, m_pChkTitle), CMyCheck*[6])
        MK_NEXT(offsetof(CDlgNobilityDonate, m_i64Donation), __int64)
        MK_NEXT(offsetof(CDlgNobilityDonate, m_nEmoney), int)
    }

    static void CheckRule(size_t& o)
    {
        MK_NEXT(offsetof(NOBILITY_RULE, nPlaces), int)
        MK_NEXT(offsetof(NOBILITY_RULE, strCondition), std::string)
        MK_NEXT(offsetof(NOBILITY_RULE, nLevel), int)
    }
};

TEST_CLASS(ClientDlgNobilityDonateHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgNobilityDonateProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgNobilityDonate) == RoundUp(o, __alignof(CDlgNobilityDonate)));
    }
    TEST_METHOD(TheRuleKeepsItsOrder)
    {
        size_t o = 0;
        DlgNobilityDonateProbe::CheckRule(o);
        Assert::IsTrue(sizeof(NOBILITY_RULE) == RoundUp(o, __alignof(NOBILITY_RULE)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNobilityDonate, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNobilityDonate, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgNobilityDonate, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgNobilityDonate, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
    TEST_METHOD(ATitleAsksForItsThresholdLessTheDonation)
    {
        Assert::IsTrue(NobilityNeed(0, 0) == 3000000);
        Assert::IsTrue(NobilityNeed(5000000, 2000001) == 3000000);
        Assert::IsTrue(NobilityNeed(5000000, 2000000) == 3000001);
        Assert::IsTrue(NobilityNeed(1000000, 9000000) == 3000000);
        Assert::IsTrue(NobilityNeed(9000000000, 1) == 9000000000);
    }
    TEST_METHOD(TheTabsBelowTheHeldTitleAreGreyed)
    {
        int nFrom = 0, nTab = 0;
        Assert::AreEqual(7, NobilityTabsByRank(0, &nFrom, &nTab)); Assert::AreEqual(6, nFrom); Assert::AreEqual(5, nTab);
        Assert::AreEqual(1, NobilityTabsByRank(1, &nFrom, &nTab)); Assert::AreEqual(0, nFrom); Assert::AreEqual(-1, nTab);
        Assert::AreEqual(1, NobilityTabsByRank(2, &nFrom, &nTab)); Assert::AreEqual(0, nFrom); Assert::AreEqual(-1, nTab);
        Assert::AreEqual(1, NobilityTabsByRank(3, &nFrom, &nTab)); Assert::AreEqual(1, nFrom); Assert::AreEqual(0, nTab);
        Assert::AreEqual(3, NobilityTabsByRank(4, &nFrom, &nTab)); Assert::AreEqual(2, nFrom); Assert::AreEqual(1, nTab);
        Assert::AreEqual(6, NobilityTabsByRank(7, &nFrom, &nTab)); Assert::AreEqual(5, nFrom); Assert::AreEqual(4, nTab);
    }
};
