#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include "MD5.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MD5Probe : CMD5
{
    static size_t Buffer() { return offsetof(MD5Probe, m_buffer); }
    static size_t Count() { return offsetof(MD5Probe, m_count); }
    static size_t State() { return offsetof(MD5Probe, m_state); }
};

static_assert(sizeof(CMD5) == 0x5C, "");

static const char* Digest(const char* text, char* out)
{
    CMD5 md5;
    md5.Update((const unsigned char*) text, (unsigned int) strlen(text));
    strcpy(out, md5.Final().c_str());
    return out;
}

TEST_CLASS(ClientMD5)
{
public:
    TEST_METHOD(MembersFollowTheVtableInTheCtorOrder)
    {
        Assert::IsTrue(MD5Probe::Buffer() == 0x4);
        Assert::IsTrue(MD5Probe::Count() == 0x44);
        Assert::IsTrue(MD5Probe::State() == 0x4C);
    }

    TEST_METHOD(DigestsTheRfc1321Vectors)
    {
        char out[64];
        Assert::AreEqual("d41d8cd98f00b204e9800998ecf8427e", Digest("", out));
        Assert::AreEqual("900150983cd24fb0d6963f7d28e17f72", Digest("abc", out));
        Assert::AreEqual("f96b697d7cb7938d525a2f31aaf161d0", Digest("message digest", out));
    }

    TEST_METHOD(UpdateInPiecesEqualsOneUpdate)
    {
        char text[200];
        for (int i = 0; i < 199; i++) text[i] = (char) ('a' + i % 26);
        text[199] = 0;
        char whole[64], pieces[64];
        Digest(text, whole);
        CMD5 md5;
        md5.Update((const unsigned char*) text, 10);
        md5.Update((const unsigned char*) text + 10, 70);
        md5.Update((const unsigned char*) text + 80, 119);
        strcpy(pieces, md5.Final().c_str());
        Assert::AreEqual(whole, pieces);
    }

    TEST_METHOD(DigestOfABlockIsTheTextOfItsMd5)
    {
        Assert::AreEqual("900150983cd24fb0d6963f7d28e17f72", MD5Digest("abc", 3).c_str());
        Assert::AreEqual("d41d8cd98f00b204e9800998ecf8427e", MD5Digest("", 0).c_str());
    }
};
