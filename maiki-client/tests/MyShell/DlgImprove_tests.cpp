#include "stdafx.h"
#include "MyShell.h"
#include "DlgImprove.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgImprove>::value, "");
static_assert(std::is_same<decltype(&CDlgImprove::Show), BOOL (CDlgImprove::*)()>::value, "");
static_assert(CDlgImprove::IDD == 211, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgImproveProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgImprove, m_bFlash), BYTE)
        MK_NEXT(offsetof(CDlgImprove, m_dwFlashTime), DWORD)
        MK_NEXT(offsetof(CDlgImprove, m_nIconRealID), int)
        MK_NEXT(offsetof(CDlgImprove, m_GoodID), OBJID)
        MK_NEXT(offsetof(CDlgImprove, m_GemID), OBJID)
        MK_NEXT(offsetof(CDlgImprove, m_pItemCopy), CItem*)
        MK_NEXT(offsetof(CDlgImprove, m_pGemItem), CItem*)
        MK_NEXT(offsetof(CDlgImprove, m_bForging), BOOL)
        MK_NEXT(offsetof(CDlgImprove, m_idGemType), OBJID)
        MK_NEXT(offsetof(CDlgImprove, m_bShowGem), BOOL)
        MK_NEXT(offsetof(CDlgImprove, m_ImgForge), CMyImage)
        MK_NEXT(offsetof(CDlgImprove, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgImprove, m_ImgSword), CMyImage)
        MK_NEXT(offsetof(CDlgImprove, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgImprove, m_ImproveBtnCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgImprove, m_ImproveBtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgImprove, m_ImproveImaGood), CMyImage)
        MK_NEXT(offsetof(CDlgImprove, m_ImproveImaGem), CMyImage)
        MK_NEXT(offsetof(CDlgImprove, m_ImproveBtnImp), CMyButton)
        MK_NEXT(offsetof(CDlgImprove, m_nImproveType), int)
    }
};

TEST_CLASS(ClientDlgImproveHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgImproveProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgImprove) == RoundUp(o, __alignof(CDlgImprove)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgImprove, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgImprove, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
