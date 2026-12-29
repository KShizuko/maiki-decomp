#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "NetMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CNetMsg) == 0x404, "");
static_assert(_MAX_MSGSIZE == 1024, "");

static_assert(sizeof(CNetwork) == 0x18, "");
static_assert(offsetof(CNetwork, m_dwMsgCount) == 4 && offsetof(CNetwork, m_dwBytesReceived) == 8 && offsetof(CNetwork, m_dwBytesSend) == 0xC, "");

static_assert(sizeof(CNetMsg) == 0x404 && sizeof(CNetwork) == 0x18, "");

static_assert(_MSG_EFFECT == 0x3FC && _MSG_QUIZGAME == 0x3FD && _MSG_TYPE1028 == 0x404, "");
static_assert(_MSG_TYPE1031 == 0x407 && _MSG_TYPE1032 == 0x408 && _MSG_TYPE1033 == 0x409 && _MSG_TYPE1034 == 0x40A && _MSG_TYPE1035 == 0x40B, "");
static_assert(_MSG_TYPE1036 == 0x40C && _MSG_TYPE1037 == 0x40D && _MSG_TYPE1038 == 0x40E && _MSG_TYPE1039 == 0x40F && _MSG_TYPE1040 == 0x410, "");
static_assert(_MSG_TYPE1041 == 0x411 && _MSG_TYPE1042 == 0x412 && _MSG_TYPE1059 == 0x423 && _MSG_TYPE1091 == 0x443, "");
static_assert(_MSG_TYPE1133 == 0x46D && _MSG_TYPE1134 == 0x46E && _MSG_TYPE1135 == 0x46F && _MSG_TYPE1136 == 0x470, "");
static_assert(_MSG_TYPE1137 == 0x471 && _MSG_TYPE1138 == 0x472 && _MSG_TYPE1139 == 0x473 && _MSG_TYPE1140 == 0x474, "");
static_assert(_MSG_TYPE2051 == 0x803 && _MSG_TYPE2052 == 0x804 && _MSG_TYPE2053 == 0x805 && _MSG_TYPE2054 == 0x806, "");
static_assert(_MSG_TYPE2056 == 0x808 && _MSG_TYPE2057 == 0x809 && _MSG_TYPE2058 == 0x80A && _MSG_TYPE2059 == 0x80B, "");
static_assert(_MSG_TYPE2060 == 0x80C && _MSG_TYPE2061 == 0x80D && _MSG_TYPE2062 == 0x80E && _MSG_TYPE2063 == 0x80F, "");

static_assert(_STATUS_EXIT == 0x44C && _STATUS_WAITING == 0x3F0 && 100116 == 0x18714, "");

namespace
{
    struct SocketProbe : CLoginSocket
    {
        static size_t Sock() { return offsetof(SocketProbe, m_sockClient); }
        static size_t State() { return offsetof(SocketProbe, m_bState); }
        static size_t InBuf() { return offsetof(SocketProbe, m_bufInput); }
        static size_t InLen() { return offsetof(SocketProbe, m_nInbufLen); }
        static size_t InStart() { return offsetof(SocketProbe, m_nInbufStart); }
        static size_t OutBuf() { return offsetof(SocketProbe, m_bufOutput); }
        static size_t OutLen() { return offsetof(SocketProbe, m_nOutbufLen); }
        static size_t Check1() { return offsetof(SocketProbe, m_nSendCheck1); }
        static size_t Check3() { return offsetof(SocketProbe, m_nSendCheck3); }
        static size_t SendEnc() { return offsetof(SocketProbe, m_pSendEncrypt); }
        static size_t RecvEnc() { return offsetof(SocketProbe, m_pRecvEncrypt); }
    };
}

static_assert(sizeof(CLoginSocket) == 0x1202C, "");
static_assert(std::is_polymorphic<CLoginSocket>::value, "");
static_assert(std::is_same<CLoginSocket, CGameSocket<0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E> >::value, "");

TEST_CLASS(ClientNetworkHeaders)
{
public:
    TEST_METHOD(SocketMembersLieInPlace)
    {
        Assert::AreEqual<size_t>(0x4, SocketProbe::Sock());
        Assert::AreEqual<size_t>(0x8, SocketProbe::State());
        Assert::AreEqual<size_t>(0xC, SocketProbe::InBuf());
        Assert::AreEqual<size_t>(0x1000C, SocketProbe::InLen());
        Assert::AreEqual<size_t>(0x10010, SocketProbe::InStart());
        Assert::AreEqual<size_t>(0x10014, SocketProbe::OutBuf());
        Assert::AreEqual<size_t>(0x12014, SocketProbe::OutLen());
        Assert::AreEqual<size_t>(0x12018, SocketProbe::Check1());
        Assert::AreEqual<size_t>(0x12020, SocketProbe::Check3());
        Assert::AreEqual<size_t>(0x12024, SocketProbe::SendEnc());
        Assert::AreEqual<size_t>(0x12028, SocketProbe::RecvEnc());
    }
};

