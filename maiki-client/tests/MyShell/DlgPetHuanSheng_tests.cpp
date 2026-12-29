#include "stdafx.h"
#include "MyShell.h"
#include "DlgPetHuanSheng.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPetHuanSheng>::value, "");
static_assert(std::is_polymorphic<CDlgPetHuanSheng>::value, "");
static_assert(std::is_same<decltype(&CDlgPetHuanSheng::Show), BOOL (CDlgPetHuanSheng::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPetHuanSheng::Open), void (CDlgPetHuanSheng::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgPetHuanSheng::SetPet), void (CDlgPetHuanSheng::*)(OBJID)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPetHuanShengProbe
{
    static_assert(CDlgPetHuanSheng::IDD == 601, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_nHeadX), int)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_nHeadY), int)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_bPet), BOOL)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_bCanDrop), BOOL)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_nType), int)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_idType), DWORD)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaDesc3), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaStarOld), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaStarNew), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaTimesAdd), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaTimesLeft), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_BtnHead), CMyButton)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaDesc2), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_StaDesc1), CMyStatic)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgPetHuanSheng, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgPetHuanShengHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPetHuanShengProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPetHuanSheng) == RoundUp(o, __alignof(CDlgPetHuanSheng)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPetHuanSheng, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPetHuanSheng, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgPetHuanSheng, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
