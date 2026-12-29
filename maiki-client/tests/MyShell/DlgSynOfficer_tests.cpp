#include "stdafx.h"
#include "MyShell.h"
#include "DlgSynOfficer.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSynOfficer>::value, "");
static_assert(std::is_polymorphic<CDlgSynOfficer>::value, "");
static_assert(std::is_same<decltype(&CDlgSynOfficer::Show), BOOL (CDlgSynOfficer::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgSynOfficer::Refresh), void (CDlgSynOfficer::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgSynOfficer::GetAssistantPos), USHORT (CDlgSynOfficer::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSynOfficerProbe
{
    static_assert(CDlgSynOfficer::IDD == 520, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSynOfficer, m_StaPos), CMyStatic)
        MK_NEXT(offsetof(CDlgSynOfficer, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgSynOfficer, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgSynOfficer, m_LstOfficer), CMyList)
        MK_NEXT(offsetof(CDlgSynOfficer, m_BtnDismiss), CMyButton)
        MK_NEXT(offsetof(CDlgSynOfficer, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSynOfficer, m_idOfficer), OBJID)
        MK_NEXT(offsetof(CDlgSynOfficer, m_nSel), int)
        MK_NEXT(offsetof(CDlgSynOfficer, m_nMode), int)
    }
};

TEST_CLASS(ClientDlgSynOfficerHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgSynOfficerProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgSynOfficer) == RoundUp(o, __alignof(CDlgSynOfficer)));
    }
};
