#include "CppUnitTest.h"
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>

#include "Dib.h"
#include "BaseFunc.h"
#include "MyIni.h"
#include "IChatInfoManager.h"
#include "DlgChatDef.h"
#include "ChatLink.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CDibProbe
{
    static size_t Info() { return offsetof(CDib, m_pInfo); }
    static size_t Bits() { return offsetof(CDib, m_pBits); }
    static size_t Bitmap() { return offsetof(CDib, m_hBitmap); }
    static size_t Trans() { return offsetof(CDib, m_nTransColor); }
    static size_t Flag() { return offsetof(CDib, m_bTransparent); }
    static int TransColor(CDib& d) { return d.m_nTransColor; }
    static bool IsTransparent(CDib& d) { return d.m_bTransparent; }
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

TEST_CLASS(ChatDib)
{
public:
    TEST_METHOD(MembersFollowInOrder)
    {
        Assert::IsTrue(CDibProbe::Info() == 4);
        Assert::IsTrue(CDibProbe::Bits() == 8);
        Assert::IsTrue(CDibProbe::Bitmap() == 0x0C);
        Assert::IsTrue(CDibProbe::Trans() == 0x10);
        Assert::IsTrue(CDibProbe::Flag() == 0x14);
        Assert::IsTrue(std::has_virtual_destructor<CDib>::value);
    }
    TEST_METHOD(TheConstructorSetsNoColour)
    {
        CDib dib;
        Assert::AreEqual(-1, CDibProbe::TransColor(dib));
        Assert::IsTrue(CDibProbe::IsTransparent(dib));
        Assert::AreEqual(-1, dib.GetBPP());
        Assert::AreEqual(-1, dib.GetLineWidth());
        Assert::AreEqual((DWORD)0, dib.GetImageSize());
        Assert::IsNull(dib.GetPixelAddress(0, 0));
        Assert::IsNull((void*)dib.MakeBitmap(NULL));
    }
    TEST_METHOD(CreateEightBitsGreyAndWhite)
    {
        CDib dib;
        Assert::IsTrue(dib.Create(5, 3, 8));
        Assert::AreEqual(5, dib.GetWidth());
        Assert::AreEqual(3, dib.GetHeight());
        Assert::AreEqual(8, dib.GetBPP());
        Assert::AreEqual(8, dib.GetLineWidth());
        Assert::AreEqual((DWORD)24, dib.GetImageSize());
        BITMAPINFOHEADER* h = &dib.GetInfo()->bmiHeader;
        Assert::AreEqual((DWORD)0x28, h->biSize);
        Assert::AreEqual((WORD)1, h->biPlanes);
        Assert::AreEqual((DWORD)0, h->biSizeImage);
        RGBQUAD* pal = dib.GetPalette();
        Assert::IsTrue(pal[0x7F].rgbRed == 0x7F && pal[0x7F].rgbGreen == 0x7F && pal[0x7F].rgbBlue == 0x7F && pal[0x7F].rgbReserved == 0);
        for (DWORD i = 0; i < dib.GetImageSize(); i++)
            Assert::AreEqual((BYTE)0xFF, dib.GetBits()[i]);
    }
    TEST_METHOD(CreateTwentyFourBits)
    {
        CDib dib;
        Assert::IsTrue(dib.Create(5, 2, 24));
        Assert::AreEqual(16, dib.GetLineWidth());
        Assert::AreEqual((DWORD)32, dib.GetImageSize());
        Assert::IsTrue(dib.Create(3, 3, 24));
        Assert::AreEqual(3, dib.GetWidth());
    }
    TEST_METHOD(PixelsAreBottomUp)
    {
        CDib dib;
        dib.Create(4, 3, 8);
        Assert::IsTrue(dib.GetPixelAddress(0, 0) == dib.GetBits() + 2 * 4);
        Assert::IsTrue(dib.GetPixelAddress(1, 2) == dib.GetBits() + 1);
        Assert::IsNull(dib.GetPixelAddress(4, 0));
        Assert::IsNull(dib.GetPixelAddress(0, 3));
        CDib d24;
        d24.Create(2, 2, 24);
        Assert::IsTrue(d24.GetPixelAddress(1, 1) == d24.GetBits() + 3);
        CDib d16;
        d16.Create(2, 2, 16);
        Assert::IsNull(d16.GetPixelAddress(0, 0));
        Assert::AreEqual((DWORD)0, d16.GetImageSize());
    }
    TEST_METHOD(TransparencyTakesTheBottomLeftColour)
    {
        CDib dib;
        dib.Create(2, 2, 24);
        BYTE* p = dib.GetPixelAddress(0, 0);
        p[0] = 0x11; p[1] = 0x22; p[2] = 0x33;
        dib.SetTransparent(true);
        Assert::AreEqual(0x332211, CDibProbe::TransColor(dib));
        dib.SetTransparent(false);
        Assert::AreEqual(-1, CDibProbe::TransColor(dib));
        Assert::IsFalse(CDibProbe::IsTransparent(dib));
        CDib d8;
        d8.Create(2, 2, 8);
        *d8.GetPixelAddress(0, 0) = 7;
        d8.SetTransparent(true);
        Assert::AreEqual(7, CDibProbe::TransColor(d8));
    }
    TEST_METHOD(CloneCopiesPixelsAndColour)
    {
        CDib src;
        src.Create(3, 2, 24);
        src.GetBits()[0] = 0x42;
        src.SetTransparent(true);
        CDib dst;
        Assert::IsTrue(dst.Clone(&src));
        Assert::AreEqual(3, dst.GetWidth());
        Assert::AreEqual((BYTE)0x42, dst.GetBits()[0]);
        Assert::AreEqual(CDibProbe::TransColor(src), CDibProbe::TransColor(dst));
        Assert::IsFalse(dst.Clone(NULL));
    }
    TEST_METHOD(BltCopiesRowsAndClips)
    {
        CDib src, dst;
        src.Create(2, 2, 24);
        dst.Create(4, 4, 24);
        memset(src.GetBits(), 0x10, src.GetImageSize());
        memset(dst.GetBits(), 0, dst.GetImageSize());
        src.Blt(&dst, 3, 3, 2, 2, 0, 0, (DWORD)-1);
        Assert::AreEqual((BYTE)0x10, dst.GetPixelAddress(3, 3)[0]);
        Assert::AreEqual((BYTE)0, dst.GetPixelAddress(2, 3)[0]);
        Assert::AreEqual((BYTE)0, dst.GetPixelAddress(3, 2)[0]);
        src.Blt(&dst, -1, 0, 2, 2, 0, 0, (DWORD)-1);
        Assert::AreEqual((BYTE)0, dst.GetPixelAddress(0, 0)[0]);
    }
    TEST_METHOD(BltSkipsTheTransparentColour)
    {
        CDib src, dst;
        src.Create(2, 1, 24);
        dst.Create(2, 1, 24);
        memset(dst.GetBits(), 0, dst.GetImageSize());
        BYTE* s = src.GetPixelAddress(0, 0);
        s[0] = 1; s[1] = 2; s[2] = 3;
        s[3] = 9; s[4] = 9; s[5] = 9;
        src.Blt(&dst, 0, 0, 2, 1, 0, 0, 0x030201);
        BYTE* d = dst.GetPixelAddress(0, 0);
        Assert::IsTrue(d[0] == 0 && d[1] == 0 && d[2] == 0);
        Assert::IsTrue(d[3] == 9 && d[4] == 9 && d[5] == 9);
    }
    TEST_METHOD(BltExpandsEightBitsThroughThePalette)
    {
        CDib src, dst;
        src.Create(2, 1, 8);
        dst.Create(2, 1, 24);
        memset(dst.GetBits(), 0, dst.GetImageSize());
        src.GetPalette()[5].rgbBlue = 0xAA; src.GetPalette()[5].rgbGreen = 0xBB; src.GetPalette()[5].rgbRed = 0xCC;
        src.GetPixelAddress(0, 0)[0] = 5;
        src.GetPixelAddress(0, 0)[1] = 6;
        src.Blt(&dst, 0, 0, 2, 1, 0, 0, 6);
        BYTE* d = dst.GetPixelAddress(0, 0);
        Assert::IsTrue(d[0] == 0xAA && d[1] == 0xBB && d[2] == 0xCC);
        Assert::IsTrue(d[3] == 0 && d[4] == 0 && d[5] == 0);
        src.Blt(&dst, 0, 0, 2, 1, 0, 0, (DWORD)-1);
        Assert::IsTrue(d[3] == 6 && d[4] == 6 && d[5] == 6);
    }
    TEST_METHOD(PasteIntersectsAndOffsets)
    {
        CDib src, dst;
        src.Create(2, 2, 8);
        dst.Create(3, 3, 8);
        memset(dst.GetBits(), 0, dst.GetImageSize());
        src.SetTransparent(false);
        *src.GetPixelAddress(1, 1) = 0x55;
        src.Paste(&dst, -1, -1);
        Assert::AreEqual((BYTE)0x55, *dst.GetPixelAddress(0, 0));
        Assert::AreEqual((BYTE)0, *dst.GetPixelAddress(1, 1));
        src.Paste(&dst, 5, 5);
        Assert::AreEqual((BYTE)0, *dst.GetPixelAddress(2, 2));
    }
};

TEST_CLASS(ChatBaseFunc)
{
public:
    TEST_METHOD(IsDBCSLeadByteRefusesWhatItCannotRead)
    {
        Assert::IsFalse(::IsDBCSLeadByte((const char*)NULL, 0));
        Assert::IsFalse(::IsDBCSLeadByte("abc", 3));
        Assert::IsFalse(::IsDBCSLeadByte("abc", -1));
        Assert::IsFalse(::IsDBCSLeadByte("abc", 1));
    }
    TEST_METHOD(IniStrGetReadsTheSectionOnly)
    {
        char path[MAX_PATH], sz[256] = "";
        FixturePath(path, sizeof(path), "chatsetup.ini");
        Assert::IsTrue(::IniStrGet(path, "strres", "team", sz) != FALSE);
        Assert::AreEqual("Team", sz);
        Assert::IsTrue(::IniStrGet(path, "STRRES", "talkto", sz) != FALSE);
        Assert::AreEqual("%sTalk_To%s", sz);
        Assert::IsFalse(::IniStrGet(path, "strres", "missing", sz));
        Assert::IsFalse(::IniStrGet(NULL, "strres", "team", sz));
        Assert::IsFalse(::IniStrGet(path, "strres", "team", NULL));
    }
};

TEST_CLASS(ChatMyIni)
{
public:
    TEST_METHOD(LoadAndLookUpTheFixture)
    {
        char path[MAX_PATH];
        CMyIni* pIni = CMyIni::CreateNew(FixturePath(path, sizeof(path), "chatgui.ini"), false);
        Assert::IsNotNull(pIni);
        Assert::IsTrue(pIni->HasSection("1024-768") != FALSE);
        Assert::IsFalse(pIni->HasSection("640-480") != FALSE);
        Assert::AreEqual(100, pIni->GetInt("1024-768", "x"));
        Assert::AreEqual(200, pIni->GetInt("1024-768", "y"));
        Assert::AreEqual(10, pIni->GetInt("800-600", "x"));
        Assert::AreEqual(0, pIni->GetInt("800-600", "zz"));
        Assert::AreEqual(0, pIni->GetInt("nowhere", "x"));
        delete pIni;
    }
    TEST_METHOD(AMissingFileMakesNothing)
    {
        char path[MAX_PATH];
        Assert::IsNull(CMyIni::CreateNew(FixturePath(path, sizeof(path), "absent.ini"), false));
    }
};

TEST_CLASS(ChatExports)
{
public:
    TEST_METHOD(QueryAnswersTheOneManager)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        Assert::IsNotNull(p);
        Assert::IsTrue(p == ChaterInfoMgrQuery());
        ChatInfoManagerDestroy();
        Assert::IsTrue(p == ChaterInfoMgrQuery());
    }
};

