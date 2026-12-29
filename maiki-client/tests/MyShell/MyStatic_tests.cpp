#include "stdafx.h"
#include "MyShell.h"
#include "MyStatic.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMyStatic) - sizeof(CStatic) == 0x110, "");
static_assert(std::is_base_of<CStatic, CMyStatic>::value, "");
static_assert(std::is_polymorphic<CMyStatic>::value, "");
static_assert(sizeof(SECRET_TEXT) == 0x330, "");
static_assert(offsetof(SECRET_TEXT, nKind) == 0x4, "");
static_assert(offsetof(SECRET_TEXT, bufFirst) == 0x8, "");
static_assert(offsetof(SECRET_TEXT, nNumber) == 0x210, "");
static_assert(offsetof(SECRET_TEXT, nFieldLen) == 0x214, "");
static_assert(offsetof(SECRET_TEXT, bufSecond) == 0x228, "");
static_assert(offsetof(SECRET_TEXT, uFirstLen) == 0x328, "");
static_assert(offsetof(SECRET_TEXT, uSecondLen) == 0x32C, "");

struct MyStaticProbe
{
    static size_t IntPoint() { return offsetof(CMyStatic, m_IntPoint); }
    static size_t FontType() { return offsetof(CMyStatic, m_nFontType); }
    static size_t PosType() { return offsetof(CMyStatic, m_nStaticPosType); }
    static size_t Color() { return offsetof(CMyStatic, m_dwFontColor); }
    static size_t Type() { return offsetof(CMyStatic, m_btType); }
    static size_t Load() { return offsetof(CMyStatic, m_bImageLoad); }
    static size_t Id() { return offsetof(CMyStatic, m_strPictureID); }
    static size_t BkAni() { return offsetof(CMyStatic, m_szBkAni); }
    static size_t Num() { return offsetof(CMyStatic, m_nNum); }
    static size_t Light() { return offsetof(CMyStatic, m_nLightType); }
    static size_t Frame() { return offsetof(CMyStatic, m_uFrame); }
    static size_t BkSrc() { return offsetof(CMyStatic, m_ptBkSrc); }
    static size_t BkWidth() { return offsetof(CMyStatic, m_nBkWidth); }
    static size_t BkHeight() { return offsetof(CMyStatic, m_nBkHeight); }
    static size_t BkStretch() { return offsetof(CMyStatic, m_bBkStretch); }
    static size_t BkOffset() { return offsetof(CMyStatic, m_ptBkOffset); }
    static size_t FontName() { return offsetof(CMyStatic, m_szFontName); }
    static size_t LineHeight() { return offsetof(CMyStatic, m_nLineHeight); }
    static size_t BlinkColor() { return offsetof(CMyStatic, m_dwBlinkColor); }
    static size_t BlinkType() { return offsetof(CMyStatic, m_nBlinkType); }
    static size_t WindowText() { return offsetof(CMyStatic, m_bWindowText); }
    static size_t Secret() { return offsetof(CMyStatic, m_pSecret); }
    static size_t SecretField() { return offsetof(CMyStatic, m_nSecretField); }
    static size_t IconWidth() { return offsetof(CMyStatic, m_wIconWidth); }
    static size_t IconHeight() { return offsetof(CMyStatic, m_wIconHeight); }
    static size_t Emotion() { return offsetof(CMyStatic, m_bEmotion); }
    static size_t FontCell() { return offsetof(CMyStatic, m_sizeFont); }
    static size_t StaticWidth() { return offsetof(CMyStatic, m_nStaticWidth); }
};

namespace
{
    BYTE RotL(BYTE b, int n) { n &= 7; return n ? (BYTE)((b << n) | (b >> (8 - n))) : b; }
    BYTE RotR(BYTE b, int n) { n &= 7; return n ? (BYTE)((b >> n) | (b << (8 - n))) : b; }

    void EncodeFirst(SECRET_TEXT& t, const char* psz)
    {
        UINT n = (UINT)strlen(psz);
        for (UINT i = 0; i < n; i++)
            t.bufFirst[i] = RotR((BYTE)(psz[i] ^ SecretKeyFirst()[i % 256]), i % 8);
        t.uFirstLen = n;
    }
    void EncodeSecond(SECRET_TEXT& t, const char* psz)
    {
        UINT n = (UINT)strlen(psz);
        for (UINT i = 0; i < n; i++)
            t.bufSecond[i] = RotL((BYTE)(psz[i] ^ SecretKeySecond()[i % 256]), 3);
        t.uSecondLen = n;
    }
}

