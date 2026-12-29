#include "stdafx.h"
#include "MyShell.h"
#include "DlgKnightageMemList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgKnightageMemList>::value, "");
static_assert(std::is_same<decltype(&CDlgKnightageMemList::Show), void (CDlgKnightageMemList::*)(int, int)>::value, "");
static_assert(std::is_polymorphic<CDlgKnightageMemList>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgKnightageMemListProbe
{
    static_assert(CDlgKnightageMemList::IDD == 309, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgKnightageMemList, m_idSelMember), DWORD)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_strDataE4), std::string)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_nCurSelMember), int)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_nMemberIndex), int)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_strSelName), std::string)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_DlgFacState), CDlgFacState)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_BtnExpel), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_BtnDemise), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_StaBg), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_StaTeamHead1), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageMemList, m_MemberList), CMyList)
    }
};

TEST_CLASS(ClientDlgKnightageMemListHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgKnightageMemListProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgKnightageMemList) == RoundUp(o, __alignof(CDlgKnightageMemList)));
        Assert::IsTrue(offsetof(CDlgKnightageMemList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgKnightageMemList, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
