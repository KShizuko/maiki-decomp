#include "stdafx.h"
#include "MyShell.h"
#include "DlgNobilityTop.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNobilityTop>::value, "");
static_assert(std::is_polymorphic<CDlgNobilityTop>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityTop::Show), BOOL (CDlgNobilityTop::*)()>::value, "");
static_assert(NOBILITYTOP_LINES == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNobilityTopProbe
{
    static_assert(CDlgNobilityTop::IDD == 637, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaMoney5), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaMoney4), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaMoney3), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaMoney2), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaMoney1), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaPos5), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaPos4), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaPos3), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaPos2), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaPos1), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityTop, m_ImgChaw5), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityTop, m_ImgChaw4), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityTop, m_ImgChaw3), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityTop, m_ImgChaw2), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityTop, m_ImgChaw1), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityTop, m_BtnMore), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityTop, m_pStaPos), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgNobilityTop, m_pImgChaw), CMyImage*[5])
        MK_NEXT(offsetof(CDlgNobilityTop, m_pStaName), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgNobilityTop, m_pStaMoney), CMyStatic*[5])
    }
};

TEST_CLASS(ClientDlgNobilityTopHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgNobilityTopProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgNobilityTop) == RoundUp(o, __alignof(CDlgNobilityTop)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNobilityTop, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNobilityTop, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgNobilityTop, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgNobilityTop, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
