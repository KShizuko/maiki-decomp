#include "stdafx.h"
#include "MyShell.h"
#include "StatusTips.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(std::has_virtual_destructor<CStatusTip>::value, "");
static_assert(__alignof(CStatusTip) == 8, "");
static_assert(std::is_base_of<CStatusTip, CStatusTip1>::value && std::is_base_of<CStatusTip, CStatusTip2>::value &&
              std::is_base_of<CStatusTip, CStatusTip4>::value && std::is_base_of<CStatusTip, CStatusTip8>::value &&
              std::is_base_of<CStatusTip, CStatusTip10>::value && std::is_base_of<CStatusTip, CStatusTip20>::value &&
              std::is_base_of<CStatusTip, CStatusTip40>::value && std::is_base_of<CStatusTip, CStatusTip80>::value &&
              std::is_base_of<CStatusTip, CStatusTip200>::value && std::is_base_of<CStatusTip, CStatusTip400>::value &&
              std::is_base_of<CStatusTip, CStatusTip800>::value, "");
static_assert(sizeof(CStatusTip1) == sizeof(CStatusTip) && sizeof(CStatusTip2) == sizeof(CStatusTip) &&
              sizeof(CStatusTip4) == sizeof(CStatusTip) && sizeof(CStatusTip8) == sizeof(CStatusTip) &&
              sizeof(CStatusTip10) == sizeof(CStatusTip) && sizeof(CStatusTip20) == sizeof(CStatusTip) &&
              sizeof(CStatusTip200) == sizeof(CStatusTip) && sizeof(CStatusTip400) == sizeof(CStatusTip), "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientStatusTipsHeader)
{
public:
    TEST_METHOD(TheTypesMembersFollowTheBase)
    {
        size_t o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip40, m_bStart), bool)
        MK_NEXT(offsetof(CStatusTip40, m_dwStartTime), DWORD)
        Assert::IsTrue(sizeof(CStatusTip40) == RoundUp(o, 8));

        o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip80, m_dwData0A0), DWORD)
        MK_NEXT(offsetof(CStatusTip80, m_dwData0A4), DWORD)
        MK_NEXT(offsetof(CStatusTip80, m_dwData1116A0), DWORD)
        MK_NEXT(offsetof(CStatusTip80, m_dwData1116A4), DWORD)
        MK_NEXT(offsetof(CStatusTip80, m_dwData0A8), DWORD)
        Assert::IsTrue(sizeof(CStatusTip80) == RoundUp(o, 8));

        o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip800, m_dwData0A0), DWORD)
        Assert::IsTrue(sizeof(CStatusTip800) == RoundUp(o, 8));
    }

    TEST_METHOD(TheRecordKeepsGameDataOrder)
    {
        Assert::IsTrue(offsetof(StatusTipsInfo, strTitle) < offsetof(StatusTipsInfo, nType));
        Assert::IsTrue(offsetof(StatusTipsInfo, nType) < offsetof(StatusTipsInfo, strName));
        Assert::IsTrue(offsetof(StatusTipsInfo, strName) < offsetof(StatusTipsInfo, strNum));
        Assert::IsTrue(offsetof(StatusTipsInfo, strNum) < offsetof(StatusTipsInfo, nPriorityLevel));
        Assert::IsTrue(offsetof(StatusTipsInfo, nPriorityLevel) < offsetof(StatusTipsInfo, i64Flag));
        Assert::IsTrue(offsetof(StatusTipsInfo, i64Flag) < offsetof(StatusTipsInfo, setNote));
        Assert::IsTrue(offsetof(StatusTipsInfo, i64Flag) % 8 == 0);
    }

    TEST_METHOD(TheOwnerAndTypesOfPartOne)
    {
        static_assert(std::is_base_of<CStatusTips, CHeroStatusTips>::value && std::is_polymorphic<CStatusTips>::value, "");
        static_assert(std::has_virtual_destructor<CStatusTips>::value, "");
        Assert::IsTrue(sizeof(CHeroStatusTips) == sizeof(CStatusTips));
        Assert::IsTrue(sizeof(CStatusTip10000) == sizeof(CStatusTip) && sizeof(CStatusTip20000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip80000) == sizeof(CStatusTip) && sizeof(CStatusTip400000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip800000) == sizeof(CStatusTip) && sizeof(CStatusTip2000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip4000000) == sizeof(CStatusTip) && sizeof(CStatusTip8000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip10000000) == sizeof(CStatusTip) && sizeof(CStatusTip400000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip800000000) == sizeof(CStatusTip) && sizeof(CStatusTip1000000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip2000000000) == sizeof(CStatusTip) && sizeof(CStatusTip4000000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip8000000000) == sizeof(CStatusTip) && sizeof(CStatusTip10000000000) == sizeof(CStatusTip) &&
                       sizeof(CStatusTip20000000000) == sizeof(CStatusTip));
        size_t o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip1000, m_strData098), std::string)
        o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip1000000, m_ucData098), BYTE)
        MK_NEXT(offsetof(CStatusTip1000000, m_dwData09C), DWORD)
        MK_NEXT(offsetof(CStatusTip1000000, m_usData0A0), WORD)
        o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip20000000, m_ucData098), BYTE)
        MK_NEXT(offsetof(CStatusTip20000000, m_ucData099), BYTE)
        MK_NEXT(offsetof(CStatusTip20000000, m_dwData09C), DWORD)
        MK_NEXT(offsetof(CStatusTip20000000, m_dwData0A0), DWORD)
        o = sizeof(CStatusTip);
        MK_NEXT(offsetof(CStatusTip80000000, m_dwData098), DWORD)
        MK_NEXT(offsetof(CStatusTip80000000, m_dwData09C), DWORD)
        Assert::IsTrue(sizeof(CStatusTip80000000) == RoundUp(o, 8));
    }
};
