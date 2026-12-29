#include "CppUnitTest.h"
#include <cstring>
#include "TalkLinkCheck.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

TEST_CLASS(ClientTalkLinkCheck)
{
public:
    TEST_METHOD(NullWordsAnswerFalse)
    {
        Assert::IsFalse(CheckTalkLink(NULL));
    }

    TEST_METHOD(EveryOtherWordsAnswerTrueAndStayAsTheyAre)
    {
        Assert::IsTrue(CheckTalkLink(""));
        char szWords[] = "hello";
        Assert::IsTrue(CheckTalkLink(szWords));
        Assert::AreEqual(0, strcmp(szWords, "hello"));
    }
};
