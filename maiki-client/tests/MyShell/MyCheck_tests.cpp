#include "stdafx.h"
#include "MyShell.h"
#include "MyCheck.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMyCheck) == (sizeof(CButton) + 0xDD + __alignof(CButton) - 1) / __alignof(CButton) * __alignof(CButton), "");
static_assert(std::is_base_of<CButton, CMyCheck>::value, "");
static_assert(std::is_polymorphic<CMyCheck>::value, "");

struct MyCheckProbe
{
    static size_t InJustNow() { return offsetof(CMyCheck, m_bInJustNow); }
    static size_t InTime() { return offsetof(CMyCheck, m_dwInTime); }
    static size_t Tip() { return offsetof(CMyCheck, m_pszTip); }
    static size_t TipColor() { return offsetof(CMyCheck, m_dwTipColor); }
    static size_t Effect() { return offsetof(CMyCheck, m_objEffect); }
    static size_t EffectTime() { return offsetof(CMyCheck, m_dwEffectTime); }
    static size_t EffectType() { return offsetof(CMyCheck, m_btEffectType); }
    static size_t Par() { return offsetof(CMyCheck, m_ChkPar); }
    static size_t Frame() { return offsetof(CMyCheck, m_ChkPar.m_uFrame); }
    static size_t Id() { return offsetof(CMyCheck, m_ChkPar.m_strCheckID); }
    static size_t BkImage() { return offsetof(CMyCheck, m_ChkPar.m_szBkImage); }
    static size_t Point() { return offsetof(CMyCheck, m_ChkPar.m_IntPoint); }
    static size_t Type() { return offsetof(CMyCheck, m_ChkPar.m_btType); }
    static size_t Current() { return offsetof(CMyCheck, m_ChkPar.m_btCurrent); }
    static size_t Rect() { return offsetof(CMyCheck, m_ChkPar.m_ShowRect); }
    static size_t Width() { return offsetof(CMyCheck, m_ChkPar.m_nWidth); }
    static size_t Height() { return offsetof(CMyCheck, m_ChkPar.m_nHeight); }
    static size_t StaticMode() { return offsetof(CMyCheck, m_ChkPar.m_bStaticMode); }
    static size_t StaticColor() { return offsetof(CMyCheck, m_ChkPar.m_dwStaticColor); }
    static size_t Enable() { return offsetof(CMyCheck, m_bEnable); }
};

TEST_CLASS(ClientMyCheckHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(MyCheckProbe::InJustNow() == b + 0x00);
        Assert::IsTrue(MyCheckProbe::InTime() == b + 0x04);
        Assert::IsTrue(MyCheckProbe::Tip() == b + 0x08);
        Assert::IsTrue(MyCheckProbe::TipColor() == b + 0x0C);
        Assert::IsTrue(MyCheckProbe::Effect() == b + 0x10);
        Assert::IsTrue(MyCheckProbe::EffectTime() == b + 0x24);
        Assert::IsTrue(MyCheckProbe::EffectType() == b + 0x28);
        Assert::IsTrue(MyCheckProbe::Par() == b + 0x2C);
        Assert::IsTrue(MyCheckProbe::Frame() == b + 0x2C);
        Assert::IsTrue(MyCheckProbe::Id() == b + 0x30);
        Assert::IsTrue(MyCheckProbe::BkImage() == b + 0x70);
        Assert::IsTrue(MyCheckProbe::Point() == b + 0xB0);
        Assert::IsTrue(MyCheckProbe::Type() == b + 0xB8);
        Assert::IsTrue(MyCheckProbe::Current() == b + 0xB9);
        Assert::IsTrue(MyCheckProbe::Rect() == b + 0xBC);
        Assert::IsTrue(MyCheckProbe::Width() == b + 0xCC);
        Assert::IsTrue(MyCheckProbe::Height() == b + 0xD0);
        Assert::IsTrue(MyCheckProbe::StaticMode() == b + 0xD4);
        Assert::IsTrue(MyCheckProbe::StaticColor() == b + 0xD8);
        Assert::IsTrue(MyCheckProbe::Enable() == b + 0xDC);
    }
};
