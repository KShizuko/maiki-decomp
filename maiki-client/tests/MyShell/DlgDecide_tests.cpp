#include "stdafx.h"
#include "MyShell.h"
#include "DlgDecide.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgDecide>::value, "");
static_assert(sizeof(DECIDE_KEYWORD) == 0x44, "");
static_assert(offsetof(DECIDE_KEYWORD, dwColor) == 0x40, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDecideProbe
{
    static size_t Type() { return offsetof(CDlgDecide, m_nType); }
    static size_t Flag() { return offsetof(CDlgDecide, m_nFlag); }
    static size_t Text() { return offsetof(CDlgDecide, m_szText); }
    static size_t EndTime() { return offsetof(CDlgDecide, m_dwEndTime); }
    static size_t Data() { return offsetof(CDlgDecide, m_dwData); }
    static size_t Effect() { return offsetof(CDlgDecide, m_objEffect); }
    static size_t AgreeFocus() { return offsetof(CDlgDecide, m_bAgreeFocus); }
    static size_t RefuseFocus() { return offsetof(CDlgDecide, m_bRefuseFocus); }
    static size_t Keyword() { return offsetof(CDlgDecide, m_setKeyword); }
    static size_t Name() { return offsetof(CDlgDecide, m_szName); }
    static size_t SynName() { return offsetof(CDlgDecide, m_szSynName); }
};

TEST_CLASS(ClientDlgDecideHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgDecide::IDD == 421);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgDecideProbe::Type(), int)
        MK_NEXT(DlgDecideProbe::Flag(), int)
        MK_NEXT(DlgDecideProbe::Text(), char[256])
        MK_NEXT(DlgDecideProbe::EndTime(), DWORD)
        MK_NEXT(DlgDecideProbe::Data(), DWORD)
        MK_NEXT(DlgDecideProbe::Effect(), CRoleEffect)
        Assert::IsTrue(sizeof(CRoleEffect) == 0x14);
        MK_NEXT(DlgDecideProbe::AgreeFocus(), BOOL)
        MK_NEXT(DlgDecideProbe::RefuseFocus(), BOOL)
        MK_NEXT(DlgDecideProbe::Keyword(), std::vector<DECIDE_KEYWORD>)
        MK_NEXT(DlgDecideProbe::Name(), char[256])
        MK_NEXT(DlgDecideProbe::SynName(), char[256])
        MK_NEXT(offsetof(CDlgDecide, m_ImgFamily4), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgFamily3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgFamily2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgFamily1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgCombat4), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgCombat3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgCombat2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgCombat1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTradeC), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTradeB), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTradeA), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeamB2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeamB1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeamA3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeamA2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeamA1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeacherB2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeacherB1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeacherA3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeacherA2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgTeacherA1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynB3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynB2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynB1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynA3), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynA2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgSynA1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgMarryB2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgMarryB1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgMarryA2), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgMarryA1), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_ImgFriend), CMyImage)
        MK_NEXT(offsetof(CDlgDecide, m_BtnMarryRefuse), CMyButton)
        MK_NEXT(offsetof(CDlgDecide, m_BtnMarryAgree), CMyButton)
        MK_NEXT(offsetof(CDlgDecide, m_BtnRefuse), CMyButton)
        MK_NEXT(offsetof(CDlgDecide, m_BtnAgree), CMyButton)
        Assert::IsTrue(sizeof(CDlgDecide) == RoundUp(o, __alignof(CDlgDecide)));
    }
};
