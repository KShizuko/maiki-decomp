#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeamList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeamList>::value, "");
static_assert(std::is_polymorphic<CDlgTeamList>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamList::Show), BOOL (CDlgTeamList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamList::Refresh), void (CDlgTeamList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamList::Join), void (CDlgTeamList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamList::Detail), void (CDlgTeamList::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeamListProbe
{
    static_assert(CDlgTeamList::IDD == 650, "");
    static_assert(CDlgTeamList::ROW_AMOUNT == 5, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeamList, m_dwPage), DWORD)
        MK_NEXT(offsetof(CDlgTeamList, m_dwPageAmount), DWORD)
        MK_NEXT(offsetof(CDlgTeamList, m_pBtnDetail), decltype(CDlgTeamList::m_pBtnDetail))
        MK_NEXT(offsetof(CDlgTeamList, m_pBtnJoin), decltype(CDlgTeamList::m_pBtnJoin))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaActive), decltype(CDlgTeamList::m_pStaActive))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaMember), decltype(CDlgTeamList::m_pStaMember))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaLeader), decltype(CDlgTeamList::m_pStaLeader))
        MK_NEXT(offsetof(CDlgTeamList, m_pImgExp), decltype(CDlgTeamList::m_pImgExp))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaLeaderLabel), decltype(CDlgTeamList::m_pStaLeaderLabel))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaMemberLabel), decltype(CDlgTeamList::m_pStaMemberLabel))
        MK_NEXT(offsetof(CDlgTeamList, m_pStaActiveLabel), decltype(CDlgTeamList::m_pStaActiveLabel))
        MK_NEXT(offsetof(CDlgTeamList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeaderLabel1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeaderLabel2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeaderLabel3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeaderLabel4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeaderLabel5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeader1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeader2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeader3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeader4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaLeader5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMemberLabel1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMemberLabel2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMemberLabel3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMemberLabel4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMemberLabel5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMember1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMember2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMember3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMember4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaMember5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActiveLabel1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActiveLabel2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActiveLabel3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActiveLabel4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActiveLabel5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActive1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActive2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActive3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActive4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_StaActive5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamList, m_ImgExp5), CMyImage)
        MK_NEXT(offsetof(CDlgTeamList, m_ImgExp4), CMyImage)
        MK_NEXT(offsetof(CDlgTeamList, m_ImgExp3), CMyImage)
        MK_NEXT(offsetof(CDlgTeamList, m_ImgExp2), CMyImage)
        MK_NEXT(offsetof(CDlgTeamList, m_ImgExp1), CMyImage)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnJoin5), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnJoin4), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnJoin3), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnJoin2), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnJoin1), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTeamList, m_BtnCloseX), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeamListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeamListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTeamList) == RoundUp(o, __alignof(CDlgTeamList)));
    }
};
