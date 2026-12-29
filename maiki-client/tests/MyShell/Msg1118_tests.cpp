#include "CppUnitTest.h"
#include <cstddef>
#include "Msg1118.h"
#include "Msg1123.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1118Probe : CMsg1118
{
    typedef CMsg1118::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1118Probe, m_pInfo); }
};
struct Msg1123Probe : CMsg1123
{
    typedef CMsg1123::MSG_Info Info;
};

static_assert(sizeof(CMsg1118) == 0x408, "");
static_assert(sizeof(Msg1118Probe::Info) == 0x20, "");
static_assert(offsetof(Msg1118Probe::Info, idUser) == 0x4 && offsetof(Msg1118Probe::Info, usAction) == 0x8 && offsetof(Msg1118Probe::Info, idSkill) == 0xC, "");
static_assert(offsetof(Msg1118Probe::Info, idTarget) == 0x10 && offsetof(Msg1118Probe::Info, usPosX) == 0x14 && offsetof(Msg1118Probe::Info, usPosY) == 0x16, "");
static_assert(offsetof(Msg1118Probe::Info, dwTime) == 0x18 && offsetof(Msg1118Probe::Info, usCheck) == 0x1C && offsetof(Msg1118Probe::Info, dwMagic) == 0x10, "");
static_assert(_MSG_TYPE1118 == 0x45E && _MSG_TYPE1123 == 0x463, "");
static_assert(sizeof(CMsg1123) == 0x408, "");
static_assert(sizeof(CMsg1118) == 0x408 && sizeof(Msg1118Probe::Info) == 0x20 && _MSG_TYPE1118 == 0x45E, "");
static_assert(sizeof(Msg1123Probe::Info) == 0x10 && offsetof(Msg1123Probe::Info, usAction) == 0x4 && offsetof(Msg1123Probe::Info, dwData) == 0x8 && offsetof(Msg1123Probe::Info, dwData0C) == 0xC, "");

TEST_CLASS(ClientMsg1118)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(Msg1118Probe::InfoPtr() == 0x404);
    }

    TEST_METHOD(EncodeObscuresTheAttack)
    {
        OBJID idSkill = 1234, idTarget = 0;
        USHORT usPosX = 100, usPosY = 200;
        CMsg1118::Encode(1000001, &idSkill, &idTarget, &usPosX, &usPosY);
        Assert::AreEqual((unsigned)0xDDAEBFBF, (unsigned)idSkill);
        Assert::AreEqual((unsigned)0xA5988569, (unsigned)idTarget);
        Assert::AreEqual((unsigned)0x7D3E, (unsigned)usPosX);
        Assert::AreEqual((unsigned)0xAF95, (unsigned)usPosY);
    }
};
