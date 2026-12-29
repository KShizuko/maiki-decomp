#include "stdafx.h"
#include "MyShell.h"
#include "ChatNotifyBar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<IChatNotify, CChatNotifyBar>::value, "");
static_assert(std::is_polymorphic<CChatNotice>::value, "");
static_assert(!std::has_virtual_destructor<CChatNotice>::value, "");
static_assert(!std::has_virtual_destructor<CChatNotifyBar>::value, "");
static_assert(std::is_same<decltype(&CChatNotifyBar::AddNotice), void (CChatNotifyBar::*)(const char*, DWORD, int, int)>::value, "");
static_assert(std::is_same<decltype(&CChatNotifyBar::DelNotice), void (CChatNotifyBar::*)(const char*, int, int)>::value, "");
static_assert(std::is_same<decltype(&OpenChatSession), void (*)(const char*, DWORD, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct ChatNotifyBarProbe
{
    static void CheckNotice(size_t& o)
    {
        MK_NEXT(offsetof(CChatNotice, m_bBlink), BOOL)
        MK_NEXT(offsetof(CChatNotice, m_bMoveLeft), BOOL)
        MK_NEXT(offsetof(CChatNotice, m_nClick), int)
        MK_NEXT(offsetof(CChatNotice, m_dwClickTime), DWORD)
        MK_NEXT(offsetof(CChatNotice, m_bFlip), BOOL)
        MK_NEXT(offsetof(CChatNotice, m_dwLook), DWORD)
        MK_NEXT(offsetof(CChatNotice, m_strName), std::string)
        MK_NEXT(offsetof(CChatNotice, m_strSession), std::string)
        MK_NEXT(offsetof(CChatNotice, m_rect), RECT)
        MK_NEXT(offsetof(CChatNotice, m_nChannel), int)
        MK_NEXT(offsetof(CChatNotice, m_nKind), int)
    }
    static void CheckBar(size_t& o)
    {
        MK_NEXT(offsetof(CChatNotifyBar, m_bShow), BOOL)
        MK_NEXT(offsetof(CChatNotifyBar, m_pBtnConceal), CMyButton*)
        MK_NEXT(offsetof(CChatNotifyBar, m_pBtnMore), CMyButton*)
        MK_NEXT(offsetof(CChatNotifyBar, m_nMaxShow), int)
        MK_NEXT(offsetof(CChatNotifyBar, m_setNotice), std::list<CChatNotice*>)
        MK_NEXT(offsetof(CChatNotifyBar, m_pfnConcealProc), WNDPROC)
        MK_NEXT(offsetof(CChatNotifyBar, m_pfnMoreProc), WNDPROC)
        MK_NEXT(offsetof(CChatNotifyBar, m_strTalkName), std::string)
        MK_NEXT(offsetof(CChatNotifyBar, m_strBlackName), std::string)
        MK_NEXT(offsetof(CChatNotifyBar, m_rcFrame), RECT)
        MK_NEXT(offsetof(CChatNotifyBar, m_bShowFrame), BOOL)
    }
};

TEST_CLASS(ClientChatNotifyBarHeader)
{
public:
    TEST_METHOD(TheIconsMembersKeepTheirOrder)
    {
        size_t o = sizeof(void*);
        ChatNotifyBarProbe::CheckNotice(o);
        Assert::IsTrue(sizeof(CChatNotice) == RoundUp(o, __alignof(CChatNotice)));
    }
    TEST_METHOD(TheBarsMembersKeepTheirOrder)
    {
        size_t o = sizeof(void*);
        ChatNotifyBarProbe::CheckBar(o);
        Assert::IsTrue(sizeof(CChatNotifyBar) == RoundUp(o, __alignof(CChatNotifyBar)));
    }
};
