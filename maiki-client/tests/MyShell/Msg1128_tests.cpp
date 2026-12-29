#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Msg1128.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1128Probe : CMsg1128
{
    typedef CMsg1128::MSG_Info Info;
    typedef CMsg1128::RecordInfo Record;
    static size_t InfoPtr() { return offsetof(Msg1128Probe, m_pInfo); }
};

static_assert(sizeof(CMsg1128) == 0x408, "");
static_assert(sizeof(Msg1128Probe::Record) == 0x74, "");
static_assert(offsetof(Msg1128Probe::Record, usData4) == 0x4 && offsetof(Msg1128Probe::Record, dwData8) == 0x8, "");
static_assert(offsetof(Msg1128Probe::Record, szData0C) == 0xC && offsetof(Msg1128Probe::Record, usData1C) == 0x1C && offsetof(Msg1128Probe::Record, szData20) == 0x20, "");
static_assert(offsetof(Msg1128Probe::Info, dwData) == 0x4 && offsetof(Msg1128Probe::Info, usPage) == 0x8 && offsetof(Msg1128Probe::Info, sAmount) == 0xA && offsetof(Msg1128Probe::Info, setRecord) == 0xC, "");
static_assert(_MSG_TYPE1128 == 0x468, "");

TEST_CLASS(ClientMsg1128Header)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(Msg1128Probe::InfoPtr() == 0x404);
    }
};
