#include "stdafx.h"
#include "MyShell.h"
#include "MenuGroup.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CMenuGroup>::value, "");
static_assert(std::is_polymorphic<CMenuGroup>::value, "");
static_assert(CMenuGroup::IDD == 268, "");
static_assert(MENU_GROUP_CLICK == 5000 && GEAR_CLICK == 5001 && MONEY_CLICK == 5002 && ITEM_CLICK == 5003 && JOIN_CLICK == 5004 &&
              OTHER_CLICK == 5005, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct MenuGroupProbe
{
    static size_t Parent() { return offsetof(CMenuGroup, m_ParentWnd); }
};

TEST_CLASS(ClientMenuGroupHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = sizeof(CMyDialog);
        size_t o = b;
        MK_NEXT(offsetof(CMenuGroup, m_bCreate), BOOL)
        MK_NEXT(MenuGroupProbe::Parent(), CWnd*)
        MK_NEXT(offsetof(CMenuGroup, m_StaOther), CMyStatic)
        MK_NEXT(offsetof(CMenuGroup, m_GroupChkOther), CMyCheck)
        MK_NEXT(offsetof(CMenuGroup, m_StaGem), CMyStatic)
        MK_NEXT(offsetof(CMenuGroup, m_StaMoney), CMyStatic)
        MK_NEXT(offsetof(CMenuGroup, m_StaEquip), CMyStatic)
        MK_NEXT(offsetof(CMenuGroup, m_StaEudemon), CMyStatic)
        MK_NEXT(offsetof(CMenuGroup, m_GroupChkJoin), CMyCheck)
        MK_NEXT(offsetof(CMenuGroup, m_GroupChkStop), CMyCheck)
        MK_NEXT(offsetof(CMenuGroup, m_GroupChkMoney), CMyCheck)
        MK_NEXT(offsetof(CMenuGroup, m_GroupChkItem), CMyCheck)
        Assert::IsTrue(sizeof(CMenuGroup) == RoundUp(o, __alignof(CMenuGroup)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CMenuGroup, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CMenuGroup, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
