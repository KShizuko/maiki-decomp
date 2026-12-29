#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <string>
#include <type_traits>
#include "Msg1043.h"
#include "Msg1053.h"
#include "Msg1142.h"
#include "Msg2065.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1043Probe : CMsg1043
{
    typedef CMsg1043::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1043Probe, m_pInfo); }
    static size_t PackerOff() { return offsetof(Msg1043Probe, m_StrPacker); }
};
struct Msg1053Probe : CMsg1053 { typedef CMsg1053::MSG_Info Info; static size_t InfoPtr() { return offsetof(Msg1053Probe, m_pInfo); } };
struct Msg1142Probe : CMsg1142
{
    typedef CMsg1142::MSG_Info Info;
    typedef CMsg1142::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1142Probe, m_pInfo); }
};
struct Msg2065Probe : CMsg2065 { typedef CMsg2065::MSG_Info Info; static size_t InfoPtr() { return offsetof(Msg2065Probe, m_pInfo); } };

typedef Msg1043Probe::Info  Info1043;
typedef Msg1053Probe::Info  Info1053;
typedef Msg1142Probe::Info  Info1142;
typedef Msg1142Probe::Entry Entry1142;
typedef Msg2065Probe::Info  Info2065;

static_assert(_MSG_TYPE1043 == 0x413 && _MSG_TYPE1053 == 0x41D && _MSG_TYPE1142 == 0x476 && _MSG_TYPE2065 == 0x811, "");
static_assert(sizeof(CMsg1043) == 0x414 && sizeof(CMsg1053) == 0x408 && sizeof(CMsg1142) == 0x408 && sizeof(CMsg2065) == 0x408, "");

static_assert(sizeof(Info1043) == 0x14, "");
static_assert(offsetof(Info1043, usAction) == 0x4 && offsetof(Info1043, idBoard) == 0x8 && offsetof(Info1043, dwData) == 0xC && offsetof(Info1043, szBuf) == 0x10, "");

static_assert(sizeof(Info1053) == 0x1C, "");
static_assert(offsetof(Info1053, id) == 0x4 && offsetof(Info1053, usLevel) == 0x8 && offsetof(Info1053, usProfession) == 0xA && offsetof(Info1053, szName) == 0xC, "");

static_assert(sizeof(Info1142) == 0x88 && sizeof(Entry1142) == 0x74, "");
static_assert(offsetof(Info1142, dwData4) == 0x4 && offsetof(Info1142, usAction) == 0x8 && offsetof(Info1142, dwData0C) == 0xC && offsetof(Info1142, dwData10) == 0x10 && offsetof(Info1142, usAmount) == 0x10
    && offsetof(Info1142, setEntry) == 0x14, "");
static_assert(offsetof(Entry1142, idItem) == 0x4 && offsetof(Entry1142, idType) == 0x8 && offsetof(Entry1142, usAmount) == 0xC && offsetof(Entry1142, usAmountLimit) == 0xE && offsetof(Entry1142, ucGem1) == 0x11
    && offsetof(Entry1142, ucMagic3) == 0x15, "");
static_assert(offsetof(Entry1142, dwGrow) == 0x18 && offsetof(Entry1142, dwData1C) == 0x1C && offsetof(Entry1142, dwWarGhostExp) == 0x20 && offsetof(Entry1142, dwGemAtkType) == 0x24
    && offsetof(Entry1142, dwAvailabeTime) == 0x28 && offsetof(Entry1142, ucData2C) == 0x2C && offsetof(Entry1142, ucData31) == 0x31, "");
static_assert(offsetof(Entry1142, szData32) == 0x32 && offsetof(Entry1142, szData42) == 0x42 && offsetof(Entry1142, dwData54) == 0x54 && offsetof(Entry1142, szName) == 0x58 && offsetof(Entry1142, dwData68) == 0x68
    && offsetof(Entry1142, dwData6C) == 0x6C && offsetof(Entry1142, nData70) == 0x70, "");

