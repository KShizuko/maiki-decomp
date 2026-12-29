#include "stdafx.h"
#include "MyShell.h"
#include "DlgLogin.h"
#include "LoginData.h"
#include "CppUnitTest.h"
#include <float.h>
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static const char* LoginFixture(char* buf, size_t cb, const char* name)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\login\\") + strlen(name) + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\login\\");
    strcat(buf, name);
    return buf;
}

static CServerStateIni LoadStateFixture()
{
    char path[MAX_PATH];
    CLoginIni ini;
    Assert::IsTrue(ini.Load(LoginFixture(path, sizeof(path), "serverstate.ini")) != FALSE);
    CServerStateIni state;
    state.Load(ini);
    return state;
}

static CLoginServerStatus Status(double dPercent, double dOpen)
{
    CLoginServerStatus info;
    info.bSet = TRUE;
    info.dPercent = dPercent;
    info.dOpen = dOpen;
    return info;
}

static double NaN()
{
    double d = 0;
    ParseLoginNumber("error", d);
    return d;
}

TEST_CLASS(ClientLoginData)
{
public:
    TEST_METHOD(NumbersAreTheMoviesToNumber)
    {
        double d = 0;
        Assert::IsTrue(ParseLoginNumber("0x00FF00", d) != FALSE);  Assert::AreEqual(65280.0, d);
        Assert::IsTrue(ParseLoginNumber("606060", d) != FALSE);    Assert::AreEqual(606060.0, d);
        Assert::IsTrue(ParseLoginNumber(" 12 \r", d) != FALSE);    Assert::AreEqual(12.0, d);
        Assert::IsTrue(ParseLoginNumber("1e2", d) != FALSE);       Assert::AreEqual(100.0, d);
        Assert::IsTrue(ParseLoginNumber("-7.5", d) != FALSE);      Assert::AreEqual(-7.5, d);
        Assert::IsFalse(ParseLoginNumber("", d) != FALSE);         Assert::IsTrue(_isnan(d) != 0);
        Assert::IsFalse(ParseLoginNumber("error", d) != FALSE);
        Assert::IsFalse(ParseLoginNumber("12abc", d) != FALSE);
        Assert::IsFalse(ParseLoginNumber("0xZZ", d) != FALSE);
        Assert::IsFalse(ParseLoginNumber(NULL, d) != FALSE);
        DWORD dw = 0x123456;
        Assert::IsTrue(ParseLoginColor("606060", dw) != FALSE);    Assert::AreEqual((DWORD)0x093F6C, dw);
        Assert::IsTrue(ParseLoginColor("0x1FF6600", dw) != FALSE); Assert::AreEqual((DWORD)0xFF6600, dw);
        dw = 0x123456;
        Assert::IsFalse(ParseLoginColor("error", dw) != FALSE);    Assert::AreEqual((DWORD)0x123456, dw);
    }

    TEST_METHOD(TheTextHelpersCountACharacterOnce)
    {
        std::string str = "a\x81\x5B" "b";
        Assert::AreEqual(3, GetLoginTextLength(str));
        Assert::AreEqual(-1, FindLoginText(str, "[", FALSE));
        Assert::AreEqual(2, FindLoginText(str, "b", FALSE));
        Assert::AreEqual(std::string("\x81\x5B"), SubLoginText(str, 1, 2));
        Assert::AreEqual(std::string("a"), SubLoginText(str, 1, 0));
        Assert::AreEqual(std::string(""), SubLoginText(str, 0, -1));
        Assert::AreEqual(str, SubLoginText(str, 0, 99));
        Assert::AreEqual(3, FindLoginText("x]y]z", "]", TRUE));
        Assert::AreEqual(1, FindLoginText("x]y]z", "]", FALSE));
    }

    TEST_METHOD(TheIniIsReadAsTheMoviesINIread)
    {
        CLoginIni ini;
        Assert::IsTrue(ini.GetData("a", "b") == NULL);
        ini.Parse("top=1\r\n"
                  "[ Sec One ]\r\n"
                  "Key A =  value with blanks  \r\n"
                  "c=x//cut here\r\n"
                  "d=y;cut too\r\n"
                  "e=a;b//c\r\n"
                  "blank=   \r\n"
                  "noequal\r\n"
                  "\r\n"
                  "[Two]\r\n"
                  "k=1\r\n"
                  "k=2\r\n"
                  "[Sec One]\r\n"
                  "z=9\r\n");
        Assert::IsTrue(ini.IsReady() != FALSE);
        Assert::AreEqual("1", ini.GetValue("top"));
        Assert::AreEqual("9", ini.GetData("SecOne", "z"));
        Assert::IsTrue(ini.GetData("SecOne", "KeyA") == NULL);
        Assert::AreEqual("2", ini.GetData("Two", "k"));
        Assert::IsTrue(ini.GetData("two", "k") == NULL);
        Assert::IsTrue(ini.GetValue("Two") == NULL);

        CLoginIni ini2;
        ini2.Parse("[S]\nKey A =  value with blanks  \r\nc=x//cut here\nd=y;cut too\ne=a;b//c\nblank=   \nnoequal\n");
        Assert::AreEqual("  value with blanks", ini2.GetData("S", "KeyA"));
        Assert::AreEqual("x", ini2.GetData("S", "c"));
        Assert::AreEqual("y", ini2.GetData("S", "d"));
        Assert::AreEqual("a;b", ini2.GetData("S", "e"));
        Assert::IsTrue(ini2.GetData("S", "blank") == NULL);
        Assert::AreEqual("noequal", ini2.GetData("S", ""));

        CLoginIni ini3;
        ini3.Parse("a=\x81\x5B\nb=2\n");
        Assert::AreEqual("\x81\x5B", ini3.GetValue("a"));
        Assert::AreEqual("2", ini3.GetValue("b"));

        char path[MAX_PATH];
        CLoginIni ini4;
        Assert::IsFalse(ini4.Load(LoginFixture(path, sizeof(path), "missing.ini")) != FALSE);
        Assert::IsFalse(ini4.IsReady() != FALSE);
    }

    TEST_METHOD(ServerStateIniIsReadKeyByKey)
    {
        CServerStateIni state = LoadStateFixture();
        Assert::IsTrue(state.IsLoaded() != FALSE);
        Assert::AreEqual(4, (int)state.m_setState.size());
        Assert::AreEqual(std::string("606060"), state.m_setState[0].strColor);
        Assert::AreEqual(std::string("0"), state.m_setState[0].strPer);
        Assert::AreEqual(std::string("Stopped"), state.m_setState[0].strText);
        Assert::AreEqual(std::string("Load: Low."), state.m_setState[1].strText);
        Assert::AreEqual(std::string("100"), state.m_setState[3].strPer);
        Assert::AreEqual(std::string("0xCCFF00"), state.m_strFontColor);
        Assert::AreEqual(std::string("SimSun"), state.m_strFontFont);
        Assert::AreEqual(std::string("12"), state.m_strFontSize);
        Assert::AreEqual(std::string("error"), state.m_strServerColor[0]);
        Assert::AreEqual(std::string("0xCCCCCC"), state.m_strServerColor[3]);
        Assert::AreEqual(std::string("Delete it from the list."), state.m_strDelRecordTip);
        Assert::AreEqual(std::string("Show the list."), state.m_strRecordMenuTip);
        Assert::AreEqual(std::string("31"), state.m_strVersionY);
        Assert::AreEqual(std::string("0xFF6600"), state.m_strVersionColor);

        char file[MAX_PATH];
        Assert::IsTrue(state.GetSoundFile(CServerStateIni::SOUND_BACKGROUND, file, sizeof(file)) != FALSE);
        Assert::AreEqual("sound/music.mp3", file);
        Assert::IsTrue(state.GetSoundFile(CServerStateIni::SOUND_SERVERERROR, file, sizeof(file)) != FALSE);
        Assert::AreEqual("sound/err.mp3", file);
        Assert::IsTrue(state.GetSoundFile(CServerStateIni::SOUND_AREAROLLOVER, file, sizeof(file)) != FALSE);
        Assert::AreEqual("sound/over.mp3", file);
        Assert::IsTrue(state.GetSoundFile(CServerStateIni::SOUND_ENTERERROR, file, sizeof(file)) != FALSE);
        Assert::AreEqual("sound/e.mp3", file);
        Assert::IsFalse(state.GetSoundFile(CServerStateIni::SOUND_SERVERRETURNRELEASE, file, sizeof(file)) != FALSE);
        Assert::IsFalse(state.GetSoundFile(CServerStateIni::SOUND_MSGOKRELEASE, file, sizeof(file)) != FALSE);
        Assert::IsFalse(state.GetSoundFile(CServerStateIni::SOUND_AMOUNT, file, sizeof(file)) != FALSE);

        const char* pszSection = NULL; const char* pszKey = NULL; const char* pszFolder = NULL;
        Assert::IsTrue(CServerStateIni::GetSoundKey(CServerStateIni::SOUND_ENTERPOPMENURELEASE, pszSection, pszKey, pszFolder) != FALSE);
        Assert::AreEqual("enterMusic", pszSection);
        Assert::AreEqual("popMenuRelease", pszKey);
        Assert::AreEqual("sound", pszFolder);
        Assert::IsTrue(CServerStateIni::GetSoundKey(CServerStateIni::SOUND_MSGCANCELRELEASE, pszSection, pszKey, pszFolder) != FALSE);
        Assert::AreEqual("messageBoxMusic", pszSection);
        Assert::AreEqual("cancelRelease", pszKey);

        CLoginIni none;
        CServerStateIni empty;
        empty.Load(none);
        Assert::IsFalse(empty.IsLoaded() != FALSE);
        Assert::IsFalse(empty.GetSoundFile(CServerStateIni::SOUND_BACKGROUND, file, sizeof(file)) != FALSE);

        CLoginIni noAmount;
        noAmount.Parse("howState=many\n[state1]\nstateText=x\n");
        CServerStateIni state2;
        state2.Load(noAmount);
        Assert::AreEqual(0, (int)state2.m_setState.size());
    }

    TEST_METHOD(TheStateChosenForAServer)
    {
        CServerStateIni state = LoadStateFixture();
        CLoginServerState info;
        GetLoginServerState(state, FALSE, NULL, info);
        Assert::IsFalse(info.bEnabled != FALSE);
        Assert::AreEqual(std::string("服务器状态不详"), info.strTip);
        Assert::IsFalse(info.bFill != FALSE);

        GetLoginServerState(state, TRUE, NULL, info);
        Assert::IsFalse(info.bEnabled != FALSE);
        Assert::AreEqual(std::string("服务器状态不详"), info.strTip);
        Assert::IsFalse(info.bFill != FALSE);

        CLoginServerStatus s = Status(0, 1);
        GetLoginServerState(state, TRUE, &s, info);
        Assert::IsTrue(info.bEnabled != FALSE);
        Assert::AreEqual(std::string("Stopped"), info.strTip);
        Assert::IsTrue(info.bFill != FALSE);
        Assert::AreEqual((DWORD)0x093F6C, info.dwColor);
        Assert::AreEqual(100.0, info.dWidth);

        s = Status(40, 0);
        GetLoginServerState(state, TRUE, &s, info);
        Assert::AreEqual(std::string("Stopped"), info.strTip);

        s = Status(40, 2);
        GetLoginServerState(state, TRUE, &s, info);
        Assert::IsFalse(info.bEnabled != FALSE);
        Assert::IsFalse(info.bFill != FALSE);

        const double dPercent[] = { 30, 50, 51, 75, 76, 100 };
        const char* pszTip[] = { "Load: Low. 30%", "Load: Low. 50%", "Load: Medium. 51%", "Load: Medium. 75%", "Load: High. 76%", "Load: High. 100%" };
        const DWORD dwColor[] = { 0x00FF00, 0x00FF00, 0xFFFF00, 0xFFFF00, 0xFF0000, 0xFF0000 };
        for (int i = 0; i < 6; i++)
        {
            s = Status(dPercent[i], 1);
            GetLoginServerState(state, TRUE, &s, info);
            Assert::IsTrue(info.bEnabled != FALSE);
            Assert::AreEqual(std::string(pszTip[i]), info.strTip);
            Assert::IsTrue(info.bFill != FALSE);
            Assert::AreEqual(dwColor[i], info.dwColor);
            Assert::AreEqual(dPercent[i], info.dWidth);
        }

        s = Status(101, 1);
        GetLoginServerState(state, TRUE, &s, info);
        Assert::AreEqual(std::string("undefined 101%"), info.strTip);
        Assert::IsFalse(info.bFill != FALSE);
        Assert::AreEqual(101.0, info.dWidth);

        s = Status(NaN(), 1);
        GetLoginServerState(state, TRUE, &s, info);
        Assert::IsFalse(info.bEnabled != FALSE);
        Assert::AreEqual(std::string("服务器状态不详"), info.strTip);

        Assert::AreEqual(std::string("37"), FormatLoginNumber(37));
        Assert::AreEqual(std::string("Infinity"), FormatLoginNumber(-log(0.0) ));
        Assert::AreEqual(std::string("NaN"), FormatLoginNumber(NaN()));
        Assert::AreEqual(std::string("0.5"), FormatLoginNumber(0.5));
    }

    TEST_METHOD(TheStatusLineIsParsedBackPerServer)
    {
        std::vector<CLoginServerStatus> set;
        Assert::AreEqual(1, ParseLoginStatus("1#1_37_100_1|2_1_3_1|3|4_1_8_0", set));
        Assert::AreEqual(4, (int)set.size());
        Assert::AreEqual(57.0, set[0].dPercent);  Assert::AreEqual(1.0, set[0].dOpen);
        Assert::AreEqual(53.0, set[1].dPercent);
        Assert::IsTrue(set[2].bSet != FALSE);
        Assert::IsTrue(_isnan(set[2].dPercent) != 0);  Assert::IsTrue(_isnan(set[2].dOpen) != 0);
        Assert::AreEqual(33.0, set[3].dPercent);  Assert::AreEqual(0.0, set[3].dOpen);
        ParseLoginStatus("1#1_50_100_1|2_59_100_1|3_60_100_1|4_69_100_1|5_70_100_1|6_79_100_1|7_80_100_1|8_100_100_1", set);
        const double dLifted[] = { 65, 74, 70, 79, 75, 84, 80, 100 };
        for (int i = 0; i < 8; i++)
            Assert::AreEqual(dLifted[i], set[i].dPercent);

        Assert::AreEqual(2, ParseLoginStatus("2", set));
        Assert::AreEqual(0, (int)set.size());
        Assert::AreEqual(0, ParseLoginStatus("x#1_1_1_1", set));
        Assert::AreEqual(1, (int)set.size());
        Assert::AreEqual(3, ParseLoginStatus("3#2_2_3_1", set));
        Assert::AreEqual(2, (int)set.size());
        Assert::IsFalse(set[0].bSet != FALSE);
        Assert::AreEqual(77.0, set[1].dPercent);
        Assert::AreEqual(1, ParseLoginStatus("1#0_1_1_1|a_1_1_1", set));
        Assert::AreEqual(0, (int)set.size());

        LOGINGROUPINFO infoGroup;
        infoGroup.nIndex = 0;
        strcpy(infoGroup.szName, "North");
        const char* const pszServer[] = { "Alpha", "Beta", "Gamma" };
        for (int i = 0; i < 3; i++)
        {
            LOGINSERVERINFO infoServer;
            infoServer.nIndex = i + 1;
            strcpy(infoServer.szName, pszServer[i]);
            infoGroup.setServer.push_back(infoServer);
        }
        std::deque<ONLINESTATUSINFO> setOnline;
        ONLINESTATUSINFO online;
        memset(&online, 0, sizeof(online));
        strcpy(online.szServerName, "Gamma"); strcpy(online.szOnline, "150"); strcpy(online.szData50, "200"); strcpy(online.szData60, "1");
        setOnline.push_back(online);
        char szLine[1024] = "";
        CDlgLogin::FormatServerStatus(szLine, 1, infoGroup, setOnline);
        Assert::AreEqual("1#1|2|3_150_200_1", szLine);
        Assert::AreEqual(1, ParseLoginStatus(szLine, set));
        Assert::AreEqual(3, (int)set.size());
        CServerStateIni state = LoadStateFixture();
        CLoginServerState info;
        GetLoginServerState(state, TRUE, &set[0], info);
        Assert::IsFalse(info.bEnabled != FALSE);
        GetLoginServerState(state, TRUE, &set[2], info);
        Assert::AreEqual(std::string("Load: High. 80%"), info.strTip);
    }

    TEST_METHOD(TheServerListIsTheMoviesArrays)
    {
        CLoginServerList list;
        Assert::AreEqual(0, list.GetGroupAmount());
        Assert::IsFalse(list.IsListComplete() != FALSE);
        list.SetArea("2#North|South|");
        Assert::AreEqual(2, list.GetGroupAmount());
        Assert::AreEqual("North", list.GetGroupName(1));
        Assert::AreEqual("South", list.GetGroupName(2));
        Assert::IsTrue(list.GetGroupName(3) == NULL);
        Assert::IsTrue(list.GetGroupName(0) == NULL);
        Assert::IsFalse(list.IsListComplete() != FALSE);
        list.AddServers("3#Alpha|Beta|Gamma|");
        Assert::IsTrue(list.IsListComplete() != FALSE);
        Assert::AreEqual("Alpha", list.GetServerName(1, 1));
        Assert::AreEqual("Gamma", list.GetServerName(1, 3));
        Assert::IsTrue(list.GetServerName(1, 4) == NULL);
        Assert::IsTrue(list.GetServerName(0, 1) == NULL);
        list.AddServers("2#Delta");
        Assert::AreEqual("Delta", list.GetServerName(2, 1));
        Assert::IsTrue(list.GetServerName(2, 2) == NULL);
        Assert::IsTrue(list.GetServerName(3, 1) == NULL);
        list.SetArea("1#East");
        Assert::AreEqual(3, list.GetGroupAmount());
        Assert::AreEqual("East", list.GetGroupName(3));
        Assert::IsTrue(list.GetServerName(1, 1) == NULL);

        CLoginServerList odd;
        odd.SetArea("x#A|B");
        Assert::AreEqual(0, odd.GetGroupAmount());
        odd.AddServers("1#A");
        Assert::IsFalse(odd.IsListComplete() != FALSE);
        odd.SetArea("2");
        Assert::AreEqual(2, odd.GetGroupAmount());
        Assert::IsTrue(odd.GetGroupName(1) == NULL);
        Assert::IsFalse(IsLoginNameOpen(odd.GetGroupName(1)) != FALSE);
        Assert::IsTrue(IsLoginNameOpen("North") != FALSE);
        Assert::IsFalse(IsLoginNameOpen("error") != FALSE);
        Assert::IsFalse(IsLoginNameOpen(NULL) != FALSE);
        CLoginServerList big;
        big.SetArea("100000#A");
        Assert::AreEqual(1000, big.GetGroupAmount());
    }

    TEST_METHOD(TheAccountMenuFromSetRecAccount)
    {
        std::vector<std::string> set;
        Assert::AreEqual(3, SplitLoginAccounts("alpha|beta|gamma", set));
        Assert::AreEqual(std::string("alpha"), set[0]);
        Assert::AreEqual(std::string("gamma"), set[2]);
        Assert::AreEqual(1, SplitLoginAccounts("", set));
        Assert::AreEqual(std::string(""), set[0]);
        Assert::AreEqual(3, SplitLoginAccounts("a||b", set));
        Assert::AreEqual(std::string(""), set[1]);
        Assert::AreEqual(1, SplitLoginAccounts(NULL, set));
        Assert::AreEqual(10, GetLoginMenuLines(10));
        Assert::AreEqual(0, GetLoginMenuLines(11));
        Assert::AreEqual(1, GetLoginMenuLines(1));
    }

    TEST_METHOD(TheVersionText)
    {
        char sz[256] = "";
        FormatLoginVersion("1116", sz, sizeof(sz), 936);
        Assert::AreEqual("Version\xA3\xBA" "1116", sz);
        FormatLoginVersion("1116\r\n", sz, sizeof(sz), 936);
        Assert::AreEqual("Version\xA3\xBA" "1116", sz);
        FormatLoginVersion("1.0=x&y", sz, sizeof(sz), 936);
        Assert::AreEqual("Version\xA3\xBA" "1", sz);
        FormatLoginVersion("", sz, sizeof(sz), 936);
        Assert::AreEqual("Version\xA3\xBA" "onLoad", sz);
        FormatLoginVersion(NULL, sz, sizeof(sz), 936);
        Assert::AreEqual("Version Error", sz);
        FormatLoginVersion("1116", sz, sizeof(sz), 1252);
        Assert::AreEqual("Version:1116", sz);
    }

    TEST_METHOD(ThePagesOfSixteenAndTheBoxesLines)
    {
        Assert::AreEqual(0, GetLoginPageAmount(0));
        Assert::AreEqual(0, GetLoginPageAmount(16));
        Assert::AreEqual(2, GetLoginPageAmount(17));
        Assert::AreEqual(2, GetLoginPageAmount(32));
        Assert::AreEqual(3, GetLoginPageAmount(33));
        Assert::AreEqual("Are you sure you would", GetLoginMsgLine(LGN_MSG_DELETE, 0));
        Assert::AreEqual("account from the list?", GetLoginMsgLine(LGN_MSG_DELETE, 2));
        Assert::IsTrue(GetLoginMsgLine(LGN_MSG_DELETE, 3) == NULL);
        Assert::AreEqual("not recommended.", GetLoginMsgLine(LGN_MSG_SAVE, 4));
        Assert::AreEqual("Exit Eudemons Online?", GetLoginMsgLine(LGN_MSG_EXIT, 0));
        Assert::IsTrue(GetLoginMsgLine(LGN_MSG_EXIT, 1) == NULL);
        Assert::IsTrue(GetLoginMsgLine(LGN_MSG_ERROR, 0) == NULL);
        Assert::IsTrue(GetLoginMsgLine(LGN_MSG_DELETE, -1) == NULL);
    }

    TEST_METHOD(TheAccountFieldWhereTheTopMenuRests)
    {
        RECT rc = { 0 };
        CLoginLayout::GetRect(LGN_CTRL_ACCOUNT, rc);
        Assert::AreEqual(436L, rc.left);  Assert::AreEqual(345L, rc.top);
        Assert::AreEqual(576L, rc.right); Assert::AreEqual(365L, rc.bottom);
        CLoginLayout::GetRect(LGN_CTRL_MENU, rc);
        Assert::AreEqual(576L, rc.left);  Assert::AreEqual(341L, rc.top);
        Assert::AreEqual(606L, rc.right); Assert::AreEqual(369L, rc.bottom);
    }

    TEST_METHOD(TheLayoutIsTheMoviesPlaces)
    {
        RECT rc;
        Assert::IsTrue(CLoginLayout::GetRect(LGN_CTRL_GROUP, rc) != FALSE);
        Assert::AreEqual(407L, rc.left);  Assert::AreEqual(86L, rc.top);  Assert::AreEqual(607L, rc.right);  Assert::AreEqual(117L, rc.bottom);
        CLoginLayout::GetRect(LGN_CTRL_GROUP + 15, rc);
        Assert::AreEqual(407L, rc.left);  Assert::AreEqual(579L, rc.top);
        Assert::IsFalse(CLoginLayout::GetRect(LGN_CTRL_GROUP + 16, rc) != FALSE);
        CLoginLayout::GetArtRect(LGN_CTRL_GROUP, rc);
        Assert::AreEqual(404L, rc.left);  Assert::AreEqual(84L, rc.top);  Assert::AreEqual(611L, rc.right);  Assert::AreEqual(120L, rc.bottom);
        CLoginLayout::GetRect(LGN_CTRL_SERVER, rc);
        Assert::AreEqual(338L, rc.left);  Assert::AreEqual(146L, rc.top);  Assert::AreEqual(678L, rc.right);  Assert::AreEqual(170L, rc.bottom);
        CLoginLayout::GetRect(LGN_CTRL_SERVER + 14, rc);
        Assert::AreEqual(608L, rc.top);
        Assert::IsTrue(CLoginLayout::GetBarRect(0, rc) != FALSE);
        Assert::AreEqual(342L, rc.left);  Assert::AreEqual(167L, rc.top);  Assert::AreEqual(672L, rc.right);  Assert::AreEqual(174L, rc.bottom);
        Assert::IsFalse(CLoginLayout::GetBarRect(15, rc) != FALSE);
        CLoginLayout::GetRect(LGN_CTRL_PASSWORD, rc);
        Assert::AreEqual(431L, rc.left);  Assert::AreEqual(382L, rc.top);
        CLoginLayout::GetRect(LGN_CTRL_ENTER, rc);
        Assert::AreEqual(521L, rc.left);  Assert::AreEqual(409L, rc.top);  Assert::AreEqual(589L, rc.right);  Assert::AreEqual(443L, rc.bottom);
        CLoginLayout::GetRect(LGN_CTRL_MENU_ITEM + 1, rc);
        Assert::AreEqual(424L, rc.left);  Assert::AreEqual(388L, rc.top);
        CLoginLayout::GetRect(LGN_CTRL_PAGE_LEFT, rc);
        Assert::AreEqual(469L, rc.left);  Assert::AreEqual(632L, rc.top);  Assert::AreEqual(493L, rc.right);
        CLoginLayout::GetMsgRect(LGN_MSG_EXIT, rc);
        Assert::AreEqual(338L, rc.left);  Assert::AreEqual(290L, rc.top);  Assert::AreEqual(639L, rc.right);  Assert::AreEqual(447L, rc.bottom);
        CLoginLayout::GetMsgRect(LGN_MSG_ERROR, rc);
        Assert::AreEqual(342L, rc.left);  Assert::AreEqual(281L, rc.top);
        Assert::IsTrue(CLoginLayout::GetMsgButtonRect(LGN_MSG_SAVE, LGN_CTRL_MSG_CANCEL, rc) != FALSE);
        Assert::AreEqual(512L, rc.left);  Assert::AreEqual(402L, rc.top);
        Assert::IsFalse(CLoginLayout::GetMsgButtonRect(LGN_MSG_ERROR, LGN_CTRL_MSG_CANCEL, rc) != FALSE);
        Assert::IsFalse(CLoginLayout::GetRect(LGN_CTRL_NONE, rc) != FALSE);
        Assert::IsFalse(CLoginLayout::GetRect(406, rc) != FALSE);
    }

    TEST_METHOD(TheHitTestFollowsTheDepths)
    {
        POINT pt = { 450, 100 };
        Assert::AreEqual((int)LGN_CTRL_GROUP, CLoginLayout::HitTest(LGN_PANEL_GROUP, LGN_MSG_NONE, 0, FALSE, pt));
        pt.x = 485; pt.y = 645;
        Assert::AreEqual((int)LGN_CTRL_NONE, CLoginLayout::HitTest(LGN_PANEL_GROUP, LGN_MSG_NONE, 0, FALSE, pt));
        Assert::AreEqual((int)LGN_CTRL_PAGE_LEFT, CLoginLayout::HitTest(LGN_PANEL_GROUP, LGN_MSG_NONE, 0, TRUE, pt));
        pt.x = 400; pt.y = 168;
        Assert::AreEqual((int)LGN_CTRL_BAR, CLoginLayout::HitTest(LGN_PANEL_SERVER, LGN_MSG_NONE, 0, FALSE, pt));
        Assert::AreEqual((int)LGN_CTRL_SERVER, CLoginLayout::HitTest(LGN_PANEL_SERVER, LGN_MSG_NONE, 0, FALSE, pt, FALSE));
        pt.y = 155;
        Assert::AreEqual((int)LGN_CTRL_SERVER, CLoginLayout::HitTest(LGN_PANEL_SERVER, LGN_MSG_NONE, 0, FALSE, pt));
        pt.x = 500; pt.y = 390;
        Assert::AreEqual((int)LGN_CTRL_PASSWORD, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_NONE, 0, FALSE, pt));
        Assert::AreEqual((int)LGN_CTRL_MENU_ITEM + 1, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_NONE, 3, FALSE, pt));
        pt.x = 620; pt.y = 350;
        Assert::AreEqual((int)LGN_CTRL_DELETE, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_NONE, 0, FALSE, pt));
        pt.x = 450; pt.y = 355;
        Assert::AreEqual((int)LGN_CTRL_ACCOUNT, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_NONE, 0, FALSE, pt));
        pt.x = 420; pt.y = 410;
        Assert::AreEqual((int)LGN_CTRL_MSG_OK, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_DELETE, 0, FALSE, pt));
        pt.x = 450; pt.y = 355;
        Assert::AreEqual((int)LGN_CTRL_MSG_MASK, CLoginLayout::HitTest(LGN_PANEL_ACCOUNT, LGN_MSG_DELETE, 0, FALSE, pt));
        Assert::AreEqual((int)LGN_CTRL_NONE, CLoginLayout::HitTest(LGN_PANEL_NONE, LGN_MSG_NONE, 0, FALSE, pt));
    }

    TEST_METHOD(TheMoviesPicturesByControlAndState)
    {
        Assert::AreEqual(229, GetLoginArt(LGN_CTRL_ENTER, LGN_ART_UP));
        Assert::AreEqual(231, GetLoginArt(LGN_CTRL_ENTER, LGN_ART_OVER));
        Assert::AreEqual(233, GetLoginArt(LGN_CTRL_ENTER, LGN_ART_DOWN));
        Assert::AreEqual(236, GetLoginArt(LGN_CTRL_SAVE, LGN_ART_UP));
        Assert::AreEqual(218, GetLoginArt(LGN_CTRL_GROUP_RETURN, LGN_ART_DOWN));
        Assert::AreEqual(223, GetLoginArt(LGN_CTRL_SERVER_EXIT, LGN_ART_OVER));
        Assert::AreEqual(68, GetLoginArt(LGN_CTRL_MSG_CANCEL, LGN_ART_OVER));
        Assert::AreEqual(63, GetLoginArt(LGN_CTRL_MSG_OK, LGN_ART_DOWN));
        Assert::AreEqual(189, GetLoginArt(LGN_CTRL_PAGE_LEFT, LGN_ART_DISABLED));
        Assert::AreEqual(203, GetLoginArt(LGN_CTRL_MENU, LGN_ART_OVER));
        Assert::AreEqual(198, GetLoginArt(LGN_CTRL_DELETE, LGN_ART_DOWN));
        Assert::AreEqual(81, GetLoginArt(LGN_CTRL_GROUP + 15, LGN_ART_UP));
        Assert::AreEqual(81, GetLoginArt(LGN_CTRL_SERVER + 14, LGN_ART_UP));
        Assert::AreEqual(0, GetLoginArt(LGN_CTRL_ACCOUNT, LGN_ART_UP));
        Assert::AreEqual(0, GetLoginArt(LGN_CTRL_ENTER, 4));
        Assert::AreEqual(1, GetLoginArtTop(194));
        Assert::AreEqual(0, GetLoginArtTop(196));
        Assert::IsTrue(IsLoginArtTurned(LGN_CTRL_PAGE_LEFT) && !IsLoginArtTurned(LGN_CTRL_PAGE_RIGHT));
        int w = 0, h = 0;
        Assert::IsTrue(GetLoginArtSize(LGN_ART_BAR, w, h) && w == 186 && h == 8);
        Assert::IsTrue(GetLoginArtSize(183, w, h) && w == 34 && h == 28);
        Assert::IsFalse(GetLoginArtSize(250, w, h));
        Assert::AreEqual(91, GetLoginSlotSprite(LGN_CTRL_GROUP));
        Assert::AreEqual(86, GetLoginSlotSprite(LGN_CTRL_SERVER + 3));
        Assert::AreEqual(0, GetLoginSlotSprite(LGN_CTRL_ENTER));
    }

    TEST_METHOD(ThePanelsPicturesAtTheirRestingFrames)
    {
        CLoginArtPart part[2];
        Assert::AreEqual(1, GetLoginPanelArt(LGN_PANEL_GROUP, part, 2));
        Assert::AreEqual(250, part[0].nArt);
        Assert::IsTrue(part[0].pt.x == 395 && part[0].pt.y == 80 && IsRectEmpty(&part[0].rcSrc));
        Assert::AreEqual(2, GetLoginPanelArt(LGN_PANEL_SERVER, part, 2));
        Assert::IsTrue(part[0].nArt == 254 && part[0].pt.x == 334 && part[0].pt.y == 100);
        Assert::IsTrue(part[1].nArt == 253 && part[1].pt.x == 331 && part[1].pt.y == 137);
        Assert::IsTrue(CRect(0, 44, 358, 600) == CRect(part[1].rcSrc));
        Assert::AreEqual(2, GetLoginPanelArt(LGN_PANEL_ACCOUNT, part, 2));
        Assert::IsTrue(part[0].nArt == 257 && part[0].pt.x == 334 && part[0].pt.y == 276);
        Assert::IsTrue(CRect(0, 0, 314, 133) == CRect(part[0].rcSrc));
        Assert::IsTrue(part[1].pt.x == 334 && part[1].pt.y == 409);
        Assert::IsTrue(CRect(0, 162, 314, 242) == CRect(part[1].rcSrc));
        Assert::AreEqual(1, GetLoginPanelArt(LGN_PANEL_ACCOUNT, part, 1));
        Assert::AreEqual(0, GetLoginPanelArt(LGN_PANEL_NONE, part, 2));
        Assert::AreEqual(2, GetLoginSlotParts(LGN_CTRL_GROUP, part, 2));
        Assert::IsTrue(part[0].pt.x == 404 && part[0].pt.y == 84 && CRect(0, 0, 155, 36) == CRect(part[0].rcSrc));
        Assert::IsTrue(part[1].pt.x == 559 && part[1].pt.y == 84 && CRect(293, 0, 345, 36) == CRect(part[1].rcSrc));
        Assert::AreEqual(1, GetLoginSlotParts(LGN_CTRL_SERVER, part, 2));
        Assert::IsTrue(IsRectEmpty(&part[0].rcSrc) != FALSE);
        Assert::AreEqual(0, GetLoginSlotParts(LGN_CTRL_ENTER, part, 2));
    }

    TEST_METHOD(TheSlotsFramesPlatesAndNames)
    {
        Assert::AreEqual(25, GetLoginSlotFrame(FALSE, 100000));
        Assert::AreEqual(2, GetLoginSlotFrame(TRUE, 0));
        Assert::AreEqual(3, GetLoginSlotFrame(TRUE, 42));
        Assert::AreEqual(10, GetLoginSlotFrame(TRUE, 100000));
        Assert::AreEqual(11, GetLoginSlotFrame(FALSE, 0));
        Assert::AreEqual(19, GetLoginSlotFrame(FALSE, 334));
        Assert::AreEqual(25, GetLoginSlotFrame(FALSE, 584));
        int nAlpha = -1;
        Assert::AreEqual((int)LGN_SLOT_NONE, GetLoginSlotPlate(1, nAlpha));
        Assert::AreEqual(0, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_COMPUTED, GetLoginSlotPlate(2, nAlpha));
        Assert::AreEqual(255, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_COMPUTED, GetLoginSlotPlate(9, nAlpha));
        Assert::AreEqual((int)LGN_SLOT_ALPHA, GetLoginSlotPlate(10, nAlpha));
        Assert::AreEqual(255, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_ALPHA, GetLoginSlotPlate(11, nAlpha));
        Assert::AreEqual(238, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_ALPHA, GetLoginSlotPlate(19, nAlpha));
        Assert::AreEqual(101, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_ALPHA, GetLoginSlotPlate(24, nAlpha));
        Assert::AreEqual(16, nAlpha);
        Assert::AreEqual((int)LGN_SLOT_NONE, GetLoginSlotPlate(25, nAlpha));
        Assert::AreEqual((DWORD)0xFBDB5C, GetLoginSlotNameColor(1, 0xFBDB5C));
        Assert::AreEqual((DWORD)0xFBDF6D, GetLoginSlotNameColor(2, 0xFBDB5C));
        Assert::AreEqual((DWORD)0xFFFFFF, GetLoginSlotNameColor(10, 0xFBDB5C));
        Assert::AreEqual((DWORD)0xFBDD66, GetLoginSlotNameColor(24, 0xFBDB5C));
        Assert::AreEqual((DWORD)0xFBDB5C, GetLoginSlotNameColor(25, 0xFBDB5C));
        Assert::AreEqual((DWORD)0xFEFEFE, GetLoginSlotNameColor(9, 0xFFFFFF));
    }

    TEST_METHOD(TheBarTrackAroundItsHole)
    {
        RECT rcDest, rcSrc;
        int nArea = 0;
        CRect rcOutline(0, 0, 330, 6), rcHole(2, 1, 326, 5), rcPicture(0, 0, 186, 8), rcIn;
        for (int nPart = 0; nPart < 4; nPart++)
        {
            Assert::IsTrue(GetLoginBarTrackPart(nPart, rcDest, rcSrc) != FALSE);
            CRect rcD(rcDest), rcS(rcSrc);
            Assert::IsTrue(rcIn.IntersectRect(rcD, rcOutline) && rcIn == rcD);
            Assert::IsFalse(rcIn.IntersectRect(rcD, rcHole) != FALSE);
            Assert::IsTrue(rcIn.IntersectRect(rcS, rcPicture) && rcIn == rcS);
            nArea += rcD.Width() * rcD.Height();
        }
        Assert::AreEqual(330 * 6 - 324 * 4, nArea);
        Assert::IsTrue(GetLoginBarTrackPart(0, rcDest, rcSrc) != FALSE);
        Assert::IsTrue(CRect(1, 1, 185, 2) == CRect(rcSrc));
        Assert::IsFalse(GetLoginBarTrackPart(4, rcDest, rcSrc) != FALSE);
    }
};

