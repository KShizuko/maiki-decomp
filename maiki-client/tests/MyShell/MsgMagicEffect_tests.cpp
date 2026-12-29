#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMagicEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgMagicEffectProbe : CMsgMagicEffect
{
    typedef CMsgMagicEffect::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgMagicEffectProbe, m_pInfo); }
};

static_assert(sizeof(CMsgMagicEffect) == 0x408, "");
static_assert(sizeof(MagicEffectRoleInfo) == 0x8, "");
static_assert(offsetof(MagicEffectRoleInfo, idRole) == 0x0 && offsetof(MagicEffectRoleInfo, dwData) == 0x4, "");
static_assert(sizeof(MsgMagicEffectProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, idUser) == 0x4 && offsetof(MsgMagicEffectProbe::Info, idTarget) == 0x8, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usPosX) == 0x8 && offsetof(MsgMagicEffectProbe::Info, usPosY) == 0xA, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usType) == 0xC && offsetof(MsgMagicEffectProbe::Info, usLevel) == 0xE, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, ucDir) == 0x10 && offsetof(MsgMagicEffectProbe::Info, ucEffectNum) == 0x11, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, setEffectRole) == 0x14, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usData12) == 0x12 && sizeof(MsgMagicEffectProbe::Info) == 0x1C, "");

TEST_CLASS(ClientMsgMagicEffectHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgMagicEffectProbe::InfoPtr() == 0x404);
    }
};
