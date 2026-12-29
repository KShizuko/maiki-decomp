#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "EncryptData.h"
#include "RC5_321216.h"
#include "ImageString.h"
#include "FDword.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CEncryptData) == 0xC4 && std::has_virtual_destructor<CEncryptData>::value, "");
static_assert(std::is_same<decltype(((CEncryptData*) 0)->set_key((const DWORD*) 0, 0)), DWORD*>::value, "");

struct EncryptDataProbe
{
    static DWORD* Key(CEncryptData& d) { return d.l_key; }
    static const DWORD* Data(const CEncryptData& d) { return d.m_dwValue; }
    static DWORD* SetKey(CEncryptData& d, const DWORD* key, DWORD bits) { return d.set_key(key, bits); }
    static void Encrypt(CEncryptData& d, const DWORD* in, DWORD* out) { d.encrypt(in, out); }
    static void Decrypt(CEncryptData& d, const DWORD* in, DWORD* out) { d.decrypt(in, out); }
    static size_t KeyOffset() { return offsetof(CEncryptData, l_key); }
    static size_t DataOffset() { return offsetof(CEncryptData, m_dwValue); }
};

struct ImageStringProbe : CImageString
{
    static size_t Duration() { return offsetof(ImageStringProbe, m_dwDuration); }
    static size_t Digits() { return offsetof(ImageStringProbe, m_setDigit); }
    static size_t Pos() { return offsetof(ImageStringProbe, m_posShow); }
    static size_t Style() { return offsetof(ImageStringProbe, m_ucStyle); }
    static const char* Text(const CImageString& o) { return ((const ImageStringProbe&) o).m_szString; }
};
static_assert(sizeof(ImageDigitInfo) == 0x18, "");
static_assert(sizeof(CImageString) - sizeof(std::vector<ImageDigitInfo>) + 0x10 == 0x44 && std::has_virtual_destructor<CImageString>::value, "");
static_assert(sizeof(CFDword) == 0x10 && std::has_virtual_destructor<CFDword>::value, "");
static_assert(std::is_same<decltype(CFDword::CreateNew(0, 0)), CFDword*>::value, "");

TEST_CLASS(ClientPlayerHelperHeaders)
{
public:
    TEST_METHOD(ImageStringLayoutMatchesTheConstructor)
    {
        Assert::IsTrue(ImageStringProbe::Duration() == 0x4);
        Assert::IsTrue(ImageStringProbe::Digits() == 0xC);
        Assert::IsTrue(ImageStringProbe::Pos() - ImageStringProbe::Digits() - sizeof(std::vector<ImageDigitInfo>) == 0x10);
        Assert::IsTrue(ImageStringProbe::Style() - ImageStringProbe::Pos() == 0x15);
    }

    TEST_METHOD(ImageStringStylesMakeTheirDigits)
    {
        CImageString obj;
        obj.SetStyle(5, 0);
        obj.SetString("12");
        Assert::AreEqual(0, strcmp(ImageStringProbe::Text(obj), "12"));
        Assert::AreEqual(1.0, obj.GetDigit(0)->dPos);
        Assert::AreEqual(0.0, obj.GetDigit(0)->dStep);
        Assert::AreEqual(2.0, obj.GetDigit(1)->dPos);
        Assert::AreEqual(-1.0, obj.GetDigit(1)->dStep);
        Assert::IsTrue(obj.GetDigit(2) == NULL);
        Assert::IsTrue(obj.GetDigit(0)->ucDigit == 0x80);
        obj.SetStyle(4, 0);
        obj.SetString("345");
        Assert::IsTrue(obj.GetDigit(2) != NULL && obj.GetDigit(3) == NULL);
        Assert::AreEqual(2.0, obj.GetDigit(2)->dStep);
        obj.SetString(NULL);
        obj.SetString("0123456789012345");
        Assert::AreEqual(0, strcmp(ImageStringProbe::Text(obj), "345"));
    }

    TEST_METHOD(ImageStringStyleTwoRestartsWhatChanged)
    {
        CImageString obj;
        obj.SetStyle(2, 0);
        obj.SetString("12");
        Assert::IsTrue(obj.GetDigit(1) != NULL && obj.GetDigit(2) == NULL);
        obj.GetDigit(0)->dPos = 50.0;
        obj.GetDigit(1)->dPos = 50.0;
        obj.SetString("13");
        Assert::AreEqual(50.0, obj.GetDigit(0)->dPos);
        Assert::AreEqual(0.0, obj.GetDigit(1)->dPos);
    }
};

