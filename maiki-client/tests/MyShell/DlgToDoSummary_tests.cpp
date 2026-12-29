#include "stdafx.h"
#include "MyShell.h"
#include "DlgToDoSummary.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgToDoSummary>::value, "");
static_assert(std::is_polymorphic<CDlgToDoSummary>::value, "");
static_assert(std::is_same<decltype(&CDlgToDoSummary::Show), BOOL (CDlgToDoSummary::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgToDoSummaryProbe
{
    static_assert(CDlgToDoSummary::IDD == 622, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem8), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem7), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem6), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg8), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg7), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg6), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaMore), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_ImgMore), CMyImage)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem5), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem4), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem3), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem2), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_StaItem1), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg5), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg4), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg3), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg2), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnImg1), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnMore), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgToDoSummary, m_pStaItem), CMyStatic*[8])
        MK_NEXT(offsetof(CDlgToDoSummary, m_pBtnImg), CMyButton*[8])
        MK_NEXT(offsetof(CDlgToDoSummary, m_dwColorDone), DWORD)
        MK_NEXT(offsetof(CDlgToDoSummary, m_dwColorOpen), DWORD)
        MK_NEXT(offsetof(CDlgToDoSummary, m_dwColorShut), DWORD)
        MK_NEXT(offsetof(CDlgToDoSummary, m_setInfo), VEC_INSTRUCTINFO)
    }
};

TEST_CLASS(ClientDlgToDoSummaryHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgToDoSummaryProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgToDoSummary) == RoundUp(o, __alignof(CDlgToDoSummary)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgToDoSummary, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgToDoSummary, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgToDoSummary, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgToDoSummary, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