TEST_CLASS(ClientMyStaticHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereShowReadsThem)
    {
        const size_t b = sizeof(CStatic);
        Assert::IsTrue(MyStaticProbe::IntPoint() == b + 0x00);
        Assert::IsTrue(MyStaticProbe::FontType() == b + 0x08);
        Assert::IsTrue(MyStaticProbe::PosType() == b + 0x0C);
        Assert::IsTrue(MyStaticProbe::Color() == b + 0x10);
        Assert::IsTrue(MyStaticProbe::Type() == b + 0x14);
        Assert::IsTrue(MyStaticProbe::Load() == b + 0x18);
        Assert::IsTrue(MyStaticProbe::Id() == b + 0x1C);
        Assert::IsTrue(MyStaticProbe::BkAni() == b + 0x5C);
        Assert::IsTrue(MyStaticProbe::Num() == b + 0x9C);
        Assert::IsTrue(MyStaticProbe::Light() == b + 0xA0);
        Assert::IsTrue(MyStaticProbe::Frame() == b + 0xA4);
        Assert::IsTrue(MyStaticProbe::BkSrc() == b + 0xA8);
        Assert::IsTrue(MyStaticProbe::BkWidth() == b + 0xB0);
        Assert::IsTrue(MyStaticProbe::BkHeight() == b + 0xB4);
        Assert::IsTrue(MyStaticProbe::BkStretch() == b + 0xB8);
        Assert::IsTrue(MyStaticProbe::BkOffset() == b + 0xBC);
        Assert::IsTrue(MyStaticProbe::FontName() == b + 0xC4);
        Assert::IsTrue(MyStaticProbe::LineHeight() == b + 0xE4);
        Assert::IsTrue(MyStaticProbe::BlinkColor() == b + 0xE8);
        Assert::IsTrue(MyStaticProbe::BlinkType() == b + 0xEC);
        Assert::IsTrue(MyStaticProbe::WindowText() == b + 0xF0);
        Assert::IsTrue(MyStaticProbe::Secret() == b + 0xF4);
        Assert::IsTrue(MyStaticProbe::SecretField() == b + 0xF8);
        Assert::IsTrue(MyStaticProbe::IconWidth() == b + 0xFC);
        Assert::IsTrue(MyStaticProbe::IconHeight() == b + 0xFE);
        Assert::IsTrue(MyStaticProbe::Emotion() == b + 0x100);
        Assert::IsTrue(MyStaticProbe::FontCell() == b + 0x104);
        Assert::IsTrue(MyStaticProbe::StaticWidth() == b + 0x10C);
    }

    TEST_METHOD(TheKeysAndMasksAreRight)
    {
        Assert::AreEqual(0x44, (int)SecretKeyFirst()[0]);
        Assert::AreEqual(0x84, (int)SecretKeyFirst()[15]);
        Assert::AreEqual(0x21, (int)SecretKeySecond()[0]);
        Assert::AreEqual(0x4D, (int)SecretKeySecond()[3]);
        Assert::AreEqual(0x07, (int)SECRET_MASK[3]);
    }

    TEST_METHOD(RotateRightTurnsTheLowBitsToTheTop)
    {
        Assert::AreEqual(0x30, (int)SECRET_TEXT::RotateRight(0x81, 3));
        Assert::AreEqual(0xC0, (int)SECRET_TEXT::RotateRight(0x81, 1));
        Assert::AreEqual(0x81, (int)SECRET_TEXT::RotateRight(0x81, 0));
        Assert::AreEqual(0x81, (int)SECRET_TEXT::RotateRight(0x81, 8));
    }

    TEST_METHOD(TheFirstTextsFieldThreeIsCountedAndRead)
    {
        SECRET_TEXT t;
        EncodeFirst(t, "aa bb cc dddd ee");
        for (int i = 0; i < 16; i++)
            Assert::AreEqual((int)"aa bb cc dddd ee"[i], (int)SECRET_TEXT::DecodeFirst(t.bufFirst, i));
        Assert::AreEqual(4, t.GetLength(0));
        Assert::AreEqual(4, t.nFieldLen[0]);
        Assert::AreEqual((int)'d', (int)t.GetChar(0, 0));
        Assert::AreEqual((int)'d', (int)t.GetChar(0, 3));
        Assert::AreEqual(0, (int)t.GetChar(0, 4));
        Assert::AreEqual(0, (int)t.GetChar(0, 9));
        t.nKind = 1;
        Assert::AreEqual((int)'a', (int)t.GetChar(0, 1));
    }

    TEST_METHOD(TheFirstTextsFieldsAreReadAsNumbers)
    {
        SECRET_TEXT t;
        EncodeFirst(t, "12 345 6789 x");
        Assert::AreEqual(12, t.GetFirstFieldInt(0));
        Assert::AreEqual(345, t.GetFirstFieldInt(1));
        Assert::AreEqual(6789, t.GetFirstFieldInt(2));
        Assert::AreEqual(0, t.GetFirstFieldInt(3));
        SECRET_TEXT u;
        EncodeFirst(u, "12 34");
        Assert::AreEqual(0, u.GetFirstFieldInt(1));
        t.nKind = 1;
        Assert::AreEqual(0, t.GetFirstFieldInt(0));
    }

    TEST_METHOD(TheSecondTextsFieldIsTheModeLessOne)
    {
        SECRET_TEXT t;
        t.nKind = 2;
        EncodeSecond(t, "x yy zzz");
        for (int i = 0; i < 8; i++)
            Assert::AreEqual((int)"x yy zzz"[i], (int)SECRET_TEXT::DecodeSecond(t.bufSecond, i));
        Assert::AreEqual(2, t.GetLength(2));
        Assert::AreEqual(2, t.nFieldLen[2]);
        Assert::AreEqual((int)'z', (int)t.GetChar(3, 2));
        Assert::AreEqual(0, (int)t.GetChar(-1, 0));
    }
};
