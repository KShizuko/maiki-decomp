#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "WanderNpc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct WanderNpcProbe : CWanderNpc
{
    static size_t Time() { return offsetof(WanderNpcProbe, m_dwWanderTime); }
    static size_t Ready() { return offsetof(WanderNpcProbe, m_bWanderReady); }
    static size_t Center() { return offsetof(WanderNpcProbe, m_posCenter); }
    static size_t RangeX() { return offsetof(WanderNpcProbe, m_nRangeX); }
    static size_t RangeY() { return offsetof(WanderNpcProbe, m_nRangeY); }
    static size_t Pause() { return offsetof(WanderNpcProbe, m_bPause); }
};

static_assert(sizeof(CWanderNpc) == ((sizeof(CPlayer) + 7 * 4 + 7) & ~7u), "");
static_assert(std::has_virtual_destructor<CWanderNpc>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::Process), void (CWanderNpc::*)(void*)>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::ProcessCommand), BOOL (CWanderNpc::*)(void)>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::SetCenter), void (CWanderNpc::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::SetRange), void (CWanderNpc::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::Pause), void (CWanderNpc::*)(void)>::value, "");
static_assert(std::is_same<decltype(&CWanderNpc::Resume), void (CWanderNpc::*)(void)>::value, "");

TEST_CLASS(ClientWanderNpcHeader)
{
public:
    TEST_METHOD(SevenDwordsAfterThePlayer)
    {
        const size_t p = sizeof(CPlayer);
        Assert::IsTrue(WanderNpcProbe::Time() == p);
        Assert::IsTrue(WanderNpcProbe::Ready() == p + 0x4);
        Assert::IsTrue(WanderNpcProbe::Center() == p + 0x8);
        Assert::IsTrue(WanderNpcProbe::RangeX() == p + 0x10);
        Assert::IsTrue(WanderNpcProbe::RangeY() == p + 0x14);
        Assert::IsTrue(WanderNpcProbe::Pause() == p + 0x18);
    }
};
