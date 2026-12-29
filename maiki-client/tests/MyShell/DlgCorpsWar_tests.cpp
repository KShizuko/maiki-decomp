#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsWar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsWar>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsWar>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsWar::Show), BOOL (CDlgCorpsWar::*)()>::value, "");
static_assert(CORPSWAR_TAB_GUIDE == 0 && CORPSWAR_TAB_CHANNEL == 1 && CORPSWAR_TAB_PK == 2 && CORPSWAR_TAB_CONTRIBUTE == 3
    && CORPSWAR_TAB_ATTENDEE == 4 && CORPSWAR_TAB_EXIT == 5 && CORPSWAR_TAB_AMOUNT == 6, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsWarProbe
{
    static_assert(CDlgCorpsWar::IDD == 626, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsWar, m_SliGuide), CMySlider)
        MK_NEXT(offsetof(CDlgCorpsWar, m_LstGuide), CMyList)
        MK_NEXT(offsetof(CDlgCorpsWar, m_EditChannel), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsWar, m_SliChannel), CMySlider)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnChannelUp), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnChannelDown), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnNextTime), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaResult), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDefTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDef5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDef4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDef3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDef2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDef1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDefender), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAttendee), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtkTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtk5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtk4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtk3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtk2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtk1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaInvader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_SliRank), CMySlider)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaListTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_LstRank), CMyList)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkExit), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkGuide), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkChannel), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkContribute), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkPk), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_ChkAttendee), CMyCheck)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaShieldInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaPoleInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaKillUnit), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaCountDown), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaLand), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaLandLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaLeaderLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaPole), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaPoleLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaMinor), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaMain), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaKill), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaKillLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaGold), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaGoldLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaPerson), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDefLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtkLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaDefAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAtkAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_StaAttendeeLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsWar, m_PrgShield), CMyProgress)
        MK_NEXT(offsetof(CDlgCorpsWar, m_PrgPole), CMyProgress)
        MK_NEXT(offsetof(CDlgCorpsWar, m_SliData58A8), CMySlider)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnData59A0), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_BtnData5A3C), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCorpsWar, m_dwColorAtk), DWORD)
        MK_NEXT(offsetof(CDlgCorpsWar, m_dwColorDef), DWORD)
        MK_NEXT(offsetof(CDlgCorpsWar, m_dwColorText), DWORD)
        MK_NEXT(offsetof(CDlgCorpsWar, m_nMapX), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_nMapY), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_nMapWidth), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_nMapHeight), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_nTab), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_pChkTab), CMyCheck*[6])
        MK_NEXT(offsetof(CDlgCorpsWar, m_pStaDef), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsWar, m_pStaAtk), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsWar, m_nPage), int)
        MK_NEXT(offsetof(CDlgCorpsWar, m_pNextTime), struct tm*)
    }
};

TEST_CLASS(ClientDlgCorpsWarHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsWarProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsWar) == RoundUp(o, __alignof(CDlgCorpsWar)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsWar, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsWar, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsWar, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCorpsWar, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
