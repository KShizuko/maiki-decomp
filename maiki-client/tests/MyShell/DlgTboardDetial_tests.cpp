#include "stdafx.h"
#include "MyShell.h"
#include "DlgTboardDetial.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTboardDetial>::value, "");
static_assert(std::is_polymorphic<CDlgTboardDetial>::value, "");
static_assert(std::is_same<decltype(&CDlgTboardDetial::Show), BOOL (CDlgTboardDetial::*)()>::value, "");
static_assert(IDC_STA_TITLE == 1457 && IDC_STA_TDEGREE == 1694 && IDC_STA_NAME == 1389 && IDC_STA_LEVEL == 1632, "");
static_assert(IDC_STA_JOB == 1494 && IDC_STA_INFO == 1695 && IDC_BTN_CLOSE == 1180 && IDC_BTN_CANCELBOARD == 1696, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTboardDetialProbe
{
    static_assert(CDlgTboardDetial::IDD == 338, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTboardDetial, m_BtnCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaCaption), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaTDegreeLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaJobLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaNameLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaLevelLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaTDegree), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaJob), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardDetial, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTboardDetial, m_BtnCancelBoard), CMyButton)
        MK_NEXT(offsetof(CDlgTboardDetial, m_nViewMode), int)
    }
};

TEST_CLASS(ClientDlgTboardDetialHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTboardDetialProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTboardDetial) == RoundUp(o, __alignof(CDlgTboardDetial)));
    }
};
