#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "BoothManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct BoothManagerProbe : CBoothManager
{
    static size_t Data04() { return offsetof(BoothManagerProbe, m_idData04); }
    static size_t Npc() { return offsetof(BoothManagerProbe, m_idNpc); }
    static size_t Active() { return offsetof(BoothManagerProbe, m_bActive); }
    static size_t CryOut() { return offsetof(BoothManagerProbe, m_szCryOut); }
    static size_t Data210() { return offsetof(BoothManagerProbe, m_dwData210); }
    static size_t Data214() { return offsetof(BoothManagerProbe, m_dwData214); }
    static size_t Data248() { return offsetof(BoothManagerProbe, m_pData248); }
};

static_assert(sizeof(CBoothManager) == 0x218 + sizeof(DEQUE_ITEM) + 4, "");
static_assert(offsetof(CBoothManager, m_dequeItem) == 0x218, "");
static_assert(std::has_virtual_destructor<CBoothManager>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::AddItem), void (CBoothManager::*)(OBJID, DWORD, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::DelItem), void (CBoothManager::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::SendDelItem), void (CBoothManager::*)(OBJID, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::ClearItem), BOOL (CBoothManager::*)()>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::GetOpenTime), DWORD (CBoothManager::*)()>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::Open), BOOL (CBoothManager::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBoothManager::Close), void (CBoothManager::*)()>::value, "");

TEST_CLASS(ClientBoothManagerHeader)
{
public:
    TEST_METHOD(PlainMembersPrecedeTheDeque)
    {
        Assert::IsTrue(BoothManagerProbe::Data04() == 0x4);
        Assert::IsTrue(BoothManagerProbe::Npc() == 0x8);
        Assert::IsTrue(BoothManagerProbe::Active() == 0xC);
        Assert::IsTrue(BoothManagerProbe::CryOut() == 0x10);
        Assert::IsTrue(BoothManagerProbe::Data210() == 0x210);
        Assert::IsTrue(BoothManagerProbe::Data214() == 0x214);
        Assert::IsTrue(BoothManagerProbe::Data248() == 0x218 + sizeof(DEQUE_ITEM));
    }
};
