#include "stdafx.h"
#include "MyShell.h"
#include "DlgNewsChannel.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNewsChannel>::value, "");
static_assert(std::is_polymorphic<CDlgNewsChannel>::value, "");
static_assert(std::is_same<decltype(&CDlgNewsChannel::Show), BOOL (CDlgNewsChannel::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNewsChannelProbe
{
    static_assert(CDlgNewsChannel::IDD == 599, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgNewsChannel, m_pChkChannel), CMyCheck*[30])
        MK_NEXT(offsetof(CDlgNewsChannel, m_pStaChannel), CMyStatic*[30])
        MK_NEXT(offsetof(CDlgNewsChannel, m_nChannel), int[30])
        MK_NEXT(offsetof(CDlgNewsChannel, m_bShowNews), BOOL)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaAllLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaHideLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkAll), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkHide), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNewsChannel, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel1), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel2), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel3), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel4), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel5), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel6), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel7), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel8), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel9), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel10), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel11), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel12), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel13), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel14), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel15), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel16), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel17), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel18), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel19), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel20), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel21), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel22), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel23), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel24), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel25), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel26), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel27), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel28), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel29), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_StaChannel30), CMyStatic)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel9), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel8), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel7), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel6), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel5), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel4), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel30), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel3), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel29), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel28), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel27), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel26), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel25), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel24), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel23), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel22), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel21), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel20), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel2), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel19), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel18), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel17), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel16), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel15), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel14), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel13), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel12), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel11), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel10), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_ChkChannel1), CMyCheck)
        MK_NEXT(offsetof(CDlgNewsChannel, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgNewsChannel, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgNewsChannelHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgNewsChannelProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgNewsChannel) == RoundUp(o, __alignof(CDlgNewsChannel)));
    }
};
