#include "stdafx.h"
#include "MyShell.h"
#include "DlgTalk.h"
#include "NetworkDef.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgTalk>::value, "");
static_assert(std::is_polymorphic<CDlgTalk>::value, "");
static_assert(std::is_same<decltype(&CDlgTalk::Show), BOOL (CDlgTalk::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTalk::AfterCreate), void (CDlgTalk::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTalk::IsCaptureKey), BOOL (CDlgTalk::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTalk::SetTalkName), void (CDlgTalk::*)(const char*, UINT)>::value, "");
static_assert(std::is_same<decltype(&CDlgTalk::GetTalkChannel), int (CDlgTalk::*)()>::value, "");
static_assert(std::is_same<decltype(&MarkChatWords), int (*)(const char*, char*, int)>::value, "");
static_assert(std::is_same<decltype(&CopyChatWords), int (*)(const char*, char*, int)>::value, "");
static_assert(GM_CLICK == 0x138F, "");
static_assert(IDD_MENU_TALK == 174 && IDD_DIALOG_TALKTARGET == 345, "");
static_assert(MENU_TALK_CLICK == 5000 && G_CLICK == 5001 && S_CLICK == 5002 && D_CLICK == 5003 && B_CLICK == 5004 && H_CLICK == 5005, "");
static_assert(_TXTATR_NORMAL == 2000 && _TXTATR_PRIVATE == 2001 && _TXTATR_TEAM == 2003 && _TXTATR_SYNDICATE == 2004 && _TXTATR_SYSTEM == 2005 && _TXTATR_TALK == 2007 && _TXTATR_FRIEND == 2009, "");
static_assert(_MAX_WORDS_PS == 2, "");
static_assert(WM_MY_MESSAGE == 0x464, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef char		TlkNames[10][16];
typedef UINT		TlkModes[10];
typedef CRect		TlkRects[8];

struct DlgTalkProbe
{
    static_assert(CDlgTalk::IDD == 145, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTalk, m_uTalkMode), UINT)
        MK_NEXT(offsetof(CDlgTalk, m_strTargetName), TlkNames)
        MK_NEXT(offsetof(CDlgTalk, m_uTargetTalkMode), TlkModes)
        MK_NEXT(offsetof(CDlgTalk, m_nTargetAmount), int)
        MK_NEXT(offsetof(CDlgTalk, m_nCurTargetIndex), int)
        MK_NEXT(offsetof(CDlgTalk, m_MenuTalk), CMenuTalk)
        MK_NEXT(offsetof(CDlgTalk, m_DlgListBox), CDlgTalkTarget)
        MK_NEXT(offsetof(CDlgTalk, m_DlgListAction), CDlgTxtAction)
        MK_NEXT(offsetof(CDlgTalk, m_bEnter), bool)
        MK_NEXT(offsetof(CDlgTalk, m_bGameMsgEx), bool)
        MK_NEXT(offsetof(CDlgTalk, m_BkBmp), CBitmap)
        MK_NEXT(offsetof(CDlgTalk, m_ListBox), CListBox)
        MK_NEXT(offsetof(CDlgTalk, m_dwLastTime), DWORD)
        MK_NEXT(offsetof(CDlgTalk, m_nListAmount), int)
        MK_NEXT(offsetof(CDlgTalk, m_nListIndex), int)
        MK_NEXT(offsetof(CDlgTalk, m_TalkPlayerID), OBJID)
        MK_NEXT(offsetof(CDlgTalk, m_uAddBtnMode), UINT)
        MK_NEXT(offsetof(CDlgTalk, m_uDelIndex), UINT)
        MK_NEXT(offsetof(CDlgTalk, m_PrgRect), TlkRects)
        MK_NEXT(offsetof(CDlgTalk, m_bMouseMove), BOOL)
        MK_NEXT(offsetof(CDlgTalk, m_bData1E7C), bool)
        MK_NEXT(offsetof(CDlgTalk, m_strTalkName), std::string)
        MK_NEXT(offsetof(CDlgTalk, m_strAdMsg), std::string)
        MK_NEXT(offsetof(CDlgTalk, m_nBarPosX), int)
        MK_NEXT(offsetof(CDlgTalk, m_nBarPosY), int)
        MK_NEXT(offsetof(CDlgTalk, m_StaTxtAction), CMyStatic)
        MK_NEXT(offsetof(CDlgTalk, m_TargetListBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_EmotionListBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_ViewEquipBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkActBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkMyChatBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkClearBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_HideGoodBox), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkDataCob), CMyCombo)
        MK_NEXT(offsetof(CDlgTalk, m_TalkNameEdt), CMyEdit)
        MK_NEXT(offsetof(CDlgTalk, m_TalkModeImg), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkSendBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkMipmapBtn), CMyCheck)
        MK_NEXT(offsetof(CDlgTalk, m_TalkHelpBtn), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_TalkPkChk), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_BtnVip), CMyButton)
        MK_NEXT(offsetof(CDlgTalk, m_bFocusNameEdt), BOOL)
        MK_NEXT(offsetof(CDlgTalk, m_nTextActionIndex), int)
        MK_NEXT(offsetof(CDlgTalk, m_dwFlashTime), DWORD)
        MK_NEXT(offsetof(CDlgTalk, m_bTestReply), BOOL)
    }
};

TEST_CLASS(ClientDlgTalkHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTalkProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTalk) == RoundUp(o, __alignof(CDlgTalk)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTalk, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTalk, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