struct CNotice
{
    int nType; DWORD dwData; DWORD dwParam; CHAT_NOTIFY_INFO info; bool bInfo;
};

class CTestNotify : public IChatNotify
{
public:
    CTestNotify() : m_nCount(0) {}
    virtual void OnChatNotify(int nType, DWORD dwData, DWORD dwParam)
    {
        if (m_nCount >= 8) return;
        CNotice& n = m_set[m_nCount++];
        n.nType = nType; n.dwData = dwData; n.dwParam = dwParam; n.bInfo = dwParam != 0;
        if (dwParam) memcpy(&n.info, (const void*)dwParam, sizeof(CHAT_NOTIFY_INFO));
    }
    int m_nCount;
    CNotice m_set[8];
};

TEST_CLASS(ChatManager)
{
public:
    TEST_METHOD(TheNoticeInfoKeepsItsOffsets)
    {
        Assert::IsTrue(offsetof(CHAT_NOTIFY_INFO, szName) == 4);
        Assert::IsTrue(offsetof(CHAT_NOTIFY_INFO, dwLook) == 0x504);
        Assert::IsTrue(offsetof(CHAT_NOTIFY_INFO, szMsg) == 0x104);
        Assert::IsTrue(sizeof(((CHAT_NOTIFY_INFO*)0)->szName) == 0x100);
        Assert::IsTrue(offsetof(CHAT_NOTIFY_INFO, nState) == 0x508);
        Assert::IsTrue(sizeof(CHAT_NOTIFY_INFO) == 0x50C);
    }
    TEST_METHOD(TheTextsAreTheIniOrTheDefaults)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        for (int i = E_STR_TALKTO; i < E_STR_MAX; i++)
            Assert::IsNotNull(p->GetString(i));
        if (GetFileAttributesA("ini/chatSetup.ini") == INVALID_FILE_ATTRIBUTES)
        {
            Assert::AreEqual("%sTalk To%s_ERROR", p->GetString(E_STR_TALKTO));
            Assert::AreEqual("team_ERROR", p->GetString(E_STR_TEAM));
            Assert::AreEqual("duck_ERROR", p->GetString(E_STR_DUKE));
            Assert::AreEqual("lord_ERROR", p->GetString(E_STR_LORD));
        }
    }
    TEST_METHOD(TheSessionNameIsTheNameOrTheTeam)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        const char* a = p->GetSessionName("Alice", E_CHATTYPE_PRIVATE);
        Assert::AreEqual("Alice", a);
        const char* b = p->GetSessionName("Alice", E_CHATTYPE_TEAM);
        Assert::IsTrue(a == b);
        Assert::AreEqual(p->GetString(E_STR_TEAM), b);
        p->GetSessionName("Bob", E_CHATTYPE_PRIVATE);
        Assert::AreEqual("Bob", p->GetSessionName("Carol", E_CHATTYPE_MAX));
    }
    TEST_METHOD(ReceiversAreKeptOnceAndToldInOrder)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        CTestNotify a, b;
        p->AddNotify(&a);
        p->AddNotify(&b);
        p->AddNotify(&a);
        p->NotifyClose();
        Assert::AreEqual(1, a.m_nCount);
        Assert::AreEqual(1, b.m_nCount);
        Assert::AreEqual((int)CHAT_NOTIFY_CLOSE, a.m_set[0].nType);
        Assert::IsTrue(a.m_set[0].dwData == 0 && a.m_set[0].dwParam == 0);
        p->RemoveNotify(&a);
        p->NotifyClose();
        Assert::AreEqual(1, a.m_nCount);
        Assert::AreEqual(2, b.m_nCount);
        p->RemoveNotify(&b);
        p->RemoveNotify(&b);
    }
    TEST_METHOD(CloseSessionTellsBeforeAndAfter)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        CTestNotify r;
        p->AddNotify(&r);
        p->CloseSession("Nobody", E_CHATTYPE_PRIVATE);
        p->CloseSession("Team", E_CHATTYPE_TEAM);
        p->RemoveNotify(&r);
        Assert::AreEqual(4, r.m_nCount);
        Assert::AreEqual((int)CHAT_NOTIFY_DELSESSIONFIRST, r.m_set[0].nType);
        Assert::AreEqual((int)CHAT_NOTIFY_DELSESSION, r.m_set[1].nType);
        Assert::AreEqual((int)E_CHATTYPE_PRIVATE, r.m_set[1].info.nType);
        Assert::AreEqual("Nobody", r.m_set[1].info.szName);
        Assert::AreEqual((int)E_CHATTYPE_TEAM, r.m_set[3].info.nType);
        Assert::AreEqual("Team", r.m_set[3].info.szName);
    }
    TEST_METHOD(AMissingSessionAnswersNothing)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        CTestNotify r;
        p->AddNotify(&r);
        Assert::IsFalse(p->DelChatInfo("Nobody", E_CHATTYPE_PRIVATE));
        Assert::IsNull(p->GetChatInfo("Nobody", E_CHATTYPE_PRIVATE));
        Assert::AreEqual((WORD)0, p->GetMsgAmount("Nobody", E_CHATTYPE_TEAM));
        Assert::IsNull(p->GetMsg("Nobody", 3, E_CHATTYPE_PRIVATE));
        Assert::AreEqual((DWORD)0, p->GetLook("Nobody", E_CHATTYPE_PRIVATE));
        p->SetChatInfo("Nobody", 1, 2, 3, 4, 5, "#", "#a", "x", 6);
        Assert::IsFalse(p->CloseChatDlg("Nobody", E_CHATTYPE_PRIVATE));
        p->RemoveNotify(&r);
        Assert::AreEqual(0, r.m_nCount);
    }
    TEST_METHOD(TheStartingState)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        Assert::IsFalse(p->IsHide());
        Assert::IsNull(p->GetCurName());
        Assert::AreEqual((int)E_CHATTYPE_PRIVATE, p->GetCurType());
        Assert::AreEqual(0, p->CheckFocus());
        Assert::IsFalse(p->IsSessionVisible("Nobody", E_CHATTYPE_PRIVATE));
        Assert::IsNull(p->GetMuteWords());
    }
    TEST_METHOD(TheNewSlotsStandWhereTheExeCallsThem)
    {
        IChatInfoManager* p = ChaterInfoMgrQuery();
        void** pVtbl = *(void***)p;
        std::vector<WCHAR*> setWords;
        ((void (__thiscall*)(void*, void*))pVtbl[37])(p, &setWords);
        Assert::IsTrue(((void* (__thiscall*)(void*))pVtbl[38])(p) == (void*)&setWords);
        Assert::IsTrue(p->GetMuteWords() == &setWords);
        CTestNotify r;
        ((void (__thiscall*)(void*, IChatNotify*))pVtbl[20])(p, &r);
        ((void (__thiscall*)(void*, int, DWORD, DWORD))pVtbl[22])(p, 0xD6, 5, 0);
        ((void (__thiscall*)(void*, IChatNotify*))pVtbl[21])(p, &r);
        p->NotifyClose();
        Assert::AreEqual(1, r.m_nCount);
        Assert::AreEqual((int)CHAT_NOTIFY_NODLG, r.m_set[0].nType);
        Assert::IsTrue(r.m_set[0].dwData == 5);
        Assert::AreEqual(p->GetCurState(), ((int (__thiscall*)(void*))pVtbl[6])(p));
        p->Destroy();
        Assert::IsNull(p->GetMuteWords());
    }
};

