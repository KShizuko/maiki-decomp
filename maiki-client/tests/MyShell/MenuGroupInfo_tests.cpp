#include "stdafx.h"
#include "MyShell.h"
#include "MenuGroupInfo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CMenuGroupInfo>::value, "");
static_assert(std::is_polymorphic<CMenuGroupInfo>::value, "");
static_assert(CMenuGroupInfo::IDD == 391, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct MenuGroupInfoProbe
{
    static size_t Data68() { return offsetof(CMenuGroupInfo, m_nData68); }
};

TEST_CLASS(ClientMenuGroupInfoHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        const size_t b = sizeof(CMyDialog);
        size_t o = b;
        MK_NEXT(MenuGroupInfoProbe::Data68(), int)
        MK_NEXT(offsetof(CMenuGroupInfo, m_btMode), BYTE)
        MK_NEXT(offsetof(CMenuGroupInfo, m_BtnLeader), CMyButton)
        MK_NEXT(offsetof(CMenuGroupInfo, m_BtnKick), CMyButton)
        MK_NEXT(offsetof(CMenuGroupInfo, m_BtnChat), CMyButton)
        MK_NEXT(offsetof(CMenuGroupInfo, m_BtnFriend), CMyButton)
        MK_NEXT(offsetof(CMenuGroupInfo, m_BtnInfo), CMyButton)
        Assert::IsTrue(sizeof(CMenuGroupInfo) == RoundUp(o, __alignof(CMenuGroupInfo)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CMenuGroupInfo, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CMenuGroupInfo, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
