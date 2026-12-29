#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ImgNumCounter.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct ImgNumCounterProbe : CImgNumCounter
{
#define INC_OFF(m) static size_t m##_off() { return offsetof(ImgNumCounterProbe, m); }
    INC_OFF(m_nNumber) INC_OFF(m_nCurrent) INC_OFF(m_nStep) INC_OFF(m_dwBeginTime) INC_OFF(m_dwInterval) INC_OFF(m_objImgString)
    INC_OFF(m_nData5C)
#undef INC_OFF
};

static_assert(sizeof(CImgNumCounter) == 0x18 + sizeof(CImageString) + 4, "");
static_assert(std::is_same<decltype(((CImgNumCounter*) 0)->Start(0)), void>::value, "");
static_assert(std::is_same<decltype(&CImgNumCounter::Start), void (CImgNumCounter::*)(int, int, DWORD, int)>::value, "");
static_assert(std::is_same<decltype(((CImgNumCounter*) 0)->Show()), BOOL>::value, "");
static_assert(std::is_same<decltype(((CImgNumCounter*) 0)->End()), void>::value, "");
static_assert(std::is_same<decltype(((CImgNumCounter*) 0)->IsData5CZero()), bool>::value, "");

TEST_CLASS(ClientImgNumCounterHeader)
{
public:
    TEST_METHOD(CounterMembersSitWhereTheConstructorWritesThem)
    {
        Assert::IsTrue(ImgNumCounterProbe::m_nNumber_off() == 0x4);
        Assert::IsTrue(ImgNumCounterProbe::m_nCurrent_off() == 0x8);
        Assert::IsTrue(ImgNumCounterProbe::m_nStep_off() == 0xC);
        Assert::IsTrue(ImgNumCounterProbe::m_dwBeginTime_off() == 0x10);
        Assert::IsTrue(ImgNumCounterProbe::m_dwInterval_off() == 0x14);
        Assert::IsTrue(ImgNumCounterProbe::m_objImgString_off() == 0x18);
        Assert::IsTrue(ImgNumCounterProbe::m_nData5C_off() == 0x18 + sizeof(CImageString));
    }
};
