#include "stdafx.h"
#include "MyShell.h"
#include "DlgTrusteeship.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTrusteeship>::value, "");
static_assert(std::is_polymorphic<CDlgTrusteeship>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTrusteeshipProbe
{
    static_assert(CDlgTrusteeship::IDD == 483, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTrusteeship, m_ImgEud4), CMyImage)
        MK_NEXT(offsetof(CDlgTrusteeship, m_ImgEud3), CMyImage)
        MK_NEXT(offsetof(CDlgTrusteeship, m_ImgEud2), CMyImage)
        MK_NEXT(offsetof(CDlgTrusteeship, m_ImgEud1), CMyImage)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnModel4), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnModel3), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnModel2), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnModel1), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaScore4), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaScore3), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaScore2), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaScore1), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTip4), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTime4), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTime3), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTime2), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaTime1), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaData2830), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaData2980), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaData2AD0), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_StaData2C20), CMyStatic)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnView4), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnView3), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnView2), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnView1), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTrusteeship, m_pStaName), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pImgEud), CMyImage*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pStaScore), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pStaTime), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pBtnView), CMyButton*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pStaTip), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_pBtnModel), CMyButton*[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_idItem), OBJID[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_idType), OBJID[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_SimpleRole), C3DSimpleRole[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_bTimed), BOOL[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_idSelItem), OBJID)
        MK_NEXT(offsetof(CDlgTrusteeship, m_dwLimit), DWORD[4])
        MK_NEXT(offsetof(CDlgTrusteeship, m_dwSelLimit), DWORD)
    }
};

TEST_CLASS(ClientDlgTrusteeshipHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTrusteeshipProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTrusteeship) == RoundUp(o, __alignof(CDlgTrusteeship)));
    }
};
