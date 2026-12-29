#include "stdafx.h"
#include "MyShell.h"
#include "MyStatic.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientMfcText)
{
public:
    TEST_METHOD(ATextOnAWindowThatIsNotThereIsLost)
    {
        CWnd wnd;
        bool bThrown = false;
        try { wnd.SetWindowText("Sunflowers"); }
        catch (CException* e) { e->Delete(); bThrown = true; }
        Assert::IsFalse(bThrown);
    }

    TEST_METHOD(ATextOnAWindowIsSet)
    {
        CWnd wnd;
        wnd.m_hWnd = ::CreateWindowExA(0, "STATIC", "", WS_POPUP, 0, 0, 10, 10, NULL, NULL, NULL, NULL);
        Assert::IsNotNull(wnd.m_hWnd);
        wnd.SetWindowText("Sunflowers");
        char szText[32] = "";
        ::GetWindowTextA(wnd.m_hWnd, szText, 32);
        ::DestroyWindow(wnd.m_hWnd);
        wnd.m_hWnd = NULL;
        Assert::AreEqual("Sunflowers", szText);
    }
};
