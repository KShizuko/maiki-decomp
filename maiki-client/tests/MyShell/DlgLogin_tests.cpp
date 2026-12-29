#include "stdafx.h"
#include "MyShell.h"
#include "DlgLogin.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <cstring>
#include <deque>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgLogin>::value, "");
static_assert(std::is_polymorphic<CDlgLogin>::value, "");
static_assert(sizeof(CEncryptString) == 0x20C, "");
static_assert(CDlgLogin::IDD == 379, "");
static_assert(GI_ENTER == 28 && GI_NUMENTER == 156 && GI_TABLE == 15 && GI_ESCAPE == 1, "");
static_assert(sizeof(LOGINSERVERINFO) == 0xA4, "");
static_assert(offsetof(LOGINSERVERINFO, szName) == 4 && offsetof(LOGINSERVERINFO, szServerName) == 0x44 && offsetof(LOGINSERVERINFO, szIp) == 0x84, "");
static_assert(offsetof(LOGINGROUPINFO, szName) == 4 && offsetof(LOGINGROUPINFO, setServer) == 0x44, "");
static_assert(sizeof(ONLINESTATUSINFO) == 0x62, "");
static_assert(offsetof(ONLINESTATUSINFO, szOnline) == 0x40 && offsetof(ONLINESTATUSINFO, szData50) == 0x50 && offsetof(ONLINESTATUSINFO, szData60) == 0x60, "");
static_assert(sizeof(CGameInputStr) == 0x9CC, "");

struct DlgLoginProbe
{
    static size_t Input() { return offsetof(CDlgLogin, m_GameInputStr); }
    static size_t GivenAccount() { return offsetof(CDlgLogin, m_bGivenAccount); }
    static size_t StatusUrl() { return offsetof(CDlgLogin, m_strStatusUrl); }
    static size_t Buf11F0() { return offsetof(CDlgLogin, m_pBuf11F0); }
    static size_t Online() { return offsetof(CDlgLogin, m_setOnlineStatus); }
    static size_t Account() { return offsetof(CDlgLogin, m_setAccount); }
    static size_t Group() { return offsetof(CDlgLogin, m_setGroup); }
    static size_t OnlineAmount() { return offsetof(CDlgLogin, m_nOnlineAmount); }
    static size_t Data1288() { return offsetof(CDlgLogin, m_bData1288); }
    static size_t Flash() { return offsetof(CDlgLogin, m_pFlash); }
};

