#include "stdafx.h"
#include "MyShell.h"
#include "DlgMsgSend.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMsgSend>::value, "");
static_assert(std::is_polymorphic<CDlgMsgSend>::value, "");
static_assert(std::is_same<decltype(&CDlgMsgSend::Show), BOOL (CDlgMsgSend::*)()>::value, "");
static_assert(CDlgMsgSend::IDD == 232, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMsgSendProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMsgSend, m_FriendID), OBJID)
        MK_NEXT(offsetof(CDlgMsgSend, m_btType), BYTE)
        MK_NEXT(offsetof(CDlgMsgSend, m_dwSendTime), DWORD)
        MK_NEXT(offsetof(CDlgMsgSend, m_ImgBk), CMyImage)
        MK_NEXT(offsetof(CDlgMsgSend, m_BtnEmotion), CMyButton)
        MK_NEXT(offsetof(CDlgMsgSend, m_StaNameTip), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgSend, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMsgSend, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgSend, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMsgSend, m_MsgSendData), CMyEdit)
        MK_NEXT(offsetof(CDlgMsgSend, m_MsgSendSend), CMyButton)
        MK_NEXT(offsetof(CDlgMsgSend, m_MsgSendName), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgSend, m_MsgSendClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgMsgSend) == RoundUp(o, __alignof(CDlgMsgSend)));
    }
};

TEST_CLASS(ClientDlgMsgSendHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgMsgSendProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMsgSend, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMsgSend, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
