#include "stdafx.h"
#include "MyShell.h"
#include "DlgSpecialRepair.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSpecialRepair>::value, "");
static_assert(std::is_polymorphic<CDlgSpecialRepair>::value, "");
static_assert(std::is_same<decltype(&CDlgSpecialRepair::Show), BOOL (CDlgSpecialRepair::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSpecialRepairProbe
{
    static_assert(CDlgSpecialRepair::IDD == 408, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSpecialRepair, m_idNpc), OBJID)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_bReady), BOOL)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_idOre), OBJID)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_idPickItem), OBJID)
        Assert::IsTrue(offsetof(CDlgSpecialRepair, m_idPickItem) - offsetof(CDlgSpecialRepair, m_idNpc) == 0x10);
        MK_NEXT(offsetof(CDlgSpecialRepair, m_StaOre), CMyStatic)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_StaItem), CMyStatic)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_ImgHammer), CMyImage)
        MK_NEXT(offsetof(CDlgSpecialRepair, m_ImgOre), CMyImage)
    }
};

TEST_CLASS(ClientDlgSpecialRepairHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSpecialRepairProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSpecialRepair) == RoundUp(o, __alignof(CDlgSpecialRepair)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSpecialRepair, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSpecialRepair, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
