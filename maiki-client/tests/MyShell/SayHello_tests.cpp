#include "stdafx.h"
#include "SayHello.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CSayHello) == 0x228, "");
static_assert(std::is_same<decltype(&CutText), void (*)(std::string, int, std::vector<std::string>*)>::value, "");
static_assert(std::is_same<decltype(&ShowEmotionText), int (*)(int, int, DWORD, const char*, void*, int, int, const char*, int, int)>::value, "");

struct SayHelloProbe : CSayHello
{
    static size_t Words() { return offsetof(SayHelloProbe, m_szWords); }
    static size_t X() { return offsetof(SayHelloProbe, m_iX); }
    static size_t Dir() { return offsetof(SayHelloProbe, m_iDir); }
    static size_t Font() { return offsetof(SayHelloProbe, m_objFontSize); }
    static size_t TimeStart() { return offsetof(SayHelloProbe, m_dwTimeStart); }
    static size_t Emotion() { return offsetof(SayHelloProbe, m_bEmotion); }
    static size_t ShowTime() { return offsetof(SayHelloProbe, m_dwShowTime); }
    static size_t Scale() { return offsetof(SayHelloProbe, m_fScale); }
    static DWORD GetShowTime(const CSayHello& h) { return static_cast<const SayHelloProbe&>(h).m_dwShowTime; }
    static float GetScale(const CSayHello& h) { return static_cast<const SayHelloProbe&>(h).m_fScale; }
};

TEST_CLASS(SayHelloWords)
{
public:
    TEST_METHOD(MembersFollowTheStores)
    {
        Assert::IsTrue(SayHelloProbe::Words() == 0 && SayHelloProbe::X() == 0x200 && SayHelloProbe::Dir() == 0x208);
        Assert::IsTrue(SayHelloProbe::Font() == 0x20C && SayHelloProbe::TimeStart() == 0x214 && SayHelloProbe::Emotion() == 0x21C);
        Assert::IsTrue(SayHelloProbe::ShowTime() == 0x220 && SayHelloProbe::Scale() == 0x224);
    }

    TEST_METHOD(TheCtorSetsTheTimeAndTheScale)
    {
        CSayHello hello;
        Assert::AreEqual((DWORD) 6000, SayHelloProbe::GetShowTime(hello));
        Assert::AreEqual(1.0f, SayHelloProbe::GetScale(hello));
    }

    TEST_METHOD(SetWordsRefusesWhatDoesNotFit)
    {
        CSayHello hello;
        memset(&hello, 0, sizeof(hello));
        char szLong[129]; memset(szLong, 'x', 128); szLong[128] = 0;
        hello.SetWords(szLong);
        Assert::AreEqual((char) 0, ((char*) &hello)[0]);
        hello.SetWords(NULL);
        hello.SetWords("hello");
        Assert::AreEqual(0, strcmp((char*) &hello, "hello"));
        Assert::AreEqual((char) 0, ((char*) &hello)[SayHelloProbe::Emotion()]);
        Assert::AreEqual((DWORD) 6000, SayHelloProbe::GetShowTime(hello));
        Assert::AreEqual(1.0f, SayHelloProbe::GetScale(hello));
    }

    TEST_METHOD(AScaleAboveOneTakes511Bytes)
    {
        CSayHello hello;
        memset(&hello, 0, sizeof(hello));
        static char szLong[513]; memset(szLong, 'x', 511); szLong[511] = 0;
        hello.SetWords(szLong, 3000, 1.5f);
        Assert::AreEqual((size_t) 511, strlen((char*) &hello));
        Assert::AreEqual((DWORD) 3000, SayHelloProbe::GetShowTime(hello));
        Assert::AreEqual(1.5f, SayHelloProbe::GetScale(hello));
        szLong[511] = 'x'; szLong[512] = 0;
        hello.SetWords("a");
        hello.SetWords(szLong, 3000, 1.5f);
        Assert::AreEqual(0, strcmp((char*) &hello, "a"));
        hello.SetWords(szLong + 384, 3000, 1.0f);
        Assert::AreEqual(0, strcmp((char*) &hello, "a"));
    }

    TEST_METHOD(OneEmotionBecomesItsNumber)
    {
        CSayHello hello;
        memset(&hello, 0, sizeof(hello));
        hello.SetWords("#12");
        Assert::AreEqual(0, strcmp((char*) &hello, "12"));
        Assert::AreEqual((char) 1, ((char*) &hello)[SayHelloProbe::Emotion()]);
        hello.SetWords("#123");
        Assert::AreEqual(0, strcmp((char*) &hello, "#123"));
        Assert::AreEqual((char) 0, ((char*) &hello)[SayHelloProbe::Emotion()]);
        hello.SetWords("#1a");
        Assert::AreEqual(0, strcmp((char*) &hello, "#1a"));
        Assert::AreEqual((char) 0, ((char*) &hello)[SayHelloProbe::Emotion()]);
    }
};
