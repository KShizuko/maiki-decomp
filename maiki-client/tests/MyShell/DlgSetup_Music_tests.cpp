#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup_Music.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup_Music>::value, "");
static_assert(std::is_polymorphic<CDlgSetup_Music>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Music::Show), void (CDlgSetup_Music::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupMusicProbe
{
    static_assert(CDlgSetup_Music::IDD == 305, "");
    static_assert(IDC_SLIDER_SOUND == 1609 && IDC_SLIDER_MUSIC == 1610 && IDC_STA_SOUND == 1588 && IDC_STA_MUSIC == 1589 && IDC_CHK_SOUND == 1579
                  && IDC_CHK_MUSIC == 1580 && IDC_BTN_SOUNDRIGHT == 1583 && IDC_BTN_SOUNDLEFT == 1582 && IDC_BTN_MUSICRIGHT == 1585
                  && IDC_BTN_MUSICLEFT == 1584, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup_Music, m_bMusic), BOOL)
        MK_NEXT(offsetof(CDlgSetup_Music, m_nMusicVolume), int)
        MK_NEXT(offsetof(CDlgSetup_Music, m_bSound), BOOL)
        MK_NEXT(offsetof(CDlgSetup_Music, m_nSoundVolume), int)
        MK_NEXT(offsetof(CDlgSetup_Music, m_ImgSound1), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Music, m_ImgSound2), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Music, m_SliderSound), CMySlider)
        MK_NEXT(offsetof(CDlgSetup_Music, m_SliderMusic), CMySlider)
        MK_NEXT(offsetof(CDlgSetup_Music, m_StaSound), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Music, m_StaMusic), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Music, m_SoundChk), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Music, m_MusicChk), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Music, m_SoundRightBtn), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Music, m_SoundLeftBtn), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Music, m_MusicRightBtn), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Music, m_MusicLeftBtn), CMyButton)
    }
};

TEST_CLASS(ClientDlgSetupMusicHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupMusicProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup_Music) == RoundUp(o, __alignof(CDlgSetup_Music)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup_Music, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSetup_Music, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
    TEST_METHOD(ARecordIsItsVolumeAndItsCheck)
    {
        BOOL bOn = 9; int nVolume = 9;
        SplitVolumeData(-1, &bOn, &nVolume);
        Assert::AreEqual(1, (int)bOn); Assert::AreEqual(75, nVolume);
        SplitVolumeData(751, &bOn, &nVolume);
        Assert::AreEqual(1, (int)bOn); Assert::AreEqual(75, nVolume);
        SplitVolumeData(1000, &bOn, &nVolume);
        Assert::AreEqual(0, (int)bOn); Assert::AreEqual(100, nVolume);
        SplitVolumeData(0, &bOn, &nVolume);
        Assert::AreEqual(0, (int)bOn); Assert::AreEqual(0, nVolume);
    }
};
