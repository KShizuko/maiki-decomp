#include "CppUnitTest.h"
#include <cstddef>
#include "Msg1126.h"
#include "Msg1127.h"
#include "NetworkDef.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1126Probe : CMsg1126 { typedef CMsg1126::MSG_Info Info; };
struct Msg1127Probe : CMsg1127 { typedef CMsg1127::MSG_Info Info; };

static_assert(sizeof(CMsg1126) == 0x408 && sizeof(CMsg1127) == 0x408, "");
static_assert(_MSG_TYPE1126 == 0x466 && _MSG_TYPE1127 == 0x467, "");
static_assert(sizeof(((Msg1126Probe::Info*)0)->ucData) == 18, "");
static_assert(offsetof(Msg1126Probe::Info, idItem) == 0x4 && offsetof(Msg1126Probe::Info, dwData8) == 0x8 && offsetof(Msg1126Probe::Info, ucData) == 0xC, "");
static_assert(sizeof(Msg1126Probe::Info) >= 0x1E, "");
static_assert(offsetof(Msg1127Probe::Info, idUser) == 0x4 && offsetof(Msg1127Probe::Info, dwSeconds) == 0x8, "");
static_assert(offsetof(Msg1127Probe::Info, dwData0C) == 0xC && offsetof(Msg1127Probe::Info, dwKeyLow) == 0x10 && offsetof(Msg1127Probe::Info, dwKeyHigh) == 0x14, "");
static_assert(offsetof(Msg1127Probe::Info, dwKey2Low) == 0x18 && offsetof(Msg1127Probe::Info, dwKey2High) == 0x1C && sizeof(Msg1127Probe::Info) == 0x20, "");

TEST_CLASS(ClientMsg1126Header)
{
public:
    TEST_METHOD(RecordsAreRight)
    {
        Assert::IsTrue(offsetof(Msg1127Probe::Info, dwKeyLow) == 0x10);
    }
};
