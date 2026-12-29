#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgWalk.h"
#include "MsgWalkEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgWalkProbe : CMsgWalk
{
    typedef CMsgWalk::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgWalkProbe, m_pInfo); }
};

static_assert(sizeof(CMsgWalk) == 0x408, "");
static_assert(sizeof(MsgWalkProbe::Info) == 0xC, "");
static_assert(offsetof(MsgWalkProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgWalkProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgWalkProbe::Info, ucDir) == 0x8, "");
static_assert(offsetof(MsgWalkProbe::Info, ucRun) == 0x9, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgWalk::*)(char*, DWORD)>(&CMsgWalk::Create)), BOOL (CMsgWalk::*)(char*, DWORD)>::value, "");

struct MsgWalkExProbe : CMsgWalkEx
{
    typedef CMsgWalkEx::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgWalkExProbe, m_pInfo); }
};

static_assert(sizeof(CMsgWalkEx) == 0x408, "");
static_assert(sizeof(MsgWalkExProbe::Info) == 0x14 && offsetof(MsgWalkExProbe::Info, dwTimeStamp) == 0x4, "");
static_assert(offsetof(MsgWalkExProbe::Info, idUser) == 0x8 && offsetof(MsgWalkExProbe::Info, usPosX) == 0xC && offsetof(MsgWalkExProbe::Info, usPosY) == 0xE, "");
static_assert(offsetof(MsgWalkExProbe::Info, ucDir) == 0x10 && offsetof(MsgWalkExProbe::Info, ucMode) == 0x11, "");
static_assert(_MSG_WALKEX == 0xBBD, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgWalkEx::*)(OBJID, int, int, int, int)>(&CMsgWalkEx::Create)), BOOL (CMsgWalkEx::*)(OBJID, int, int, int, int)>::value, "");

TEST_CLASS(ClientMsgWalkHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgWalkProbe::InfoPtr() == 0x404);
    }
};
