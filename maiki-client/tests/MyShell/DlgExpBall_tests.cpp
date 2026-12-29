#include "stdafx.h"
#include "MyShell.h"
#include "DlgExpBall.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgExpBall>::value, "");
static_assert(std::is_polymorphic<CDlgExpBall>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgExpBallProbe
{
    static int Idd() { return CDlgExpBall::IDD; }
    static size_t PickTarget() { return offsetof(CDlgExpBall, m_nPickTarget); }
    static size_t Mode() { return offsetof(CDlgExpBall, m_nMode); }
    static size_t Target() { return offsetof(CDlgExpBall, m_bTarget); }
    static size_t Ball() { return offsetof(CDlgExpBall, m_bBall); }
    static size_t Result() { return offsetof(CDlgExpBall, m_bResult); }
    static size_t IdBall() { return offsetof(CDlgExpBall, m_idBall); }
    static size_t IdPet() { return offsetof(CDlgExpBall, m_idPet); }
    static size_t SimpleRole() { return offsetof(CDlgExpBall, m_SimpleRole); }
    static size_t RolePnt() { return offsetof(CDlgExpBall, m_RolePnt); }
    static size_t Exp() { return offsetof(CDlgExpBall, m_i64Exp); }
    static size_t Data120() { return offsetof(CDlgExpBall, m_nData120); }
    static size_t SpecialBall() { return offsetof(CDlgExpBall, m_bSpecialBall); }
    static size_t StaTitle() { return offsetof(CDlgExpBall, m_StaTitle); }
    static size_t BtnSwitch() { return offsetof(CDlgExpBall, m_BtnSwitch); }
    static size_t Sta2148() { return offsetof(CDlgExpBall, m_Sta2148); }
    static size_t StaBallExp() { return offsetof(CDlgExpBall, m_StaBallExp); }
    static size_t Sta2153() { return offsetof(CDlgExpBall, m_Sta2153); }
    static size_t ImgRole() { return offsetof(CDlgExpBall, m_ImgRole); }
    static size_t ImgBall() { return offsetof(CDlgExpBall, m_ImgBall); }
    static size_t StaName() { return offsetof(CDlgExpBall, m_StaName); }
    static size_t StaResult() { return offsetof(CDlgExpBall, m_StaResult); }
    static size_t Sta2150() { return offsetof(CDlgExpBall, m_Sta2150); }
    static size_t StaTimes() { return offsetof(CDlgExpBall, m_StaTimes); }
    static size_t BtnHelp() { return offsetof(CDlgExpBall, m_BtnHelp); }
    static size_t BtnOk() { return offsetof(CDlgExpBall, m_BtnOk); }
    static size_t BtnCancel() { return offsetof(CDlgExpBall, m_BtnCancel); }
    static size_t BtnClose() { return offsetof(CDlgExpBall, m_BtnClose); }
};

TEST_CLASS(ClientDlgExpBallHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgExpBallProbe::Idd() == 427);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgExpBallProbe::PickTarget(), int)
        MK_NEXT(DlgExpBallProbe::Mode(), int)
        MK_NEXT(DlgExpBallProbe::Target(), BOOL)
        MK_NEXT(DlgExpBallProbe::Ball(), BOOL)
        MK_NEXT(DlgExpBallProbe::Result(), BOOL)
        MK_NEXT(DlgExpBallProbe::IdBall(), OBJID)
        MK_NEXT(DlgExpBallProbe::IdPet(), OBJID)
        MK_NEXT(DlgExpBallProbe::SimpleRole(), C3DSimpleRole)
        MK_NEXT(DlgExpBallProbe::RolePnt(), CPoint)
        MK_NEXT(DlgExpBallProbe::Exp(), __int64)
        MK_NEXT(DlgExpBallProbe::Data120(), int)
        MK_NEXT(DlgExpBallProbe::SpecialBall(), BOOL)
        MK_NEXT(DlgExpBallProbe::StaTitle(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::BtnSwitch(), CMyButton)
        MK_NEXT(DlgExpBallProbe::Sta2148(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::StaBallExp(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::Sta2153(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::ImgRole(), CMyImage)
        MK_NEXT(DlgExpBallProbe::ImgBall(), CMyImage)
        MK_NEXT(DlgExpBallProbe::StaName(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::StaResult(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::Sta2150(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::StaTimes(), CMyStatic)
        MK_NEXT(DlgExpBallProbe::BtnHelp(), CMyButton)
        MK_NEXT(DlgExpBallProbe::BtnOk(), CMyButton)
        MK_NEXT(DlgExpBallProbe::BtnCancel(), CMyButton)
        MK_NEXT(DlgExpBallProbe::BtnClose(), CMyButton)
        Assert::IsTrue(sizeof(CDlgExpBall) == RoundUp(o, __alignof(CDlgExpBall)));
    }
};
