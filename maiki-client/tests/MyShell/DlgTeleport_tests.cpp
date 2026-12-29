#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeleport.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeleport>::value, "");
static_assert(std::is_polymorphic<CDlgTeleport>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleport::Show), BOOL (CDlgTeleport::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleport::IsPicking), BOOL (CDlgTeleport::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleport::SetMode), void (CDlgTeleport::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleport::ResetMode), void (CDlgTeleport::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);
#define MK_STA(m) MK_NEXT(offsetof(CDlgTeleport, m), CMyStatic)
#define MK_BTN(m) MK_NEXT(offsetof(CDlgTeleport, m), CMyButton)
#define MK_CHK(m) MK_NEXT(offsetof(CDlgTeleport, m), CMyCheck)

struct DlgTeleportProbe
{
    static_assert(CDlgTeleport::IDD == 645, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeleport, m_dwData0E0), DWORD)
        MK_NEXT(offsetof(CDlgTeleport, m_nMode), int)
        MK_BTN(m_BtnClose)
        MK_STA(m_StaInfo3) MK_STA(m_StaTitle) MK_STA(m_StaInfo2) MK_STA(m_StaInfo)
        MK_CHK(m_ChkMentor) MK_CHK(m_ChkLegion) MK_CHK(m_ChkFriend)
        MK_CHK(m_ChkFamily) MK_CHK(m_ChkEnemy) MK_CHK(m_ChkBusiness)
        MK_BTN(m_BtnCloseX) MK_BTN(m_BtnReturn) MK_BTN(m_BtnStay) MK_BTN(m_BtnHelp)
    }
};

TEST_CLASS(ClientDlgTeleportHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeleportProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTeleport) == RoundUp(o, __alignof(CDlgTeleport)));
    }
};
