#include "stdafx.h"
#include "MyShell.h"
#include "NewsManager.h"
#include "ShellExecuteThread.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_polymorphic<CNewsManager>::value && std::has_virtual_destructor<CNewsManager>::value, "");
static_assert(sizeof(NewsItem) == 0x12C, "");
static_assert(std::is_empty<CShellExecuteThread>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(CNewsManager, m) == o); o += sizeof(T);

TEST_CLASS(ClientNewsManagerHeader)
{
public:
    TEST_METHOD(TheMembersSitInTheCtorsOrder)
    {
        Assert::IsTrue(offsetof(CNewsManager, m_bStop) == 0x04);
        Assert::IsTrue(offsetof(CNewsManager, m_hThread) == 0x08);
        Assert::IsTrue(offsetof(CNewsManager, m_setNews) == 0x0C);
        size_t o = 0x0C + sizeof(VECTOR_NEWSCHANNEL);
        MK_NEXT(m_dwFirstTime, DWORD);
        MK_NEXT(m_dwShowTime, DWORD);
        MK_NEXT(m_dwLoadTime, DWORD);
        MK_NEXT(m_pManager, IHttpNewsManager*);
        MK_NEXT(m_strLink, std::string);
        MK_NEXT(m_strTitle, std::string);
        MK_NEXT(m_pfnQuery, QUERYHTTPNEWSMANAGER);
        MK_NEXT(m_hModule, HMODULE);
        MK_NEXT(m_strKeepTitle, std::string);
        MK_NEXT(m_strKeepLink, std::string);
        MK_NEXT(m_nEnable, int);
        Assert::IsTrue(RoundUp(o, __alignof(CNewsManager)) == sizeof(CNewsManager));
    }

    TEST_METHOD(TheChannelRecordIsItsIndexThenItsItems)
    {
        Assert::IsTrue(offsetof(NewsChannelNews, nChannel) == 0);
        Assert::IsTrue(offsetof(NewsChannelNews, setItem) == 4);
    }
};
