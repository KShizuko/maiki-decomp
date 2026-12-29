#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudemonRebirth.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudemonRebirth>::value, "");
static_assert(std::is_polymorphic<CDlgEudemonRebirth>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRebirth::Show), BOOL (CDlgEudemonRebirth::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRebirth::Refresh), void (CDlgEudemonRebirth::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRebirth::Claim), void (CDlgEudemonRebirth::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRebirth::GetMaxAmount), int (CDlgEudemonRebirth::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRebirth::GetHoverItemID), OBJID (CDlgEudemonRebirth::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudemonRebirthProbe
{
    static_assert(CDlgEudemonRebirth::IDD == 651, "");
    static_assert(CDlgEudemonRebirth::ROW_AMOUNT == 5, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaimTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaim5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirthTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirth5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQuality5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQualityTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgBack5), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgHead5), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnOne5), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnMax5), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgHead4), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgBack4), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgBack3), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgBack2), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_ImgBack1), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaStock), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirthTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirth4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirthTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirth3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirthTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirth2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirthTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaRebirth1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQualityTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQuality4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQualityTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQuality3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQualityTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQuality2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQualityTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaQuality1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaimTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaim4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaimTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaim3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaimTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaim2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaimTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_StaClaim1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnOne4), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnOne3), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnOne2), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnOne1), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnMax4), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnMax3), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnMax2), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnMax1), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaQuality), decltype(CDlgEudemonRebirth::m_pStaQuality))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaQualityTx), decltype(CDlgEudemonRebirth::m_pStaQualityTx))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaRebirth), decltype(CDlgEudemonRebirth::m_pStaRebirth))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaRebirthTx), decltype(CDlgEudemonRebirth::m_pStaRebirthTx))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaClaim), decltype(CDlgEudemonRebirth::m_pStaClaim))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pStaClaimTx), decltype(CDlgEudemonRebirth::m_pStaClaimTx))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pBtnOne), decltype(CDlgEudemonRebirth::m_pBtnOne))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pBtnMax), decltype(CDlgEudemonRebirth::m_pBtnMax))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pImgBack), decltype(CDlgEudemonRebirth::m_pImgBack))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_pImgHead), decltype(CDlgEudemonRebirth::m_pImgHead))
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_nPage), int)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_nLastPage), int)
        MK_NEXT(offsetof(CDlgEudemonRebirth, m_nRow), int)
    }
};

TEST_CLASS(ClientDlgEudemonRebirthHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudemonRebirthProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudemonRebirth) == RoundUp(o, __alignof(CDlgEudemonRebirth)));
    }
};