static_assert(sizeof(CEncryptClientEx) == 0x41C, "");
static_assert(offsetof(CEncryptClientEx, m_bufEncrypt1) == 0x004, "");
static_assert(offsetof(CEncryptClientEx, m_bufAnd) == 0x304, "");
static_assert(offsetof(CEncryptClientEx, m_usPosEncrypt) == 0x404, "");
static_assert(offsetof(CEncryptClientEx, m_usPosDecrypt) == 0x406, "");
static_assert(offsetof(CEncryptClientEx, m_ucKey) == 0x408, "");
static_assert(offsetof(CEncryptClientEx, m_dwData418) == 0x418, "");

TEST_CLASS(ClientEncryptClientEx)
{
public:
    TEST_METHOD(TablesFollowTheKeysRecurrence)
    {
        CEncryptClientEx* p = EncryptClientExCreate(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E);
        Assert::IsNotNull(p);
        const unsigned char key[8] = { 0x2A, 0x9A, 0xCD, 0x37, 0x63, 0x7E, 0x2F, 0x30 };
        Assert::AreEqual(0, memcmp(key, p->m_ucKey, 8));
        Assert::AreEqual<DWORD>(0x37CD9A2A, p->m_dwKey410);
        Assert::AreEqual<DWORD>(0x37CD9A2A, p->m_dwKey414);
        Assert::AreEqual<DWORD>(1, p->m_dwData418);
        Assert::AreEqual<int>(0x9A, p->m_bufEncrypt1[0]);
        Assert::AreEqual<int>(0x71, p->m_bufEncrypt1[1]);
        Assert::AreEqual<int>(0x7E, p->m_bufEncrypt2[0]);
        Assert::AreEqual<int>(0xDE, p->m_bufEncrypt2[1]);
        for (int i = 0; i < 256; i++)
        {
            Assert::AreEqual<int>(p->m_bufEncrypt1[i] ^ p->m_bufEncrypt2[i], p->m_bufXor[i]);
            Assert::AreEqual<int>(p->m_bufEncrypt1[i] & p->m_bufEncrypt2[i], p->m_bufAnd[i]);
        }
        Assert::AreEqual<int>(0, p->m_usPosEncrypt); Assert::AreEqual<int>(0, p->m_usPosDecrypt);
        Assert::AreEqual<BOOL>(1, p->Release());
    }
    TEST_METHOD(EncryptAndDecryptAreInverse)
    {
        CEncryptClientEx a(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E), b(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E);
        unsigned char one[1] = { 0x00 };
        a.Encrypt(one, 1);
        Assert::AreEqual<int>(0xA1, one[0]);
        Assert::AreEqual<int>(1, a.m_usPosEncrypt); Assert::AreEqual<int>(0, a.m_usPosDecrypt);
        unsigned char buf[600], ref[600];
        for (int i = 0; i < 600; i++) ref[i] = buf[i] = (unsigned char) (i * 7 + 3);
        a.Encrypt(buf, 600);
        b.Decrypt(one, 1);
        Assert::AreEqual<int>(0x00, one[0]);
        b.Decrypt(buf, 600);
        Assert::AreEqual(0, memcmp(ref, buf, 600));
        Assert::AreEqual<int>(601, b.m_usPosDecrypt);
        a.Reset();
        Assert::AreEqual<int>(0, a.m_usPosEncrypt);
    }
    TEST_METHOD(ChangeKeyAndClone)
    {
        CEncryptClientEx a(0x2A, 0xCD, 0x37, 0x9A, 0x63, 0x2F, 0x30, 0x7E);
        unsigned char t1[256], t2[256];
        memcpy(t1, a.m_bufEncrypt1, 256); memcpy(t2, a.m_bufEncrypt2, 256);
        a.ChangeKey(0x00030002);
        for (int i = 0; i < 256; i += 4)
        {
            Assert::AreEqual<DWORD>(*(const DWORD*) &t1[i] ^ 4, *(const DWORD*) &a.m_bufEncrypt1[i]);
            Assert::AreEqual<DWORD>(*(const DWORD*) &t2[i] ^ 9, *(const DWORD*) &a.m_bufEncrypt2[i]);
            Assert::AreEqual<DWORD>(*(const DWORD*) &a.m_bufEncrypt1[i] ^ *(const DWORD*) &a.m_bufEncrypt2[i], *(const DWORD*) &a.m_bufXor[i]);
        }
        unsigned char x[3] = { 1, 2, 3 };
        a.Encrypt(x, 3);
        CEncryptClientEx* c = a.Clone();
        Assert::IsNotNull(c);
        Assert::AreEqual(0, memcmp(a.m_bufEncrypt1, c->m_bufEncrypt1, 0x418));
        Assert::AreEqual<int>(3, c->m_usPosEncrypt);
        c->Release();
    }
};
