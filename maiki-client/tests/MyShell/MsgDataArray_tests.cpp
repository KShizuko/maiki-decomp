#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgDataArray.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgDataArrayProbe : CMsgDataArray
{
    typedef CMsgDataArray::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgDataArrayProbe, m_pInfo); }
};

static_assert(sizeof(CMsgDataArray) == 0x408, "");
static_assert(sizeof(MsgDataArrayProbe::Info) == 0xC, "");
static_assert(offsetof(MsgDataArrayProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgDataArrayProbe::Info, ucAction) == 0x4, "");
static_assert(offsetof(MsgDataArrayProbe::Info, ucAmount) == 0x5, "");
static_assert(offsetof(MsgDataArrayProbe::Info, dwLong) == 0x8 && offsetof(MsgDataArrayProbe::Info, ucChar) == 0x8 && offsetof(MsgDataArrayProbe::Info, usShort) == 0x8, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgDataArray::*)(unsigned char, int, const DWORD*)>(&CMsgDataArray::Create)), BOOL (CMsgDataArray::*)(unsigned char, int, const DWORD*)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgDataArray::*)(char*, DWORD)>(&CMsgDataArray::Create)), BOOL (CMsgDataArray::*)(char*, DWORD)>::value, "");
static_assert(_DATAARRAY_ACTION_MEDAL == 0 && _DATAARRAY_ACTION_HONORTITLE == 1, "");
static_assert(_DATAARRAY_ACTION_TABLE == 75 && _DATAARRAY_ACTION_HERO4CD8 == 70 && _DATAARRAY_ACTION_BITIDSET == 90 && _DATAARRAY_ACTION_HERO11E4 == 97, "");
static_assert(_DATAARRAY_ACTION_SEND4D == 0x4D && _DATAARRAY_ACTION_SEND4C == 0x4C && _DATAARRAY_ACTION_SEND60 == 0x60 && _DATAARRAY_ACTION_SEND62 == 0x62, "");

static_assert(std::is_same<decltype(static_cast<BOOL (CMsgDataArray::*)(unsigned char, int, const char*)>(&CMsgDataArray::Create)), BOOL (CMsgDataArray::*)(unsigned char, int, const char*)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgDataArray::*)(unsigned char)>(&CMsgDataArray::Create)), BOOL (CMsgDataArray::*)(unsigned char)>::value, "");
static_assert(_DATAARRAY_ACTION_100 == 0x64 && _DATAARRAY_ACTION_104 == 0x68 && _DATAARRAY_ACTION_109 == 0x6D && _DATAARRAY_ACTION_130 == 0x82, "");
static_assert(_DATAARRAY_ACTION_199 == 0xC7 && _DATAARRAY_ACTION_203 == 0xCB && _DATAARRAY_ACTION_210 == 0xD2 && _DATAARRAY_ACTION_211 == 0xD3 && _DATAARRAY_ACTION_231 == 0xE7, "");

TEST_CLASS(ClientMsgDataArrayHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgDataArrayProbe::InfoPtr() == 0x404);
    }

    TEST_METHOD(TheLegionsListHasElevenValuesBeforeItsId)
    {
        char buf[64];
        memset(buf, 0, sizeof(buf));
        MsgDataArrayProbe::Info* p = (MsgDataArrayProbe::Info*)buf;
        for (int i = 0; i < 12; i++)
            p->dwLong[i] = 100 + i;
        Assert::AreEqual(110, *(int*)(buf + 0x30));
        Assert::AreEqual(111, *(int*)(buf + 0x34));
        Assert::AreEqual(106, *(int*)(buf + 0x20));
    }
};
