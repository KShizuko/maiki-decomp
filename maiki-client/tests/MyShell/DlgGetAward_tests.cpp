#include "stdafx.h"
#include "MyShell.h"
#include "DlgGetAward.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgGetAward>::value, "");
static_assert(std::is_polymorphic<CDlgGetAward>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

typedef std::map<int, int> GawMaskMap;

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgGetAwardProbe
{
    static int Idd() { return CDlgGetAward::IDD; }
    static size_t IdItem() { return offsetof(CDlgGetAward, m_idItem); }
    static size_t SimpleRole() { return offsetof(CDlgGetAward, m_SimpleRole); }
    static size_t Turn() { return offsetof(CDlgGetAward, m_nTurn); }
    static size_t Rotate() { return offsetof(CDlgGetAward, m_nRotate); }
    static size_t Item() { return offsetof(CDlgGetAward, m_bItem); }
    static size_t RolePnt() { return offsetof(CDlgGetAward, m_RolePnt); }
    static size_t Mask() { return offsetof(CDlgGetAward, m_mapAwardMask); }
    static size_t ImgRole() { return offsetof(CDlgGetAward, m_ImgRole); }
    static size_t StaName() { return offsetof(CDlgGetAward, m_StaName); }
    static size_t StaType() { return offsetof(CDlgGetAward, m_StaType); }
    static size_t Sta2289() { return offsetof(CDlgGetAward, m_Sta2289); }
    static size_t Sta2292() { return offsetof(CDlgGetAward, m_Sta2292); }
    static size_t Sta2290() { return offsetof(CDlgGetAward, m_Sta2290); }
    static size_t BtnOk() { return offsetof(CDlgGetAward, m_BtnOk); }
    static size_t BtnCancel() { return offsetof(CDlgGetAward, m_BtnCancel); }
    static size_t BtnHelp() { return offsetof(CDlgGetAward, m_BtnHelp); }
    static size_t BtnClose() { return offsetof(CDlgGetAward, m_BtnClose); }
    static size_t StaTitle() { return offsetof(CDlgGetAward, m_StaTitle); }
    static size_t BtnRight() { return offsetof(CDlgGetAward, m_BtnRight); }
    static size_t BtnLeft() { return offsetof(CDlgGetAward, m_BtnLeft); }
};

TEST_CLASS(ClientDlgGetAwardHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgGetAwardProbe::Idd() == 458);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgGetAwardProbe::IdItem(), OBJID)
        MK_NEXT(DlgGetAwardProbe::SimpleRole(), C3DSimpleRole)
        MK_NEXT(DlgGetAwardProbe::Turn(), int)
        MK_NEXT(DlgGetAwardProbe::Rotate(), int)
        MK_NEXT(DlgGetAwardProbe::Item(), BOOL)
        MK_NEXT(DlgGetAwardProbe::RolePnt(), CPoint)
        MK_NEXT(DlgGetAwardProbe::Mask(), GawMaskMap)
        MK_NEXT(DlgGetAwardProbe::ImgRole(), CMyImage)
        MK_NEXT(DlgGetAwardProbe::StaName(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::StaType(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::Sta2289(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::Sta2292(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::Sta2290(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::BtnOk(), CMyButton)
        MK_NEXT(DlgGetAwardProbe::BtnCancel(), CMyButton)
        MK_NEXT(DlgGetAwardProbe::BtnHelp(), CMyButton)
        MK_NEXT(DlgGetAwardProbe::BtnClose(), CMyButton)
        MK_NEXT(DlgGetAwardProbe::StaTitle(), CMyStatic)
        MK_NEXT(DlgGetAwardProbe::BtnRight(), CMyButton)
        MK_NEXT(DlgGetAwardProbe::BtnLeft(), CMyButton)
        Assert::IsTrue(sizeof(CDlgGetAward) == RoundUp(o, __alignof(CDlgGetAward)));
    }
};
