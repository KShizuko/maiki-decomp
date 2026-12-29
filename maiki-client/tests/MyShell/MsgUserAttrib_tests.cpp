#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgUserAttrib.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgUserAttribProbe : CMsgUserAttrib
{
    typedef CMsgUserAttrib::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgUserAttribProbe, m_pInfo); }
};

static_assert(sizeof(CMsgUserAttrib) == 0x408, "");
static_assert(sizeof(UserAttribStruct) == 0x8, "");
static_assert(offsetof(UserAttribStruct, ucAttributeType) == 0x0 && offsetof(UserAttribStruct, dwAttributeData) == 0x4, "");
static_assert(sizeof(MsgUserAttribProbe::Info) == 0xC + 35 * 8, "");
static_assert(offsetof(MsgUserAttribProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgUserAttribProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgUserAttribProbe::Info, dwAttributeNum) == 0x8, "");
static_assert(offsetof(MsgUserAttribProbe::Info, aUserAttrib) == 0xC, "");
static_assert(_MAX_MSGATRRIB == 35, "");
static_assert(_USERATTRIB_LIFE == 0 && _USERATTRIB_MAXLIFE == 1 && _USERATTRIB_MANA == 2 && _USERATTRIB_MONEY == 4 && _USERATTRIB_EXP == 5 && _USERATTRIB_PK == 6 && _USERATTRIB_PORFESSION == 7 && _USERATTRIB_PP == 9 && _USERATTRIB_ADDPOINT == 11 && _USERATTRIB_LOOK == 12 && _USERATTRIB_LEV == 13, "");
static_assert(_USERATTRIB_SOUL == 14 && _USERATTRIB_HEALTH == 15 && _USERATTRIB_FORCE == 16 && _USERATTRIB_SPEED == 17 && _USERATTRIB_PROFFER == 20 && _USERATTRIB_KO_ORDER == 22 && _USERATTRIB_EXPLOIT == 24 && _USERATTRIB_USERSTATUS == 26 && _USERATTRIB_HAIR == 27 && _USERATTRIB_XP == 28, "");
static_assert(_USERATTRIB_NOBILITYRANK == 18 && _USERATTRIB_MERCENARYLEVEL == 25 && _USERATTRIB_ACTIONSPEED == 29 && _USERATTRIB_MERCENARYEXP == 30 && _USERATTRIB_TUTOR_EXP == 32 && _USERATTRIB_TUTOR_LEVEL == 33 && _USERATTRIB_DEX == 34 && _USERATTRIB_POTENTIAL == 35 && _USERATTRIB_KEEPEFFECT2 == 36 && _USERATTRIB_MAXENERGY == 37 && _USERATTRIB_MAXEUDEMON == 39 && _USERATTRIB_MAXLIFEPERCENT == 40, "");
static_assert(_USERATTRIB_PACKAGESIZE == 41 && _USERATTRIB_EMONEY == 46 && _USERATTRIB_EXPHIGH == 47 && _USERATTRIB_DATA48 == 48 && _USERATTRIB_MIRROR == 50, "");
static_assert(_USERATTRIB_DATA44 == 44 && _USERATTRIB_DATA45 == 45 && _USERATTRIB_DATA52 == 52 && _USERATTRIB_DATA54 == 54 && _USERATTRIB_DATA55 == 55 && _USERATTRIB_DATA56 == 56 && _USERATTRIB_DATA57 == 57 && _USERATTRIB_DATA58 == 58 && _USERATTRIB_DATA59 == 59, "");
static_assert(_USERATTRIB_DATA62 == 62 && _USERATTRIB_DATA63 == 63 && _USERATTRIB_DATA64 == 64 && _USERATTRIB_USERSTATUS3 == 70 && _USERATTRIB_USERSTATUS4 == 71, "");
static_assert(sizeof(MsgUserAttribProbe::Info) == 0xC + 35 * 8 && sizeof(UserAttribStruct) == 8, "");
static_assert(std::is_same<decltype(&CMsgUserAttrib::Create), BOOL (CMsgUserAttrib::*)(char*, DWORD)>::value, "");

TEST_CLASS(ClientMsgUserAttribHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgUserAttribProbe::InfoPtr() == 0x404);
    }
};
