#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMercenary.h"
#include "Msg1129.h"
#include "Msg2050.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgMercenaryProbe : CMsgMercenary
{
    typedef CMsgMercenary::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgMercenaryProbe, m_pInfo); }
};
struct Msg1129Probe : CMsg1129
{
    typedef CMsg1129::MSG_Info Info;
    static size_t Packer() { return offsetof(Msg1129Probe, m_StrPacker); }
    static size_t InfoPtr() { return offsetof(Msg1129Probe, m_pInfo); }
};
struct Msg2050Probe : CMsg2050
{
    typedef CMsg2050::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2050Probe, m_pInfo); }
};

static_assert(sizeof(CMsgMercenary) == 0x408, "");
static_assert(sizeof(MsgMercenaryProbe::Info) == 0x10A, "");
static_assert(offsetof(MsgMercenaryProbe::Info, usAction) == 0x4 && offsetof(MsgMercenaryProbe::Info, dwData) == 0x6 && offsetof(MsgMercenaryProbe::Info, dwList) == 0xA, "");
static_assert(_MSG_MERCENARY == 0x801 && _MSG_TYPE1129 == 0x469 && _MSG_TYPE2050 == 0x802, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgMercenary::*)(USHORT, DWORD, DWORD)>(&CMsgMercenary::Create)), BOOL (CMsgMercenary::*)(USHORT, DWORD, DWORD)>::value, "");
static_assert(sizeof(CMsg1129) == 0x414, "");
static_assert(offsetof(Msg1129Probe::Info, dwData4) == 0x4 && offsetof(Msg1129Probe::Info, dwData18) == 0x18 && offsetof(Msg1129Probe::Info, id) == 0x1C, "");
static_assert(offsetof(Msg1129Probe::Info, usAction) == 0x20 && offsetof(Msg1129Probe::Info, usData22) == 0x22, "");
static_assert(offsetof(Msg1129Probe::Info, szBuf) == 0x24 && _MAX_MSGSIZE - offsetof(Msg1129Probe::Info, szBuf) == 0x3DC, "");
static_assert(sizeof(CMsg1129) == 0x414, "");
static_assert(sizeof(CMsg2050) == 0x408, "");
static_assert(offsetof(Msg2050Probe::Info, idItem) == 0x4 && offsetof(Msg2050Probe::Info, dwAction) == 0x8, "");
static_assert(offsetof(Msg2050Probe::Info, dwData) == 0xC && sizeof(((Msg2050Probe::Info*)0)->dwData) == 0x54 && sizeof(g_dwMsg2050Data) == 0x54, "");

TEST_CLASS(ClientMsgMercenaryHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgMercenaryProbe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2050Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1129Probe::Packer() == 0x404 && Msg1129Probe::InfoPtr() == 0x410);
    }
};
