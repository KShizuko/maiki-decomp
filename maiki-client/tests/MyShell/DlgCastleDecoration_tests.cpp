#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleDecoration.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleDecoration>::value, "");
static_assert(std::is_polymorphic<CDlgCastleDecoration>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleDecoration::Show), void (CDlgCastleDecoration::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleDecoration::Refresh), void (CDlgCastleDecoration::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleDecoration::SelectUnit), void (CDlgCastleDecoration::*)(OBJID)>::value, "");
static_assert(CASTLEDECORATION_ITEMS == 6, "");
static_assert(CASTLEDECORATION_MODES == 2, "");
static_assert(std::is_same<MAP_CASTLEDECORATION::key_type, std::string>::value, "");
static_assert(std::is_same<MAP_CASTLEDECORATION::mapped_type, VECTOR_CASTLEUNIT>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleDecorationProbe
{
    static_assert(CDlgCastleDecoration::IDD == 629, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaNameBg), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnRotate), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_SliList), CMySlider)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaTypeText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaPosText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaPos), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaAreaText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaArea), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_LstUnit), CMyTreeList)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgView), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnMove), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGo), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnRemove), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaLine), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem6), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem5), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem4), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem3), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem2), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ImgItem1), CMyImage)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ChkRemove), CMyCheck)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_ChkBuy), CMyCheck)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy6), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy5), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy4), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy3), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy2), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnGoldBuy1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy6), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy5), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy4), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy3), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy2), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_BtnStoneBuy1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaMaxText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaMax), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaKindText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaKind), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaTotalText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaTypesText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaTypes), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaPlacedText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_StaPlaced), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_nMode), int)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_pImgItem), CMyImage*[6])
        MK_NEXT(offsetof(CDlgCastleDecoration, m_pBtnStoneBuy), CMyButton*[6])
        MK_NEXT(offsetof(CDlgCastleDecoration, m_pBtnGoldBuy), CMyButton*[6])
        MK_NEXT(offsetof(CDlgCastleDecoration, m_pChkMode), CMyCheck*[2])
        MK_NEXT(offsetof(CDlgCastleDecoration, m_mapUnit), MAP_CASTLEDECORATION)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_nSel), int)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_nPage), int)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorTotal), DWORD)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorText), DWORD)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_idViewType), OBJID)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_bViewRole), bool)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_nViewLook), int)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_idUnit), OBJID)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_bKeepSel), bool)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_objRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorItem), DWORD)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorChild), DWORD)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorAmount), DWORD)
        MK_NEXT(offsetof(CDlgCastleDecoration, m_dwColorUnused), DWORD)
    }
};

TEST_CLASS(ClientDlgCastleDecorationHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleDecorationProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleDecoration) == RoundUp(o, __alignof(CDlgCastleDecoration)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndCreatedFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleDecoration, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleDecoration, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleDecoration, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
