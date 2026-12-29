#include "stdafx.h"
#include "MyShell.h"
#include "DlgNewsList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNewsList>::value, "");
static_assert(std::is_polymorphic<CDlgNewsList>::value, "");
static_assert(std::is_same<decltype(&CDlgNewsList::Show), BOOL (CDlgNewsList::*)()>::value, "");
static_assert(sizeof(NEWS_LIST_LINE) == 0x0C, "");
static_assert(sizeof(NewsItem) == 0x12C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNewsListProbe
{
    static_assert(CDlgNewsList::IDD == 598, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgNewsList, m_nPage), int)
        MK_NEXT(offsetof(CDlgNewsList, m_setNews), std::deque<NewsItem>)
        MK_NEXT(offsetof(CDlgNewsList, m_Line), NEWS_LIST_LINE[8])
        MK_NEXT(offsetof(CDlgNewsList, m_BtnCustom), CMyButton)
        MK_NEXT(offsetof(CDlgNewsList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex8), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex7), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex6), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex5), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex4), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex3), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex2), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaIndex1), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews8), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews7), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews6), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews5), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews4), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews3), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews2), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaNews1), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead8), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead7), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead6), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead5), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead4), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead3), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead2), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_StaRead1), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNewsList, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgNewsList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNewsList, m_BtnPageUp), CMyButton)
    }
};

TEST_CLASS(ClientDlgNewsListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgNewsListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgNewsList) == RoundUp(o, __alignof(CDlgNewsList)));
    }
};
