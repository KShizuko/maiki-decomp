#include "stdafx.h"
#include "MyShell.h"
#include "DlgEnmState.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEnmState>::value, "");
static_assert(std::is_polymorphic<CDlgEnmState>::value, "");
static_assert(FACE_IMAGE == 3, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEnmStateProbe
{
    static int Idd() { return CDlgEnmState::IDD; }
    static size_t IdEnemy() { return offsetof(CDlgEnmState, m_idEnemy); }
    static size_t Page() { return offsetof(CDlgEnmState, m_nPage); }
    static size_t Bless() { return offsetof(CDlgEnmState, m_bBless); }
    static size_t Tip() { return offsetof(CDlgEnmState, m_strTip); }
    static size_t Name() { return offsetof(CDlgEnmState, m_strName); }
    static size_t PageHeight() { return offsetof(CDlgEnmState, m_nPageHeight); }
    static size_t Sta1943() { return offsetof(CDlgEnmState, m_Sta1943); }
    static size_t Sta1944() { return offsetof(CDlgEnmState, m_Sta1944); }
    static size_t Sta3076() { return offsetof(CDlgEnmState, m_Sta3076); }
    static size_t Img1433() { return offsetof(CDlgEnmState, m_Img1433); }
    static size_t Sta3075() { return offsetof(CDlgEnmState, m_Sta3075); }
    static size_t Btn2507() { return offsetof(CDlgEnmState, m_Btn2507); }
    static size_t Btn1432() { return offsetof(CDlgEnmState, m_Btn1432); }
    static size_t Sta1219() { return offsetof(CDlgEnmState, m_Sta1219); }
    static size_t Sta3074() { return offsetof(CDlgEnmState, m_Sta3074); }
    static size_t Sta1217() { return offsetof(CDlgEnmState, m_Sta1217); }
    static size_t Sta1940() { return offsetof(CDlgEnmState, m_Sta1940); }
    static size_t Sta1218() { return offsetof(CDlgEnmState, m_Sta1218); }
    static size_t Sta1941() { return offsetof(CDlgEnmState, m_Sta1941); }
    static size_t Sta1220() { return offsetof(CDlgEnmState, m_Sta1220); }
    static size_t Sta1942() { return offsetof(CDlgEnmState, m_Sta1942); }
    static size_t Sta1215() { return offsetof(CDlgEnmState, m_Sta1215); }
    static size_t Sta1939() { return offsetof(CDlgEnmState, m_Sta1939); }
    static size_t Btn1431() { return offsetof(CDlgEnmState, m_Btn1431); }
    static size_t Sta1211() { return offsetof(CDlgEnmState, m_Sta1211); }
    static size_t Sta1212() { return offsetof(CDlgEnmState, m_Sta1212); }
    static size_t Sta1936() { return offsetof(CDlgEnmState, m_Sta1936); }
    static size_t Sta1935() { return offsetof(CDlgEnmState, m_Sta1935); }
    static size_t Sta3073() { return offsetof(CDlgEnmState, m_Sta3073); }
    static size_t Sta1937() { return offsetof(CDlgEnmState, m_Sta1937); }
    static size_t Sta1933() { return offsetof(CDlgEnmState, m_Sta1933); }
    static size_t Sta1209() { return offsetof(CDlgEnmState, m_Sta1209); }
    static size_t Sta1210() { return offsetof(CDlgEnmState, m_Sta1210); }
    static size_t Sta1934() { return offsetof(CDlgEnmState, m_Sta1934); }
    static size_t Sta1213() { return offsetof(CDlgEnmState, m_Sta1213); }
    static size_t Sta3071() { return offsetof(CDlgEnmState, m_Sta3071); }
    static size_t Sta1214() { return offsetof(CDlgEnmState, m_Sta1214); }
    static size_t Sta3072() { return offsetof(CDlgEnmState, m_Sta3072); }
    static size_t Sta1216() { return offsetof(CDlgEnmState, m_Sta1216); }
    static size_t Sta1938() { return offsetof(CDlgEnmState, m_Sta1938); }
    static size_t BtnExamine() { return offsetof(CDlgEnmState, m_BtnExamine); }
    static size_t ImgBusinessTime() { return offsetof(CDlgEnmState, m_ImgBusinessTime); }
    static size_t BtnBless() { return offsetof(CDlgEnmState, m_BtnBless); }
    static size_t Sta1931() { return offsetof(CDlgEnmState, m_Sta1931); }
    static size_t Sta1930() { return offsetof(CDlgEnmState, m_Sta1930); }
    static size_t Sta1929() { return offsetof(CDlgEnmState, m_Sta1929); }
    static size_t Sta1928() { return offsetof(CDlgEnmState, m_Sta1928); }
    static size_t Sta1927() { return offsetof(CDlgEnmState, m_Sta1927); }
    static size_t Sta1926() { return offsetof(CDlgEnmState, m_Sta1926); }
    static size_t StaTitle() { return offsetof(CDlgEnmState, m_StaTitle); }
    static size_t BtnHelp() { return offsetof(CDlgEnmState, m_BtnHelp); }
    static size_t BtnTrack() { return offsetof(CDlgEnmState, m_BtnTrack); }
    static size_t StaNobility() { return offsetof(CDlgEnmState, m_StaNobility); }
    static size_t EnmStateImaface() { return offsetof(CDlgEnmState, m_EnmStateImaface); }
    static size_t Sta6() { return offsetof(CDlgEnmState, m_Sta6); }
    static size_t Sta5() { return offsetof(CDlgEnmState, m_Sta5); }
    static size_t Sta1() { return offsetof(CDlgEnmState, m_Sta1); }
    static size_t Sta2() { return offsetof(CDlgEnmState, m_Sta2); }
    static size_t Sta3() { return offsetof(CDlgEnmState, m_Sta3); }
    static size_t Sta4() { return offsetof(CDlgEnmState, m_Sta4); }
    static size_t Sta7() { return offsetof(CDlgEnmState, m_Sta7); }
    static size_t EnmStateBtnClose() { return offsetof(CDlgEnmState, m_EnmStateBtnClose); }
};

TEST_CLASS(ClientDlgEnmStateHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgEnmStateProbe::Idd() == 270);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgEnmState, m_iShowMode), int)
        MK_NEXT(DlgEnmStateProbe::IdEnemy(), OBJID)
        MK_NEXT(DlgEnmStateProbe::Page(), int)
        MK_NEXT(DlgEnmStateProbe::Bless(), BOOL)
        MK_NEXT(DlgEnmStateProbe::Tip(), std::string)
        MK_NEXT(DlgEnmStateProbe::Name(), std::string)
        MK_NEXT(DlgEnmStateProbe::PageHeight(), int)
        MK_NEXT(DlgEnmStateProbe::Sta1943(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1944(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3076(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Img1433(), CMyImage)
        MK_NEXT(DlgEnmStateProbe::Sta3075(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Btn2507(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::Btn1432(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::Sta1219(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3074(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1217(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1940(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1218(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1941(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1220(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1942(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1215(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1939(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Btn1431(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::Sta1211(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1212(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1936(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1935(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3073(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1937(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1933(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1209(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1210(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1934(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1213(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3071(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1214(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3072(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1216(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1938(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::BtnExamine(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::ImgBusinessTime(), CMyImage)
        MK_NEXT(DlgEnmStateProbe::BtnBless(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::Sta1931(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1930(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1929(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1928(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1927(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1926(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::StaTitle(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::BtnHelp(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::BtnTrack(), CMyButton)
        MK_NEXT(DlgEnmStateProbe::StaNobility(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::EnmStateImaface(), CMyImage)
        MK_NEXT(DlgEnmStateProbe::Sta6(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta5(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta1(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta2(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta3(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta4(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::Sta7(), CMyStatic)
        MK_NEXT(DlgEnmStateProbe::EnmStateBtnClose(), CMyButton)
        Assert::IsTrue(sizeof(CDlgEnmState) == RoundUp(o, __alignof(CDlgEnmState)));
    }
};