static std::string Masked(const char* pszText, const WCHAR* pszWord1, const WCHAR* pszWord2 = NULL)
{
    char szText[256];
    strcpy_s(szText, pszText);
    std::vector<WCHAR*> setWords;
    setWords.push_back(NULL);
    setWords.push_back((WCHAR*)pszWord1);
    if (pszWord2) setWords.push_back((WCHAR*)pszWord2);
    MaskMuteWords(szText, setWords);
    return szText;
}

TEST_CLASS(ChatMuteWords)
{
public:
    TEST_METHOD(AWordIsStarredWhereverItStands)
    {
        Assert::AreEqual("*** and *** ba", Masked("bad and bad ba", L"bad").c_str());
        Assert::AreEqual("x***", Masked("xbad", L"bad").c_str());
        Assert::AreEqual("***", Masked("bad", L"bad").c_str());
    }
    TEST_METHOD(AnythingElseIsKept)
    {
        Assert::AreEqual("Bad ba d", Masked("Bad ba d", L"bad").c_str());
        Assert::AreEqual("ba", Masked("ba", L"bad").c_str());
        Assert::AreEqual("text", Masked("text", L"").c_str());
    }
    TEST_METHOD(AStarInAWordStandsForAnyCharacterAndLeavesIt)
    {
        Assert::AreEqual("*X* bd", Masked("bXd bd", L"b*d").c_str());
    }
    TEST_METHOD(ALaterWordReadsTheStars)
    {
        Assert::AreEqual("***ge", Masked("badge", L"bad", L"badge").c_str());
        Assert::AreEqual("****e", Masked("badge", L"bad", L"***g").c_str());
        Assert::AreEqual("****", Masked("aaaa", L"aa").c_str());
        Assert::AreEqual("**a", Masked("aaa", L"aa").c_str());
    }
    TEST_METHOD(ADoubleByteCharacterBecomesOneStar)
    {
        if (GetACP() != 936) return;
        static const WCHAR s_szWord[] = { 0x9B54, 0x57DF, 0 };
        Assert::AreEqual("a**b", Masked("a\xC4\xA7\xD3\xF2" "b", s_szWord).c_str());
    }
};

