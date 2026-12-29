#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "BaseFunc.h"
#include "NetworkDef.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMouseInfo) == 16 && offsetof(CMouseInfo, dwDownTime) == 12, "");
static_assert(_MOUSE_NONE == 0, "");

static_assert(sizeof(OBJID) == 4, "");
static_assert(sizeof(CMyPos) == 8 && sizeof(CMyRect) == 16 && sizeof(CMy3DDir) == 8 && sizeof(CMy3DPos) == 12 && sizeof(CMy3DPose) == 12 && sizeof(CMySize) == 8, "");
static_assert(_MAX_NAMESIZE == 16 && _MAX_NAMESIZE_CLI == 32 && _MAX_STRING == 256, "");
static_assert(_STATUS_EXIT == 1100, "");
static_assert(_STATUS_NONE == 1000 && _STATUS_NORMAL == 1010 && _STATUS_DESTROY == 1101, "");
static_assert(WM_MY_MESSAGE == WM_USER + 100 && CMD_NORMAL == 1000, "");
static_assert(std::is_same<decltype(&LogMsg), void (*)(const char*, ...)>::value, "");
static_assert(_VERSION == 119, "");

static_assert(_MAX_MSGSIZE == 1024, "");
static_assert(_PORT_ACCOUNTSERVER == 9958 && _PORT_GAMESERVER == 5816, "");
static_assert(_MSG_GENERAL == 1000 && _MSG_LOGIN == 1002 && _MSG_TALK == 1004 && _MSG_ACTION == 1010, "");
static_assert(_MSG_LOGINREPLY == 1055, "");
static_assert(_MSG_MAPITEM == 1101 && _MSG_DICE == 1113 && _MSG_NPCINFO == 2030 && _MSG_DATAARRAY == 2036, "");
static_assert(_TXTATR_NORMAL == 2000 && _TXTATR_SYSTEM == 2005, "");

TEST_CLASS(ClientBaseFunc)
{
public:
    TEST_METHOD(ExchangeShortBitsRotatesTheLowWordRight)
    {
        Assert::AreEqual(0x1234u, ExchangeShortBits(0x1234, 0));
        Assert::AreEqual(0x4123u, ExchangeShortBits(0x1234, 4));
        Assert::AreEqual(0x3412u, ExchangeShortBits(0x1234, 8));
        Assert::AreEqual(0x2341u, ExchangeShortBits(0x1234, 12));
        Assert::AreEqual(0x4123u, ExchangeShortBits(0xABCD1234, 4));
        Assert::AreEqual(0x0002u, ExchangeShortBits(0x0001, 15));
    }

    TEST_METHOD(ExchangeLongBitsRotatesTheDwordRight)
    {
        Assert::AreEqual(0x12345678u, ExchangeLongBits(0x12345678, 0));
        Assert::AreEqual(0x81234567u, ExchangeLongBits(0x12345678, 4));
        Assert::AreEqual(0x56781234u, ExchangeLongBits(0x12345678, 16));
        Assert::AreEqual(0x23456781u, ExchangeLongBits(0x12345678, 28));
        Assert::AreEqual(0x00000002u, ExchangeLongBits(0x00000001, 31));
    }

    TEST_METHOD(GameIsDBCSLeadByteOverloadIsDeclared)
    {
        static_assert(std::is_same<decltype(IsDBCSLeadByte((const char*) 0, 0)), BOOL>::value, "");
        static_assert(std::is_same<decltype(IsDBCSLeadByte((BYTE) 0)), BOOL>::value, "");
        Assert::IsTrue(true);
    }
};

static const char* FixturePath(char* buf, size_t cb, const char* name)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\") + strlen(name) + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\");
    strcat(buf, name);
    return buf;
}

