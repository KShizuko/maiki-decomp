#include "stdafx.h"
#include "MyShell.h"
#include "DlgDice.h"
#include "DiceManager.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgDice>::value, "");
static_assert(std::is_polymorphic<CDlgDice>::value, "");
static_assert(IDC_DICE_BTN_DICELIST == 1422 && IDC_DICE_STA_MPC == 1420 && IDC_DICE_STA_ALL == 1421, "");
static_assert(IDC_DICE_BTN_CHIP100 == 1417 && IDC_DICE_BTN_CHIP10000 == 1419 && IDC_DICE_IMA_SMALL == 1413 && IDC_DICE_IMA_BIG == 1414 && IDC_DICE_BTN_HIDE == 1416, "");
static_assert(IDC_DICE_IMA_ALL1 == 1393 && IDC_DICE_IMA_ALL6 == 1398 && IDC_DICE_IMA_4 == 1399 && IDC_DICE_IMA_17 == 1412, "");
static_assert(DICE_VALUE_SMALL == 0 && DICE_VALUE_BIG == 1 && DICE_VALUE_111 == 2 && DICE_VALUE_ALL == 22, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDiceProbe
{
    static constexpr int Idd() { return CDlgDice::IDD; }
    static size_t ChipType() { return offsetof(CDlgDice, m_btChipType); }
    static size_t CurChipIn() { return offsetof(CDlgDice, m_nCurChipIn); }
    static size_t ChipRect() { return offsetof(CDlgDice, m_ChipRect); }
    static size_t ChipRectSize() { return sizeof(CDlgDice::m_ChipRect); }
    static size_t ChipIndex() { return offsetof(CDlgDice, m_nChipIndex); }
    static size_t ShowChipIndex() { return offsetof(CDlgDice, m_nShowChipIndex); }
    static size_t Hide() { return offsetof(CDlgDice, m_bHide); }
    static void Controls()
    {
        size_t o = RoundUp(offsetof(CDlgDice, m_bHide) + 1, 4);
        MK_NEXT(offsetof(CDlgDice, m_DiceStaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnResume), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceStaChip), CMyStatic)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnDiceList), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceStaMpc), CMyStatic)
        MK_NEXT(offsetof(CDlgDice, m_DiceStaAll), CMyStatic)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnChip100), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnChip1000), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnChip10000), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaSmall), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaBig), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceBtnHide), CMyButton)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll1), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll2), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll3), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll4), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll5), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceImaAll6), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma4), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma5), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma6), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma7), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma8), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma9), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma10), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma11), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma12), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma13), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma14), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma15), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma16), CMyImage)
        MK_NEXT(offsetof(CDlgDice, m_DiceIma17), CMyImage)
        Assert::IsTrue(sizeof(CDlgDice) == RoundUp(o, __alignof(CDlgDice)));
    }
};

static_assert(DlgDiceProbe::Idd() == 262, "");

TEST_CLASS(ClientDlgDiceHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = sizeof(CMyDialog);
        Assert::IsTrue(DlgDiceProbe::ChipType() == b + 0x00);
        Assert::IsTrue(DlgDiceProbe::CurChipIn() == b + 0x04);
        Assert::IsTrue(DlgDiceProbe::ChipRect() == b + 0x08);
        Assert::IsTrue(DlgDiceProbe::ChipRectSize() == 0x30);
        Assert::IsTrue(DlgDiceProbe::ChipIndex() == b + 0x38);
        Assert::IsTrue(DlgDiceProbe::ShowChipIndex() == b + 0x3C);
        Assert::IsTrue(DlgDiceProbe::Hide() == b + 0x40);
        DlgDiceProbe::Controls();
    }
};
