#include "stdafx.h"
#include "MyShell.h"
#include "DlgCost.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCost>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef BOOL CostReset[2];

struct DlgCostProbe
{
    static size_t Reset() { return offsetof(CDlgCost, m_bReset); }
    static size_t Effect() { return offsetof(CDlgCost, m_objEffect); }
    static size_t PtEffect() { return offsetof(CDlgCost, m_ptEffect); }
    static size_t PriceType() { return offsetof(CDlgCost, m_btPriceType); }
    static size_t Str94() { return offsetof(CDlgCost, m_str94); }
    static size_t SkipPoint() { return offsetof(CDlgCost, m_nSkipPoint); }
    static size_t SkipGold() { return offsetof(CDlgCost, m_nSkipGold); }
    static size_t PriceAsked() { return offsetof(CDlgCost, m_bPriceAsked); }
    static size_t ItemID() { return offsetof(CDlgCost, m_idItem); }
};

TEST_CLASS(ClientDlgCostHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgCost::IDD == 431);
        Assert::IsTrue(sizeof(CRoleEffect) == 0x14);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgCostProbe::Reset(), CostReset)
        MK_NEXT(DlgCostProbe::Effect(), CRoleEffect)
        MK_NEXT(DlgCostProbe::PtEffect(), CPoint)
        MK_NEXT(DlgCostProbe::PriceType(), BYTE)
        MK_NEXT(DlgCostProbe::Str94(), CString)
        MK_NEXT(DlgCostProbe::SkipPoint(), int)
        MK_NEXT(DlgCostProbe::SkipGold(), int)
        MK_NEXT(DlgCostProbe::PriceAsked(), BOOL)
        MK_NEXT(DlgCostProbe::ItemID(), OBJID)
        MK_NEXT(offsetof(CDlgCost, m_ImgPoint), CMyImage)
        MK_NEXT(offsetof(CDlgCost, m_ImgGold), CMyImage)
        MK_NEXT(offsetof(CDlgCost, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgCost, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCost, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgCost, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgCost, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgCost, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCost, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCost, m_EdtPoint), CMyEdit)
        MK_NEXT(offsetof(CDlgCost, m_EdtGold), CMyEdit)
        MK_NEXT(offsetof(CDlgCost, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgCost) == RoundUp(o, __alignof(CDlgCost)));
    }
};
