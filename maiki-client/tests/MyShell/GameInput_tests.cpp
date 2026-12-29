#include "stdafx.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "GameInput.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_polymorphic<CGameInput>::value, "");
static_assert(!std::is_polymorphic<CGameInputStr>::value, "");
static_assert(sizeof(CEncryptString) == 0x20C, "");
static_assert(sizeof(CGameInput) == 0x464, "");
static_assert(sizeof(CGameInputStr) == 0x9CC, "");
static_assert(GI_LSHIFT == 0x2A && GI_RSHIFT == 0x36 && GI_CAPSLOCK == 0x3A && GI_LARROW == 0xCB && GI_RARROW == 0xCD && GI_BACKSPACE == 0x0E && GI_DEL == 0xD3 && GI_NUMDEL == 0x53, "");
static_assert(KEYREPEAT_INTERVAL == 200, "");

struct GameInputProbe
{
    static size_t DI() { return offsetof(CGameInput, m_pDI); }
    static size_t Keyboard() { return offsetof(CGameInput, m_pKeyboard); }
    static size_t Diks() { return offsetof(CGameInput, m_diks); }
    static size_t OldDiks() { return offsetof(CGameInput, m_oldDiks); }
    static size_t Wnd() { return offsetof(CGameInput, m_hWnd); }
    static size_t Delay() { return offsetof(CGameInput, m_dwDelay); }
    static size_t BeginDelay() { return offsetof(CGameInput, m_dwBeginDelay); }
    static size_t Rand() { return offsetof(CGameInput, m_objRand); }
    static size_t Cmd() { return offsetof(CGameInput, m_szCmd); }
    static size_t MaxLength() { return offsetof(CGameInputStr, m_nMaxLength); }
    static size_t Str() { return offsetof(CGameInputStr, m_szStr); }
    static size_t CursorPos() { return offsetof(CGameInputStr, m_nCursorPos); }
    static size_t OldChar() { return offsetof(CGameInputStr, m_ucOldChar); }
    static size_t Repeat() { return offsetof(CGameInputStr, m_dwRepeat); }
    static size_t BRepeat() { return offsetof(CGameInputStr, m_bRepeat); }
    static size_t Mask() { return offsetof(CGameInputStr, m_bMask); }
    static size_t BackSpace() { return offsetof(CGameInputStr, m_bBackSpaceRepate); }
    static size_t Del() { return offsetof(CGameInputStr, m_bDelRepate); }
    static size_t Arrow() { return offsetof(CGameInputStr, m_bArrowRepate); }
    static size_t ArrowTime() { return offsetof(CGameInputStr, m_dwArrowRepate); }
    static size_t Text() { return offsetof(CGameInputStr, m_strText); }
    static size_t KeySet() { return offsetof(CGameInputStr, m_bKeySet); }
    static size_t Encode() { return offsetof(CGameInputStr, m_bEncode); }
    static size_t RandKey() { return offsetof(CGameInputStr, m_bRandKey); }
    static size_t Uppercase() { return offsetof(CGameInputStr, m_bUppercase); }
    static size_t Key() { return offsetof(CGameInputStr, m_ucKey); }
    static size_t Temp() { return offsetof(CGameInputStr, m_strTemp); }
    static void SetUppercase(CGameInputStr& input, BOOL b) { input.m_bUppercase = b; }
};

