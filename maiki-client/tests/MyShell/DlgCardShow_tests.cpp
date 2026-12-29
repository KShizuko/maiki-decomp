#include "stdafx.h"
#include "MyShell.h"
#include "DlgCardShow.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCardShow>::value, "");
static_assert(std::is_polymorphic<CDlgCardShow>::value, "");
static_assert(std::is_same<decltype(&CDlgCardShow::Show), BOOL (CDlgCardShow::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCardShow::AddCard), void (CDlgCardShow::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CDlgCardShow::SetShowParam), void (CDlgCardShow::*)(DWORD, int, int, int, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CDlgCardShow::SetTimeParam), void (CDlgCardShow::*)(DWORD, DWORD, DWORD)>::value, "");
static_assert(sizeof(CARDSHOW_ITEM) == 0x14, "");
static_assert(offsetof(CARDSHOW_ITEM, idCard) == 0x0 && offsetof(CARDSHOW_ITEM, dwBegin) == 0x4 && offsetof(CARDSHOW_ITEM, dwFlags) == 0x8
    && offsetof(CARDSHOW_ITEM, nFocus) == 0xC && offsetof(CARDSHOW_ITEM, dwNumber) == 0x10, "");
static_assert(sizeof(CARDSHOW_ORDER) == 8, "");
static_assert(sizeof(CRoleEffect) == 0x14, "");
static_assert(sizeof(FEATUREHUB_ENTRY328) == 8, "");
static_assert(std::is_same<MAP_CARDTIMER::key_type, UINT>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCardShowProbe
{
    static_assert(CDlgCardShow::IDD == 681, "");
    static_assert(std::is_same<decltype(&CDlgCardShow::AddItem), void (CDlgCardShow::*)(OBJID, DWORD)>::value, "");
    static_assert(std::is_same<decltype(&CDlgCardShow::ShowFocus), void (CDlgCardShow::*)(int, BOOL)>::value, "");
    static_assert(std::is_same<decltype(&CDlgCardShow::SetOrder), void (CDlgCardShow::*)(int)>::value, "");
    static_assert(std::is_same<decltype(&CDlgCardShow::NextTimerId), UINT (CDlgCardShow::*)()>::value, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCardShow, m_StaDataNew), CMyStatic)
        MK_NEXT(offsetof(CDlgCardShow, m_StaData), CMyStatic)
        MK_NEXT(offsetof(CDlgCardShow, m_ImgCard3), CMyImage)
        MK_NEXT(offsetof(CDlgCardShow, m_ImgCard2), CMyImage)
        MK_NEXT(offsetof(CDlgCardShow, m_ImgCard1), CMyImage)
        MK_NEXT(offsetof(CDlgCardShow, m_nStepNear), int)
        MK_NEXT(offsetof(CDlgCardShow, m_nStepFar), int)
        MK_NEXT(offsetof(CDlgCardShow, m_nWidthNear), int)
        MK_NEXT(offsetof(CDlgCardShow, m_dwElapse), DWORD)
        MK_NEXT(offsetof(CDlgCardShow, m_dwShowDelay), DWORD)
        MK_NEXT(offsetof(CDlgCardShow, m_nCardWidth), int)
        MK_NEXT(offsetof(CDlgCardShow, m_nCardHeight), int)
        MK_NEXT(offsetof(CDlgCardShow, m_nPosX), int)
        MK_NEXT(offsetof(CDlgCardShow, m_nPosY), int)
        MK_NEXT(offsetof(CDlgCardShow, m_dwLife), DWORD)
        MK_NEXT(offsetof(CDlgCardShow, m_setCard), DEQUE_CARDSHOW)
        MK_NEXT(offsetof(CDlgCardShow, m_pImgCard), CMyImage*[3])
        MK_NEXT(offsetof(CDlgCardShow, m_setOrder), CARDSHOW_ORDER[3])
        MK_NEXT(offsetof(CDlgCardShow, m_objAppearEffect), CRoleEffect[3])
        MK_NEXT(offsetof(CDlgCardShow, m_ptAppearEffect), POINT[3])
        MK_NEXT(offsetof(CDlgCardShow, m_objLeaveEffect), CRoleEffect[3])
        MK_NEXT(offsetof(CDlgCardShow, m_ptLeaveEffect), POINT[3])
        MK_NEXT(offsetof(CDlgCardShow, m_uTimerId), UINT)
        MK_NEXT(offsetof(CDlgCardShow, m_mapTimer), MAP_CARDTIMER)
    }
};

TEST_CLASS(ClientDlgCardShowHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCardShowProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCardShow) == RoundUp(o, __alignof(CDlgCardShow)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndCreatedFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCardShow, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCardShow, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCardShow, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }

    TEST_METHOD(APackedNumberIsItsTwoWords)
    {
        Assert::AreEqual(5, CardNumberLow(5));
        Assert::AreEqual(0, CardNumberHigh(5));
        Assert::AreEqual(3, CardNumberLow(0x00070003));
        Assert::AreEqual(7, CardNumberHigh(0x00070003));
        Assert::AreEqual(0xFFFF, CardNumberLow(0x0001FFFF));
        Assert::AreEqual(-1, CardNumberHigh(0xFFFF0000));
    }
};
