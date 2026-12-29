#include "stdafx.h"
#include "MyShell.h"
#include "DlgCourtship.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCourtship>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef char CourtshipName[40];

struct DlgCourtshipProbe
{
    static size_t Name() { return offsetof(CDlgCourtship, m_szName); }
    static size_t NameSize() { return sizeof(((CDlgCourtship*)0)->m_szName); }
};

TEST_CLASS(ClientDlgCourtshipHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgCourtship::IDD == 463);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCourtship, m_BtnThanks), CMyButton)
        MK_NEXT(offsetof(CDlgCourtship, m_BtnKissBack), CMyButton)
        MK_NEXT(offsetof(CDlgCourtship, m_BtnContact), CMyButton)
        MK_NEXT(offsetof(CDlgCourtship, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgCourtship, m_setText), std::vector<std::string>)
        MK_NEXT(DlgCourtshipProbe::Name(), CourtshipName)
        Assert::IsTrue(DlgCourtshipProbe::NameSize() == 40);
        Assert::IsTrue(sizeof(CDlgCourtship) == RoundUp(o, __alignof(CDlgCourtship)));
    }
};
