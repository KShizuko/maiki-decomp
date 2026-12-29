#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup_Hotkey.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup_Hotkey>::value, "");
static_assert(std::is_polymorphic<CDlgSetup_Hotkey>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Hotkey::Show), void (CDlgSetup_Hotkey::*)(int, int)>::value, "");
static_assert(HOTKEYF_SHIFT == 1 && HOTKEYF_CONTROL == 2 && HOTKEYF_ALT == 4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupHotkeyProbe
{
    static_assert(CDlgSetup_Hotkey::IDD == 304, "");
    static_assert(IDC_BTN_UP == 1477 && IDC_BTN_DOWN == 1478 && IDC_LIST_HOTKEYN == 1594 && IDC_LIST_HOTKEYM == 1593 && IDC_BTN_SETKEY == 1591
                  && IDC_BTN_RESETKEYS == 1592 && IDC_STA_KEY == 1590, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_StaKey), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_ListHotKeyN), CMyList)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_ListHotKeyM), CMyList)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_BtnSetKey), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_BtnResetKey), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_nHotKeyIndex), int)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_nListIndex), int)
        MK_NEXT(offsetof(CDlgSetup_Hotkey, m_nSelIndex), int)
    }
};

TEST_CLASS(ClientDlgSetupHotkeyHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupHotkeyProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup_Hotkey) == RoundUp(o, __alignof(CDlgSetup_Hotkey)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup_Hotkey, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSetup_Hotkey, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
    TEST_METHOD(AHotkeysTextNamesItsModifiersAndItsKey)
    {
        const struct { int nValue; const char* psz; } a[] = { { 2081, "CTRL + Q" }, { 1065, "SHIFT + A" }, { 3066, "CTRL + SHIFT + B" }, { 4048, "ALT + 0" },
            { 5112, "SHIFT + ALT + F1" }, { 6123, "CTRL + ALT + F12" }, { 65, "A" }, { 7065, "A" }, { 2124, "CTRL + |" } };
        for (int i = 0; i < sizeof(a) / sizeof(a[0]); i++)
        {
            CString str;
            HotkeyValueText(a[i].nValue, &str);
            Assert::AreEqual(a[i].psz, (LPCTSTR)str);
        }
        CString strNone;
        HotkeyValueText(-1, &strNone);
        Assert::AreEqual("", (LPCTSTR)strNone);
        const struct { int nValue; int nLength; } z[] = { { 0, 0 }, { 2000, 7 } };
        for (int i = 0; i < 2; i++)
        {
            CString str;
            HotkeyValueText(z[i].nValue, &str);
            Assert::AreEqual(z[i].nLength, str.GetLength());
        }
    }
    static BOOL Parse(const char* a, const char* b, const char* c, int* pnValue)
    {
        std::vector<std::string> setWord;
        if (a) setWord.push_back(a);
        if (b) setWord.push_back(b);
        if (c) setWord.push_back(c);
        return HotkeyFromWords(setWord, pnValue);
    }
    TEST_METHOD(AHotkeysWordsGiveItsNumber)
    {
        int n = 0;
        Assert::IsTrue(Parse("CTRL ", " Q", NULL, &n)); Assert::AreEqual(2081, n);
        Assert::IsTrue(Parse("CTRL", "Q", NULL, &n)); Assert::AreEqual(2081, n);
        Assert::IsTrue(Parse("ALT ", " SHIFT ", " F5", &n)); Assert::AreEqual(5116, n);
        Assert::IsTrue(Parse("SHIFT ", " CTRL ", " F12", &n)); Assert::AreEqual(3123, n);
        Assert::IsTrue(Parse("7", NULL, NULL, &n)); Assert::AreEqual(55, n);
        n = 77;
        Assert::IsFalse(Parse("ALT", NULL, NULL, &n)); Assert::AreEqual(77, n);
        Assert::IsFalse(Parse("CTRL ", " ALT", NULL, &n));
    }
    TEST_METHOD(TheKeysHeldBecomeAText)
    {
        CString str;
        Assert::IsTrue(HotkeyPressedText(FALSE, FALSE, TRUE, 'Q', &str)); Assert::AreEqual("CTRL + Q", (LPCTSTR)str);
        str.Empty(); Assert::IsTrue(HotkeyPressedText(TRUE, FALSE, FALSE, VK_F10, &str)); Assert::AreEqual("ALT + F10", (LPCTSTR)str);
        str.Empty(); Assert::IsTrue(HotkeyPressedText(FALSE, TRUE, FALSE, VK_SHIFT, &str)); Assert::AreEqual("SHIFT", (LPCTSTR)str);
        str.Empty(); Assert::IsTrue(HotkeyPressedText(FALSE, FALSE, FALSE, '0', &str)); Assert::AreEqual("0", (LPCTSTR)str);
        str.Empty(); Assert::IsFalse(HotkeyPressedText(TRUE, TRUE, FALSE, 'A', &str)); Assert::AreEqual("ALT + SHIFT + A", (LPCTSTR)str);
    }
};