static_assert(sizeof(Info2065) == 0x12, "");
static_assert(offsetof(Info2065, usAction) == 0x4 && offsetof(Info2065, usData) == 0x6 && offsetof(Info2065, usYear) == 0x8 && offsetof(Info2065, ucMonth) == 0xA && offsetof(Info2065, ucDay) == 0xB
    && offsetof(Info2065, ucData0C) == 0xC && offsetof(Info2065, usSunrise) == 0xE && offsetof(Info2065, usSunset) == 0x10, "");
static_assert(VTIME_LOGIN == 1 && VTIME_UPDATE == 2 && VTIME_SUNRISE == 3 && VTIME_SUNSET == 4, "");

static_assert(std::is_same<decltype(static_cast<bool (CMsg1053::*)(OBJID, USHORT, USHORT, const char*)>(&CMsg1053::Create)), bool (CMsg1053::*)(OBJID, USHORT, USHORT, const char*)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsg1043::*)(USHORT, OBJID, const char*, DWORD)>(&CMsg1043::Create)), BOOL (CMsg1043::*)(USHORT, OBJID, const char*, DWORD)>::value, "");

struct MessageBytes
{
    char    buf[1024];
    MessageBytes() { memset(buf, 0, sizeof(buf)); }
    int     W(int n) const { return *(const WORD*)(buf + n); }
    int     D(int n) const { return *(const int*)(buf + n); }
    int     B(int n) const { return *(const BYTE*)(buf + n); }
};

