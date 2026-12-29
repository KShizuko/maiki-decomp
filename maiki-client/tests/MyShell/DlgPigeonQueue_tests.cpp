#include "stdafx.h"
#include "MyShell.h"
#include "DlgPigeonQueue.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPigeonQueue>::value, "");
static_assert(std::is_polymorphic<CDlgPigeonQueue>::value, "");
static_assert(std::is_same<decltype(&CDlgPigeonQueue::Show), BOOL (CDlgPigeonQueue::*)()>::value, "");
static_assert(CDlgPigeonQueue::IDD == 447, "");
static_assert(IDC_BTN_CLOSE == 1180 && IDC_BTN_UP == 1477 && IDC_BTN_DOWN == 1478 && IDC_STA_TITLE == 1457, "");
static_assert(WM_MY_MESSAGE == 0x464, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPigeonQueueProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgPigeonQueue, m_btMode), BYTE)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_btState), BYTE)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_btAdNo), BYTE)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_pBtnUrgent), CMyButton*[20])
        MK_NEXT(offsetof(CDlgPigeonQueue, m_pBtnContact), CMyButton*[10])
        MK_NEXT(offsetof(CDlgPigeonQueue, m_pStaRow), CMyStatic*[20])
        MK_NEXT(offsetof(CDlgPigeonQueue, m_usPage), WORD)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_usUrgentRow), WORD)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_dwResetOnPage), DWORD)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_bHaveList), BOOL)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_dw118), DWORD)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_dwData1BC), DWORD)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_StaVipFree), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnDown2), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUp2), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_StaAnnounced), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact9), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact8), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact7), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact6), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact4), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact3), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact2), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact1), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnContact0), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_ChkAdQueue), CMyCheck)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_ChkMyAd), CMyCheck)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_ChkAdPublish), CMyCheck)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_ChkMyPublish), CMyCheck)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_StaNoMsg), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2285), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2284), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2283), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2282), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2281), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2280), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2279), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2296), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2278), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2295), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2294), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2293), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2292), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2291), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2290), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2289), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2288), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2287), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2286), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_Sta2277), CMyStatic)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent9_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent9_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent8_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent8_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent7_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent7_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent6_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent5_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent6_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent5_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent4_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent4_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent3_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent3_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent2_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent2_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent1_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent1_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent0_20), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnUrgent0_5), CMyButton)
        MK_NEXT(offsetof(CDlgPigeonQueue, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgPigeonQueue) == RoundUp(o, __alignof(CDlgPigeonQueue)));
    }
};

TEST_CLASS(ClientDlgPigeonQueueHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgPigeonQueueProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPigeonQueue, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPigeonQueue, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
