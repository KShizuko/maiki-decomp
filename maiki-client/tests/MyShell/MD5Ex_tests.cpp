#include "CppUnitTest.h"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include "MD5Ex.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MD5ExProbe : CMD5Ex
{
    static size_t State() { return offsetof(MD5ExProbe, m_state); }
    static size_t Count() { return offsetof(MD5ExProbe, m_count); }
    static size_t Buffer() { return offsetof(MD5ExProbe, m_buffer); }
    static size_t Digest() { return offsetof(MD5ExProbe, m_digest); }
};

static_assert(sizeof(CMD5Ex) == 0x6C, "");

static bool HexIs(const char* text, const char* expected)
{
    char* p = MD5StringHex(text);
    bool same = p != NULL && strcmp(p, expected) == 0;
    free(p);
    return same;
}

TEST_CLASS(ClientMD5Ex)
{
public:
    TEST_METHOD(MembersInTheInstructionsOrder)
    {
        Assert::IsTrue(MD5ExProbe::State() == 0x0);
        Assert::IsTrue(MD5ExProbe::Count() == 0x10);
        Assert::IsTrue(MD5ExProbe::Buffer() == 0x18);
        Assert::IsTrue(MD5ExProbe::Digest() == 0x58);
    }

    TEST_METHOD(DigestsTheRfc1321Suite)
    {
        Assert::IsTrue(HexIs("", "d41d8cd98f00b204e9800998ecf8427e"));
        Assert::IsTrue(HexIs("a", "0cc175b9c0f1b6a831c399e269772661"));
        Assert::IsTrue(HexIs("abc", "900150983cd24fb0d6963f7d28e17f72"));
        Assert::IsTrue(HexIs("message digest", "f96b697d7cb7938d525a2f31aaf161d0"));
        Assert::IsTrue(HexIs("abcdefghijklmnopqrstuvwxyz", "c3fcd3d76192e4007dfb496cca67e13b"));
        Assert::IsTrue(HexIs("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789", "d174ab98d277d9f5a5611c2c9f419d9f"));
        Assert::IsTrue(HexIs("12345678901234567890123456789012345678901234567890123456789012345678901234567890",
            "57edf4a22be3c955ac49da2e2107b67a"));
    }

    TEST_METHOD(HexTextIsLowercaseTwoDigitsPerByte)
    {
        unsigned char digest[16] = { 0x00, 0x01, 0x0F, 0x10, 0xAB, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7E };
        char* p = MD5HexText(digest);
        Assert::IsTrue(p != NULL);
        Assert::AreEqual("00010f10abff0000000000000000007e", p);
        free(p);
    }

    TEST_METHOD(UpdateInPiecesEqualsOneUpdateAndFinalClearsTheContext)
    {
        char text[200];
        for (int i = 0; i < 199; i++) text[i] = (char) ('a' + i % 26);
        text[199] = 0;
        CMD5Ex whole, pieces;
        whole.Init();
        whole.Update((const unsigned char*) text, 199);
        whole.Final();
        pieces.Init();
        pieces.Update((const unsigned char*) text, 10);
        pieces.Update((const unsigned char*) text + 10, 70);
        pieces.Update((const unsigned char*) text + 80, 119);
        pieces.Final();
        Assert::IsTrue(memcmp(whole.GetDigest(), pieces.GetDigest(), 16) == 0);
        const unsigned char* raw = (const unsigned char*) &whole;
        for (int i = 0; i < 0x58; i++)
            Assert::IsTrue(raw[i] == 0);
    }
};
