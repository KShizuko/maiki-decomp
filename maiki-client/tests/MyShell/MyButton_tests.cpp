#include "stdafx.h"
#include "MyShell.h"
#include "MyButton.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMyButton) == (sizeof(CButton) + 0x264 + (sizeof(std::string) - 0x10) + __alignof(CButton) - 1) / __alignof(CButton) * __alignof(CButton), "");
static_assert(std::is_base_of<CButton, CMyButton>::value, "");
static_assert(std::is_polymorphic<CMyButton>::value, "");
static_assert(sizeof(CRoleEffect) == 0x14, "");

struct MyButtonProbe
{
    static size_t Tip() { return offsetof(CMyButton, m_strTip); }
    static size_t TipColor() { return offsetof(CMyButton, m_dwTipColor); }
    static size_t InJustNow() { return offsetof(CMyButton, m_bInJustNow); }
    static size_t InTime() { return offsetof(CMyButton, m_dwInTime); }
};

TEST_CLASS(ClientMyButtonHeader)
{
public:
    TEST_METHOD(ThePictureNeedsAFourthFrameToLookDisabled)
    {
        Assert::AreEqual(0u, CMyButton::GetDisabledFrame(0));
        Assert::AreEqual(0u, CMyButton::GetDisabledFrame(3));
        Assert::AreEqual(3u, CMyButton::GetDisabledFrame(4));
    }

    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(offsetof(CMyButton, m_objEffect) == b + 0x00);
        Assert::IsTrue(offsetof(CMyButton, m_BtnPnt) == b + 0x14);
        Assert::IsTrue(offsetof(CMyButton, m_IntPnt) == b + 0x1C);
        Assert::IsTrue(offsetof(CMyButton, m_nTipPosX) == b + 0x24);
        Assert::IsTrue(offsetof(CMyButton, m_nTipPosY) == b + 0x28);
        Assert::IsTrue(offsetof(CMyButton, m_bStaticMode) == b + 0x2C);
        Assert::IsTrue(offsetof(CMyButton, m_dwStaticColor) == b + 0x30);
        Assert::IsTrue(offsetof(CMyButton, m_nStaticFontSize) == b + 0x34);
        Assert::IsTrue(offsetof(CMyButton, m_ShowRect) == b + 0x38);
        Assert::IsTrue(offsetof(CMyButton, m_nWidth) == b + 0x48);
        Assert::IsTrue(offsetof(CMyButton, m_nHeight) == b + 0x4C);
        Assert::IsTrue(offsetof(CMyButton, m_uFrame) == b + 0x50);
        Assert::IsTrue(offsetof(CMyButton, m_btOwnerID) == b + 0x54);
        Assert::IsTrue(offsetof(CMyButton, m_nButtonID) == b + 0x58);
        Assert::IsTrue(offsetof(CMyButton, m_pszImage) == b + 0x5C);
        Assert::IsTrue(offsetof(CMyButton, m_szImage) == b + 0x60);
        Assert::IsTrue(offsetof(CMyButton, m_szBkImage) == b + 0x1A0);
        Assert::IsTrue(offsetof(CMyButton, m_dwEffectTime) == b + 0x1E0);
        Assert::IsTrue(offsetof(CMyButton, m_btEffectType) == b + 0x1E4);
        Assert::IsTrue(offsetof(CMyButton, m_szCoverImage) == b + 0x1E5);
        Assert::IsTrue(offsetof(CMyButton, m_dwFrameTime) == b + 0x228);
        Assert::IsTrue(offsetof(CMyButton, m_ptImageOffset) == b + 0x22C);
        Assert::IsTrue(offsetof(CMyButton, m_ptBkOffset) == b + 0x234);
        Assert::IsTrue(MyButtonProbe::Tip() == b + 0x23C);
        const size_t s = MyButtonProbe::Tip() + sizeof(std::string);
        Assert::IsTrue(MyButtonProbe::TipColor() == s);
        Assert::IsTrue(MyButtonProbe::InJustNow() == s + 0x04);
        Assert::IsTrue(MyButtonProbe::InTime() == s + 0x08);
        Assert::IsTrue(offsetof(CMyButton, m_bChecked) == s + 0x0C);
        Assert::IsTrue(offsetof(CMyButton, m_bPlaying) == s + 0x0D);
        Assert::IsTrue(offsetof(CMyButton, m_bMouseIn) == s + 0x0E);
        Assert::IsTrue(offsetof(CMyButton, m_bLink) == s + 0x0F);
        Assert::IsTrue(offsetof(CMyButton, m_nShowType) == s + 0x10);
        Assert::IsTrue(offsetof(CMyButton, m_nState) == s + 0x14);
    }
};
