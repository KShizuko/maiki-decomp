#include "stdafx.h"
#include "MyShell.h"
#include "DlgFriend.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgFriend>::value, "");
static_assert(CDlgFriend::IDD == 160, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFriendProbe
{
    static size_t CurIndex() { return offsetof(CDlgFriend, m_nCurIndex); }
    static size_t SortType() { return offsetof(CDlgFriend, m_btSortType); }
    static size_t OnlineAmount() { return offsetof(CDlgFriend, m_nOnlineAmount); }
};

TEST_CLASS(ClientDlgFriendHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgFriendProbe::CurIndex(), int)
        MK_NEXT(DlgFriendProbe::SortType(), BYTE)
        MK_NEXT(DlgFriendProbe::OnlineAmount(), int)
    }

    TEST_METHOD(TheCardsSitWhereClearFriendListReadsThem)
    {
        size_t o = DlgFriendProbe::OnlineAmount() + sizeof(int);
        MK_NEXT(offsetof(CDlgFriend, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgFriend, m_StaStirps1), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaSex1), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaPro1), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaLev1), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_BtnMsg1), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_BtnDel1), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgFriend, m_StaStirps2), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaSex2), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaPro2), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaLev2), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_BtnMsg2), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_BtnDel2), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgFriend, m_StaStirps3), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaSex3), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaPro3), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_StaLev3), CMyStatic)
        MK_NEXT(offsetof(CDlgFriend, m_BtnMsg3), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_BtnDel3), CMyButton)
        MK_NEXT(offsetof(CDlgFriend, m_BtnSortOnline), CMyButton)
    }
};
