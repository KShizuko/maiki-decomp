#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Radar.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct RadarProbe : CRadar
{
    static size_t Npc() { return offsetof(RadarProbe, m_setNpcInfo); }
    static size_t Tip() { return offsetof(RadarProbe, m_setTipInfo); }
    static size_t BmpShow() { return offsetof(RadarProbe, m_pBmpShow); }
    static size_t BmpMap() { return offsetof(RadarProbe, m_pBmpMap); }
    static size_t MaskWidth() { return offsetof(RadarProbe, m_nMaskWidth); }
    static size_t MaskHeight() { return offsetof(RadarProbe, m_nMaskHeight); }
    static size_t MaskData() { return offsetof(RadarProbe, m_pMaskData); }
    static size_t NpcInfoSize() { return sizeof(NpcInfo); }
    static size_t TipX() { return offsetof(TipInfo, nPosX); }
    static size_t TipY() { return offsetof(TipInfo, nPosY); }
    static size_t TipColor() { return offsetof(TipInfo, dwColor); }
    static size_t TipText() { return offsetof(TipInfo, strText); }
};

static_assert(sizeof(CMyPos) == 8, "");
static_assert(_MODE_128 == 0 && _MODE_256 == 1 && _MODE_512 == 2, "");
static_assert(std::is_same<decltype(&CRadar::Show), void (CRadar::*)(CMyPos, OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CRadar::ShowBigMap), void (CRadar::*)(CMyPos, OBJID, CMySize)>::value, "");
static_assert(std::is_same<decltype(&CRadar::ShowTip), void (CRadar::*)()>::value, "");
static_assert(std::is_polymorphic<CRadar>::value, "");

TEST_CLASS(ClientRadarHeader)
{
public:
    TEST_METHOD(MembersFollowTheVectors)
    {
        Assert::IsTrue(RadarProbe::NpcInfoSize() == 0x10);
        Assert::IsTrue(RadarProbe::Tip() == RadarProbe::Npc() + sizeof(std::vector<int>));
        Assert::IsTrue(RadarProbe::BmpShow() == RadarProbe::Tip() + sizeof(std::vector<int>));
        Assert::IsTrue(RadarProbe::BmpMap() == RadarProbe::BmpShow() + 4);
        Assert::IsTrue(RadarProbe::MaskWidth() == RadarProbe::BmpMap() + 4);
        Assert::IsTrue(RadarProbe::MaskHeight() == RadarProbe::MaskWidth() + 4);
        Assert::IsTrue(RadarProbe::MaskData() == RadarProbe::MaskHeight() + 4);
    }

    TEST_METHOD(TipInfoIsPositionColourText)
    {
        Assert::IsTrue(RadarProbe::TipX() == 0);
        Assert::IsTrue(RadarProbe::TipY() == 4);
        Assert::IsTrue(RadarProbe::TipColor() == 8);
        Assert::IsTrue(RadarProbe::TipText() == 0xC);
    }
};
