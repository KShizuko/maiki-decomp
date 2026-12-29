#include "stdafx.h"
#include "MyShell.h"
#include "DlgConfirm.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgConfirm>::value, "");
static_assert(CDlgConfirm::IDD == 158, "");
static_assert(sizeof(CONFIRM_KEYWORD) == 0x38, "");
static_assert(TRADE_CONFIRM == 0 && EXIT_CONFIRM == 22 && TEAMDISMISS_CONFIRM == 33 && FACTIONADDENEMY_CONFIRM == 36, "");
static_assert(CONFIRM_TYPE_85 == 0x55 && CONFIRM_TYPE_TEXT == 0xF423F, "");
static_assert(ACTION_MSG_WIDTH == 20, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef char ConfirmName[128];
typedef char ConfirmText[256];
typedef BOOL ConfirmLine[10];

struct DlgConfirmProbe
{
    static size_t PtRole() { return offsetof(CDlgConfirm, m_ptRole); }
    static size_t SimpleRole() { return offsetof(CDlgConfirm, m_SimpleRole); }
    static size_t ItemType() { return offsetof(CDlgConfirm, m_idItemType); }
    static size_t Name() { return offsetof(CDlgConfirm, m_szName); }
    static size_t IconWidth() { return offsetof(CDlgConfirm, m_nIconWidth); }
    static size_t IconHeight() { return offsetof(CDlgConfirm, m_nIconHeight); }
    static size_t RichText() { return offsetof(CDlgConfirm, m_bRichText); }
    static size_t Text() { return offsetof(CDlgConfirm, m_strText); }
    static size_t Text2() { return offsetof(CDlgConfirm, m_strText2); }
    static size_t LeftLeft() { return offsetof(CDlgConfirm, m_nLeftLeft); }
    static size_t Type() { return offsetof(CDlgConfirm, m_uType); }
    static size_t EdtNum() { return offsetof(CDlgConfirm, m_nEdtNum); }
    static size_t EndTime() { return offsetof(CDlgConfirm, m_dwEndTime); }
    static size_t Skip() { return offsetof(CDlgConfirm, m_nSkip); }
    static size_t TargetID() { return offsetof(CDlgConfirm, m_TargetID); }
    static size_t Line() { return offsetof(CDlgConfirm, m_nLine); }
    static size_t LineFlags() { return offsetof(CDlgConfirm, m_bLine); }
    static size_t RcOk() { return offsetof(CDlgConfirm, m_rcBtnOk); }
    static size_t RcCancel() { return offsetof(CDlgConfirm, m_rcBtnCancel); }
    static size_t RcSpecial() { return offsetof(CDlgConfirm, m_rcBtnSpecial); }
    static size_t RcEdtName() { return offsetof(CDlgConfirm, m_rcEdtName); }
    static size_t RcExercise() { return offsetof(CDlgConfirm, m_rcBtnExercise); }
    static size_t Width() { return offsetof(CDlgConfirm, m_nWidth); }
    static size_t Data5A8() { return offsetof(CDlgConfirm, m_bData5A8); }
    static size_t Keyword() { return offsetof(CDlgConfirm, m_setKeyword); }
};

TEST_CLASS(ClientDlgConfirmHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(sizeof(C3DSimpleRole) == 0x88);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgConfirm, m_dwData0E0), DWORD)
        MK_NEXT(offsetof(CDlgConfirm, m_bData0E4), BYTE)
        MK_NEXT(offsetof(CDlgConfirm, m_dwData0E8), DWORD)
        MK_NEXT(DlgConfirmProbe::PtRole(), CPoint)
        MK_NEXT(DlgConfirmProbe::SimpleRole(), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgConfirm, m_dwData17C), DWORD)
        MK_NEXT(DlgConfirmProbe::ItemType(), OBJID)
        MK_NEXT(DlgConfirmProbe::Name(), ConfirmName)
        MK_NEXT(DlgConfirmProbe::IconWidth(), int)
        MK_NEXT(DlgConfirmProbe::IconHeight(), int)
        MK_NEXT(DlgConfirmProbe::RichText(), BOOL)
        MK_NEXT(DlgConfirmProbe::Text(), ConfirmText)
        MK_NEXT(DlgConfirmProbe::Text2(), ConfirmText)
        MK_NEXT(DlgConfirmProbe::LeftLeft(), int)
        MK_NEXT(DlgConfirmProbe::Type(), UINT)
        MK_NEXT(DlgConfirmProbe::EdtNum(), int)
        MK_NEXT(DlgConfirmProbe::EndTime(), DWORD)
        MK_NEXT(DlgConfirmProbe::Skip(), int)
        MK_NEXT(DlgConfirmProbe::TargetID(), OBJID)
        MK_NEXT(offsetof(CDlgConfirm, m_szText428), ConfirmText)
        MK_NEXT(DlgConfirmProbe::Line(), int)
        MK_NEXT(DlgConfirmProbe::LineFlags(), ConfirmLine)
        MK_NEXT(DlgConfirmProbe::RcOk(), CRect)
        MK_NEXT(DlgConfirmProbe::RcCancel(), CRect)
        MK_NEXT(DlgConfirmProbe::RcSpecial(), CRect)
        MK_NEXT(DlgConfirmProbe::RcEdtName(), CRect)
        MK_NEXT(DlgConfirmProbe::RcExercise(), CRect)
        MK_NEXT(DlgConfirmProbe::Width(), int)
        MK_NEXT(DlgConfirmProbe::Data5A8(), BYTE)
        MK_NEXT(DlgConfirmProbe::Keyword(), std::vector<CONFIRM_KEYWORD>)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnExercise), CMyButton)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnPartner), CMyButton)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnRegister), CMyButton)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmStaRole), CMyStatic)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmImg), CMyImage)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmEdtData), CMyEdit)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmEdtName), CMyEdit)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgConfirm, m_ConfirmBtnSpecial), CMyButton)
        Assert::IsTrue(sizeof(CDlgConfirm) == RoundUp(o, __alignof(CDlgConfirm)));
    }

    TEST_METHOD(TheDonationsGoldInMagicStonesIsRoundedUp)
    {
        const float fRate = 1.369863e-5f;
        Assert::AreEqual(0x3765D32Bu, *(const unsigned int*)&fRate);
        Assert::AreEqual(0, NobilityGoldToEmoney(0));
        Assert::AreEqual(1, NobilityGoldToEmoney(1));
        Assert::AreEqual(1, NobilityGoldToEmoney(72000));
        Assert::AreEqual(2, NobilityGoldToEmoney(73100));
        Assert::AreEqual(42, NobilityGoldToEmoney(3000000));
        Assert::AreEqual(54795, NobilityGoldToEmoney(4000000000u));
    }
};
