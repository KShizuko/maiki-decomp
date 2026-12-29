#include "stdafx.h"
#include "MyShell.h"
#include "DlgMipmap.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMipmap>::value, "");
static_assert(std::is_same<decltype(&CDlgMipmap::Show), BOOL (CDlgMipmap::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgMipmap>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMipmapProbe
{
    static_assert(CDlgMipmap::IDD == 278, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMipmap, m_MapID), OBJID)
        MK_NEXT(offsetof(CDlgMipmap, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnExePeople), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnExeCarryMaster), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_StaCastle), CMyStatic)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnAlc), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnAutoPath), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnViewchg), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_BtnBigout), CMyButton)
        MK_NEXT(offsetof(CDlgMipmap, m_StaPosy), CMyStatic)
        MK_NEXT(offsetof(CDlgMipmap, m_StaPosx), CMyStatic)
        MK_NEXT(offsetof(CDlgMipmap, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMipmap, m_iMipmapmode), int)
        MK_NEXT(offsetof(CDlgMipmap, m_nPathMode), int)
    }
};

TEST_CLASS(ClientDlgMipmapHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMipmapProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMipmap) == RoundUp(o, __alignof(CDlgMipmap)));
        Assert::IsTrue(offsetof(CDlgMipmap, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMipmap, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