TEST_CLASS(ClientBaseFuncBodies)
{
public:
    TEST_METHOD(Double2IntRoundsHalfUp)
    {
        Assert::AreEqual(1, Double2Int(0.5));
        Assert::AreEqual(1, Double2Int(1.25));
        Assert::AreEqual(2, Double2Int(1.5));
        Assert::AreEqual(0, Double2Int(0.25));
    }

    TEST_METHOD(ReplaceStringSwapsEveryMatchWithinTheLimit)
    {
        char s[] = "a[b]c[d]";
        ReplaceString(s, '[', '?');
        Assert::AreEqual("a?b]c?d]", s);
        ReplaceString(NULL, 'x', 'y');
        char big[1030];
        memset(big, 'x', sizeof(big) - 1); big[sizeof(big) - 1] = 0;
        ReplaceString(big, 'x', 'y');
        Assert::AreEqual('x', big[0]);
    }

    TEST_METHOD(TheBoundedCopiesNeverPassTheBuffer)
    {
        char s[9];
        memset(s, '#', sizeof(s));
        Assert::IsTrue(SafeStrcpy(s, 8, "0123456789"));
        Assert::AreEqual("0123456", s);
        Assert::AreEqual('#', s[8]);
        Assert::IsTrue(SafeStrcat(s, 8, "xyz"));
        Assert::AreEqual("0123456", s);
        Assert::IsTrue(SafeStrcpy(s, 8, "0123"));
        Assert::IsTrue(SafeStrcat(s, 8, "xyzuvw"));
        Assert::AreEqual("0123xyz", s);
        memset(s, 0, 8);
        Assert::IsTrue(SafeStrncpy(s, 8, "abcdef", 2));
        Assert::AreEqual("ab", s);
        memset(s, '#', 8);
        Assert::IsTrue(SafeStrncpy(s, 8, "abcdef", 2));
        Assert::IsTrue(s[1] == 'b' && s[2] == '#' && s[7] == 0);
        Assert::IsTrue(SafeStrncpy(s, 8, "0123456789", 8));
        Assert::AreEqual("0123456", s);
        Assert::AreEqual('#', s[8]);
        Assert::IsFalse(SafeStrncpy(s, 8, "abc", -1));
        Assert::IsFalse(SafeStrcpy(NULL, 8, "abc"));
        Assert::IsFalse(SafeStrcat(s, 8, NULL));
        Assert::AreEqual("0123456", s);
    }

    TEST_METHOD(IniColorGetTellsAMissingKey)
    {
        char szDir[MAX_PATH], szOld[MAX_PATH];
        ::GetCurrentDirectoryA(sizeof(szOld), szOld);
        FixturePath(szDir, sizeof(szDir), "");
        ::SetCurrentDirectoryA(szDir);
        int nFound = 1, nMissing = 2, nNoFile = 3;
        BOOL bFound = IniColorGet("basefunc.ini", "Other", "Number", &nFound);
        BOOL bMissing = IniColorGet("basefunc.ini", "Other", "dawn", &nMissing);
        BOOL bNoFile = IniColorGet("none.ini", "Other", "Number", &nNoFile);
        ::SetCurrentDirectoryA(szOld);
        Assert::IsTrue(bFound && nFound == 7);
        Assert::IsTrue(!bMissing && nMissing == 444444);
        Assert::IsTrue(!bNoFile && nNoFile == 444444);
    }

    TEST_METHOD(RandGetOfZeroIsZero)
    {
        Assert::AreEqual(0, RandGet(0));
        int r = RandGet(5);
        Assert::IsTrue(r >= 0 && r < 5);
    }

    TEST_METHOD(StringCheckWalksTheGbkPairs)
    {
        Assert::IsFalse(!!StringCheck(NULL));
        char szEmpty[] = "", szAscii[] = "abc 1\t", szPair[] = "\xB0\xA1z", szLowTrail[] = "\xB0\x40", szHighTrail[] = "\xB0\xFE", szLead7F[] = "\xB0\x7F", szLowBad[] = "\xB0\x3F";
        char szLeadEnd[] = "ab\xB0", szTrailFF[] = "\xB0\xFF", szLone80[] = "a\x80" "b", szLoneFF[] = "\xFFz";
        Assert::IsTrue(!!StringCheck(szEmpty));
        Assert::IsTrue(!!StringCheck(szAscii));
        Assert::IsTrue(!!StringCheck(szPair));
        Assert::IsTrue(!!StringCheck(szLowTrail));
        Assert::IsTrue(!!StringCheck(szHighTrail));
        Assert::IsFalse(!!StringCheck(szLead7F));
        Assert::IsFalse(!!StringCheck(szLowBad));
        Assert::IsFalse(!!StringCheck(szLeadEnd));
        Assert::IsFalse(!!StringCheck(szTrailFF));
        Assert::IsFalse(!!StringCheck(szLone80));
        Assert::IsTrue(!!StringCheck(szLoneFF));
    }

    TEST_METHOD(IsDBCSLeadByteRefusesANegativeIndex)
    {
        Assert::IsFalse(!!IsDBCSLeadByte("abc", -1));
    }

    TEST_METHOD(TimeGetSecondIsTheClock)
    {
        DWORD dwBefore = (DWORD)time(NULL);
        DWORD dwNow = TimeGetSecond();
        Assert::IsTrue(dwNow >= dwBefore && dwNow <= dwBefore + 2);
    }

    TEST_METHOD(GetDateIsADayOfMonth)
    {
        DWORD d = GetDate();
        Assert::IsTrue(d >= 1 && d <= 31);
    }

    TEST_METHOD(MouseSetCheckProcessRoundTrip)
    {
        int x = 0, y = 0;
        MouseSet(12, 34, 1);
        Assert::AreEqual(1, MouseCheck(x, y));
        Assert::AreEqual(12, x); Assert::AreEqual(34, y);
        MouseProcess();
        Assert::AreEqual((int)_MOUSE_NONE, MouseCheck(x, y));
    }

    TEST_METHOD(IniStrGetAndIniDataGetReadTheFixture)
    {
        char path[512];
        FixturePath(path, sizeof(path), "basefunc.ini");
        char value[256] = "";
        Assert::IsTrue(IniStrGet(path, "Section", "Key", value) != 0);
        Assert::AreEqual("Value", value);
        int n = 0;
        Assert::IsTrue(IniDataGet(path, "Section", "Number", n) != 0);
        Assert::AreEqual(42, n);
        Assert::IsTrue(IniDataGet(path, "Other", "Number", n) != 0);
        Assert::AreEqual(7, n);
        Assert::IsTrue(IniStrGet(path, "Other", "Name", value) != 0);
        Assert::AreEqual("Maiki", value);
        Assert::IsTrue(IniStrGet(path, "Other", "Key", value) == 0);
        Assert::IsTrue(IniStrGet(path, "Missing", "Key", value) == 0);
        Assert::IsTrue(IniStrGet(NULL, "Section", "Key", value) == 0);
        Assert::IsTrue(IniDataGet(path, "Section", NULL, n) == 0);
        Assert::IsTrue(IniStrGet("no-such-file.ini", "Section", "Key", value) == 0);
    }
    TEST_METHOD(RepairStringLeavesTheStringAlone)
    {
        char s[8] = { 'a', 'b', (char)0xB0, 0, 0, 0, 0, 0 };
        RepairString(s);
        Assert::AreEqual('a', s[0]);
        Assert::AreEqual('b', s[1]);
        Assert::AreEqual((char)0xB0, s[2]);
        Assert::AreEqual((char)0, s[3]);
        RepairString(NULL);
    }
    TEST_METHOD(GameIsDBCSLeadByteWalksTheLeadBytes)
    {
        const char s[] = "a\xB0\xA1\xB0\xA1z";
        BOOL bLead = ::IsDBCSLeadByte((BYTE) 0xB0);
        Assert::IsFalse(IsDBCSLeadByte(s, 0) != FALSE);
        Assert::IsTrue((IsDBCSLeadByte(s, 1) != FALSE) == (bLead != FALSE));
        Assert::IsFalse(IsDBCSLeadByte(s, 2) != FALSE);
        Assert::IsTrue((IsDBCSLeadByte(s, 3) != FALSE) == (bLead != FALSE));
        Assert::IsFalse(IsDBCSLeadByte(s, 5) != FALSE);
        Assert::IsFalse(IsDBCSLeadByte(s, 6) != FALSE);
        Assert::IsFalse(IsDBCSLeadByte((const char*) NULL, 0) != FALSE);
    }
    TEST_METHOD(StringSplitIntAppendsEachRunAndTheRest)
    {
        std::vector<int> set;
        set.push_back(9);
        StringSplitInt(std::string("1,22,-3"), set, ',');
        Assert::AreEqual((size_t)4, set.size());
        Assert::AreEqual(9, set[0]);
        Assert::AreEqual(1, set[1]);
        Assert::AreEqual(22, set[2]);
        Assert::AreEqual(-3, set[3]);
        std::vector<int> one;
        StringSplitInt(std::string("5"), one, ',');
        Assert::AreEqual((size_t)1, one.size());
        Assert::AreEqual(5, one[0]);
    }
    TEST_METHOD(StringSplitKeepsEmptyRuns)
    {
        std::vector<std::string> set;
        StringSplit(std::string("ab,c,,d"), set, ',');
        Assert::AreEqual((size_t)4, set.size());
        Assert::AreEqual(std::string("ab"), set[0]);
        Assert::AreEqual(std::string("c"), set[1]);
        Assert::AreEqual(std::string(""), set[2]);
        Assert::AreEqual(std::string("d"), set[3]);
    }
    TEST_METHOD(RandBetweenStaysInItsBounds)
    {
        for (int i = 0; i < 200; i++)
        {
            int n = RandBetween(3, 7);
            Assert::IsTrue(n >= 3 && n <= 7);
        }
        Assert::AreEqual(4, RandBetween(4, 4));
    }
    TEST_METHOD(CheckNameRefusesTheWords)
    {
        Assert::IsFalse(CheckName("xGMx") != FALSE);
        Assert::IsFalse(CheckName("gM") != FALSE);
        Assert::IsFalse(CheckName("\xCC\xA8\xB6\xC0") != FALSE);
    }
    TEST_METHOD(StrCopyLimitCopiesWholeCharactersAndNoTerminator)
    {
        char sz[8];
        memset(sz, 'x', sizeof(sz));
        Assert::IsTrue(StrCopyLimit(sz, "abcdef", 3) == sz);
        Assert::AreEqual('a', sz[0]);
        Assert::AreEqual('c', sz[2]);
        Assert::AreEqual('x', sz[3]);
        memset(sz, 'x', sizeof(sz));
        StrCopyLimit(sz, "a\xB0\xA1", 2);
        Assert::AreEqual('a', sz[0]);
        if (::IsDBCSLeadByte((BYTE)0xB0))
            Assert::AreEqual('x', sz[1]);
        else
            Assert::AreEqual((char)0xB0, sz[1]);
        Assert::IsTrue(StrCopyLimit(NULL, "a", 1) == NULL);
        Assert::IsTrue(StrCopyLimit(sz, NULL, 1) == sz);
        Assert::IsTrue(StrCopyLimit(sz, "a", 0) == sz);
    }
    TEST_METHOD(Int64MulDivTakesBothBranches)
    {
        Assert::AreEqual(25000, Int64MulDiv(50, 200, 100000));
        Assert::AreEqual(50000, Int64MulDiv(100000000000000LL, 200000000000000LL, 100000));
        Assert::AreEqual(0, Int64MulDiv(5, 0, 100000));
        Assert::AreEqual(0, Int64MulDiv(5, 10, 0));
    }
    TEST_METHOD(HexToInt64ReadsBothHalves)
    {
        Assert::AreEqual((__int64)31, HexToInt64("1F"));
        Assert::AreEqual((__int64)0x100000000LL, HexToInt64("100000000"));
        Assert::AreEqual((__int64)0xABCDEF000LL, HexToInt64("ABCDEF000"));
        Assert::AreEqual((__int64)0, HexToInt64(""));
        Assert::AreEqual((__int64)0, HexToInt64(NULL));
    }
    TEST_METHOD(ServerClockFollowsThePingWords)
    {
        DWORD dwServer = 1210464000;
        g_dwPingServerBias = 0;
        g_dwPingServerSecond = dwServer;
        g_dwPingLocalSecond = ::TimeGetSecond();
        DWORD dwNow = ServerSecond();
        Assert::IsTrue(dwNow >= dwServer && dwNow <= dwServer + 2);
        struct tm* pTm = ServerTime();
        Assert::IsTrue(pTm != NULL);
        Assert::AreEqual(108, pTm->tm_year);
        Assert::AreEqual(4, pTm->tm_mon);
        Assert::AreEqual(11, pTm->tm_mday);
        Assert::AreEqual(0, pTm->tm_hour);
        pTm = ServerTimeAfter(3600);
        Assert::AreEqual(1, pTm->tm_hour);
        g_dwPingServerBias = 86400;
        pTm = ServerTime();
        Assert::AreEqual(10, pTm->tm_mday);
        g_dwPingServerBias = 0;
        Assert::AreEqual(11, ServerDaysTo(2008, 5, 21, 12));
        g_dwPingServerSecond = 0;
        g_dwPingLocalSecond = 0;
    }
};