TEST_CLASS(ClientEncryptDataBodies)
{
public:
    TEST_METHOD(SetValueGetValueRoundTrips)
    {
        CEncryptData data;
        Assert::AreEqual(0, data.GetValue());
        data.SetValue(12345);
        Assert::AreEqual(12345, data.GetValue());
        data.SetValue(-1);
        Assert::AreEqual(-1, data.GetValue());
        data.SetValue(0x7FFFFFFF);
        Assert::AreEqual(0x7FFFFFFF, data.GetValue());
        data.SetValue(0x01020304);
        Assert::AreEqual(0x01020304, data.GetValue());
    }

    TEST_METHOD(TwoInstancesKeepTheirOwnValues)
    {
        CEncryptData a1;
        CEncryptData a2;
        a1.SetValue(100);
        a2.SetValue(200);
        Assert::AreEqual(100, a1.GetValue());
        Assert::AreEqual(200, a2.GetValue());
    }

    TEST_METHOD(TheCipherIsRC6)
    {
        Assert::IsTrue(EncryptDataProbe::KeyOffset() == 0x4);
        Assert::IsTrue(EncryptDataProbe::DataOffset() == 0xB4);
        CEncryptData data;
        const DWORD key[4] = { 0, 0, 0, 0 };
        DWORD* s = EncryptDataProbe::SetKey(data, key, 128);
        Assert::IsTrue(s == EncryptDataProbe::Key(data));
        const DWORD plain[4] = { 0, 0, 0, 0 };
        DWORD cipher[4] = { 0, 0, 0, 0 };
        EncryptDataProbe::Encrypt(data, plain, cipher);
        Assert::IsTrue(cipher[0] == 0x36A5C38F);
        Assert::IsTrue(cipher[1] == 0x78F7B156);
        Assert::IsTrue(cipher[2] == 0x4EDF29C1);
        Assert::IsTrue(cipher[3] == 0x1EA44898);
        DWORD back[4] = { 1, 1, 1, 1 };
        EncryptDataProbe::Decrypt(data, cipher, back);
        Assert::IsTrue(back[0] == 0 && back[1] == 0 && back[2] == 0 && back[3] == 0);
    }

    TEST_METHOD(AStoredValueIsNotItsPlainBytes)
    {
        CEncryptData data;
        data.SetValue(0x01020304);
        const DWORD* d = EncryptDataProbe::Data(data);
        Assert::IsFalse(d[0] == 4 && d[1] == 3 && d[2] == 2 && d[3] == 1);
    }
};

