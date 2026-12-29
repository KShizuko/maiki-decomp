#include "stdafx.h"
#include "MyShell.h"
#include "DlgNorMsg.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNorMsg>::value, "");
static_assert(std::is_polymorphic<CDlgNorMsg>::value, "");
static_assert(std::is_same<decltype(&CDlgNorMsg::Show), BOOL (CDlgNorMsg::*)()>::value, "");
static_assert(CDlgNorMsg::IDD == 326, "");
static_assert(_MSGDLG_SETRECT == 25, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNorMsgProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNorMsg, m_bThumbMoved), bool)
        MK_NEXT(offsetof(CDlgNorMsg, m_nTrackBase), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_nTrackLength), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_bChannelShow), bool)
        MK_NEXT(offsetof(CDlgNorMsg, m_nThumbPos), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_bDrag), bool)
        MK_NEXT(offsetof(CDlgNorMsg, m_bThumbSet), bool)
        MK_NEXT(offsetof(CDlgNorMsg, m_nThumbTime), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_nDragOffset), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_bShowBk), bool)
        MK_NEXT(offsetof(CDlgNorMsg, m_nMsgUpDown), int)
        MK_NEXT(offsetof(CDlgNorMsg, m_btnUp), CMyButton)
        MK_NEXT(offsetof(CDlgNorMsg, m_btnThumb), CMyButton)
        MK_NEXT(offsetof(CDlgNorMsg, m_btnChannel), CMyButton)
        MK_NEXT(offsetof(CDlgNorMsg, m_btnDown), CMyButton)
        MK_NEXT(offsetof(CDlgNorMsg, m_btnChange), CMyPackButton)
        Assert::IsTrue(sizeof(CDlgNorMsg) == RoundUp(o, __alignof(CDlgNorMsg)));
    }
};

TEST_CLASS(ClientDlgNorMsgHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNorMsgProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNorMsg, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNorMsg, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
