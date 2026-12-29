#include "stdafx.h"
#include "MyShell.h"
#include "DlgItemLockList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgItemLockList>::value, "");
static_assert(std::is_polymorphic<CDlgItemLockList>::value, "");
static_assert(std::is_same<decltype(&CDlgItemLockList::Show), BOOL (CDlgItemLockList::*)()>::value, "");
static_assert(ITEMLOCKLIST_ROWS == 10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgItemLockListProbe
{
    static_assert(CDlgItemLockList::IDD == 679, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgItemLockList, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName10), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName9), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName8), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName7), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName6), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName5), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName4), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName3), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName2), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_StaItemName1), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_ImgItem1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLockAll), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock10), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock9), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock8), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock7), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock6), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock5), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock4), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock3), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock2), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockList, m_BtnLock1), CMyButton)
    }
    static void CheckTail(size_t& o)
    {
        typedef CMyImage* PIMG[ITEMLOCKLIST_ROWS];
        typedef CMyButton* PBTN[ITEMLOCKLIST_ROWS];
        typedef CMyStatic* PSTA[ITEMLOCKLIST_ROWS];
        MK_NEXT(offsetof(CDlgItemLockList, m_nPage), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_pImgItem), PIMG)
        MK_NEXT(offsetof(CDlgItemLockList, m_pBtnLock), PBTN)
        MK_NEXT(offsetof(CDlgItemLockList, m_pStaItemName), PSTA)
        MK_NEXT(offsetof(CDlgItemLockList, m_nLeftUpX), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nLeftUpY), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nRightUpX), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nRightUpY), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nLeftDownX), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nLeftDownY), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nRightDownX), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nRightDownY), int)
        MK_NEXT(offsetof(CDlgItemLockList, m_nRightOffset), int)
    }
};

TEST_CLASS(ClientDlgItemLockListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgItemLockListProbe::CheckWidgets(o);
        DlgItemLockListProbe::CheckTail(o);
        Assert::IsTrue(sizeof(CDlgItemLockList) == RoundUp(o, __alignof(CDlgItemLockList)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgItemLockList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgItemLockList, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
