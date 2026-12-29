#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeleportList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeleportList>::value, "");
static_assert(std::is_polymorphic<CDlgTeleportList>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportList::Show), BOOL (CDlgTeleportList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportList::PreTranslateMessage), BOOL (CDlgTeleportList::*)(MSG*)>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportList::Open), void (CDlgTeleportList::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportList::Refresh), void (CDlgTeleportList::*)()>::value, "");
static_assert(CDlgTeleportList::ROW_AMOUNT == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);
#define MK_STA(m) MK_NEXT(offsetof(CDlgTeleportList, m), CMyStatic)
#define MK_BTN(m) MK_NEXT(offsetof(CDlgTeleportList, m), CMyButton)

struct DlgTeleportListProbe
{
    static_assert(CDlgTeleportList::IDD == 646, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeleportList, m_setData0E0), std::vector<std::string>)
        MK_NEXT(offsetof(CDlgTeleportList, m_dwData0F0), DWORD)
        MK_NEXT(offsetof(CDlgTeleportList, m_nPage), int)
        MK_NEXT(offsetof(CDlgTeleportList, m_nPageMax), int)
        MK_NEXT(offsetof(CDlgTeleportList, m_bMore), BOOL)
        MK_NEXT(offsetof(CDlgTeleportList, m_dwKind), DWORD)
        MK_NEXT(offsetof(CDlgTeleportList, m_pStaName), CMyStatic*[5])
        MK_STA(m_StaTitle) MK_STA(m_StaName5) MK_STA(m_StaName4) MK_STA(m_StaName3) MK_STA(m_StaName2) MK_STA(m_StaName1)
        MK_BTN(m_BtnPageDown) MK_BTN(m_BtnPageUp)
    }
};

TEST_CLASS(ClientDlgTeleportListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeleportListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTeleportList) == RoundUp(o, __alignof(CDlgTeleportList)));
    }
};