TEST_CLASS(ClientNewMessages)
{
public:
    TEST_METHOD(TheMembersFollowTheBuffer)
    {
        Assert::IsTrue(Msg1043Probe::InfoPtr() == 0x404 && Msg1043Probe::PackerOff() == 0x408);
        Assert::IsTrue(Msg1053Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1142Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2065Probe::InfoPtr() == 0x404);
    }

    TEST_METHOD(ABidOnTheWire)
    {
        MessageBytes m;
        Info1043* p = (Info1043*)m.buf;
        CNetStringPacker packer;
        packer.SetBuf(p->szBuf, 1024 - sizeof(Info1043) + 1);
        p->unMsgType = _MSG_TYPE1043;
        p->usAction = 1;
        p->idBoard = 2;
        p->dwData = 5000;
        packer.AddString("ab");
        p->unMsgSize = (USHORT)(sizeof(Info1043) - 1 + packer.GetSize());
        Assert::AreEqual(0x13 + 4, m.W(0));
        Assert::AreEqual(0x413, m.W(2));
        Assert::AreEqual(1, m.W(4));
        Assert::AreEqual(2, m.D(8));
        Assert::AreEqual(5000, m.D(0xC));
        Assert::AreEqual(1, m.B(0x10));
        Assert::AreEqual(2, m.B(0x11));
        Assert::AreEqual((int)'a', m.B(0x12));
        char sz[256] = "";
        Assert::IsTrue(packer.GetString(0, sz, 255) != FALSE);
        Assert::AreEqual("ab", sz);
    }

    TEST_METHOD(ABoardsLineInItsThreeForms)
    {
        DWORD dwMinutes = 0, dwValue = 0;
        int nState = -1;
        char szName[128] = "", szSecond[128] = "";
        Assert::IsTrue(Msg1043ReadBoard("90 700 2 Lions Tigers", dwMinutes, dwValue, nState, szName, szSecond));
        Assert::IsTrue(dwMinutes == 90 && dwValue == 700 && nState == 2);
        Assert::AreEqual("Lions", szName);
        Assert::AreEqual("Tigers", szSecond);

        szName[0] = szSecond[0] = '\0';
        Assert::IsTrue(Msg1043ReadBoard("61 5 1 Lions", dwMinutes, dwValue, nState, szName, szSecond));
        Assert::IsTrue(dwMinutes == 61 && dwValue == 5 && nState == 1);
        Assert::AreEqual("Lions", szName);
        Assert::AreEqual("", szSecond);

        szName[0] = '\0';
        Assert::IsTrue(Msg1043ReadBoard("3 0 0", dwMinutes, dwValue, nState, szName, szSecond));
        Assert::IsTrue(dwMinutes == 3 && dwValue == 0 && nState == 0);
        Assert::AreEqual("", szName);
        Assert::IsFalse(Msg1043ReadBoard("3 0", dwMinutes, dwValue, nState, szName, szSecond));
        Assert::IsFalse(Msg1043ReadBoard("", dwMinutes, dwValue, nState, szName, szSecond));
    }

    TEST_METHOD(ARestorableCharacterOnTheWire)
    {
        MessageBytes m;
        Info1053* p = (Info1053*)m.buf;
        p->unMsgSize = sizeof(Info1053);
        p->unMsgType = _MSG_TYPE1053;
        p->id = 1000001;
        p->usLevel = 70;
        p->usProfession = 30;
        strcpy(p->szName, "Hero");
        Assert::AreEqual(0x1C, m.W(0));
        Assert::AreEqual(0x41D, m.W(2));
        Assert::AreEqual(1000001, m.D(4));
        Assert::AreEqual(70, m.W(8));
        Assert::AreEqual(30, m.W(0xA));
        Assert::AreEqual("Hero", (const char*)m.buf + 0xC);
    }

    TEST_METHOD(TheSeizedItemsQuestion)
    {
        Assert::IsTrue(Msg1142Question(FALSE, TRUE) == 0);
        Assert::IsTrue(Msg1142Question(TRUE, TRUE) == 1);
        Assert::IsTrue(Msg1142Question(FALSE, FALSE) == 2);
        Assert::IsTrue(Msg1142Question(TRUE, FALSE) == 3);
        Assert::IsTrue(Msg1142Question(7, 9) == 1);
    }

    TEST_METHOD(SeizedItemsOnTheWire)
    {
        MessageBytes m;
        Info1142* p = (Info1142*)m.buf;
        p->unMsgType = _MSG_TYPE1142;
        p->usAction = 2;
        p->usAmount = 2;
        p->setEntry[1].dwData0 = 77;
        p->setEntry[1].idType = 410301;
        p->setEntry[1].usAmount = 30;
        strcpy(p->setEntry[1].szName, "Hunter");
        p->setEntry[1].nData70 = -10;
        p->unMsgSize = (USHORT)(offsetof(Info1142, setEntry) + 2 * sizeof(Entry1142));
        Assert::AreEqual(0xFC, m.W(0));
        Assert::AreEqual(2, m.W(8));
        Assert::AreEqual(2, m.W(0x10));
        Assert::AreEqual(77, m.D(0x88));
        Assert::AreEqual(410301, m.D(0x90));
        Assert::AreEqual(30, m.W(0x94));
        Assert::AreEqual("Hunter", (const char*)m.buf + 0x88 + 0x58);
        Assert::AreEqual(-10, m.D(0x88 + 0x70));
        Assert::IsTrue(offsetof(Info1142, setEntry) + 8 * sizeof(Entry1142) <= 1024);
        Assert::IsTrue(offsetof(Info1142, setEntry) + 9 * sizeof(Entry1142) > 1024);
    }

    TEST_METHOD(ADayOnTheWire)
    {
        MessageBytes m;
        Info2065* p = (Info2065*)m.buf;
        p->unMsgSize = sizeof(Info2065);
        p->unMsgType = _MSG_TYPE2065;
        p->usAction = VTIME_SUNRISE;
        p->usData = 3600;
        p->usYear = 2008;
        p->ucMonth = 7;
        p->ucDay = 15;
        p->usSunrise = 21600;
        p->usSunset = 64800;
        Assert::AreEqual(0x12, m.W(0));
        Assert::AreEqual(0x811, m.W(2));
        Assert::AreEqual(3, m.W(4));
        Assert::AreEqual(3600, m.W(6));
        Assert::AreEqual(2008, m.W(8));
        Assert::AreEqual(7, m.B(0xA));
        Assert::AreEqual(15, m.B(0xB));
        Assert::AreEqual(21600, m.W(0xE));
        Assert::AreEqual(64800, m.W(0x10));
    }
};
