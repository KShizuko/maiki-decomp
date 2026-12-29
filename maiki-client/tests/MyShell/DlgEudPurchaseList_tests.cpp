#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchaseList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchaseList>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchaseList>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseList::Show), BOOL (CDlgEudPurchaseList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseList::ShowList), void (CDlgEudPurchaseList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseList::SetListType), void (CDlgEudPurchaseList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseList::SetPage), void (CDlgEudPurchaseList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseList::GetListType), int (CDlgEudPurchaseList::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchaseListProbe
{
    static_assert(CDlgEudPurchaseList::IDD == 469, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_pBtnDetail), CMyButton*[6])
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_pStaLine), CMyStatic*[6])
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_nPageEnd), int)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_nListType), int)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_nHeadRow), int)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaAttr), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaKind), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnPageLeft), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_StaLine1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnPageRight), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnOK), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail6), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseList, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchaseListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchaseListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchaseList) == RoundUp(o, __alignof(CDlgEudPurchaseList)));
    }
    TEST_METHOD(TheVc6SizesSumToTheObject)
    {
        Assert::IsTrue(0xE0 + 15 * 4 + 10 * 0x150 + 11 * 0x2A4 == 0x2B48);
    }
};
