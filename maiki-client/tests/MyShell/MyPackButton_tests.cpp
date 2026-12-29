#include "stdafx.h"
#include "MyShell.h"
#include "MyPackButton.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyButton, CMyPackButton>::value, "");
static_assert(sizeof(CMyPackButton) >= sizeof(CMyButton) + 0x10 && sizeof(CMyPackButton) <= sizeof(CMyButton) + 0x14, "");

TEST_CLASS(ClientMyPackButtonHeader)
{
public:
    TEST_METHOD(ThePointsFollowTheButton)
    {
        const size_t s = sizeof(CMyButton);
        Assert::IsTrue(offsetof(CMyPackButton, m_MoveInitPos) == s);
        Assert::IsTrue(offsetof(CMyPackButton, m_MovePos) == s + 0x08);
    }
};
