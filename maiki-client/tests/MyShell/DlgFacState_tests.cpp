#include "stdafx.h"
#include "MyShell.h"
#include "DlgFacState.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgFacState>::value, "");
static_assert(std::is_polymorphic<CDlgFacState>::value, "");
static_assert(IDD_DIALOG_FACSTATE == 257, "");
static_assert(IDC_STATE_IMAFACE == 1791 && IDC_STA_SYNJOB == 1793 && IDC_STA_PROSITION == 1792 && IDC_STA_PK == 1566
	&& IDC_STA_NOBILITY == 1205 && IDC_STA_NAME == 1389 && IDC_STA_LEVEL == 1632 && IDC_FACSTATE_BTN_CLOSE == 1375
	&& IDC_STA_TITLE == 1457 && IDC_STA5 == 1206, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFacStateProbe
{
    static int Idd() { return CDlgFacState::IDD; }
    static size_t BtnAddress() { return offsetof(CDlgFacState, m_BtnAddress); }
    static size_t BtnPrivateChat() { return offsetof(CDlgFacState, m_BtnPrivateChat); }
    static size_t Sta1794() { return offsetof(CDlgFacState, m_Sta1794); }
    static size_t BtnBless() { return offsetof(CDlgFacState, m_BtnBless); }
    static size_t Sta1932() { return offsetof(CDlgFacState, m_Sta1932); }
    static size_t Sta1931() { return offsetof(CDlgFacState, m_Sta1931); }
    static size_t Sta1930() { return offsetof(CDlgFacState, m_Sta1930); }
    static size_t Sta1929() { return offsetof(CDlgFacState, m_Sta1929); }
    static size_t Sta1928() { return offsetof(CDlgFacState, m_Sta1928); }
    static size_t Sta1927() { return offsetof(CDlgFacState, m_Sta1927); }
    static size_t StaTitle() { return offsetof(CDlgFacState, m_StaTitle); }
    static size_t Sta5() { return offsetof(CDlgFacState, m_Sta5); }
    static size_t BtnHelp() { return offsetof(CDlgFacState, m_BtnHelp); }
    static size_t ImgFace() { return offsetof(CDlgFacState, m_ImgFace); }
    static size_t SynJob() { return offsetof(CDlgFacState, m_StaSynJob); }
    static size_t Prosition() { return offsetof(CDlgFacState, m_StaProsition); }
    static size_t Pk() { return offsetof(CDlgFacState, m_StaPk); }
    static size_t Nobility() { return offsetof(CDlgFacState, m_StaNobility); }
    static size_t Name() { return offsetof(CDlgFacState, m_StaName); }
    static size_t Mate() { return offsetof(CDlgFacState, m_StaMate); }
    static size_t Level() { return offsetof(CDlgFacState, m_StaLevel); }
    static size_t Close() { return offsetof(CDlgFacState, m_BtnClose); }
    static size_t SzName() { return offsetof(CDlgFacState, m_szName); }
    static size_t Bless() { return offsetof(CDlgFacState, m_bBless); }
    static size_t Self() { return offsetof(CDlgFacState, m_bSelf); }
    static size_t Tip() { return offsetof(CDlgFacState, m_strTip); }
    static size_t NameSize() { return sizeof(((CDlgFacState*)0)->m_szName); }
};

TEST_CLASS(ClientDlgFacStateHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgFacStateProbe::Idd() == 257);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgFacStateProbe::BtnAddress(), CMyButton)
        MK_NEXT(DlgFacStateProbe::BtnPrivateChat(), CMyButton)
        MK_NEXT(DlgFacStateProbe::Sta1794(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::BtnBless(), CMyButton)
        MK_NEXT(DlgFacStateProbe::Sta1932(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta1931(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta1930(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta1929(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta1928(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta1927(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::StaTitle(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Sta5(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::BtnHelp(), CMyButton)
        MK_NEXT(DlgFacStateProbe::ImgFace(), CMyImage)
        MK_NEXT(DlgFacStateProbe::SynJob(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Prosition(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Pk(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Nobility(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Name(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Mate(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Level(), CMyStatic)
        MK_NEXT(DlgFacStateProbe::Close(), CMyButton)
        Assert::IsTrue(DlgFacStateProbe::NameSize() == 16);
        o = RoundUp(o, 1); Assert::IsTrue(DlgFacStateProbe::SzName() == o); o += 16;
        MK_NEXT(DlgFacStateProbe::Bless(), bool)
        MK_NEXT(DlgFacStateProbe::Self(), bool)
        MK_NEXT(DlgFacStateProbe::Tip(), std::string)
        Assert::IsTrue(sizeof(CDlgFacState) == RoundUp(o, __alignof(CDlgFacState)));
    }
};
