#include "stdafx.h"
#include "MyShell.h"
#include "FieldTips.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CStatusTip, CRealmStatusTip>::value, "");
static_assert(std::is_base_of<CStatusTips, CRealmStatusTips>::value, "");
static_assert(std::is_base_of<IRealmObserver, CRealmStatusTips>::value, "");
static_assert(sizeof(CRealmStatusTip) == sizeof(CStatusTip) + 8, "");
static_assert(sizeof(CRealmStatusTips) == sizeof(CStatusTips) + 4, "");
static_assert(std::is_same<decltype(&CRealmStatusTips::HasRealmTip), BOOL (CRealmStatusTips::*)(__int64, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CRealmStatusTips::RemoveRealmTip), void (CRealmStatusTips::*)(__int64, OBJID)>::value, "");

TEST_CLASS(ClientFieldTipsHeader)
{
public:
    TEST_METHOD(TheIconsMembersFollowTheBase)
    {
        Assert::IsTrue(offsetof(CRealmStatusTip, m_dwData098) == sizeof(CStatusTip));
        Assert::IsTrue(offsetof(CRealmStatusTip, m_idRealm) == sizeof(CStatusTip) + 4);
    }
    TEST_METHOD(TheListenerFollowsTheOwnersBase)
    {
        CRealmStatusTips* p = reinterpret_cast<CRealmStatusTips*>(0x1000);
        IRealmObserver* q = p;
        Assert::IsTrue(reinterpret_cast<size_t>(q) - 0x1000 == sizeof(CStatusTips));
    }
};
