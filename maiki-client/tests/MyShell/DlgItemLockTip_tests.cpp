#include "stdafx.h"
#include "MyShell.h"
#include "DlgItemLockTip.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgItemLockTip>::value, "");
static_assert(std::is_polymorphic<CDlgItemLockTip>::value, "");
static_assert(std::is_same<decltype(&CDlgItemLockTip::Show), BOOL (CDlgItemLockTip::*)()>::value, "");
static_assert(ITEMLOCKTIP_ROWS == 10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgItemLockTipProbe
{
    static_assert(CDlgItemLockTip::IDD == 676, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaLockTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName10), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName9), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName8), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName7), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName6), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName5), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName4), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName3), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName2), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaItemName1), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgItem1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLockAll), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock10), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock9), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock8), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock7), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock6), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock5), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock4), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock3), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock2), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnLock1), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline9), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline8), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline7), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline6), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline5), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline4), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline3), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline2), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline10), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerOffline1), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName10), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName9), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName8), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName7), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName6), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName5), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName4), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName3), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName2), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerName1), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName9), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName8), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName7), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName6), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName5), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName4), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName3), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName2), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName10), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockName1), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartner1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal10), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal9), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal8), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal7), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal6), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal5), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal4), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal3), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal2), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerRepeal1), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal9), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal8), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal7), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal6), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal5), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal4), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal3), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal2), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal10), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockRepeal1), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockPrev), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnUnlockNext), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgPartnerTick1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlockTick1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerPrev), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnPartnerNext), CMyButton)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock9), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock8), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock7), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock6), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock5), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock4), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock3), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock2), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock10), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_ImgUnlock1), CMyImage)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaUnlockTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_StaPartnerTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgItemLockTip, m_BtnOk), CMyButton)
    }
    typedef CMyImage* PIMG;
    typedef CMyStatic* PSTA;
    typedef CMyButton* PBTN;
    static void CheckTail(size_t& o)
    {
        MK_NEXT(offsetof(CDlgItemLockTip, m_pImgItem), PIMG[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pStaItemName), PSTA[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pBtnLock), PBTN[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pImgUnlock), PIMG[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pImgUnlockTick), PIMG[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pStaUnlockName), PSTA[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pBtnUnlockRepeal), PBTN[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pImgPartner), PIMG[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pImgPartnerTick), PIMG[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pStaPartnerName), PSTA[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pBtnPartnerRepeal), PBTN[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_pStaPartnerOffline), PSTA[10])
        MK_NEXT(offsetof(CDlgItemLockTip, m_nUnlockPage), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nPartnerPage), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nItemPage), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_strPartnerName), std::string)
        MK_NEXT(offsetof(CDlgItemLockTip, m_DlgEnmState), CDlgEnmState)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nFocusUnlock), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_idUnlockItem), OBJID)
        MK_NEXT(offsetof(CDlgItemLockTip, m_idBinder), OBJID)
        MK_NEXT(offsetof(CDlgItemLockTip, m_idPartner), OBJID)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nPanelWidth), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nPanelX), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nHeight), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nLeftUpX), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nLeftUpY), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nRightUpX), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nRightUpY), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nLeftDownX), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nLeftDownY), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nRightDownX), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nRightDownY), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nRightOffset), int)
        MK_NEXT(offsetof(CDlgItemLockTip, m_nColItem), int[6])
        MK_NEXT(offsetof(CDlgItemLockTip, m_nColUnlock), int[7])
        MK_NEXT(offsetof(CDlgItemLockTip, m_nColPartner), int[7])
    }
};

TEST_CLASS(ClientDlgItemLockTipHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgItemLockTipProbe::CheckWidgets(o);
        DlgItemLockTipProbe::CheckTail(o);
        Assert::IsTrue(sizeof(CDlgItemLockTip) == RoundUp(o, __alignof(CDlgItemLockTip)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgItemLockTip, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgItemLockTip, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
