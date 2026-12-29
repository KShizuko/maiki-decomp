#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterStorage.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterStorage>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterStorage::Show), BOOL (CDlgMonsterStorage::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef CRect		StoRects[5];
typedef CMyButton*	StoButtons[5];
typedef CMyImage*	StoImages[5];
typedef CMyEdit*	StoEdits[5];
typedef CMyStatic*	StoStatics[5];

struct DlgMonsterStorageProbe
{
    static_assert(CDlgMonsterStorage::IDD == 434, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterStorage, m_nOpenMode), int)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_btMode), BYTE)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_rcRow), StoRects)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_iCurMonster), int)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_nPage), int)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_nCurRow), int)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_CurMonsterID), OBJID)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_nPickIndex), int)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_btSelectMask), BYTE)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_DlgMonsterSkill), CDlgMonsterSkill)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_DlgMonsterDetail), CDlgMonsterDetail)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_DlgMonsterDetail2), CDlgMonsterDetail2)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgHead), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pEdtName), StoEdits)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgBg), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pStaIdent), StoStatics)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pStaLevel), StoStatics)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pStaQuality), StoStatics)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgMood), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pStaRebirth), StoStatics)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgRebirth), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgAffinity), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgCrown), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pBtnGetBack), StoButtons)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgCounsel), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_pImgRefine), StoImages)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRefine5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRefine4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRefine3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRefine2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRefine1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCounsel5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCounsel4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCounsel3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCounsel2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCounsel1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnPrevPage), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnNextPage), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBack2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnGetBack5), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnGetBack4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnGetBack3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnGetBack2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnGetBack1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCrown5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCrown4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCrown3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCrown2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgCrown1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgAffinity5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgAffinity4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgAffinity3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgAffinity2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgAffinity1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaRebirth3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaRebirth2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaRebirth1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaRebirth4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaRebirth5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRebirth1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRebirth2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRebirth3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRebirth4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgRebirth5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgHead4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgHead5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgMood1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgMood2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgMood3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgMood4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgMood5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBg5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBg4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBg3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBg2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ImgBg1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_EditMonster1), CMyEdit)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_EditMonster2), CMyEdit)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_EditMonster3), CMyEdit)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_EditMonster4), CMyEdit)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_EditMonster5), CMyEdit)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaIdent1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaIdent2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaIdent3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaIdent4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaIdent5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaLevel1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaLevel2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaLevel3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaLevel4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaLevel5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaQuality1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaQuality2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaQuality3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaQuality4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_StaQuality5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_GriSkill), CMyGrid)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ChkSkill), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ChkDetail), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_DropBtn), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_ChkList), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_CloseBtn), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_Slider), CMySlider)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterStorage, m_BtnPageDown), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterStorageHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterStorageProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterStorage) == RoundUp(o, __alignof(CDlgMonsterStorage)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterStorage, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterStorage, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