TEST_CLASS(ChatDialogRecords)
{
public:
    TEST_METHOD(ATipStartsEmpty)
    {
        TIP_INFO tip;
        RECT rcZero = { 0, 0, 0, 0 };
        Assert::IsTrue(memcmp(&tip.rcItem, &rcZero, sizeof(RECT)) == 0);
        Assert::IsTrue(memcmp(&tip.rcTip, &rcZero, sizeof(RECT)) == 0);
        Assert::IsTrue(tip.strText.empty());
    }
    TEST_METHOD(ResetClearsBothRectanglesAndTheText)
    {
        TIP_INFO tip;
        tip.rcItem.left = 1; tip.rcItem.bottom = 2; tip.rcTip.top = 3; tip.rcTip.right = 4;
        tip.strText = "#01 smile";
        tip.Reset();
        Assert::AreEqual(0L, tip.rcItem.left);
        Assert::AreEqual(0L, tip.rcItem.bottom);
        Assert::AreEqual(0L, tip.rcTip.top);
        Assert::AreEqual(0L, tip.rcTip.right);
        Assert::IsTrue(tip.strText.empty());
    }
    TEST_METHOD(ATipCopiesWhole)
    {
        TIP_INFO a, b;
        a.rcItem.left = 10; a.rcTip.bottom = 20; a.strText = "text";
        b = a;
        Assert::AreEqual(10L, b.rcItem.left);
        Assert::AreEqual(20L, b.rcTip.bottom);
        Assert::AreEqual(std::string("text"), b.strText);
    }
    TEST_METHOD(AKeptMessageHoldsItsLineTextAndSender)
    {
        CHAT_MSG msg;
        msg.strText = "line"; msg.strMsg = "text"; msg.bSelf = TRUE;
        Assert::AreEqual(std::string("line"), msg.strText);
        Assert::AreEqual(std::string("text"), msg.strMsg);
        Assert::IsTrue(msg.bSelf == TRUE);
        static_assert(offsetof(CHAT_MSG, strText) == 0, "");
        static_assert(offsetof(CHAT_MSG, strMsg) < offsetof(CHAT_MSG, bSelf), "");
    }
};

