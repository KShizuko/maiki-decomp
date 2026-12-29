#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MapSound.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapSoundProbe : CMapSound
{
    static size_t World() { return offsetof(MapSoundProbe, m_posWorld); }
    static size_t Cell() { return offsetof(MapSoundProbe, m_posCell); }
    static size_t Focus() { return offsetof(MapSoundProbe, m_bFocus); }
    static size_t Sound() { return offsetof(MapSoundProbe, m_pSound); }
    static size_t Range() { return offsetof(MapSoundProbe, m_nRange); }
    static size_t Volume() { return offsetof(MapSoundProbe, m_nVolume); }
    static size_t File() { return offsetof(MapSoundProbe, m_szFile); }
    static size_t Interval() { return offsetof(MapSoundProbe, m_dwInterval); }
    static size_t Wait() { return offsetof(MapSoundProbe, m_bWait); }
    static size_t WaitPoint() { return offsetof(MapSoundProbe, m_dwWaitPoint); }
    static size_t Active() { return offsetof(MapSoundProbe, m_bActive); }
};

static_assert(sizeof(CMapSound) == 0x140, "");
static_assert(sizeof(CMapSound) == 0x140, "");
static_assert(_MAX_PATH == 260, "");
static_assert(std::is_base_of<CMapObj, CMapSound>::value, "");
static_assert(MAP_SOUND == 15, "");
static_assert(std::is_same<decltype(&CMapSound::SetWorldPos), void (CMapSound::*)(CMyPos)>::value, "");
static_assert(std::is_same<decltype(&CMapSound::LoadDataObj), void (CMapSound::*)(FILE*)>::value, "");
static_assert(std::is_same<decltype(&CMapSound::Play), void (CMapSound::*)()>::value, "");

TEST_CLASS(ClientMapSoundHeader)
{
public:
    TEST_METHOD(MembersFollowTheBase)
    {
        Assert::IsTrue(MapSoundProbe::World() == 0xC);
        Assert::IsTrue(MapSoundProbe::Cell() == 0x14);
        Assert::IsTrue(MapSoundProbe::Focus() == 0x1C);
        Assert::IsTrue(MapSoundProbe::Sound() == 0x20);
        Assert::IsTrue(MapSoundProbe::Range() == 0x24);
        Assert::IsTrue(MapSoundProbe::Volume() == 0x28);
        Assert::IsTrue(MapSoundProbe::File() == 0x2C);
        Assert::IsTrue(MapSoundProbe::Interval() == 0x130);
        Assert::IsTrue(MapSoundProbe::Wait() == 0x134);
        Assert::IsTrue(MapSoundProbe::WaitPoint() == 0x138);
        Assert::IsTrue(MapSoundProbe::Active() == 0x13C);
    }
};
