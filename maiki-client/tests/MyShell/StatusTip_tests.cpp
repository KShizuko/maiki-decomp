#include "stdafx.h"
#include "MyShell.h"
#include "StatusTip.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_polymorphic<CStatusTip>::value, "");
static_assert(std::has_virtual_destructor<CStatusTip>::value, "");
static_assert(__alignof(CStatusTip) == 8, "");
static_assert(std::is_polymorphic<CStatusTips>::value && std::has_virtual_destructor<CStatusTips>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientStatusTipHeader)
{
public:
    TEST_METHOD(TheIconsMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(offsetof(CStatusTip, m_rc) == 0x08);
        Assert::IsTrue(offsetof(CStatusTip, m_dwTime) == 0x18);
        Assert::IsTrue(offsetof(CStatusTip, m_fData1C) == 0x1C);
        Assert::IsTrue(offsetof(CStatusTip, m_info) == 0x20);
        size_t o = offsetof(CStatusTip, m_info) + sizeof(StatusTipsInfo);
        MK_NEXT(offsetof(CStatusTip, m_setTip), std::vector<std::string>)
        MK_NEXT(offsetof(CStatusTip, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CStatusTip, m_bFlash), BOOL)
        Assert::IsTrue(sizeof(CStatusTip) == RoundUp(o, 8));
    }

    TEST_METHOD(TheOwnersMembersAreInOrder)
    {
        size_t o = sizeof(void*);
        MK_NEXT(offsetof(CStatusTips, m_strName), std::string)
        MK_NEXT(offsetof(CStatusTips, m_nType), int)
        MK_NEXT(offsetof(CStatusTips, m_setTip), std::vector<CStatusTip*>)
        MK_NEXT(offsetof(CStatusTips, m_pBtn), CMyButton*)
        MK_NEXT(offsetof(CStatusTips, m_bOpen), BOOL)
        MK_NEXT(offsetof(CStatusTips, m_dwOpenTime), DWORD)
        MK_NEXT(offsetof(CStatusTips, m_pOldProc), WNDPROC)
        Assert::IsTrue(sizeof(CStatusTips) == o);
    }
};
