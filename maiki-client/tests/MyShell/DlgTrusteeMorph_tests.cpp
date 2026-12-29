#include "stdafx.h"
#include "MyShell.h"
#include "DlgTrusteeMorph.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTrusteeMorph>::value, "");
static_assert(std::is_polymorphic<CDlgTrusteeMorph>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTrusteeMorphProbe
{
    static_assert(CDlgTrusteeMorph::IDD == 482, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaStonePlus), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaClover), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaTrustee), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaNeedScore), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaMainScore), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaStone), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaMorphCount), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaBg), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_StaUsedScore), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnMorph), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnClover), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnLocate), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnRetake), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnContinue), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_bClover), BOOL)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_bTrusteed), BOOL)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_dwLimit), DWORD)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_dwScore), DWORD)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_dwLuck), DWORD)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_dwData226C), DWORD)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_bWaitResult), BOOL)
        MK_NEXT(offsetof(CDlgTrusteeMorph, m_dwSelLimit), DWORD)
    }
};

TEST_CLASS(ClientDlgTrusteeMorphHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTrusteeMorphProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTrusteeMorph) == RoundUp(o, __alignof(CDlgTrusteeMorph)));
    }
};
