#include "stdafx.h"
#include "MyShell.h"
#include "DlgChannel.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgChannel>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgChannelHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgChannel::IDD == 405);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgChannel, m_ChkSetup), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkAll), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkSystem), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkAboutMe), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkAuction), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkSyndicate), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkFriend), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkTeam), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkPrivate), CMyCheck)
        MK_NEXT(offsetof(CDlgChannel, m_ChkTalk), CMyCheck)
        Assert::IsTrue(sizeof(CDlgChannel) == RoundUp(o, __alignof(CDlgChannel)));
    }
};