#include "AniFile.h"
#include "BmpManager.h"
#include <new>

struct CAniFileProbe
{
    static void Add(CAniFile& file, const char* pszIndex, const char* pszFrame0, const char* pszFrame1 = NULL, const char* pszFrame2 = NULL)
    {
        ANI_INFO info;
        info.strIndex = pszIndex;
        const char* frames[3] = { pszFrame0, pszFrame1, pszFrame2 };
        for (int i = 0; i < 3; i++)
            if (frames[i])
                info.setFrame.push_back(std::string(frames[i]));
        file.m_setAniInfo.push_back(info);
    }
    static const char* Name(CAniFile& file) { return file.m_szFileName; }
};

struct CBmpManagerProbe
{
    static CAniFile& File(CBmpManager& mgr, int nType) { return mgr.m_aniFile[nType]; }
    static MAP_BMP& Map(CBmpManager& mgr, int nType) { return mgr.m_mapBmp[nType]; }
    static std::vector<std::string>& Tips(CBmpManager& mgr) { return mgr.m_setEmotionTip; }
};

TEST_CLASS(ChatPictures)
{
public:
    TEST_METHOD(TheAniFileRefusesSilently)
    {
        CAniFile file;
        Assert::IsFalse(file.Load(NULL));
        char path[MAX_PATH];
        Assert::IsFalse(file.Load(FixturePath(path, sizeof(path), "no-such-file.ani")));
        Assert::AreEqual("", CAniFileProbe::Name(file));
        Assert::IsTrue(file.GetAniInfo().empty());
    }
    TEST_METHOD(TheAniFileFindsBySectionTitle)
    {
        CAniFile file;
        CAniFileProbe::Add(file, "CSHelp", "a.bmp", "b.bmp");
        CAniFileProbe::Add(file, "CSHelp", "c.bmp");
        CAniFileProbe::Add(file, "chatbk", "d.bmp");
        ANI_INFO* pInfo = file.Find("CSHelp");
        Assert::IsNotNull(pInfo);
        Assert::AreEqual((size_t)2, pInfo->setFrame.size());
        Assert::IsTrue(pInfo == &file.GetAniInfo()[0]);
        Assert::IsTrue(file.Find("chatbk") == &file.GetAniInfo()[2]);
        Assert::IsNull(file.Find("cshelp"));
        Assert::IsNull(file.Find("CSHel"));
        Assert::IsNull(file.Find(NULL));
    }
    TEST_METHOD(TheAniFileFramesWrapAround)
    {
        CAniFile file;
        CAniFileProbe::Add(file, "ICON1_bmp", "f0.bmp", "f1.bmp", "f2.bmp");
        Assert::AreEqual(3, file.GetFrameAmount("ICON1_bmp"));
        Assert::AreEqual(0, file.GetFrameAmount("ICON2_bmp"));
        Assert::AreEqual("f0.bmp", file.GetFrame("ICON1_bmp", 0));
        Assert::AreEqual("f2.bmp", file.GetFrame("ICON1_bmp", 2));
        Assert::AreEqual("f1.bmp", file.GetFrame("ICON1_bmp", 4));
        Assert::AreEqual("f0.bmp", file.GetFrame("ICON1_bmp", (UINT)-1));
        Assert::IsNull(file.GetFrame("ICON2_bmp", 0));
    }
    TEST_METHOD(TheManagersGettersReadItsMembers)
    {
        CBmpManager mgr;
        CAniFileProbe::Add(CBmpManagerProbe::File(mgr, EBMP_EMOTION), "ICON0_bmp", "i0.bmp");
        CAniFileProbe::Add(CBmpManagerProbe::File(mgr, EBMP_EMOTION), "ICON1_bmp", "i1a.bmp", "i1b.bmp");
        CAniFileProbe::Add(CBmpManagerProbe::File(mgr, EBMP_CHAT), "CSPgle", "p0.bmp", "p1.bmp");
        CBmpManagerProbe::Tips(mgr).push_back("Cool");
        CBmpManagerProbe::Tips(mgr).push_back("Sad");

        Assert::AreEqual(0, mgr.GetEmotionAmount(EBMP_EMOTION));
        CDib dib;
        CBmpManagerProbe::Map(mgr, EBMP_EMOTION)["ICON1_bmp"].push_back(&dib);
        Assert::AreEqual(1, mgr.GetEmotionAmount(EBMP_EMOTION));
        Assert::AreEqual(0, mgr.GetEmotionAmount(EBMP_CHAT));

        Assert::AreEqual("ICON0_bmp", mgr.GetEmotionTitle(0, EBMP_EMOTION));
        Assert::AreEqual("ICON1_bmp", mgr.GetEmotionTitle(1, EBMP_EMOTION));
        Assert::AreEqual("CSPgle", mgr.GetEmotionTitle(0, EBMP_CHAT));
        Assert::AreEqual("Cool", mgr.GetEmotionTip(0));
        Assert::AreEqual("Sad", mgr.GetEmotionTip(1));
        Assert::AreEqual(2, mgr.GetFrameAmount("ICON1_bmp", EBMP_EMOTION));
        Assert::AreEqual(2, mgr.GetFrameAmount("CSPgle", EBMP_CHAT));
        Assert::AreEqual(0, mgr.GetFrameAmount("CSPgle", EBMP_EMOTION));
        Assert::AreEqual(0, mgr.GetFrameAmount("CSPgri", EBMP_CHAT));
        CBmpManagerProbe::Map(mgr, EBMP_EMOTION).clear();
    }
    TEST_METHOD(GetBmpAnswersTheKeptPictureModuloItsFrames)
    {
        CBmpManager mgr;
        CDib dib0, dib1;
        std::vector<CDib*>& set = CBmpManagerProbe::Map(mgr, EBMP_CHAT)["CSHelp"];
        set.push_back(&dib0);
        set.push_back(&dib1);
        Assert::IsTrue(mgr.GetBmp("CSHelp", 0, EBMP_CHAT) == &dib0);
        Assert::IsTrue(mgr.GetBmp("CSHelp", 1, EBMP_CHAT) == &dib1);
        Assert::IsTrue(mgr.GetBmp("CSHelp", 5, EBMP_CHAT) == &dib1);
        Assert::IsTrue(mgr.GetBmp("CSHelp", -1, EBMP_CHAT) == &dib1);
        Assert::IsNull(mgr.GetBmp("CSHelp", 0, EBMP_FACEICON));
        Assert::IsNull(mgr.GetBmp("CSClose", 0, EBMP_CHAT));
        Assert::AreEqual((size_t)1, CBmpManagerProbe::Map(mgr, EBMP_CHAT).size());
        Assert::AreEqual((size_t)0, CBmpManagerProbe::Map(mgr, EBMP_FACEICON).size());
        CBmpManagerProbe::Map(mgr, EBMP_CHAT).clear();
    }
    TEST_METHOD(DestroyDeletesEveryPictureAndKeepsTheFiles)
    {
        CBmpManager mgr;
        CAniFileProbe::Add(CBmpManagerProbe::File(mgr, EBMP_FACEICON), "Face1_bmp", "x.bmp");
        CBmpManagerProbe::Map(mgr, EBMP_FACEICON)["Face1_bmp"].push_back(new CDib);
        CBmpManagerProbe::Map(mgr, EBMP_ITEMEMOTION)["ICON3_bmp"].push_back(new CDib);
        CBmpManagerProbe::Map(mgr, EBMP_ITEMEMOTION)["ICON3_bmp"].push_back(NULL);
        CBmpManagerProbe::Tips(mgr).push_back("Cool");
        mgr.Destroy();
        for (int i = 0; i < EBMP_MAX; i++)
            Assert::IsTrue(CBmpManagerProbe::Map(mgr, i).empty());
        Assert::IsTrue(CBmpManagerProbe::Tips(mgr).empty());
        Assert::AreEqual(1, mgr.GetFrameAmount("Face1_bmp", EBMP_FACEICON));
    }
    TEST_METHOD(GetFullPathPrefixesTheCurrentDirectory)
    {
        char dir[MAX_PATH] = "";
        ::GetCurrentDirectoryA(MAX_PATH, dir);
        std::string expected = std::string(dir) + "\\ani\\chat.ani";
        const char* p1 = GetFullPath("ani\\chat.ani");
        Assert::AreEqual(expected.c_str(), p1);
        const char* p2 = GetFullPath("x");
        Assert::IsTrue(p1 == p2);
        Assert::AreEqual((std::string(dir) + "\\x").c_str(), p2);
    }
    TEST_METHOD(GetDibSizeIsWidthAndHeight)
    {
        CDib dib;
        Assert::IsTrue(dib.Create(5, 3, 24));
        SIZE size = GetDibSize(&dib);
        Assert::AreEqual(5L, size.cx);
        Assert::AreEqual(3L, size.cy);
    }
    TEST_METHOD(CreateDibRgnLeavesOutTheKeysPixels)
    {
        CDib dib;
        Assert::IsTrue(dib.Create(4, 2, 24));
        for (int x = 1; x <= 2; x++)
        {
            BYTE* p = dib.GetPixelAddress(x, 0);
            p[0] = 8; p[1] = 0; p[2] = 0;
        }
        HBITMAP hBmp = dib.MakeBitmap(NULL);
        Assert::IsNotNull(hBmp);
        BMP_KEY key;
        key.byFirst = 8; key.bySecond = 0; key.byThird = 0;
        HRGN hRgn = CreateDibRgn(hBmp, GetDibSize(&dib), key);
        Assert::IsNotNull(hRgn);
        RECT rc;
        ::GetRgnBox(hRgn, &rc);
        Assert::AreEqual(0L, rc.left);  Assert::AreEqual(0L, rc.top);
        Assert::AreEqual(4L, rc.right); Assert::AreEqual(2L, rc.bottom);
        Assert::IsTrue(::PtInRegion(hRgn, 0, 0) != FALSE);
        Assert::IsFalse(::PtInRegion(hRgn, 1, 0) != FALSE);
        Assert::IsFalse(::PtInRegion(hRgn, 2, 0) != FALSE);
        Assert::IsTrue(::PtInRegion(hRgn, 3, 0) != FALSE);
        Assert::IsTrue(::PtInRegion(hRgn, 1, 1) != FALSE);
        ::DeleteObject(hRgn);
        Assert::IsNull(CreateDibRgn(NULL, GetDibSize(&dib), key));
    }
};

