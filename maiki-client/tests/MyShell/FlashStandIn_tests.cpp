#include "stdafx.h"
#include "FlashStandIn.h"
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

class CFSOwner : public CWnd
{
public:
    CFSOwner() : m_nCalls(0) {}
    int         m_nCalls;
    std::string m_strCommand;
    std::string m_strArgs;
    void OnFSCommand(LPCTSTR command, LPCTSTR args)
    {
        m_nCalls++;
        m_strCommand = command;
        m_strArgs = args;
    }
    DECLARE_EVENTSINK_MAP()
};

BEGIN_EVENTSINK_MAP(CFSOwner, CWnd)
    ON_EVENT(CFSOwner, 2034, 150, OnFSCommand, VTS_BSTR VTS_BSTR)
END_EVENTSINK_MAP()

struct FakeScreenLog
{
    int         m_nMade, m_nKind, m_nPlay, m_nStop, m_nShow, m_nReleased;
    std::string m_strVariables;
    CRect       m_rect;
    void Reset() { m_nMade = m_nKind = m_nPlay = m_nStop = m_nShow = m_nReleased = 0; m_strVariables.clear(); m_rect.SetRectEmpty(); }
};
static FakeScreenLog g_objFakeScreenLog;

class CFakeFlashScreen : public IFlashScreen
{
public:
    virtual void OnVariable(const char* pszName, const char* pszValue)
    {
        g_objFakeScreenLog.m_strVariables += std::string(pszName) + "=" + pszValue + ";";
    }
    virtual void Play() { g_objFakeScreenLog.m_nPlay++; }
    virtual void Stop() { g_objFakeScreenLog.m_nStop++; }
    virtual void MoveScreen(int x, int y, int nWidth, int nHeight) { g_objFakeScreenLog.m_rect.SetRect(x, y, x + nWidth, y + nHeight); }
    virtual void Show() { g_objFakeScreenLog.m_nShow++; }
    virtual void Release() { g_objFakeScreenLog.m_nReleased++; delete this; }
};

IFlashScreen* CreateFlashScreen(CFlashStandIn* pStandIn, int nKind)
{
    g_objFakeScreenLog.m_nMade++;
    g_objFakeScreenLog.m_nKind = nKind;
    return new CFakeFlashScreen;
}

