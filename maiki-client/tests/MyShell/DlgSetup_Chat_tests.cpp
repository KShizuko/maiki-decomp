#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup_Chat.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup_Chat>::value, "");
static_assert(std::is_polymorphic<CDlgSetup_Chat>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Chat::Show), void (CDlgSetup_Chat::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupChatProbe
{
    static_assert(CDlgSetup_Chat::IDD == 303, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup_Chat, m_setFontSize), std::vector<unsigned short>)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_setFontName), std::vector<std::string>)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nBlackNameTop), int)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nCurFontSize), int)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nCurFontName), int)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nChatSetMode), int)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_usCurChannel), unsigned short)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_dwColor), DWORD[10])
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nColorLog), int[5])
        MK_NEXT(offsetof(CDlgSetup_Chat, m_bColorImg), BOOL)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_nCurBlackName), int)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_dwBlackNameData), DWORD)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_szBlackName), char[64])
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnCustomize), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnChannelSet), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgFontSet), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_StaFontSize), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_StaFontName), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkChatBg), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnFontSizeAdd), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnFontSizeSub), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnFontNameAdd), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnFontNameSub), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName8), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName7), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_SliderBlackName), CMySlider)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnBlackNameUp), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnBlackNameDown), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_GridColor), CMyGrid)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgBlackName), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgChannel), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName6), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName5), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName4), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName3), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName2), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkName1), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_EditBlackName), CMyEdit)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnDelBlackName), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnBlackName), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnAddBlackName), CMyButton)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkTeam), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkSec), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkPub), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkFriend), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ChkBan), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_BtnColorSet), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor1), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor2), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor3), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor4), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor5), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor6), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor7), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor8), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor9), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgColor10), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgFriend), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgPub), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgSec), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgTeam), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Chat, m_ImgBan), CMyImage)
    }
};

TEST_CLASS(ClientDlgSetupChatHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupChatProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup_Chat) == RoundUp(o, __alignof(CDlgSetup_Chat)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup_Chat, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSetup_Chat, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