#include "ChatGui.h"

struct CChatGuiProbe
{
    static int Size(CChatGui& gui, int i, int j) { return gui.m_nSize[i][j]; }
    static BOOL Scale(CChatGui& gui) { return gui.m_bScale; }
    static float ScaleX(CChatGui& gui) { return gui.m_fScaleX; }
    static float ScaleY(CChatGui& gui) { return gui.m_fScaleY; }
    static CMyIni* Ini(CChatGui& gui) { return gui.m_pIni; }
    static MAP_WNDID& Map(CChatGui& gui) { return gui.m_mapWnd; }
};

TEST_CLASS(ChatGui)
{
public:
    TEST_METHOD(TheFileNameIsRight)
    {
        Assert::AreEqual(0, memcmp(g_pszChatGuiIni, "ini/CHATGUI.ini", 16));
    }
    TEST_METHOD(TheStartingState)
    {
        CChatGui gui;
        static const int s_nSize[7][2] = { { 6, 11 }, { 6, 12 }, { 7, 13 }, { 8, 15 }, { 8, 16 }, { 10, 19 }, { 11, 21 } };
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 2; j++)
                Assert::AreEqual(s_nSize[i][j], CChatGuiProbe::Size(gui, i, j));
        Assert::IsFalse(CChatGuiProbe::Scale(gui) != FALSE);
        Assert::AreEqual(0.0f, CChatGuiProbe::ScaleX(gui));
        Assert::AreEqual(0.0f, CChatGuiProbe::ScaleY(gui));
        Assert::IsNull(CChatGuiProbe::Ini(gui));
        Assert::IsTrue(CChatGuiProbe::Map(gui).empty());
    }
    TEST_METHOD(PlaceWndWithoutAWindowDoesNothing)
    {
        CChatGui gui;
        gui.PlaceWnd(NULL, 2002);
        Assert::IsTrue(CChatGuiProbe::Map(gui).empty());
    }
    TEST_METHOD(InitReadsTheFileFromTheCurrentDirectory)
    {
        char szOld[MAX_PATH] = "";
        ::GetCurrentDirectoryA(MAX_PATH, szOld);
        char path[MAX_PATH];
        FixturePath(path, sizeof(path), "");
        Assert::IsTrue(::SetCurrentDirectoryA(path) != FALSE);
        {
            CChatGui gui;
            gui.Init();
            ::SetCurrentDirectoryA(szOld);
            CMyIni* pIni = CChatGuiProbe::Ini(gui);
            Assert::IsNotNull(pIni);
            Assert::IsTrue(pIni->HasSection("0-2002") != FALSE);
            Assert::AreEqual(12, pIni->GetInt("0-2002", "x"));
            Assert::AreEqual(-1, pIni->GetInt("0-2002", "y"));
        }
        ::SetCurrentDirectoryA(szOld);
    }
};