static double s_dKbRandom[32];
static int s_nKbRandom = 0;
static double KbRandom() { return s_dKbRandom[s_nKbRandom++ % 32]; }
static void SetKbRandom(double d) { for (int i = 0; i < 32; i++) s_dKbRandom[i] = d; s_nKbRandom = 0; }

static POINT KbCentre(const RECT& rc) { POINT pt = { (rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2 }; return pt; }

TEST_CLASS(ClientLoginSoftKeyboard)
{
public:
    TEST_METHOD(TheKeyboardIsMadeClosed)
    {
        CLoginSoftKeyboard kb;
        Assert::IsFalse(kb.IsVisible() != FALSE);
        Assert::IsFalse(kb.IsLocked() != FALSE);
        Assert::AreEqual("[小写]", kb.GetCaseText());
        POINT pt = { 300, 600 };
        Assert::AreEqual((int)LGN_KB_NONE, kb.HitTest(pt));
        const char* setOther[13] = { ".", "_", "-", "0", "9", "8", "7", "6", "5", "4", "3", "2", "1" };
        Assert::AreEqual((size_t)13, kb.GetOtherData().size());
        for (int i = 0; i < 13; i++)
            Assert::AreEqual(setOther[i], kb.GetOtherData()[i].c_str());
    }

    TEST_METHOD(TheLettersAndTheirCase)
    {
        Assert::AreEqual("z", GetLoginLetterKey(0, FALSE).c_str());
        Assert::AreEqual("a", GetLoginLetterKey(25, FALSE).c_str());
        Assert::AreEqual("Z", GetLoginLetterKey(0, TRUE).c_str());
        Assert::AreEqual("M", GetLoginLetterKey(13, TRUE).c_str());
        Assert::AreEqual("", GetLoginLetterKey(26, TRUE).c_str());
        CLoginSoftKeyboard kb;
        std::string strKey;
        Assert::AreEqual((int)LGN_KB_DO_CLICK, kb.Release(LGN_KB_LETTER + 0, strKey));
        Assert::AreEqual("z", strKey.c_str());
        Assert::AreEqual("z", kb.GetKeyText(LGN_KB_LETTER + 0).c_str());
        kb.Press(LGN_KB_LOCK, 0, 0);
        Assert::AreEqual(3, kb.GetFrame(LGN_KB_LOCK));
        Assert::AreEqual((int)LGN_KB_DO_NONE, kb.Release(LGN_KB_LOCK, strKey));
        Assert::IsTrue(kb.IsLocked() != FALSE);
        Assert::AreEqual(2, kb.GetFrame(LGN_KB_LOCK));
        Assert::AreEqual("[大写]", kb.GetCaseText());
        kb.Release(LGN_KB_LETTER + 25, strKey);
        Assert::AreEqual("A", strKey.c_str());
        kb.RollOut(LGN_KB_LOCK);
        Assert::AreEqual(2, kb.GetFrame(LGN_KB_LOCK));
        kb.Release(LGN_KB_LOCK, strKey);
        Assert::AreEqual(1, kb.GetFrame(LGN_KB_LOCK));
        kb.RollOver(LGN_KB_LOCK);
        Assert::AreEqual(2, kb.GetFrame(LGN_KB_LOCK));
    }

    TEST_METHOD(TheShuffle)
    {
        std::vector<std::string> set;
        const char* setIn[4] = { "a", "b", "c", "d" };
        for (int i = 0; i < 4; i++) set.push_back(setIn[i]);
        SetKbRandom(0);
        std::vector<std::string> mix = MixLoginKeyData(set, KbRandom);
        Assert::IsTrue(set.empty());
        Assert::AreEqual("abcd", (mix[0] + mix[1] + mix[2] + mix[3]).c_str());
        for (int i = 0; i < 4; i++) set.push_back(setIn[i]);
        SetKbRandom(0.999);
        mix = MixLoginKeyData(set, KbRandom);
        Assert::AreEqual("dcba", (mix[0] + mix[1] + mix[2] + mix[3]).c_str());
        for (int i = 0; i < 4; i++) set.push_back(setIn[i]);
        s_dKbRandom[0] = 0.5; s_dKbRandom[1] = 0.1; s_dKbRandom[2] = 0.9; s_dKbRandom[3] = 0; s_nKbRandom = 0;
        mix = MixLoginKeyData(set, KbRandom);
        Assert::AreEqual("cadb", (mix[0] + mix[1] + mix[2] + mix[3]).c_str());
    }

    TEST_METHOD(TheLayoutInitPosComputes)
    {
        CLoginSoftKeyboard kb;
        kb.SetInitPos(310, -156);
        SetKbRandom(0);
        kb.Show(KbRandom);
        Assert::AreEqual(15, s_nKbRandom);
        Assert::IsTrue(kb.IsVisible() != FALSE);
        Assert::AreEqual(175.0, kb.GetMaxSize());
        Assert::AreEqual(310.0, kb.GetX());
        Assert::AreEqual(-156.0, kb.GetY());
        double x = 0, y = 0;
        kb.GetKeyPos(LGN_KB_LETTER + 5, x, y);
        Assert::AreEqual(48.75, x);
        Assert::AreEqual(43.75, y);
        kb.GetKeyPos(LGN_KB_LETTER + 25, x, y);
        Assert::AreEqual(48.75, x);
        Assert::AreEqual(262.5, y);
        kb.GetKeyPos(LGN_KB_LOCK, x, y);
        Assert::AreEqual(92.5, x);
        Assert::AreEqual(262.5, y);
        kb.GetKeyPos(LGN_KB_BACKSPACE, x, y);
        Assert::AreEqual(136.25, x);
        Assert::AreEqual(262.5, y);
        kb.GetKeyPos(LGN_KB_OTHER + 12, x, y);
        Assert::AreEqual(70.0, x);
        Assert::AreEqual(391.5, y);
        kb.GetKeyPos(LGN_KB_ENTER, x, y);
        Assert::AreEqual(110.0, x);
        Assert::AreEqual(389.5, y);
        RECT rc;
        Assert::IsTrue(kb.GetPartRect(LGN_KB_LETTER + 0, rc) != FALSE);
        Assert::IsTrue(CRect(662, 192, 709, 238) == CRect(rc));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_LETTER_BG, rc) != FALSE);
        Assert::IsTrue(CRect(652, 184, 847, 505) == CRect(rc));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_OTHER_BG, rc) != FALSE);
        Assert::IsTrue(CRect(652, 506, 847, 635) == CRect(rc));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_TOP_BG, rc) != FALSE);
        Assert::IsTrue(CRect(652, 148, 847, 183) == CRect(rc));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_EXIT, rc) != FALSE);
        Assert::IsTrue(CRect(814, 151, 842, 181) == CRect(rc));
        kb.GetBorder(rc);
        Assert::IsTrue(CRect(649, 145, 849, 637) == CRect(rc));
        SetKbRandom(0.5);
        kb.Show(KbRandom);
        Assert::AreEqual(205.0, kb.GetMaxSize());
        Assert::AreEqual(360.0, kb.GetX());
    }

    TEST_METHOD(TheHitAreas)
    {
        CLoginSoftKeyboard kb;
        kb.SetInitPos(310, -156);
        SetKbRandom(0);
        kb.Show(KbRandom);
        RECT rc;
        Assert::IsTrue(kb.GetHitRect(LGN_KB_LETTER + 0, rc) != FALSE);
        Assert::AreEqual((int)(LGN_KB_LETTER + 0), kb.HitTest(KbCentre(rc)));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_LETTER + 0, rc) != FALSE);
        POINT pt = { rc.right - 3, rc.bottom - 3 };
        Assert::AreEqual((int)LGN_KB_LETTER_BG, kb.HitTest(pt));
        Assert::IsTrue(kb.GetHitRect(LGN_KB_ENTER, rc) != FALSE);
        Assert::AreEqual((int)LGN_KB_ENTER, kb.HitTest(KbCentre(rc)));
        Assert::IsTrue(kb.GetPartRect(LGN_KB_EXIT, rc) != FALSE);
        Assert::AreEqual((int)LGN_KB_EXIT, kb.HitTest(KbCentre(rc)));
        kb.Close();
        Assert::AreEqual((int)LGN_KB_NONE, kb.HitTest(KbCentre(rc)));
    }

    TEST_METHOD(TheHandlers)
    {
        CLoginSoftKeyboard kb;
        std::string strKey;
        Assert::AreEqual((int)LGN_KB_DO_CLICK, kb.Release(LGN_KB_BACKSPACE, strKey));
        Assert::AreEqual("backspace", strKey.c_str());
        Assert::AreEqual((int)LGN_KB_DO_CLICK, kb.Release(LGN_KB_ENTER, strKey));
        Assert::AreEqual("enter", strKey.c_str());
        Assert::AreEqual((int)LGN_KB_DO_CLICK, kb.Release(LGN_KB_OTHER + 3, strKey));
        Assert::AreEqual("0", strKey.c_str());
        Assert::AreEqual((int)LGN_KB_DO_CLOSE, kb.Release(LGN_KB_EXIT, strKey));
        Assert::AreEqual(2, kb.GetFrame(LGN_KB_EXIT));
        Assert::AreEqual(10, kb.GetArt(LGN_KB_EXIT));
        Assert::AreEqual((int)LGN_KB_DO_DRAG_OVER, kb.Release(LGN_KB_TOP_BG, strKey));
        Assert::AreEqual((DWORD)0x86A78C, kb.GetKeyColor(LGN_KB_LETTER + 4));
        kb.RollOver(LGN_KB_LETTER + 4);
        Assert::AreEqual((DWORD)0xFF6600, kb.GetKeyColor(LGN_KB_LETTER + 4));
        kb.Press(LGN_KB_LETTER + 4, 0, 0);
        Assert::AreEqual(23, kb.GetArt(LGN_KB_LETTER + 4));
        kb.DragOut(LGN_KB_LETTER + 4);
        Assert::AreEqual(17, kb.GetArt(LGN_KB_LETTER + 4));
        Assert::AreEqual((DWORD)0x86A78C, kb.GetKeyColor(LGN_KB_LETTER + 4));
        kb.RollOver(LGN_KB_BACKSPACE);
        Assert::AreEqual((DWORD)0xDD4D0F, kb.GetArrowColor());
        kb.Press(LGN_KB_BACKSPACE, 0, 0);
        Assert::AreEqual(23, kb.GetArt(LGN_KB_BACKSPACE));
        Assert::AreEqual((DWORD)0x86A78C, kb.GetArrowColor());
    }

    TEST_METHOD(TheDragBounds)
    {
        CLoginSoftKeyboard kb;
        kb.SetInitPos(310, -156);
        SetKbRandom(0);
        kb.Show(KbRandom);
        RECT rc;
        kb.GetPartRect(LGN_KB_LETTER_BG, rc);
        POINT pt = KbCentre(rc);
        kb.Press(LGN_KB_LETTER_BG, pt.x, pt.y);
        Assert::IsTrue(kb.IsDragging() != FALSE);
        Assert::AreEqual(310.0, kb.GetX(), 1e-3);
        Assert::AreEqual(-156.0, kb.GetY(), 1e-3);
        kb.Drag(pt.x - 100.0, pt.y + 50.0);
        Assert::AreEqual(210.0, kb.GetX(), 1e-3);
        Assert::AreEqual(-106.0, kb.GetY(), 1e-3);
        kb.Drag(pt.x - 1000.0, pt.y + 1000.0);
        Assert::AreEqual(-150.0, kb.GetX());
        Assert::AreEqual(-60.0, kb.GetY());
        kb.Drag(pt.x + 5000.0, pt.y - 5000.0);
        Assert::AreEqual(550.0, kb.GetX());
        Assert::AreEqual(-250.0, kb.GetY());
        kb.ReleaseDrag();
        Assert::IsFalse(kb.IsDragging() != FALSE);
        kb.Drag(pt.x, pt.y);
        Assert::AreEqual(550.0, kb.GetX());
        kb.Create();
        Assert::IsFalse(kb.IsVisible() != FALSE);
        Assert::AreEqual(".", kb.GetOtherData()[0].c_str());
    }

    TEST_METHOD(TheKeyStringXorsTheAccount)
    {
        Assert::AreEqual("a", GetLoginKeyboardString("a", 1, "abc", 1).c_str());
        Assert::AreEqual("a", GetLoginKeyboardString("a", 2, "", 1).c_str());
        Assert::AreEqual("\x03", GetLoginKeyboardString("a", 2, "abc", 1).c_str());
        Assert::AreEqual("\x03", GetLoginKeyboardString("a", 0, "abc", 1).c_str());
        Assert::AreEqual("zero", GetLoginKeyboardString("a", 2, "abc", 3).c_str());
        Assert::AreEqual("\x02", GetLoginKeyboardString("a", 2, "abc", 5).c_str());
        Assert::AreEqual("#", GetLoginKeyboardString("A", 2, "b", 0).c_str());
    }

    TEST_METHOD(TheKeyStringAsTheExeTakesIt)
    {
        const char* pszAccount = "player1";
        const char* setKey[6] = { "q", "Z", "7", "_", ".", "-" };
        for (int nStart = 0; nStart < 12; nStart++)
        {
            for (int k = 0; k < 6; k++)
            {
                std::string str = GetLoginKeyboardString(setKey[k], 2, pszAccount, nStart);
                int nIndex = nStart < 7 ? nStart : nStart % 7;
                if (setKey[k][0] == pszAccount[nIndex])
                {
                    Assert::AreEqual("zero", str.c_str());
                    continue;
                }
                Assert::AreEqual((size_t)1, str.size());
                Assert::AreEqual((int)(unsigned char)setKey[k][0], (int)((unsigned char)str[0] ^ (unsigned char)pszAccount[nIndex]));
            }
        }
        Assert::AreEqual((int)'z', (int)GetLoginKeyboardString("p", 2, pszAccount, 0)[0]);
        double dNaN = 0;
        ParseLoginNumber("", dNaN);
        Assert::AreEqual("\x02", GetLoginKeyboardString("r", 2, pszAccount, dNaN).c_str());
    }
};
