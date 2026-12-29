#include "stdafx.h"
#include "MyShell.h"
#include "DlgKnightage.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgKnightage>::value, "");
static_assert(std::is_polymorphic<CDlgKnightage>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgKnightageProbe
{
    static_assert(CDlgKnightage::IDD == 307, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgKnightage, m_nPageMode), int)
        MK_NEXT(offsetof(CDlgKnightage, m_dwDataE4), DWORD)
        MK_NEXT(offsetof(CDlgKnightage, m_iCurDlg), int)
        MK_NEXT(offsetof(CDlgKnightage, m_DlgKnightageBase), CDlgKnightageBase)
        MK_NEXT(offsetof(CDlgKnightage, m_DlgKnightageMemList), CDlgKnightageMemList)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnUpPower), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnRecon), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnRecruit), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_ChkFamily), CMyCheck)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnDisband), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1706), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1705), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1704), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1703), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1702), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1701), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1700), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1699), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1698), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1697), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1696), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_Sta1695), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_ImgSynIcon), CMyImage)
        MK_NEXT(offsetof(CDlgKnightage, m_ImgFamilyIcon), CMyImage)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnQuitFamily), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnQuitSyn), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightage, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgKnightage, m_ChkMember), CMyCheck)
        MK_NEXT(offsetof(CDlgKnightage, m_ChkEnemy), CMyCheck)
        MK_NEXT(offsetof(CDlgKnightage, m_ChkBillBoard), CMyCheck)
        MK_NEXT(offsetof(CDlgKnightage, m_ChkBase), CMyCheck)
        MK_NEXT(offsetof(CDlgKnightage, m_CloseBtn), CMyButton)
    }
};

TEST_CLASS(ClientDlgKnightageHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgKnightageProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgKnightage) == RoundUp(o, __alignof(CDlgKnightage)));
        Assert::IsTrue(offsetof(CDlgKnightage, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgKnightage, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
