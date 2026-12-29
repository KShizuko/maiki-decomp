#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchaseAsk.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchaseAsk>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchaseAsk>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseAsk::Show), BOOL (CDlgEudPurchaseAsk::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudPurchaseAsk::SetEudemon), void (CDlgEudPurchaseAsk::*)(OBJID)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchaseAskProbe
{
    static_assert(CDlgEudPurchaseAsk::IDD == 475, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_nPetX), int)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_nPetY), int)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_btTurn), BYTE)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_nRotate), int)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_ImgCrown), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaPetName), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaTypeName), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaData2B0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaAmountLimit), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaMonsterName), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_StaPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_ImgMoney), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_ImgPet), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_ImgInfo02), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_ImgInfo01), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_BtnAgree), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseAsk, m_BtnRefuse), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchaseAskHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchaseAskProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchaseAsk) == RoundUp(o, __alignof(CDlgEudPurchaseAsk)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedSlideAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudPurchaseAsk, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudPurchaseAsk, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudPurchaseAsk, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgEudPurchaseAsk, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
        Assert::IsTrue(offsetof(CDlgEudPurchaseAsk, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
