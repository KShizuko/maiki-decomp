#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterLuck.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterLuck>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterLuck::Show), BOOL (CDlgMonsterLuck::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterLuckProbe
{
    static_assert(CDlgMonsterLuck::IDD == 438, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterLuck, m_nPick), int)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_idMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_3dMonster), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_bMonster), BOOL)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_bItem), BOOL)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_bSuccess), BOOL)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_nMode), int)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_StaItemName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_StaMonsterName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_StaMonster), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterLuck, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterLuckHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterLuckProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterLuck) == RoundUp(o, __alignof(CDlgMonsterLuck)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterLuck, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterLuck, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
