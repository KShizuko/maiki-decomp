#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Msg1119.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1119Probe : CMsg1119
{
    typedef CMsg1119::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1119Probe, m_pInfo); }
};

static_assert(sizeof(CMsg1119) == 0x408, "");
static_assert(sizeof(Msg1119Probe::Info) == 0x20, "");
static_assert(offsetof(Msg1119Probe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(Msg1119Probe::Info, usAction) == 0x4 && offsetof(Msg1119Probe::Info, id) == 0x8, "");
static_assert(offsetof(Msg1119Probe::Info, dwData) == 0xC && offsetof(Msg1119Probe::Info, dwData2) == 0x1C, "");
static_assert(_MSG_TYPE1119 == 0x45F, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsg1119::*)(OBJID, USHORT, DWORD, DWORD)>(&CMsg1119::Create)), BOOL (CMsg1119::*)(OBJID, USHORT, DWORD, DWORD)>::value, "");

TEST_CLASS(ClientMsg1119Header)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(Msg1119Probe::InfoPtr() == 0x404);
    }
};