TEST_CLASS(ChatLink)
{
public:
    TEST_METHOD(NoTextStartsNothing)
    {
        std::string str = "x";
        Assert::AreEqual((int)CHATLINK_NONE, ChatLinkTarget("", str));
        Assert::IsTrue(str.empty());
        Assert::AreEqual((int)CHATLINK_NONE, ChatLinkTarget(NULL, str));
    }
    TEST_METHOD(WebLinksGoToTheBrowserWithALocalHost)
    {
        std::string str;
        Assert::AreEqual((int)CHATLINK_BROWSER, ChatLinkTarget("http://example.com/a?b=1", str));
        Assert::AreEqual(std::string("http://localhost/a?b=1"), str);
        Assert::AreEqual((int)CHATLINK_BROWSER, ChatLinkTarget("ftp://user:pw@example.com:21/f", str));
        Assert::AreEqual(std::string("ftp://user:pw@localhost:21/f"), str);
        Assert::AreEqual((int)CHATLINK_BROWSER, ChatLinkTarget("www.example.com:8080/x", str));
        Assert::AreEqual(std::string("localhost:8080/x"), str);
    }
    TEST_METHOD(TheBrowserTestIsCaseSensitiveAndAnchored)
    {
        std::string str;
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("HTTP://example.com", str));
        Assert::AreEqual(std::string("HTTP://localhost"), str);
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("see http://example.com", str));
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("https://example.com/p", str));
        Assert::AreEqual(std::string("https://localhost/p"), str);
    }
    TEST_METHOD(OtherSchemesGoToTheShellWithALocalHost)
    {
        std::string str;
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("file://\\\\server\\share\\a.exe", str));
        Assert::AreEqual(std::string("file://\\\\localhost\\share\\a.exe"), str);
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("file://server/share/a.exe", str));
        Assert::AreEqual(std::string("file://localhost/share/a.exe"), str);
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("mailto:a@example.com?subject=x", str));
        Assert::AreEqual(std::string("mailto:a@localhost?subject=x"), str);
    }
    TEST_METHOD(ALocalPathIsKept)
    {
        std::string str;
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("file:///c:/windows/notepad.exe", str));
        Assert::AreEqual(std::string("file:///c:/windows/notepad.exe"), str);
        Assert::AreEqual((int)CHATLINK_SHELL, ChatLinkTarget("file:c:\\a.txt", str));
        Assert::AreEqual(std::string("file:c:\\a.txt"), str);
    }
};
