#include "stdafx.h"
#include "MyShell.h"
#include "DlgKnightageBase.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgKnightageBase>::value, "");
static_assert(std::is_same<decltype(&CDlgKnightageBase::Show), void (CDlgKnightageBase::*)(int, int)>::value, "");
static_assert(std::is_polymorphic<CDlgKnightageBase>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgKnightageBaseProbe
{
    static_assert(CDlgKnightageBase::IDD == 308, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgKnightageBase, m_BtnTutorial), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta2239), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1966), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Img2433), CMyImage)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1961), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Img2430), CMyImage)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1960), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1949), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta2468), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta2466), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta2467), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_BtnDareOut), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta13E0), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1530), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1680), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta17D0), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1920), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1A70), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_BtnJoin), CMyButton)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1947), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1946), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1945), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1944), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1943), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1942), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1941), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1940), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1939), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1938), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1937), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1936), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1935), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_Sta1934), CMyStatic)
        MK_NEXT(offsetof(CDlgKnightageBase, m_BtnEndow), CMyButton)
    }
};

TEST_CLASS(ClientDlgKnightageBaseHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgKnightageBaseProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgKnightageBase) == RoundUp(o, __alignof(CDlgKnightageBase)));
        Assert::IsTrue(offsetof(CDlgKnightageBase, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgKnightageBase, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
