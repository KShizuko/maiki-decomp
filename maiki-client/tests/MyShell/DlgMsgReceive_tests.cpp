#include "stdafx.h"
#include "MyShell.h"
#include "DlgMsgReceive.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMsgReceive>::value, "");
static_assert(std::is_polymorphic<CDlgMsgReceive>::value, "");
static_assert(std::is_same<decltype(&CDlgMsgReceive::Show), BOOL (CDlgMsgReceive::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMsgReceiveProbe
{
    static_assert(CDlgMsgReceive::IDD == 238, "");
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMsgReceive, m_nCurIndex), int)
        MK_NEXT(offsetof(CDlgMsgReceive, m_btType), BYTE)
        MK_NEXT(offsetof(CDlgMsgReceive, m_szReceiveName), char[32])
        MK_NEXT(offsetof(CDlgMsgReceive, m_EdtMsgReceive), CMyEdit)
        MK_NEXT(offsetof(CDlgMsgReceive, m_StaNameTip), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgReceive, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgReceive, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMsgReceive, m_MsgReceiveTime), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgReceive, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgMsgReceive, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgMsgReceive, m_MsgReceiveName), CMyStatic)
        MK_NEXT(offsetof(CDlgMsgReceive, m_MsgReceiveClose), CMyButton)
        MK_NEXT(offsetof(CDlgMsgReceive, m_MsgReceiveRevert), CMyButton)
        Assert::IsTrue(sizeof(CDlgMsgReceive) == RoundUp(o, __alignof(CDlgMsgReceive)));
    }
};

TEST_CLASS(ClientDlgMsgReceiveHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgMsgReceiveProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMsgReceive, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMsgReceive, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
