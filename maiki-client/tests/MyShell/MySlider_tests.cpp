#include "stdafx.h"
#include "MyShell.h"
#include "MySlider.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMySlider) == sizeof(CButton) + 0xB8, "");
static_assert(std::is_base_of<CButton, CMySlider>::value, "");
static_assert(std::is_polymorphic<CMySlider>::value, "");
static_assert(std::is_same<decltype(&CMySlider::Init), BOOL (CMySlider::*)(int, int, char*, BOOL, const char*)>::value, "");
static_assert(std::is_same<decltype(&CMySlider::SetSliderValue), void (CMySlider::*)(int, BOOL)>::value, "");

struct MySliderProbe
{
    static size_t Par() { return offsetof(CMySlider, m_SliPar); }
    static size_t Frame() { return offsetof(CMySlider, m_SliPar.m_uFrame); }
    static size_t Id() { return offsetof(CMySlider, m_SliPar.m_strSliderID); }
    static size_t BkId() { return offsetof(CMySlider, m_SliPar.m_strSliderBkID); }
    static size_t IntPoint() { return offsetof(CMySlider, m_SliPar.m_IntPoint); }
    static size_t Down() { return offsetof(CMySlider, m_SliPar.m_bBtnDown); }
    static size_t Width() { return offsetof(CMySlider, m_SliPar.m_wdSliderWidth); }
    static size_t MaxValue() { return offsetof(CMySlider, m_SliPar.m_wdSliderMaxValue); }
    static size_t Pos() { return offsetof(CMySlider, m_SliPar.m_nSliderPos); }
    static size_t CurPos() { return offsetof(CMySlider, m_SliPar.m_nSliderCurPos); }
    static size_t Mouse() { return offsetof(CMySlider, m_SliPar.m_MousePoint); }
    static size_t V() { return offsetof(CMySlider, m_SliPar.m_bV); }
    static size_t Offset() { return offsetof(CMySlider, m_SliPar.m_OffsetPoint); }
    static size_t Parent() { return offsetof(CMySlider, m_SliPar.m_pParent); }
    static size_t Thumb() { return offsetof(CMySlider, m_SliPar.m_nThumbSize); }
    static size_t ParSize() { return sizeof(CMySlider::MySliderParameter); }
};

TEST_CLASS(ClientMySliderHeader)
{
public:
    TEST_METHOD(ASliderWithNoTravelStandsAtZero)
    {
        Assert::AreEqual(0, CMySlider::ScaleValue(5, 100, 0));
        Assert::AreEqual(50, CMySlider::ScaleValue(30, 100, 60));
        Assert::AreEqual(33, CMySlider::ScaleValue(20, 100, 60));
    }

    TEST_METHOD(TheRecordSitsWhereTheHandlersReadIt)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(MySliderProbe::Par() == b);
        Assert::IsTrue(MySliderProbe::ParSize() == 0xB8);
        Assert::IsTrue(MySliderProbe::Frame() == b + 0x00);
        Assert::IsTrue(MySliderProbe::Id() == b + 0x04);
        Assert::IsTrue(MySliderProbe::BkId() == b + 0x44);
        Assert::IsTrue(MySliderProbe::IntPoint() == b + 0x84);
        Assert::IsTrue(MySliderProbe::Down() == b + 0x8C);
        Assert::IsTrue(MySliderProbe::Width() == b + 0x90);
        Assert::IsTrue(MySliderProbe::MaxValue() == b + 0x92);
        Assert::IsTrue(MySliderProbe::Pos() == b + 0x94);
        Assert::IsTrue(MySliderProbe::CurPos() == b + 0x98);
        Assert::IsTrue(MySliderProbe::Mouse() == b + 0x9C);
        Assert::IsTrue(MySliderProbe::V() == b + 0xA4);
        Assert::IsTrue(MySliderProbe::Offset() == b + 0xA8);
        Assert::IsTrue(MySliderProbe::Parent() == b + 0xB0);
        Assert::IsTrue(MySliderProbe::Thumb() == b + 0xB4);
    }
};
