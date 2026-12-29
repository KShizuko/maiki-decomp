#include "stdafx.h"
#include "MyShell.h"
#include "DlgBillboardList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBillboardList>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBillboardListProbe
{
    static size_t Data74() { return offsetof(CDlgBillboardList, m_nData74); }
    static size_t Data78() { return offsetof(CDlgBillboardList, m_nData78); }
    static size_t Data7C() { return offsetof(CDlgBillboardList, m_nData7C); }
    static size_t Board() { return offsetof(CDlgBillboardList, m_infoBoard); }
    static size_t BoardSize() { return sizeof(CDlgBillboardList::BoardInfo); }
    static size_t Content() { return offsetof(CDlgBillboardList, m_pStaContent); }
    static size_t SelName() { return offsetof(CDlgBillboardList, m_szSelName); }
    static size_t Text() { return offsetof(CDlgBillboardList, m_setText); }
    static size_t Name() { return offsetof(CDlgBillboardList, m_strName); }
    static size_t Scroll() { return offsetof(CDlgBillboardList, m_objScroll); }
    static size_t Publish() { return offsetof(CDlgBillboardList, m_pBtnPublish); }
    static size_t MyAd() { return offsetof(CDlgBillboardList, m_pBtnMyAd); }
    static size_t Instant() { return offsetof(CDlgBillboardList, m_pBtnInstant); }
    static size_t Help() { return offsetof(CDlgBillboardList, m_pBtnHelp); }
    static size_t Frame() { return offsetof(CDlgBillboardList, m_pStaFrame); }
};

TEST_CLASS(ClientDlgBillboardListHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgBillboardList::IDD == 461);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgBillboardListProbe::Data74(), int)
        MK_NEXT(DlgBillboardListProbe::Data78(), int)
        MK_NEXT(DlgBillboardListProbe::Data7C(), int)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaFrame3), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaFrame2), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaNum3), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaNum2), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaNum1), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaFrame), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaContent3), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaContent2), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnHelp3), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnHelp2), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnMyAd3), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnMyAd2), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnPublish3), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnPublish2), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnInstant3), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnInstant2), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnInstant1), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_StaContent1), CMyStatic)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnHelp1), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnMyAd1), CMyButton)
        MK_NEXT(offsetof(CDlgBillboardList, m_BtnPublish1), CMyButton)
        Assert::IsTrue(DlgBillboardListProbe::BoardSize() == 0xA0);
        o = RoundUp(o, 4);
        Assert::IsTrue(DlgBillboardListProbe::Board() == o);
        o += 3 * 0xA0;
        Assert::IsTrue(DlgBillboardListProbe::Content() == o);
        Assert::IsTrue(DlgBillboardListProbe::SelName() == o + 0x0C);
        Assert::IsTrue(DlgBillboardListProbe::Text() == o + 0x0C + 40);
        Assert::IsTrue(DlgBillboardListProbe::Name() > DlgBillboardListProbe::Text());
        Assert::IsTrue(DlgBillboardListProbe::Scroll() > DlgBillboardListProbe::Name());
        Assert::IsTrue(DlgBillboardListProbe::Publish() > DlgBillboardListProbe::Scroll());
        Assert::IsTrue(DlgBillboardListProbe::MyAd() == DlgBillboardListProbe::Publish() + 0x0C);
        Assert::IsTrue(DlgBillboardListProbe::Instant() == DlgBillboardListProbe::MyAd() + 0x0C);
        Assert::IsTrue(DlgBillboardListProbe::Help() == DlgBillboardListProbe::Instant() + 0x0C);
        Assert::IsTrue(DlgBillboardListProbe::Frame() == DlgBillboardListProbe::Help() + 0x0C);
    }
};
