#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonRequest.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEidolonRequest>::value, "");
static_assert(std::is_polymorphic<CDlgEidolonRequest>::value, "");
static_assert(CDlgEidolonRequest::IDD == 462, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEidolonRequestProbe
{
    static size_t DropList() { return offsetof(CDlgEidolonRequest, m_btDropList); }
    static size_t Type() { return offsetof(CDlgEidolonRequest, m_wType); }
    static size_t Attrib() { return offsetof(CDlgEidolonRequest, m_wAttrib); }
    static size_t Effect() { return offsetof(CDlgEidolonRequest, m_objEffect); }
    static size_t PtEffect() { return offsetof(CDlgEidolonRequest, m_ptEffect); }
    static size_t ResetGold() { return offsetof(CDlgEidolonRequest, m_bResetGold); }
    static size_t ResetPoint() { return offsetof(CDlgEidolonRequest, m_bResetPoint); }
    static size_t SkipGold() { return offsetof(CDlgEidolonRequest, m_nSkipGold); }
    static size_t SkipPoint() { return offsetof(CDlgEidolonRequest, m_nSkipPoint); }
    static size_t Decimal() { return offsetof(CDlgEidolonRequest, m_bDecimal); }
    static size_t PriceType() { return offsetof(CDlgEidolonRequest, m_btPriceType); }
    static size_t TipEdit() { return offsetof(CDlgEidolonRequest, m_nTipEdit); }
    static size_t ImageType() { return offsetof(CDlgEidolonRequest, m_dwImageType); }
    static size_t MinGold() { return offsetof(CDlgEidolonRequest, m_dwMinGold); }
    static size_t MinPoint() { return offsetof(CDlgEidolonRequest, m_dwMinPoint); }
    static size_t RbnRank() { return offsetof(CDlgEidolonRequest, m_nRbnRank); }
    static size_t AutoPrice() { return offsetof(CDlgEidolonRequest, m_i64AutoPrice); }
    static size_t Rate() { return offsetof(CDlgEidolonRequest, m_nRate); }
    static size_t PayMode() { return offsetof(CDlgEidolonRequest, m_nPayMode); }
    static size_t AttribType() { return offsetof(CDlgEidolonRequest, m_idAttribType); }
    static size_t RbnType() { return offsetof(CDlgEidolonRequest, m_idRbnType); }
    static size_t HoldButton() { return offsetof(CDlgEidolonRequest, m_nHoldButton); }
    static size_t NumberTyped() { return offsetof(CDlgEidolonRequest, m_btNumberTyped); }
    static size_t Chk() { return offsetof(CDlgEidolonRequest, m_pChk); }
    static size_t Sta() { return offsetof(CDlgEidolonRequest, m_pSta); }
};

TEST_CLASS(ClientDlgEidolonRequestHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCodeStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgEidolonRequestProbe::DropList(), BYTE)
        MK_NEXT(DlgEidolonRequestProbe::Type(), WORD)
        MK_NEXT(DlgEidolonRequestProbe::Attrib(), WORD)
        MK_NEXT(DlgEidolonRequestProbe::Effect(), CRoleEffect)
        MK_NEXT(DlgEidolonRequestProbe::PtEffect(), CPoint)
        MK_NEXT(DlgEidolonRequestProbe::ResetGold(), BOOL)
        MK_NEXT(DlgEidolonRequestProbe::ResetPoint(), BOOL)
        MK_NEXT(DlgEidolonRequestProbe::SkipGold(), int)
        MK_NEXT(DlgEidolonRequestProbe::SkipPoint(), int)
        MK_NEXT(DlgEidolonRequestProbe::Decimal(), BOOL)
        MK_NEXT(DlgEidolonRequestProbe::PriceType(), BYTE)
        MK_NEXT(DlgEidolonRequestProbe::TipEdit(), int)
        MK_NEXT(DlgEidolonRequestProbe::ImageType(), DWORD)
        MK_NEXT(DlgEidolonRequestProbe::MinGold(), DWORD)
        MK_NEXT(DlgEidolonRequestProbe::MinPoint(), DWORD)
        MK_NEXT(DlgEidolonRequestProbe::RbnRank(), int)
        MK_NEXT(DlgEidolonRequestProbe::AutoPrice(), __int64)
        MK_NEXT(DlgEidolonRequestProbe::Rate(), int)
        MK_NEXT(DlgEidolonRequestProbe::PayMode(), int)
        MK_NEXT(DlgEidolonRequestProbe::AttribType(), DWORD)
        MK_NEXT(DlgEidolonRequestProbe::RbnType(), DWORD)
        MK_NEXT(DlgEidolonRequestProbe::HoldButton(), int)
        MK_NEXT(DlgEidolonRequestProbe::NumberTyped(), BYTE)
        MK_NEXT(DlgEidolonRequestProbe::Chk(), CMyCheck*[2])
        MK_NEXT(DlgEidolonRequestProbe::Sta(), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnMinus), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnPlus), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaDays), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaGold), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaPoint), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_ChkGold), CMyCheck)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_ChkPoint), CMyCheck)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaAttrib), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_ImgPoint), CMyImage)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_ImgGold), CMyImage)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_EdtValue), CMyEdit)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_EdtGold), CMyEdit)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_EdtPoint), CMyEdit)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaFee), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRequest, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgEidolonRequest) == RoundUp(o, __alignof(CDlgEidolonRequest)));
    }

    TEST_METHOD(TheFixedPricesBaseRisesBetweenTheSteps)
    {
        Assert::AreEqual(250, EidolonRequestBase(0));
        Assert::AreEqual(250, EidolonRequestBase(59));
        Assert::AreEqual(300, EidolonRequestBase(60));
        Assert::AreEqual(345, EidolonRequestBase(69));
        Assert::AreEqual(350, EidolonRequestBase(70));
        Assert::AreEqual(375, EidolonRequestBase(75));
        Assert::AreEqual(400, EidolonRequestBase(80));
        Assert::AreEqual(495, EidolonRequestBase(99));
        Assert::AreEqual(500, EidolonRequestBase(100));
        Assert::AreEqual(500, EidolonRequestBase(200));
    }

    TEST_METHOD(ARequirementTakesDigitsAndOnePoint)
    {
        Assert::IsTrue(EidolonRequestTakesChar('7', "12", 2, 2, true));
        Assert::IsFalse(EidolonRequestTakesChar('.', "12", 2, 2, true));
        Assert::IsFalse(EidolonRequestTakesChar('a', "12", 2, 2, true));
        Assert::IsTrue(EidolonRequestTakesChar('.', "12", 2, 2, false));
        Assert::IsFalse(EidolonRequestTakesChar('.', "1.2", 3, 3, false));
        Assert::IsFalse(EidolonRequestTakesChar('-', "12", 2, 2, false));
        Assert::IsTrue(EidolonRequestTakesChar('5', "1.23", 4, 4, false));
        Assert::IsFalse(EidolonRequestTakesChar('5', "1.234", 5, 5, false));
        Assert::IsTrue(EidolonRequestTakesChar('5', "1.234", 1, 1, false));
        Assert::IsTrue(EidolonRequestTakesChar('5', "1.234", 2, 5, false));
        Assert::IsTrue(EidolonRequestTakesChar(8, "12", 2, 2, true));
        Assert::IsFalse(EidolonRequestTakesChar(8, "12", 1, 1, true));
        Assert::IsFalse(EidolonRequestTakesChar(8, "12", 0, 2, true));
    }
};
