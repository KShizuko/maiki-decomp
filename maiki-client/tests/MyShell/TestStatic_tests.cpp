#include "stdafx.h"
#include "MyShell.h"
#include "TestStatic.h"
#include "CppUnitTest.h"
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CTestStatic) == sizeof(CStatic), "");
static_assert(std::is_base_of<CStatic, CTestStatic>::value, "");

TEST_CLASS(ClientTestStaticHeader)
{
public:
    TEST_METHOD(TheClassIsTheStaticItself)
    {
        Assert::IsTrue(sizeof(CTestStatic) == sizeof(CStatic));
    }
};