TEST_CLASS(ClientDlgLoginHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = offsetof(CDlgLogin, m_nCurGroup);
        Assert::IsTrue(b == sizeof(CMyDialog));
        Assert::IsTrue(offsetof(CDlgLogin, m_nCurServer) == b + 0x04);
        Assert::IsTrue(offsetof(CDlgLogin, m_nCurrentFocus) == b + 0x08);
        Assert::IsTrue(offsetof(CDlgLogin, m_nSelBegin) == b + 0x0C);
        Assert::IsTrue(offsetof(CDlgLogin, m_nSelEnd) == b + 0x10);
        Assert::IsTrue(offsetof(CDlgLogin, m_nCompatible10005) == b + 0x14);
        Assert::IsTrue(offsetof(CDlgLogin, m_szServerIp) == b + 0x18);
        Assert::IsTrue(offsetof(CDlgLogin, m_szServerName) == b + 0x58);
        Assert::IsTrue(offsetof(CDlgLogin, m_szGroupName) == b + 0x98);
        Assert::IsTrue(offsetof(CDlgLogin, m_strAccount) == b + 0xD8);
        Assert::IsTrue(offsetof(CDlgLogin, m_strPassword) == b + 0x2E4);
        Assert::IsTrue(offsetof(CDlgLogin, m_strLastAccount) == b + 0x4F0);
        Assert::IsTrue(offsetof(CDlgLogin, m_bShow) == b + 0x6FC);
        Assert::IsTrue(offsetof(CDlgLogin, m_dwLoginTime) == b + 0x700);
        Assert::IsTrue(offsetof(CDlgLogin, m_bLogin) == b + 0x704);
        Assert::IsTrue(offsetof(CDlgLogin, m_dwLoginDelay) == b + 0x708);
        Assert::IsTrue(DlgLoginProbe::Input() == b + 0x70C);
        Assert::IsTrue(offsetof(CDlgLogin, m_nOpenAssist) == b + 0x70C + sizeof(CGameInputStr));
        Assert::IsTrue(DlgLoginProbe::GivenAccount() == b + 0x10DC);
        Assert::IsTrue(DlgLoginProbe::StatusUrl() == b + 0x10EC);
        Assert::IsTrue(offsetof(CDlgLogin, m_bEncode) == b + 0x10F0);
        Assert::IsTrue(offsetof(CDlgLogin, m_nRandKey) == b + 0x10F4);
        Assert::IsTrue(offsetof(CDlgLogin, m_nRandKeyNext) == b + 0x10F8);
        Assert::IsTrue(DlgLoginProbe::Buf11F0() == b + 0x1110);
        Assert::IsTrue(DlgLoginProbe::Online() == b + 0x1114);
        Assert::IsTrue(DlgLoginProbe::Account() > DlgLoginProbe::Online());
        Assert::IsTrue(DlgLoginProbe::Group() > DlgLoginProbe::Account());
        Assert::IsTrue(DlgLoginProbe::OnlineAmount() > DlgLoginProbe::Group());
        Assert::IsTrue(DlgLoginProbe::Data1288() == DlgLoginProbe::OnlineAmount() + 4);
        Assert::IsTrue(DlgLoginProbe::Flash() == DlgLoginProbe::OnlineAmount() + 8);
        Assert::IsTrue(sizeof(CDlgLogin) == (DlgLoginProbe::Flash() + sizeof(CWnd*) + __alignof(CDlgLogin) - 1) / __alignof(CDlgLogin) * __alignof(CDlgLogin));
    }
};

static std::deque<std::string> MakeAccounts(const char* const* ppsz, int nAmount)
{
    std::deque<std::string> setAccount;
    for (int i = 0; i < nAmount; i++)
        setAccount.push_back(ppsz[i]);
    return setAccount;
}

static std::string Joined(const std::deque<std::string>& setAccount)
{
    char szRecord[1024] = "";
    CDlgLogin::JoinAccount(setAccount, szRecord);
    return szRecord;
}

