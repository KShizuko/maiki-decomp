#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterNpc.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterNpc>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterNpcProbe
{
    static_assert(CDlgMonsterNpc::IDD == 343, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterNpc, m_BtnOpenHatch), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNpc, m_BtnOpenDepot), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNpc, m_BtnImprove), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNpc, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNpc, m_BtnAlive), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNpc, m_IdNpc), OBJID)
    }

    static size_t ButtonsSpan()
    {
        return offsetof(CDlgMonsterNpc, m_IdNpc) - offsetof(CDlgMonsterNpc, m_BtnOpenHatch);
    }
};

TEST_CLASS(ClientDlgMonsterNpcHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheReferencesOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterNpcProbe::Check(o);
        Assert::IsTrue(DlgMonsterNpcProbe::ButtonsSpan() == 5 * sizeof(CMyButton));
    }
};
