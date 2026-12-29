#include "stdafx.h"
#include "MyShell.h"
#include "DlgLogo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CDialog, CDlgLogo>::value, "");
static_assert(std::is_polymorphic<CDlgLogo>::value, "");
static_assert(CDlgLogo::IDD == 273, "");

TEST_CLASS(ClientDlgLogoHeader)
{
public:
    TEST_METHOD(TheMembersFollowCDialog)
    {
        Assert::IsTrue(offsetof(CDlgLogo, m_Hbr) == sizeof(CDialog));
        Assert::IsTrue(offsetof(CDlgLogo, m_bLoaded) == sizeof(CDialog) + 4);
        Assert::IsTrue(offsetof(CDlgLogo, m_nData6C) == sizeof(CDialog) + 8);
        Assert::IsTrue(sizeof(CDlgLogo) == (sizeof(CDialog) + 12 + __alignof(CDialog) - 1) / __alignof(CDialog) * __alignof(CDialog));
    }
};
