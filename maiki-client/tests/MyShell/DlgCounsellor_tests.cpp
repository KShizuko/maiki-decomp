#include "stdafx.h"
#include "MyShell.h"
#include "DlgCounsellor.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCounsellor>::value, "");
static_assert(std::is_polymorphic<CDlgCounsellor>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellor::Show), BOOL (CDlgCounsellor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellor::UpdateSlots), void (CDlgCounsellor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellor::ClearChoice), void (CDlgCounsellor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellor::ShowAppointEffect), void (CDlgCounsellor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellor::ShowRelieveEffect), void (CDlgCounsellor::*)(int)>::value, "");
static_assert(COUNSELLOR_SLOT_AMOUNT == 11, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCounsellorProbe
{
    static_assert(CDlgCounsellor::IDD == 656, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCounsellor, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgCounsellor, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgCounsellor, m_nFocus), int)
        MK_NEXT(offsetof(CDlgCounsellor, m_nChosen), int)
        MK_NEXT(offsetof(CDlgCounsellor, m_strData184), std::string)
        MK_NEXT(offsetof(CDlgCounsellor, m_idDesc), OBJID[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_idHelp), OBJID[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_idName), OBJID[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_nAmount), int)
        MK_NEXT(offsetof(CDlgCounsellor, m_rcClose), CRect)
        MK_NEXT(offsetof(CDlgCounsellor, m_rcHelp), CRect)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle9), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star9), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect9), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG9), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet9), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret9), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove9), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead9), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown9), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange9), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle10), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName10), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star10), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect10), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG10), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet10), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret10), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove10), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead10), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown10), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange10), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle11), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName11), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star11), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect11), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG11), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet11), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret11), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove11), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead11), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown11), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange11), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG8), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG7), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG6), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG5), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG4), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG3), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG2), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgJsBG1), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle8), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle7), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle6), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle5), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle4), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle3), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle2), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaJsTitle1), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet8), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet7), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet6), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet5), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet4), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet3), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet2), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSet1), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove8), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove7), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove6), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove5), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove4), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove3), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove2), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnRemove1), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead8), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead7), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead6), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead5), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead4), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange8), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange7), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange6), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange5), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange4), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange3), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange2), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnChange1), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown8), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown7), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown6), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown5), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown4), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown3), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown2), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgCrown1), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret8), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret7), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret6), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret5), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret4), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret3), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret2), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnSecret1), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star8), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star7), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star6), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star5), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star4), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star3), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star2), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_StaLev_Star1), CMyStatic)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect8), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect7), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect6), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect5), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect4), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect3), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect2), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_ImgEffect1), CMyImage)
        MK_NEXT(offsetof(CDlgCounsellor, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCounsellor, m_pBtnSet), CMyButton*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pBtnChange), CMyButton*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pBtnRemove), CMyButton*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pImgHead), CMyImage*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pImgJsBG), CMyImage*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pStaJsTitle), CMyStatic*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pImgCrown), CMyImage*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pBtnSecret), CMyButton*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pStaLev_Star), CMyStatic*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_bStar), bool[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pImgEffect), CMyImage*[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_nState), int[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_bChosen), bool[11])
        MK_NEXT(offsetof(CDlgCounsellor, m_pStaName), CMyStatic*[11])
    }
};

TEST_CLASS(ClientDlgCounsellorHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCounsellorProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCounsellor) == RoundUp(o, __alignof(CDlgCounsellor)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCounsellor, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCounsellor, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCounsellor, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCounsellor, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
