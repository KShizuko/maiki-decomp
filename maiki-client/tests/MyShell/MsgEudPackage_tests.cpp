#include "CppUnitTest.h"
#include <cstddef>
#include "Msg2046.h"
#include "MsgEudPackage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg2046Probe : CMsg2046
{
    typedef CMsg2046::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2046Probe, m_pInfo); }
};
struct MsgEudPackageProbe : CMsgEudPackage
{
    typedef CMsgEudPackage::MSG_Info Info;
    typedef CMsgEudPackage::EudItemInfo Item;
    static size_t InfoPtr() { return offsetof(MsgEudPackageProbe, m_pInfo); }
};

static_assert(_MSG_TYPE2046 == 0x7FE && _MSG_EUDPACKAGE == 0x45D, "");
static_assert(sizeof(CMsg2046) == 0x408, "");
static_assert(sizeof(Msg2046Probe::Info) == 0xFA, "");
static_assert(offsetof(Msg2046Probe::Info, usAction) == 0x4 && offsetof(Msg2046Probe::Info, dwData) == 0x6, "");
static_assert(sizeof(CMsgEudPackage) == 0x408, "");
static_assert(offsetof(MsgEudPackageProbe::Info, id) == 0x4 && offsetof(MsgEudPackageProbe::Info, ucAction) == 0x8 && offsetof(MsgEudPackageProbe::Info, ucType) == 0x9, "");
static_assert(offsetof(MsgEudPackageProbe::Info, dwData0A) == 0xA && offsetof(MsgEudPackageProbe::Info, dwData) == 0xE && offsetof(MsgEudPackageProbe::Info, usAmount) == 0xE && offsetof(MsgEudPackageProbe::Info, setItem) == 0x10, "");
static_assert(offsetof(MsgEudPackageProbe::Info, setItem) + sizeof(MsgEudPackageProbe::Item) == 0x70 && sizeof(MsgEudPackageProbe::Info) <= 0x400, "");
static_assert(sizeof(MsgEudPackageProbe::Item) == 0x60, "");
static_assert(offsetof(MsgEudPackageProbe::Item, idItem) == 0x0 && offsetof(MsgEudPackageProbe::Item, dwType) == 0x4 && offsetof(MsgEudPackageProbe::Item, usMinAttack) == 0x8 && offsetof(MsgEudPackageProbe::Item, usData274) == 0x1A, "");
static_assert(offsetof(MsgEudPackageProbe::Item, dwData30) == 0x20 && offsetof(MsgEudPackageProbe::Item, ucData31C) == 0x28 && offsetof(MsgEudPackageProbe::Item, ucStatus) == 0x2A && offsetof(MsgEudPackageProbe::Item, usLuck) == 0x2C, "");
static_assert(offsetof(MsgEudPackageProbe::Item, ucGem1) == 0x2E && offsetof(MsgEudPackageProbe::Item, usData2C4) == 0x34 && offsetof(MsgEudPackageProbe::Item, usData2BC) == 0x3A && offsetof(MsgEudPackageProbe::Item, dwData2AC) == 0x3C, "");
static_assert(offsetof(MsgEudPackageProbe::Item, dwAvailabeTime) == 0x44 && offsetof(MsgEudPackageProbe::Item, usData14) == 0x48 && offsetof(MsgEudPackageProbe::Item, dwData390) == 0x4C && offsetof(MsgEudPackageProbe::Item, szName) == 0x50, "");

TEST_CLASS(ClientMsgEudPackageHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(Msg2046Probe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgEudPackageProbe::InfoPtr() == 0x404);
    }
};
