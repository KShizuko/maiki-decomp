#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "BoothNpc.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct BoothNpcProbe
{
    static DWORD Item0(CBoothNpc* p) { return p->m_dwItem0; }
    static DWORD Item1(CBoothNpc* p) { return p->m_dwItem1; }
    static size_t OffItem0() { return offsetof(CBoothNpc, m_dwItem0); }
};

static_assert(sizeof(CBoothNpc) == 0x54, "");
static_assert(_VAR_ITEM0 == 16 && _VAR_ITEM1 == 17, "");

TEST_CLASS(RoleViewBoothNpc)
{
public:
    TEST_METHOD(TheBoothAndItsBlock)
    {
        Fakes::Reset();
        Assert::IsTrue(BoothNpcProbe::OffItem0() == 0x4C);
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_BOOTH);
        Assert::IsNotNull(pView);
        CBoothNpc* p = static_cast<CBoothNpc*>(pView);
        Assert::IsTrue(BoothNpcProbe::Item0(p) == 0 && BoothNpcProbe::Item1(p) == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 1) != 0);
        Assert::IsFalse(pView->SetVariable(_VAR_HAIR, 1) != 0);
        Assert::AreEqual(1u, (unsigned) pView->GetVariable(_VAR_DIR));
        Assert::AreEqual(10, pView->SetAction(100));
        for (int x = 7; x <= 14; x++)
            for (int y = 18; y <= 25; y++)
                Assert::AreEqual(x >= 8 && x <= 13 && y >= 20 && y <= 23, pView->HitTest(x, y, 10, 20) != 0);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->Draw(1, 2) != 0);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }
};