TEST_CLASS(ClientGameInput)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCodeReadsThem)
    {
        Assert::IsTrue(GameInputProbe::DI() == 0x4);
        Assert::IsTrue(GameInputProbe::Keyboard() == 0x8);
        Assert::IsTrue(GameInputProbe::Diks() == 0xC);
        Assert::IsTrue(GameInputProbe::OldDiks() == 0x10C);
        Assert::IsTrue(GameInputProbe::Wnd() == 0x20C);
        Assert::IsTrue(GameInputProbe::Delay() == 0x210);
        Assert::IsTrue(GameInputProbe::BeginDelay() == 0x214);
        Assert::IsTrue(GameInputProbe::Rand() == 0x218);
        Assert::IsTrue(GameInputProbe::Cmd() == 0x424);
        Assert::IsTrue(GameInputProbe::MaxLength() == 0x464);
        Assert::IsTrue(GameInputProbe::Str() == 0x468);
        Assert::IsTrue(GameInputProbe::CursorPos() == 0x568);
        Assert::IsTrue(GameInputProbe::OldChar() == 0x56C);
        Assert::IsTrue(GameInputProbe::Repeat() == 0x570);
        Assert::IsTrue(GameInputProbe::BRepeat() == 0x574);
        Assert::IsTrue(GameInputProbe::Mask() == 0x578);
        Assert::IsTrue(GameInputProbe::BackSpace() == 0x57C);
        Assert::IsTrue(GameInputProbe::Del() == 0x584);
        Assert::IsTrue(GameInputProbe::Arrow() == 0x58C);
        Assert::IsTrue(GameInputProbe::ArrowTime() == 0x590);
        Assert::IsTrue(GameInputProbe::Text() == 0x594);
        Assert::IsTrue(GameInputProbe::KeySet() == 0x7A0);
        Assert::IsTrue(GameInputProbe::Encode() == 0x7A4);
        Assert::IsTrue(GameInputProbe::RandKey() == 0x7A8);
        Assert::IsTrue(GameInputProbe::Uppercase() == 0x7AC);
        Assert::IsTrue(GameInputProbe::Key() == 0x7B0);
        Assert::IsTrue(GameInputProbe::Temp() == 0x7C0);
    }

    TEST_METHOD(TheStringAndTheKeyMap)
    {
        CGameInputStr input;
        CEncryptString text;
        text.SetString("hello");
        Assert::IsTrue(input.SetStr(text, NULL) != FALSE);
        Assert::AreEqual("hello", input.GetStr());
        Assert::IsTrue(input.m_bKeySet == FALSE);
        Assert::IsTrue(input.SetStr(text, "seed") == FALSE);
        Assert::AreEqual("", input.GetStr());
        Assert::IsTrue(input.m_bKeySet != FALSE);
        Assert::IsTrue(input.SetStr(text, "seed") != FALSE);
        Assert::AreEqual("hello", input.GetStr());
        GameInputProbe::SetUppercase(input, FALSE);
        Assert::AreEqual('1', input.Key2Char((unsigned char) GI_1));
        Assert::AreEqual('0', input.Key2Char((unsigned char) GI_0));
        Assert::AreEqual('7', input.Key2Char((unsigned char) GI_NUM7));
        Assert::AreEqual('0', input.Key2Char((unsigned char) GI_NUM0));
        Assert::AreEqual('a', input.Key2Char((unsigned char) GI_A));
        Assert::AreEqual('-', input.Key2Char((unsigned char) 0x0C));
        Assert::AreEqual('.', input.Key2Char((unsigned char) 0x34));
        Assert::AreEqual('.', input.Key2Char((unsigned char) GI_NUMDEL));
        Assert::AreEqual('-', input.Key2Char((unsigned char) 0x4A));
        Assert::AreEqual((char) 0, input.Key2Char((unsigned char) GI_ENTER));
        GameInputProbe::SetUppercase(input, TRUE);
        Assert::AreEqual('A', input.Key2Char((unsigned char) GI_A));
        Assert::AreEqual('_', input.Key2Char((unsigned char) 0x0C));
        Assert::AreEqual((int) (GI_A + 0x80), (int) input.Char2Key('A'));
        Assert::AreEqual((int) GI_A, (int) input.Char2Key('a'));
        Assert::AreEqual((int) (GI_1 + 0x80), (int) input.Char2Key('1'));
        Assert::AreEqual((int) (0x0C + 0x80), (int) input.Char2Key('_'));
        Assert::AreEqual((int) 0, (int) input.Char2Key('!'));
        input.Destroy();
        Assert::AreEqual("", input.GetStr());
    }
};
