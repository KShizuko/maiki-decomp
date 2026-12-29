#include "stdafx.h"
#include "MyShell.h"
#include "DlgMercenary.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMercenary>::value, "");
static_assert(std::is_same<decltype(&CDlgMercenary::Show), BOOL (CDlgMercenary::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgMercenary>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMercenaryProbe
{
    static_assert(CDlgMercenary::IDD == 403, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMercenary, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnAll), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnGradeA), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnGradeB), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnGradeC), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnGradeD), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnGradeS), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnTaskName), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnPublisher), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnTaskLevel), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_LstTask), CMyList)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnInfo), CMyButton)
        MK_NEXT(offsetof(CDlgMercenary, m_BtnAccept), CMyButton)
    }
};

TEST_CLASS(ClientDlgMercenaryHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMercenaryProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMercenary) == RoundUp(o, __alignof(CDlgMercenary)));
        Assert::IsTrue(offsetof(CDlgMercenary, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMercenary, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
