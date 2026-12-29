#include "stdafx.h"
#include "RoleRegistData.h"
#include "CppUnitTest.h"
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static const char* RoleRegistFixture(char* buf, size_t cb, const char* name)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\roleregist\\") + strlen(name) + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\roleregist\\");
    strcat(buf, name);
    return buf;
}

TEST_CLASS(ClientRoleRegistData)
{
public:
    TEST_METHOD(TheIniIsReadAsTheMovieReadIt)
    {
        char path[MAX_PATH];
        CSelectPlayIni ini;
        Assert::IsTrue(ini.Load(RoleRegistFixture(path, sizeof(path), "selectplay.ini")) != FALSE);
        Assert::AreEqual("$Mage text one.", ini.m_szMetierIntro[0]);
        Assert::AreEqual("$Paladin text three.$Second line.", ini.m_szMetierIntro[2]);
        Assert::AreEqual((DWORD)0xFFFF00, ini.m_fontIntro.dwColor);
        Assert::AreEqual("SimSun", ini.m_fontIntro.szFont);
        Assert::AreEqual(13, ini.m_fontIntro.nSize);
        Assert::AreEqual(3, ini.m_fontIntro.nLeading);
        Assert::AreEqual(12, ini.m_fontInfo.nSize);
        Assert::AreEqual(0, ini.m_fontInfo.nLeading);
        Assert::AreEqual((DWORD)0xFFFF33, ini.m_fontName.dwColor);
        Assert::AreEqual(14, ini.m_fontName.nSize);
        Assert::AreEqual((DWORD)0x123456, ini.m_fontAffirm.dwColor);
        Assert::AreEqual("Creating the character.", ini.m_szAffirmTitle);
        Assert::AreEqual((DWORD)0xABCDEF, ini.m_fontAffirmInfo.dwColor);
        Assert::AreEqual(11, ini.m_fontAffirmInfo.nSize);
        Assert::AreEqual((DWORD)0x00FF00, ini.m_fontError.dwColor);
        Assert::AreEqual("Exit the game", ini.m_szExitText);
        Assert::AreEqual((DWORD)0xFF0000, ini.m_fontExit.dwColor);
        Assert::AreEqual(15, ini.m_fontExit.nSize);
        Assert::AreEqual("Create it?", ini.m_szReadyText);
        Assert::AreEqual((DWORD)0x0000FF, ini.m_fontReady.dwColor);
        Assert::AreEqual("over.mp3", ini.m_szSound[CSelectPlayIni::SOUND_ROLLOVER]);
        Assert::AreEqual("press.mp3", ini.m_szSound[CSelectPlayIni::SOUND_PRESSBUT]);
        Assert::AreEqual("panel.mp3", ini.m_szSound[CSelectPlayIni::SOUND_PROPERTYPL]);
        Assert::AreEqual("", ini.m_szSound[CSelectPlayIni::SOUND_PROPERTYRI]);
        Assert::AreEqual("error.mp3", ini.m_szSound[CSelectPlayIni::SOUND_ERRORPLUS]);
        Assert::AreEqual("exit.mp3", ini.m_szSound[CSelectPlayIni::SOUND_EXITPLUS]);
        Assert::AreEqual("", ini.m_szSound[CSelectPlayIni::SOUND_READYPLUS]);
        Assert::AreEqual("cr_click.mp3", ini.m_szSound[CSelectPlayIni::SOUND_CRBNTPB]);
        Assert::AreEqual("exno_on.mp3", ini.m_szSound[CSelectPlayIni::SOUND_EXNOBNTRO]);
        Assert::AreEqual("", ini.m_szSound[CSelectPlayIni::SOUND_READYNOR]);
        Assert::AreEqual("ReadyOKP", CSelectPlayIni::GetSoundKey(CSelectPlayIni::SOUND_READYOKP));
        Assert::IsNull(CSelectPlayIni::GetSoundKey(CSelectPlayIni::SOUND_AMOUNT));
        Assert::IsNull(CSelectPlayIni::GetSoundKey(-1));
        Assert::AreEqual("160001.jpg", ini.m_szChar[0]);
        Assert::AreEqual("150001", ini.m_szCharID[0]);
        Assert::AreEqual("170002", ini.m_szCharID[5]);
        Assert::AreEqual("10001.jpg|20001.jpg|30001.jpg", ini.m_szPList[0]);
        Assert::AreEqual("10002|00002", ini.m_szIndex[1]);
    }

    TEST_METHOD(AFileWithoutPortraitsIsNotTaken)
    {
        char path[MAX_PATH];
        CSelectPlayIni ini;
        Assert::IsFalse(ini.Load(RoleRegistFixture(path, sizeof(path), "gui_151.ini")) != FALSE);
        Assert::AreEqual("", ini.m_szChar[0]);
        Assert::AreEqual((DWORD)0xFFFFFF, ini.m_fontIntro.dwColor);
        Assert::AreEqual(12, ini.m_fontIntro.nSize);
        Assert::IsFalse(ini.Load(NULL) != FALSE);
    }

    TEST_METHOD(TheColourIsTheNumberOfItsText)
    {
        Assert::AreEqual((DWORD)0xFFFF00, ParseRegistColor("0xFFFF00", 7));
        Assert::AreEqual((DWORD)0xFFFF33, ParseRegistColor("FFFF33", 7));
        Assert::AreEqual((DWORD)0x345678, ParseRegistColor("0x12345678", 7));
        Assert::AreEqual((DWORD)7, ParseRegistColor("", 7));
        Assert::AreEqual((DWORD)7, ParseRegistColor("zz", 7));
        Assert::AreEqual((DWORD)7, ParseRegistColor(NULL, 7));
    }

    TEST_METHOD(TheClassTables)
    {
        const int nChar[7] = { 0, 1, 4, 3, 6, 2, 5 };
        const int nSex[7] = { 0, 1, 2, 1, 2, 1, 2 };
        const int nMetier[7] = { 0, 1, 1, 2, 2, 3, 3 };
        const char* pszClass[7] = { "", "Mage", "Mage", "Warrior", "Warrior", "Paladin", "Paladin" };
        const char* pszSex[7] = { "", "Male", "Female", "Male", "Female", "Male", "Female" };
        const char* pszPanel[7] = { NULL, "Image24", "Image24", "Image25", "Image25", "Image26", "Image26" };
        for (int n = 0; n <= 6; n++)
        {
            Assert::AreEqual(nChar[n], GetRegistCharIndex(n));
            Assert::AreEqual(nSex[n], GetRegistSex(n));
            Assert::AreEqual(nMetier[n], GetRegistMetier(n));
            Assert::AreEqual(pszClass[n], GetRegistClassText(n));
            Assert::AreEqual(pszSex[n], GetRegistSexText(n));
            if (pszPanel[n] == NULL)
                Assert::IsNull(GetRegistClassPanel(n));
            else
                Assert::AreEqual(pszPanel[n], GetRegistClassPanel(n));
        }
        Assert::AreEqual(0, GetRegistCharIndex(7));
        Assert::AreEqual(0, GetRegistSex(-1));
        Assert::IsNull(GetRegistClassPanel(7));
    }

    TEST_METHOD(ThePortraitsAndTheLookForEachClassAndSex)
    {
        char path[MAX_PATH];
        CSelectPlayIni ini;
        Assert::IsTrue(ini.Load(RoleRegistFixture(path, sizeof(path), "selectplay.ini")) != FALSE);
        const char* pszOwnFile[7] = { "", "160001.jpg", "160002.jpg", "180001.jpg", "180002.jpg", "170001.jpg", "170002.jpg" };
        const char* pszOwnID[7] = { "", "150001", "150002", "170001", "170002", "160001", "160002" };
        for (int n = 1; n <= 6; n++)
        {
            std::vector<std::string> setFile, setID;
            Assert::IsTrue(GetRegistPortraits(ini, n, setFile, setID) != FALSE);
            BOOL bMale = (n % 2) == 1;
            Assert::AreEqual((size_t)(bMale ? 4 : 3), setFile.size());
            Assert::AreEqual(setFile.size(), setID.size());
            Assert::AreEqual(std::string(pszOwnFile[n]), setFile[0]);
            Assert::AreEqual(pszOwnID[n], GetRegistLook(setID, 0));
            Assert::AreEqual(std::string(bMale ? "10001.jpg" : "20002.jpg"), setFile[1]);
            Assert::AreEqual(bMale ? "00001" : "10002", GetRegistLook(setID, 1));
            Assert::AreEqual(bMale ? "10001" : "00002", GetRegistLook(setID, 2));
            Assert::AreEqual("", GetRegistLook(setID, (int)setID.size()));
            Assert::AreEqual("", GetRegistLook(setID, -1));
            for (size_t i = 0; i < setFile.size(); i++)
            {
                char szTitle[64], szDecoded[64];
                Assert::IsTrue(GetRegistFaceTitle(setFile[i].c_str(), szTitle, sizeof(szTitle)) != FALSE);
                int nLook = atoi(setID[i].c_str());
                sprintf(szDecoded, "Face%d", (nLook / 10000 % 1000 + 1) * 10000 + nLook % 1000);
                Assert::AreEqual(szDecoded, szTitle);
                Assert::AreEqual(bMale ? 1 : 2, nLook % 10);
            }
        }
        std::vector<std::string> setFile(1, "x"), setID(1, "y");
        Assert::IsFalse(GetRegistPortraits(ini, 0, setFile, setID) != FALSE);
        Assert::AreEqual((size_t)0, setFile.size());
        Assert::IsFalse(GetRegistPortraits(ini, 7, setFile, setID) != FALSE);
    }

    TEST_METHOD(TheFaceTitle)
    {
        char szTitle[16];
        Assert::IsTrue(GetRegistFaceTitle("160001.jpg", szTitle, sizeof(szTitle)) != FALSE);
        Assert::AreEqual("Face160001", szTitle);
        Assert::IsTrue(GetRegistFaceTitle("10002", szTitle, sizeof(szTitle)) != FALSE);
        Assert::AreEqual("Face10002", szTitle);
        Assert::IsFalse(GetRegistFaceTitle("", szTitle, sizeof(szTitle)) != FALSE);
        Assert::AreEqual("", szTitle);
        Assert::IsFalse(GetRegistFaceTitle(".jpg", szTitle, sizeof(szTitle)) != FALSE);
        Assert::IsFalse(GetRegistFaceTitle("123456789012.jpg", szTitle, sizeof(szTitle)) != FALSE);
        Assert::IsFalse(GetRegistFaceTitle(NULL, szTitle, sizeof(szTitle)) != FALSE);
    }

    TEST_METHOD(TheStretchedFramesPictures)
    {
        int nWidth = -1, nHeight = -1;
        Assert::IsTrue(GetStretchArtExtent("PublicBG01", nWidth, nHeight) != FALSE);
        Assert::AreEqual(284, nWidth); Assert::AreEqual(425, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicBG02", nWidth, nHeight) != FALSE);
        Assert::AreEqual(260, nWidth); Assert::AreEqual(215, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicInfoBG03", nWidth, nHeight) != FALSE);
        Assert::AreEqual(311, nWidth); Assert::AreEqual(155, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicInfoBG02", nWidth, nHeight) != FALSE);
        Assert::AreEqual(214, nWidth); Assert::AreEqual(155, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicSashName", nWidth, nHeight) != FALSE);
        Assert::AreEqual(109, nWidth); Assert::AreEqual(20, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicConfirm", nWidth, nHeight) != FALSE);
        Assert::AreEqual(53, nWidth); Assert::AreEqual(19, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicCancel", nWidth, nHeight) != FALSE);
        Assert::AreEqual(53, nWidth); Assert::AreEqual(19, nHeight);
        Assert::IsTrue(GetStretchArtExtent("ExitLoginBtn", nWidth, nHeight) != FALSE);
        Assert::AreEqual(66, nWidth); Assert::AreEqual(19, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicPushBtn", nWidth, nHeight) != FALSE);
        Assert::AreEqual(12, nWidth); Assert::AreEqual(14, nHeight);
        Assert::IsTrue(GetStretchArtExtent("Progress600", nWidth, nHeight) != FALSE);
        Assert::AreEqual(121, nWidth); Assert::AreEqual(6, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicBtnPageD", nWidth, nHeight) != FALSE);
        Assert::AreEqual(23, nWidth); Assert::AreEqual(16, nHeight);
        Assert::IsTrue(GetStretchArtExtent("PublicBtnClose", nWidth, nHeight) != FALSE);
        Assert::AreEqual(18, nWidth); Assert::AreEqual(18, nHeight);
        Assert::IsFalse(GetStretchArtExtent("PublicBtnPageL", nWidth, nHeight) != FALSE);
        Assert::AreEqual(0, nWidth); Assert::AreEqual(0, nHeight);
        Assert::IsFalse(GetStretchArtExtent("publicbg01", nWidth, nHeight) != FALSE);
        Assert::IsFalse(GetStretchArtExtent(NULL, nWidth, nHeight) != FALSE);
    }

    TEST_METHOD(ThePortraitsArePagedAround)
    {
        Assert::AreEqual(3, PageRegistPortrait(0, 4, FALSE));
        Assert::AreEqual(1, PageRegistPortrait(2, 4, FALSE));
        Assert::AreEqual(1, PageRegistPortrait(0, 4, TRUE));
        Assert::AreEqual(0, PageRegistPortrait(3, 4, TRUE));
        Assert::AreEqual(0, PageRegistPortrait(0, 1, TRUE));
        Assert::AreEqual(0, PageRegistPortrait(0, 1, FALSE));
        Assert::AreEqual(0, PageRegistPortrait(0, 0, TRUE));
    }

    TEST_METHOD(TheNameIsFifteenBytes)
    {
        Assert::AreEqual(15, (int)RRS_NAME_LIMIT);
        char szName[64];
        strcpy(szName, "Hero_0123456789");
        Assert::AreEqual(15, ClipRegistName(szName));
        Assert::AreEqual("Hero_0123456789", szName);
        strcpy(szName, "Hero_01234567890");
        Assert::AreEqual(15, ClipRegistName(szName));
        Assert::AreEqual("Hero_0123456789", szName);
        strcpy(szName, "\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7");
        Assert::AreEqual(14, ClipRegistName(szName));
        Assert::AreEqual("\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA", szName);
        strcpy(szName, "a\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA\xC1\xB7\xB4\xFA");
        Assert::AreEqual(15, ClipRegistName(szName));
        strcpy(szName, "");
        Assert::AreEqual(0, ClipRegistName(szName));
        Assert::AreEqual(0, ClipRegistName(NULL));
    }

    TEST_METHOD(AFieldWithoutWrapIsCutAtItsWidth)
    {
        std::vector<std::string> setLine;
        Assert::AreEqual(2, SplitRegistField("Error: your name contains forbidden words.\nPlease try another name!", 25, 3, setLine));
        Assert::AreEqual(std::string("Error: your name contains"), setLine[0]);
        Assert::AreEqual(std::string("Please try another name!"), setLine[1]);
        Assert::AreEqual(1, SplitRegistField("Invalid name", 25, 3, setLine));
        Assert::AreEqual(std::string("Invalid name"), setLine[0]);
        Assert::AreEqual(3, SplitRegistField("a\r\n\nb\nc", 25, 3, setLine));
        Assert::AreEqual(std::string(""), setLine[1]);
        Assert::AreEqual(std::string("b"), setLine[2]);
        Assert::AreEqual(1, SplitRegistField("ab\xB4\xFA" "c", 3, 3, setLine));
        Assert::AreEqual(std::string("ab"), setLine[0]);
        Assert::AreEqual(0, SplitRegistField("", 25, 3, setLine));
        Assert::AreEqual(0, SplitRegistField(NULL, 25, 3, setLine));
        Assert::AreEqual(0, SplitRegistField("abc", 0, 3, setLine));
    }

    TEST_METHOD(TheIntroductionIsWrapped)
    {
        std::vector<std::string> setLine;
        Assert::AreEqual(1, WrapRegistText("$Mage text one.", 32, setLine));
        Assert::AreEqual(std::string("Mage text one."), setLine[0]);
        Assert::AreEqual(2, WrapRegistText("$Paladin text three.$Second line.", 32, setLine));
        Assert::AreEqual(std::string("Second line."), setLine[1]);
        Assert::AreEqual(3, WrapRegistText("aaa bbb ccc ddd eee", 8, setLine));
        Assert::AreEqual(std::string("aaa bbb"), setLine[0]);
        Assert::AreEqual(std::string("ccc ddd"), setLine[1]);
        Assert::AreEqual(std::string("eee"), setLine[2]);
        Assert::AreEqual(2, WrapRegistText("abcdefghij", 6, setLine));
        Assert::AreEqual(std::string("abcdef"), setLine[0]);
        Assert::AreEqual(std::string("ghij"), setLine[1]);
        Assert::AreEqual(3, WrapRegistText("\xB4\xFA\xC1\xB7\xB4\xFA", 3, setLine));
        Assert::AreEqual(std::string("\xB4\xFA"), setLine[0]);
        Assert::AreEqual(0, WrapRegistText("", 8, setLine));
        Assert::AreEqual(0, WrapRegistText(NULL, 8, setLine));
        Assert::AreEqual(0, WrapRegistText("abc", 0, setLine));
    }

    TEST_METHOD(TheLayoutIsGuiIniSections151)
    {
        char path[MAX_PATH];
        CRoleRegistLayout layout;
        Assert::AreEqual(6, layout.Load(RoleRegistFixture(path, sizeof(path), "gui_151.ini")));
        RECT rc;
        Assert::IsTrue(layout.GetRect(1113, rc) != FALSE);
        Assert::IsTrue(CRect(866, 560, 968, 590) == CRect(rc));
        Assert::IsTrue(layout.GetRect(1115, rc) != FALSE);
        Assert::IsTrue(CRect(832, 472, 944, 496) == CRect(rc));
        Assert::IsTrue(layout.GetRect(1611, rc) != FALSE);
        Assert::IsTrue(CRect(790, 80, 920, 206) == CRect(rc));
        Assert::IsTrue(layout.GetRect(1686, rc) != FALSE);
        Assert::IsTrue(CRect(784, 228, 804, 252) == CRect(rc));
        Assert::IsTrue(layout.GetRect(1128, rc) != FALSE);
        Assert::IsTrue(CRect(916, 228, 936, 228) == CRect(rc));
        Assert::IsTrue(layout.GetRect(1116, rc) != FALSE);
        Assert::AreEqual(-1L, rc.left);
        Assert::IsFalse(layout.GetRect(1222, rc) != FALSE);
        Assert::IsTrue(CRect(rc).IsRectEmpty() != FALSE);
        Assert::IsFalse(layout.GetRect(151, rc) != FALSE);
        Assert::AreEqual(0, layout.Load(NULL));
        Assert::IsFalse(layout.GetRect(1113, rc) != FALSE);
        const int nID[18] = { 1113, 1114, 1115, 1116, 1127, 1128, 1129, 1222, 1466, 1467, 1609, 1610, 1611, 1612, 1613, 1614, 1685, 1686 };
        for (int i = 0; i < 18; i++)
            Assert::AreEqual(nID[i], CRoleRegistLayout::GetID(i));
        Assert::AreEqual(0, CRoleRegistLayout::GetID(18));
        Assert::AreEqual(0, CRoleRegistLayout::GetID(-1));
    }

    TEST_METHOD(ThePanelsAreTheMoviesPlaces)
    {
        RECT rc, rcBtn;
        CRoleRegistLayout::GetPanelRect(RRS_PANEL_READY, rc);
        Assert::IsTrue(CRect(367, 300, 657, 440) == CRect(rc));
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_READY, 0, rcBtn);
        Assert::IsTrue(CRect(408, 384, 497, 420) == CRect(rcBtn));
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_READY, 1, rcBtn);
        Assert::IsTrue(CRect(498, 384, 587, 420) == CRect(rcBtn));
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_EXIT, 0, rcBtn);
        Assert::IsTrue(CRect(409, 391, 498, 427) == CRect(rcBtn));
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_ERROR, 0, rcBtn);
        Assert::IsTrue(CRect(455, 429, 544, 465) == CRect(rcBtn));
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_ERROR, 1, rcBtn);
        Assert::IsTrue(CRect(rcBtn).IsRectEmpty() != FALSE);
        CRoleRegistLayout::GetPanelButtonRect(RRS_PANEL_AFFIRM, 0, rcBtn);
        Assert::IsTrue(CRect(rcBtn).IsRectEmpty() != FALSE);
        CRoleRegistLayout::GetPanelRect(RRS_PANEL_NONE, rc);
        Assert::IsTrue(CRect(rc).IsRectEmpty() != FALSE);
        CRect rcStage(0, 0, 1024, 768);
        for (int nPanel = RRS_PANEL_READY; nPanel < RRS_PANEL_AMOUNT; nPanel++)
        {
            CRoleRegistLayout::GetPanelRect(nPanel, rc);
            CRect rcPanel(rc), rcIn;
            Assert::IsTrue(rcIn.IntersectRect(rcPanel, rcStage) && rcIn == rcPanel);
            for (int nButton = 0; nButton < 2; nButton++)
            {
                CRoleRegistLayout::GetPanelButtonRect(nPanel, nButton, rcBtn);
                if (CRect(rcBtn).IsRectEmpty())
                    continue;
                Assert::IsTrue(rcIn.IntersectRect(CRect(rcBtn), rcPanel) && rcIn == CRect(rcBtn));
            }
        }
    }

    static void CheckArt(const CRegistArt& art, const char* pszTitle, int x, int y, int l, int t, int r, int b)
    {
        Assert::AreEqual(pszTitle, art.szTitle);
        Assert::AreEqual(x, art.x);
        Assert::AreEqual(y, art.y);
        Assert::IsTrue(CRect(l, t, r, b) == CRect(art.rcSrc));
    }

    TEST_METHOD(TheMoviesPanelPicturesAtTheirPlaces)
    {
        CRegistArt art;
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_INTRO, art) != FALSE);
        CheckArt(art, "RoleRegist30", 71, 161, 2, 4, 264, 406);
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_STATUS, art) != FALSE);
        CheckArt(art, "RoleRegist28", 341, 160, 3, 5, 225, 408);
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_READY, art) != FALSE);
        CheckArt(art, "RoleRegist79", 357, 197, 0, 0, 290, 299);
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_AFFIRM, art) != FALSE);
        CheckArt(art, "RoleRegist14", 278, 180, 3, 1, 276, 365);
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_ERROR, art) != FALSE);
        CheckArt(art, "RoleRegist50", 372, 230, 0, 0, 290, 299);
        Assert::IsTrue(GetRegistPanelArt(RRS_ART_EXIT, art) != FALSE);
        CheckArt(art, "RoleRegist2", 353, 195, 0, 0, 290, 299);
        Assert::IsFalse(GetRegistPanelArt(RRS_ART_AMOUNT, art) != FALSE);
        Assert::IsFalse(GetRegistPanelArt(-1, art) != FALSE);
    }

    TEST_METHOD(TheMoviesButtonsByStateAndWhereTheyTakeTheMouse)
    {
        CRegistArt art;
        RECT rc;
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_CREATE, RRS_STATE_UP, art) != FALSE);
        CheckArt(art, "RoleRegist24", 696, 667, 0, 0, 120, 35);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_CREATE, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist24_32over", 696, 667, 0, 0, 120, 35);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_CREATE, RRS_STATE_DOWN, art) != FALSE);
        CheckArt(art, "RoleRegist24", 696, 668, 0, 0, 120, 35);
        Assert::IsTrue(GetRegistButtonRect(RRS_BTN_CREATE, rc) != FALSE);
        Assert::IsTrue(CRect(696, 668, 816, 703) == CRect(rc));
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_RESELECT, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist26_34over", 830, 668, 1, 0, 120, 34);
        Assert::IsTrue(GetRegistButtonRect(RRS_BTN_RESELECT, rc) != FALSE);
        Assert::IsTrue(CRect(830, 669, 949, 702) == CRect(rc));
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_FACE_LEFT, RRS_STATE_UP, art) != FALSE);
        CheckArt(art, "RoleRegist46", 396, 378, 0, 0, 25, 26);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_FACE_LEFT, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist46", 394, 378, 0, 0, 25, 26);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_FACE_RIGHT, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist43", 481, 378, 0, 0, 25, 26);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_FACE_RIGHT, RRS_STATE_DOWN, art) != FALSE);
        CheckArt(art, "RoleRegist43", 479, 378, 0, 0, 25, 26);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_READY_OK, RRS_STATE_DOWN, art) != FALSE);
        CheckArt(art, "RoleRegist4_6down", 408, 388, 0, 0, 89, 36);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_READY_NO, RRS_STATE_UP, art) != FALSE);
        CheckArt(art, "RoleRegist7", 500, 388, 0, 0, 89, 36);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_ERROR_OK, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist24_52over", 460, 429, 0, 0, 120, 35);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_EXIT_OK, RRS_STATE_UP, art) != FALSE);
        CheckArt(art, "RoleRegist4", 409, 395, 0, 0, 89, 36);
        Assert::IsTrue(GetRegistButtonArt(RRS_BTN_EXIT_NO, RRS_STATE_OVER, art) != FALSE);
        CheckArt(art, "RoleRegist7_9over", 501, 395, 0, 0, 89, 36);
        Assert::IsFalse(GetRegistButtonArt(RRS_BTN_AMOUNT, RRS_STATE_UP, art) != FALSE);
        Assert::IsFalse(GetRegistButtonArt(RRS_BTN_CREATE, 3, art) != FALSE);
        Assert::IsFalse(GetRegistButtonRect(RRS_BTN_AMOUNT, rc) != FALSE);
        static const int s_nPanelOf[RRS_BTN_AMOUNT] = { -1, -1, -1, -1, RRS_ART_READY, RRS_ART_READY, RRS_ART_ERROR, RRS_ART_EXIT, RRS_ART_EXIT };
        for (int nButton = 0; nButton < RRS_BTN_AMOUNT; nButton++)
        {
            Assert::IsTrue(GetRegistButtonRect(nButton, rc) != FALSE);
            Assert::IsTrue(GetRegistButtonArt(nButton, RRS_STATE_DOWN, art) != FALSE);
            CRect rcArt(art.x, art.y, art.x + art.rcSrc.right - art.rcSrc.left, art.y + art.rcSrc.bottom - art.rcSrc.top), rcIn;
            Assert::IsTrue(rcIn.IntersectRect(rcArt, CRect(rc)) && rcIn == rcArt);
            if (s_nPanelOf[nButton] < 0)
                continue;
            CRegistArt panel;
            Assert::IsTrue(GetRegistPanelArt(s_nPanelOf[nButton], panel) != FALSE);
            CRect rcPanel(panel.x, panel.y, panel.x + panel.rcSrc.right - panel.rcSrc.left, panel.y + panel.rcSrc.bottom - panel.rcSrc.top);
            Assert::IsTrue(rcIn.IntersectRect(CRect(rc), rcPanel) && rcIn == CRect(rc));
        }
    }

    TEST_METHOD(TheClassClipsStills)
    {
        static const int s_nStill[6] = { 76, 64, 72, 56, 68, 60 };
        for (int nRoleType = 1; nRoleType <= 6; nRoleType++)
            Assert::AreEqual(s_nStill[nRoleType - 1], GetRegistStill(nRoleType));
        Assert::AreEqual(0, GetRegistStill(0));
        Assert::AreEqual(0, GetRegistStill(7));
    }

    TEST_METHOD(TheTextFieldsAndThePortraitsWindow)
    {
        RECT rc;
        BOOL bCentred = TRUE;
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_INTRO, rc, bCentred) != FALSE);
        Assert::IsTrue(CRect(112, 226, 289, 506) == CRect(rc));
        Assert::IsFalse(bCentred != FALSE);
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_CLASS, rc, bCentred) != FALSE);
        Assert::IsTrue(CRect(404, 414, 502, 429) == CRect(rc));
        Assert::IsTrue(bCentred != FALSE);
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_NAME, rc, bCentred) != FALSE);
        Assert::IsTrue(CRect(408, 483, 520, 497) == CRect(rc));
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_READY, rc, bCentred) != FALSE);
        Assert::IsTrue(CRect(410, 326, 587, 380) == CRect(rc));
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_ERROR, rc, bCentred) != FALSE);
        Assert::AreEqual(25, (int) (rc.right - rc.left) / 7);
        Assert::IsTrue(CRect(429, 363, 606, 411) == CRect(rc));
        Assert::IsTrue(GetRegistTextRect(RRS_TEXT_AFFIRM_NAME, rc, bCentred) != FALSE);
        Assert::IsTrue(CRect(352, 403, 479, 417) == CRect(rc));
        Assert::IsFalse(GetRegistTextRect(RRS_TEXT_AMOUNT, rc, bCentred) != FALSE);

        RECT rcFace, rcShown;
        GetRegistFaceRect(FALSE, rcFace, rcShown);
        Assert::IsTrue(CRect(383, 225, 520, 362) == CRect(rcFace));
        Assert::IsTrue(CRect(384, 226, 518, 361) == CRect(rcShown));
        GetRegistFaceRect(TRUE, rcFace, rcShown);
        Assert::IsTrue(CRect(362, 286, 468, 392) == CRect(rcFace));
        Assert::IsTrue(CRect(362, 286, 467, 390) == CRect(rcShown));
    }
};