TEST_CLASS(ClientFlashStandIn)
{
public:
    TEST_METHOD(TheVariablesAreKept)
    {
        CFlashStandIn flash;
        Assert::AreEqual("", (LPCTSTR)flash.GetVariable("SetMainPath"));
        flash.SetVariable("SetMainPath", "C:/game");
        flash.SetVariable("SetRoleType", "3");
        Assert::AreEqual("C:/game", (LPCTSTR)flash.GetVariable("SetMainPath"));
        Assert::AreEqual("3", (LPCTSTR)flash.GetVariable("SetRoleType"));
        flash.SetVariable("SetRoleType", "4");
        Assert::AreEqual("4", (LPCTSTR)flash.GetVariable("SetRoleType"));
        flash.SetVariable("SetLoginError", NULL);
        Assert::AreEqual("", (LPCTSTR)flash.GetVariable("SetLoginError"));
        Assert::AreEqual("", (LPCTSTR)flash.GetVariable(NULL));
    }

    TEST_METHOD(TheMovieCallsChangeNothing)
    {
        CFlashStandIn flash;
        flash.SetVariable("SetExit", "1");
        flash.SetMovie("C:/game/data/main/RoleRegist.dat");
        flash.Stop();
        flash.Play();
        Assert::AreEqual("1", (LPCTSTR)flash.GetVariable("SetExit"));
        Assert::AreEqual("", (LPCTSTR)flash.GetVariable("Movie"));
    }

    TEST_METHOD(ThePlaceIsKept)
    {
        CFlashStandIn flash;
        Assert::IsTrue(flash.GetOwner() == NULL);
        Assert::IsTrue(flash.GetRect().IsRectEmpty() != FALSE);
        CWnd wnd;
        flash.Create(&wnd, 2034, CRect(1, 2, 3, 4));
        Assert::IsTrue(flash.GetOwner() == &wnd);
        Assert::AreEqual(2034u, flash.GetDlgCtrlID());
        Assert::IsTrue(flash.GetRect() == CRect(1, 2, 3, 4));
        flash.MoveWindow(0, 0, 1024, 768, TRUE);
        Assert::IsTrue(flash.GetRect() == CRect(0, 0, 1024, 768));
    }

    TEST_METHOD(AnEventWithNoOwnerGoesNowhere)
    {
        CFlashStandIn flash;
        Assert::IsFalse(flash.FSCommand("RoleReturn", "") != FALSE);
    }

    TEST_METHOD(TheEventReachesTheOwnersSinkEntry)
    {
        AfxEnableControlContainer();
        CFSOwner owner;
        CFlashStandIn flash;
        flash.Create(&owner, 2034, CRect(0, 0, 0, 0));
        flash.FSCommand("SetName", "Hero_01");
        Assert::AreEqual(1, owner.m_nCalls);
        Assert::AreEqual(std::string("SetName"), owner.m_strCommand);
        Assert::AreEqual(std::string("Hero_01"), owner.m_strArgs);
        flash.FSCommand("SetLook", "10001");
        Assert::AreEqual(2, owner.m_nCalls);
        Assert::AreEqual(std::string("SetLook"), owner.m_strCommand);
        Assert::AreEqual(std::string("10001"), owner.m_strArgs);

        CFlashStandIn other;
        other.Create(&owner, 2035, CRect(0, 0, 0, 0));
        Assert::IsFalse(other.FSCommand("RoleReturn", "") != FALSE);
        Assert::AreEqual(2, owner.m_nCalls);
    }

    TEST_METHOD(TheMovieNamePicksTheScreen)
    {
        Assert::AreEqual((int)FLASHSCREEN_ROLEREGIST, GetFlashScreenKind("C:/game/data/main/RoleRegist.dat"));
        Assert::AreEqual((int)FLASHSCREEN_ROLEREGIST, GetFlashScreenKind("C:\\game\\DATA\\MAIN\\roleregist.DAT"));
        Assert::AreEqual((int)FLASHSCREEN_ROLEREGIST, GetFlashScreenKind("RoleRegist.dat"));
        Assert::AreEqual((int)FLASHSCREEN_LOGIN, GetFlashScreenKind("C:/game/data/main/Login.dat"));
        Assert::AreEqual((int)FLASHSCREEN_LOGIN, GetFlashScreenKind("C:\\game/data/main/login.dat"));
        Assert::AreEqual((int)FLASHSCREEN_NONE, GetFlashScreenKind("C:/game/data/main/Login.dat.old"));
        Assert::AreEqual((int)FLASHSCREEN_NONE, GetFlashScreenKind("C:/game/data/main/RoleRegist.dat.bak"));
        Assert::AreEqual((int)FLASHSCREEN_NONE, GetFlashScreenKind("C:/RoleRegist.dat/other"));
        Assert::AreEqual((int)FLASHSCREEN_NONE, GetFlashScreenKind(""));
        Assert::AreEqual((int)FLASHSCREEN_NONE, GetFlashScreenKind(NULL));
    }

    TEST_METHOD(TheScreenGetsWhatTheMovieGot)
    {
        g_objFakeScreenLog.Reset();
        {
            CWnd owner;
            CFlashStandIn flash;
            flash.SetMovie("C:/game/data/main/RoleRegist.dat");
            Assert::AreEqual(0, g_objFakeScreenLog.m_nMade);
            flash.Create(&owner, 2034, CRect(0, 0, 0, 0));
            flash.MoveWindow(0, 0, 1024, 768, TRUE);
            flash.SetMovie("C:/game/data/main/RoleRegist.dat");
            Assert::AreEqual(1, g_objFakeScreenLog.m_nMade);
            Assert::AreEqual((int)FLASHSCREEN_ROLEREGIST, g_objFakeScreenLog.m_nKind);
            Assert::IsTrue(flash.GetScreen() != NULL);
            flash.SetMovie("C:/game/data/main/RoleRegist.dat");
            Assert::AreEqual(1, g_objFakeScreenLog.m_nMade);

            flash.SetVariable("SetRoleType", "3");
            flash.SetVariable("SetExit", "1");
            flash.SetVariable("SetExit", "1");
            flash.SetVariable("SetLoginError", NULL);
            Assert::AreEqual(std::string("SetRoleType=3;SetExit=1;SetExit=1;SetLoginError=;"), g_objFakeScreenLog.m_strVariables);
            Assert::AreEqual("1", (LPCTSTR)flash.GetVariable("SetExit"));
            flash.SetMovieVariable("VAR_FOCUS", "2");
            Assert::AreEqual("2", (LPCTSTR)flash.GetVariable("VAR_FOCUS"));
            Assert::AreEqual(std::string("SetRoleType=3;SetExit=1;SetExit=1;SetLoginError=;"), g_objFakeScreenLog.m_strVariables);
            flash.SetMovieVariable(NULL, "1");
            flash.SetMovieVariable("VAR_ENDTOVC", NULL);
            Assert::AreEqual("", (LPCTSTR)flash.GetVariable("VAR_ENDTOVC"));
            flash.Play();
            flash.Stop();
            Assert::AreEqual(1, g_objFakeScreenLog.m_nPlay);
            Assert::AreEqual(1, g_objFakeScreenLog.m_nStop);
            flash.MoveWindow(10, 20, 300, 400, TRUE);
            Assert::IsTrue(g_objFakeScreenLog.m_rect == CRect(10, 20, 310, 420));

            CFlashStandIn other;
            CFlashStandIn::ShowScreens();
            Assert::AreEqual(1, g_objFakeScreenLog.m_nShow);
            Assert::AreEqual(0, g_objFakeScreenLog.m_nReleased);
        }
        Assert::AreEqual(1, g_objFakeScreenLog.m_nReleased);
        CFlashStandIn::ShowScreens();
        Assert::AreEqual(1, g_objFakeScreenLog.m_nShow);
    }
};
