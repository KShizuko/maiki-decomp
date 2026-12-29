#include "stdafx.h"
#include "MyShell.h"
#include "DlgAffinity.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgAffinity>::value, "");
static_assert(std::is_polymorphic<CDlgAffinity>::value, "");
static_assert(std::is_same<decltype(&CDlgAffinity::Show), BOOL (CDlgAffinity::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgAffinityProbe
{
    static size_t Affinity() { return offsetof(CDlgAffinity, m_btAffinity); }
    static size_t Target() { return offsetof(CDlgAffinity, m_idTarget); }
    static size_t Item() { return offsetof(CDlgAffinity, m_idItem); }
};

TEST_CLASS(ClientDlgAffinityHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(CDlgAffinity::IDD == 444);
        MK_NEXT(DlgAffinityProbe::Affinity(), BYTE)
        MK_NEXT(DlgAffinityProbe::Target(), OBJID)
        MK_NEXT(DlgAffinityProbe::Item(), OBJID)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnAffinity4), CMyButton)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnAffinity3), CMyButton)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnAffinity2), CMyButton)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnAffinity1), CMyButton)
        MK_NEXT(offsetof(CDlgAffinity, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgAffinity, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgAffinity, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgAffinity) == RoundUp(o, __alignof(CDlgAffinity)));
    }
};
