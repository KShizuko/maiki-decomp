#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudemonOrb.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudemonOrb>::value, "");
static_assert(std::is_polymorphic<CDlgEudemonOrb>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::Show), BOOL (CDlgEudemonOrb::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::SetItem), BOOL (CDlgEudemonOrb::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::PutMaterial), void (CDlgEudemonOrb::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::StartCompose), void (CDlgEudemonOrb::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::GetNeedLevel), int (CDlgEudemonOrb::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonOrb::GetNeedType), BOOL (CDlgEudemonOrb::*)(int)>::value, "");
static_assert(sizeof(CDlgEudemonOrb::ORB_NEED) == 8, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudemonOrbProbe
{
    static_assert(CDlgEudemonOrb::IDD == 683, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudemonOrb, m_pImgMaterial), CMyImage*[6])
        MK_NEXT(offsetof(CDlgEudemonOrb, m_pStaMaterial), CMyStatic*[6])
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nMaterialState), int[6])
        MK_NEXT(offsetof(CDlgEudemonOrb, m_infoNeed), CDlgEudemonOrb::ORB_NEED[6])
        MK_NEXT(offsetof(CDlgEudemonOrb, m_idMaterial), OBJID[6])
        MK_NEXT(offsetof(CDlgEudemonOrb, m_idPet), OBJID)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nFocus), int)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_idCall), OBJID)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_bReady), BOOL)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwNeedTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwPutTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwComposeTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_bResult), BOOL)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_bPreview), BOOL)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nLevel), int)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nLevelAdd), int)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nRank), int)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_nData274), int)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwComposeDelay), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwPutDelay), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_pAlchemy), ALCHEMY_INFO*)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_bCanCompose), BOOL)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_dwCallTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaArrow), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgAfter), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgBefore), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaAfter), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaBefore), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgResult), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaResultTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaResultUp), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaResultOrb), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaNeed1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_BtnImme), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_StaRank), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial6), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial5), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial4), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial3), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial2), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgMaterial1), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonOrb, m_ImgRole), CMyImage)
    }
};

TEST_CLASS(ClientDlgEudemonOrbHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudemonOrbProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudemonOrb) == RoundUp(o, __alignof(CDlgEudemonOrb)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudemonOrb, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudemonOrb, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudemonOrb, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
