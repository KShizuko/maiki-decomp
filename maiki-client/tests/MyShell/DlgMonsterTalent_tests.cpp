#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterTalent.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterTalent>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterTalent::Show), BOOL (CDlgMonsterTalent::*)()>::value, "");
static_assert(CDlgMonsterTalent::IDD == 445, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgMonsterTalentHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMonsterTalent, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgMonsterTalent, m_GriSkill), CMyGrid)
        Assert::IsTrue(sizeof(CDlgMonsterTalent) == RoundUp(o, __alignof(CDlgMonsterTalent)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterTalent, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterTalent, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
