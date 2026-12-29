#include "stdafx.h"
#include "MyShell.h"
#include "MenuTalk.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CMenuTalk>::value, "");
static_assert(std::is_polymorphic<CMenuTalk>::value, "");
static_assert(std::is_same<decltype(&CMenuTalk::Show), BOOL (CMenuTalk::*)()>::value, "");
static_assert(MENU_TALK_CLICK == 5000 && G_CLICK == 5001 && S_CLICK == 5002 && D_CLICK == 5003 && B_CLICK == 5004 && H_CLICK == 5005
              && W_CLICK == 5006, "");
static_assert(GM_CLICK == 5007, "");
static_assert(IDC_TALK_BTN_G == 1182 && IDC_TALK_BTN_S == 1183 && IDC_TALK_BTN_D == 1184 && IDC_TALK_BTN_W == 1188, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct MenuTalkProbe
{
    static_assert(CMenuTalk::IDD == 174, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CMenuTalk, m_ParentWnd), CWnd*)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnGM), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnG), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnS), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnD), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnB), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnH), CMyButton)
        MK_NEXT(offsetof(CMenuTalk, m_TalkBtnW), CMyButton)
    }
};

TEST_CLASS(ClientMenuTalkHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MenuTalkProbe::Check(o);
        Assert::IsTrue(sizeof(CMenuTalk) == RoundUp(o, __alignof(CMenuTalk)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CMenuTalk, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CMenuTalk, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
