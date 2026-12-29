#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAdBoard.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgCorpsAdBoard::IDD == 694, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CDlgCorpsAdBoard::*)(int, int)>(&CDlgCorpsAdBoard::Show)), BOOL (CDlgCorpsAdBoard::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgCorpsAdBoardHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCorpsAdBoard, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdBoard, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAdBoard, m_idAd), OBJID)
        MK_NEXT(offsetof(CDlgCorpsAdBoard, m_nState), int)
        Assert::IsTrue(sizeof(CDlgCorpsAdBoard) == RoundUp(o, __alignof(CDlgCorpsAdBoard)));
    }

    TEST_METHOD(OnlyTheState2HasATextAndANameStandsBeforeIt)
    {
        char szText[512];
        CorpsAdBoardText(szText, 2, "join us", "Dragons");
        Assert::AreEqual("Dragons : join us", szText);
        CorpsAdBoardText(szText, 2, "join us", "");
        Assert::AreEqual("join us", szText);
        CorpsAdBoardText(szText, 2, "", "Dragons");
        Assert::AreEqual("", szText);
        CorpsAdBoardText(szText, 1, "join us", "Dragons");
        Assert::AreEqual("", szText);
        CorpsAdBoardText(szText, -1, "join us", "Dragons");
        Assert::AreEqual("", szText);
        std::string strLong(600, 'x');
        CorpsAdBoardText(szText, 2, strLong, "");
        Assert::AreEqual((size_t)511, strlen(szText));
    }
};