TEST_CLASS(ClientDlgLoginData)
{
public:
    TEST_METHOD(ClampSelectKeepsTheEndInsideTheText)
    {
        int n = 7;
        CDlgLogin::ClampSelect(n, 3);
        Assert::AreEqual(3, n);
        n = -2;
        CDlgLogin::ClampSelect(n, 3);
        Assert::AreEqual(0, n);
        n = 2;
        CDlgLogin::ClampSelect(n, 3);
        Assert::AreEqual(2, n);
        n = 3;
        CDlgLogin::ClampSelect(n, 3);
        Assert::AreEqual(3, n);
        n = 1;
        CDlgLogin::ClampSelect(n, 0);
        Assert::AreEqual(0, n);
        n = -1;
        CDlgLogin::ClampSelect(n, -5);
        Assert::AreEqual(-5, n);
    }

    TEST_METHOD(XorTextXorsWithTheKeyInTurn)
    {
        char szText[8] = "abc";
        CDlgLogin::XorText(szText, 3, "\x01\x02");
        Assert::AreEqual("``b", szText);
        CDlgLogin::XorText(szText, 3, "\x01\x02");
        Assert::AreEqual("abc", szText);
        CDlgLogin::XorText(szText, 0, "\x01");
        Assert::AreEqual("abc", szText);
    }

    TEST_METHOD(CipherAccountEncodesAndDecodesTheRecord)
    {
        char szText[64] = "ab";
        Assert::IsTrue(CDlgLogin::CipherAccount(szText, sizeof(szText), TRUE) != FALSE);
        Assert::AreEqual("8009", szText);
        Assert::IsTrue(CDlgLogin::CipherAccount(szText, sizeof(szText), FALSE) != FALSE);
        Assert::AreEqual("ab", szText);

        char szRecord[0x800] = "first|second|";
        Assert::IsTrue(CDlgLogin::CipherAccount(szRecord, sizeof(szRecord), TRUE) != FALSE);
        Assert::AreEqual(26, (int) strlen(szRecord));
        Assert::IsTrue(strchr(szRecord, '|') == NULL);
        Assert::IsTrue(CDlgLogin::CipherAccount(szRecord, sizeof(szRecord), FALSE) != FALSE);
        Assert::AreEqual("first|second|", szRecord);

        char szSmall[8] = "ab";
        Assert::IsTrue(CDlgLogin::CipherAccount(szSmall, 4, TRUE) == FALSE);
        Assert::AreEqual("ab", szSmall);
        Assert::IsTrue(CDlgLogin::CipherAccount(NULL, 4, TRUE) == FALSE);
    }

    TEST_METHOD(RemoveAccountErasesTheFirstEqualEntry)
    {
        const char* const pszList[] = { "alpha", "beta", "alpha", "gamma" };
        std::deque<std::string> setAccount = MakeAccounts(pszList, 4);
        Assert::IsTrue(CDlgLogin::RemoveAccount(setAccount, "alpha") != FALSE);
        Assert::AreEqual(std::string("beta|alpha|gamma"), Joined(setAccount));
        Assert::IsTrue(CDlgLogin::RemoveAccount(setAccount, "delta") == FALSE);
        Assert::AreEqual(std::string("beta|alpha|gamma"), Joined(setAccount));
        Assert::IsTrue(CDlgLogin::RemoveAccount(setAccount, "Beta") == FALSE);
        std::deque<std::string> setEmpty;
        Assert::IsTrue(CDlgLogin::RemoveAccount(setEmpty, "alpha") == FALSE);
    }

    TEST_METHOD(RecordAccountMovesTheAccountToTheEnd)
    {
        const char* const pszList[] = { "one", "two", "three" };
        std::deque<std::string> setAccount = MakeAccounts(pszList, 3);
        CString strAccount("two");
        CDlgLogin::RecordAccount(setAccount, strAccount);
        Assert::AreEqual(std::string("one|three|two"), Joined(setAccount));
        strAccount = "four";
        CDlgLogin::RecordAccount(setAccount, strAccount);
        Assert::AreEqual(std::string("one|three|two|four"), Joined(setAccount));
        Assert::AreEqual(std::string("four"), setAccount.back());
    }

    TEST_METHOD(RecordAccountKeepsAtMostTen)
    {
        const char* const pszTen[] = { "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "a8", "a9" };
        std::deque<std::string> setAccount = MakeAccounts(pszTen, 10);
        CString strAccount("b0");
        CDlgLogin::RecordAccount(setAccount, strAccount);
        Assert::AreEqual((size_t)10, setAccount.size());
        Assert::AreEqual(std::string("a1|a2|a3|a4|a5|a6|a7|a8|a9|b0"), Joined(setAccount));
        strAccount = "a5";
        CDlgLogin::RecordAccount(setAccount, strAccount);
        Assert::AreEqual(std::string("a1|a2|a3|a4|a6|a7|a8|a9|b0|a5"), Joined(setAccount));

        const char* const pszTwelve[] = { "c0", "c1", "c2", "c3", "c4", "c5", "c6", "c7", "c8", "c9", "c10", "c11" };
        setAccount = MakeAccounts(pszTwelve, 12);
        strAccount = "d0";
        CDlgLogin::RecordAccount(setAccount, strAccount);
        Assert::AreEqual((size_t)10, setAccount.size());
        Assert::AreEqual(std::string("c3|c4|c5|c6|c7|c8|c9|c10|c11|d0"), Joined(setAccount));
    }

    TEST_METHOD(JoinAccountJoinsWithBarsAndAnswersTheAmount)
    {
        char szRecord[1024] = "";
        std::deque<std::string> setEmpty;
        Assert::AreEqual(0, CDlgLogin::JoinAccount(setEmpty, szRecord));
        Assert::AreEqual("", szRecord);

        const char* const pszOne[] = { "solo" };
        std::deque<std::string> setAccount = MakeAccounts(pszOne, 1);
        Assert::AreEqual(1, CDlgLogin::JoinAccount(setAccount, szRecord));
        Assert::AreEqual("solo", szRecord);

        std::deque<std::string> setTen;
        for (int i = 0; i < 10; i++)
            setTen.push_back(std::string(15, (char)('a' + i)));
        char szTen[1024] = "";
        Assert::AreEqual(10, CDlgLogin::JoinAccount(setTen, szTen));
        Assert::AreEqual((size_t)(10 * 15 + 9), strlen(szTen));
        Assert::AreEqual('|', szTen[15]);
        Assert::AreEqual(std::string(15, 'j'), std::string(szTen + 9 * 16));
    }

    TEST_METHOD(ClearAccountRemovesAndRewrites)
    {
        const char* const pszList[] = { "first", "second" };
        std::deque<std::string> setAccount = MakeAccounts(pszList, 2);
        Assert::IsTrue(CDlgLogin::RemoveAccount(setAccount, "second") != FALSE);
        char szRecord[1024] = "";
        int nAmount = CDlgLogin::JoinAccount(setAccount, szRecord);
        Assert::AreEqual(1, nAmount);
        Assert::AreEqual("first", szRecord);
        Assert::AreEqual(std::string("first"), setAccount[nAmount - 1]);
        Assert::IsTrue(CDlgLogin::RemoveAccount(setAccount, "first") != FALSE);
        char szNone[1024] = "";
        Assert::AreEqual(0, CDlgLogin::JoinAccount(setAccount, szNone));
        Assert::AreEqual("", szNone);
    }

    TEST_METHOD(FormatServerStatusBuildsTheGroupsLine)
    {
        LOGINGROUPINFO infoGroup;
        infoGroup.nIndex = 1;
        strcpy(infoGroup.szName, "East");
        const char* const pszServer[] = { "Alpha", "Beta", "Gamma" };
        for (int i = 0; i < 3; i++)
        {
            LOGINSERVERINFO infoServer;
            infoServer.nIndex = i + 1;
            strcpy(infoServer.szName, pszServer[i]);
            infoGroup.setServer.push_back(infoServer);
        }
        std::deque<ONLINESTATUSINFO> setOnline;
        ONLINESTATUSINFO info;
        memset(&info, 0, sizeof(info));
        strcpy(info.szServerName, "Gamma"); strcpy(info.szOnline, "120"); strcpy(info.szData50, "high"); strcpy(info.szData60, "1");
        setOnline.push_back(info);
        strcpy(info.szServerName, "Alpha"); strcpy(info.szOnline, "7"); strcpy(info.szData50, "low"); strcpy(info.szData60, "0");
        setOnline.push_back(info);
        strcpy(info.szServerName, "Alpha"); strcpy(info.szOnline, "99"); strcpy(info.szData50, "x"); strcpy(info.szData60, "9");
        setOnline.push_back(info);

        char szStatus[1024] = "";
        CDlgLogin::FormatServerStatus(szStatus, 2, infoGroup, setOnline);
        Assert::AreEqual("2#1_7_low_0|2|3_120_high_1", szStatus);

        std::deque<ONLINESTATUSINFO> setNone;
        char szBare[1024] = "";
        CDlgLogin::FormatServerStatus(szBare, 5, infoGroup, setNone);
        Assert::AreEqual("5#1|2|3", szBare);

        LOGINGROUPINFO infoEmpty;
        infoEmpty.nIndex = 0;
        infoEmpty.szName[0] = 0;
        char szEmpty[1024] = "";
        CDlgLogin::FormatServerStatus(szEmpty, 1, infoEmpty, setOnline);
        Assert::AreEqual("1", szEmpty);
    }
};
