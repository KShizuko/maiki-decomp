#include "stdafx.h"
#include "MyShell.h"
#include "DlgTotemPotency.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTotemPotency>::value, "");
static_assert(std::is_polymorphic<CDlgTotemPotency>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemPotency::Show), BOOL (CDlgTotemPotency::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemPotency::SetEudemon), void (CDlgTotemPotency::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemPotency::IsCaptureKey), BOOL (CDlgTotemPotency::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTotemPotencyProbe
{
    static_assert(CDlgTotemPotency::IDD == 496, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTotemPotency, m_dwTotemKey), DWORD)
        MK_NEXT(offsetof(CDlgTotemPotency, m_idEudemon), OBJID)
        MK_NEXT(offsetof(CDlgTotemPotency, m_StaNoFund), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemPotency, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemPotency, m_StaCostLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemPotency, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemPotency, m_EdtPotency), CMyEdit)
        MK_NEXT(offsetof(CDlgTotemPotency, m_BtnAuto), CMyButton)
        MK_NEXT(offsetof(CDlgTotemPotency, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgTotemPotency, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgTotemPotencyHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTotemPotencyProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTotemPotency) == RoundUp(o, __alignof(CDlgTotemPotency)));
    }
};