struct EncryptStringProbe : CEncryptString
{
    const DWORD* Key() const { return (const DWORD*)((const char*)this + 4); }
    const char* Buffer() const { return (const char*)this + 0x104; }
    static void Layout() { static_assert(offsetof(CEncryptString, m_szBuffer) == 0x104 && offsetof(CEncryptString, m_dwLength) == 0x204 && offsetof(CEncryptString, m_dwData208) == 0x208, ""); }
};
static BYTE Mask(const EncryptStringProbe& o, DWORD i) { return (BYTE)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)o.Key())[i & 0xFF] ^ ((i >> 4) * 0x66)); }
static_assert(sizeof(CEncryptString) == 0x20C, "");
TEST_CLASS(ClientEncryptStringBodies)
{
public:
    TEST_METHOD(SetAndGetRoundTrip)
    {
        EncryptStringProbe obj;
        obj.SetString("Dragon Gem");
        Assert::AreEqual("Dragon Gem", obj.GetString());
        Assert::IsTrue(0 != memcmp(obj.Buffer(), "Dragon Gem", 10));
    }
    TEST_METHOD(TheKeyFollowsTheSchedule)
    {
        EncryptStringProbe obj;
        const DWORD dwKey[2] = { 0x11111111, 0x22222222 };
        obj.SetKey(dwKey, 2);
        Assert::IsTrue(obj.Key()[0] == 0x11111111u);
        Assert::IsTrue(obj.Key()[1] == 0x22222222u);
        Assert::IsTrue(obj.Key()[63] == 0x22222222u);
    }
    TEST_METHOD(TheTextIsMaskedByPosition)
    {
        EncryptStringProbe obj;
        obj.SetString("ab");
        for (DWORD i = 0; i < 3; i++)
            Assert::IsTrue((BYTE)obj.Buffer()[i] == (BYTE)("ab"[i] ^ Mask(obj, i)));
        Assert::IsTrue(obj.Buffer()[3] == 0);
    }
    TEST_METHOD(GetStringHandsOutFourBuffersInTurn)
    {
        EncryptStringProbe a;
        a.SetString("first");
        char* p[5];
        for (int i = 0; i < 5; i++)
            p[i] = a.GetString();
        Assert::IsTrue(p[0] != p[1] && p[1] != p[2] && p[2] != p[3] && p[0] != p[3] && p[4] == p[0]);
        Assert::AreEqual("first", p[4]);
    }
    TEST_METHOD(GetStringIntoABufferClearsItsLastByte)
    {
        EncryptStringProbe a;
        a.SetString("abcdef");
        char sz[4] = { 'x', 'x', 'x', 'x' };
        Assert::IsTrue(a.GetString(sz, 4) == sz);
        Assert::AreEqual("abc", sz);
        char szAll[16];
        Assert::AreEqual("abcdef", a.GetString(szAll, 16));
        Assert::IsTrue(a.GetString(NULL, 16) != NULL);
    }
    TEST_METHOD(CopyTakesTheTextAndTheWord)
    {
        EncryptStringProbe a, b;
        a.SetData208(7);
        a.SetString("copied");
        b.Copy(a);
        Assert::AreEqual("copied", b.GetString());
        Assert::IsTrue(*(const DWORD*)((const char*)&b + 0x208) == 7);
        b.SetData208(9);
        Assert::AreEqual("", b.GetString());
    }
    TEST_METHOD(RandomIsTheObjectsOwnGenerator)
    {
        EncryptStringProbe a;
        const DWORD s1 = a.Random(0x7FFFFFFF);
        const DWORD s2 = a.Random(0x7FFFFFFF);
        Assert::IsTrue(s2 == (s1 * 13661u + 0x17061Bu) % 0x6CF39Bu);
        const DWORD r = a.Random(255);
        Assert::IsTrue(r == ((s2 * 13661u + 0x17061Bu) % 0x6CF39Bu) / (0x6CF39B / 255 + 1));
    }
    TEST_METHOD(GetRc5StringIsRc5OfTheUnmaskedBytes)
    {
        EncryptStringProbe a;
        a.SetString("pass");
        const unsigned char key[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
        CRc5_321216 rc5;
        rc5.Rc5InitKey(key);
        unsigned char plain[20];
        for (DWORD i = 0; i < 20; i++)
            plain[i] = (BYTE)(a.Buffer()[i] ^ Mask(a, i));
        rc5.Rc5Encrypt(plain, 16);
        char out[20];
        a.GetRc5String(&rc5, out, 20);
        Assert::IsTrue(0 == memcmp(out, plain, 16));
        Assert::IsTrue(0 == memcmp(out + 16, a.Buffer() + 16, 4));
    }
    TEST_METHOD(ANewStringIsEmptyWithItsNewWordsZero)
    {
        EncryptStringProbe obj;
        Assert::AreEqual("", obj.GetString());
        Assert::IsTrue(*(const DWORD*)((const char*)&obj + 0x204) == 0 && *(const DWORD*)((const char*)&obj + 0x208) == 0);
    }
};