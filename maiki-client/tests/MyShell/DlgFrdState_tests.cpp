#include "stdafx.h"
#include "MyShell.h"
#include "DlgFrdState.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgFrdState>::value, "");
static_assert(CDlgFrdState::IDD == 209, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

TEST_CLASS(ClientDlgFrdStateHeader)
{
public:
    TEST_METHOD(TheFirstControlFollowsTheBase)
    {
        Assert::IsTrue(offsetof(CDlgFrdState, m_FrdStateImaface) == RoundUp(sizeof(CMyDialog), __alignof(CMyImage)));
    }
};
