#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleBuildingInfo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleBuildingInfo>::value, "");
static_assert(std::is_polymorphic<CDlgCastleBuildingInfo>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingInfo::Show), void (CDlgCastleBuildingInfo::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingInfo::Refresh), void (CDlgCastleBuildingInfo::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingInfo::SelectObj), void (CDlgCastleBuildingInfo::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingInfo::TestObj), bool (CDlgCastleBuildingInfo::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingInfo::AddEffect), void (CDlgCastleBuildingInfo::*)(const char*)>::value, "");
static_assert(std::is_same<MAP_CASTLEBUILDING::key_type, std::string>::value, "");
static_assert(std::is_same<MAP_CASTLEBUILDING::mapped_type, VECTOR_CASTLEOBJ>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleBuildingInfoProbe
{
    static_assert(CDlgCastleBuildingInfo::IDD == 628, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_BtnUse), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaEffectAdd), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_ImgLine), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaRequire), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_SliList), CMySlider)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_LstBuilding), CMyTreeList)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaLogsText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaLogs), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaDetails), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaStoneText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaStone), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaOthersText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaOthers), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaGoldText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaGold), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaEmoneyText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaCastleLevText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaCastleLev), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaTypeText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaNextLevText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaNextLev), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaNextEffectText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaNextEffect), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaEffectText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaEffect), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaLevText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaUpgradable), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_ImgNext), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_ImgBuilding), CMyImage)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_BtnUpgrade), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_BtnGo), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_BtnEnter), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_mapObj), MAP_CASTLEBUILDING)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_nSel), int)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_bKeepSel), bool)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_idKeepObj), OBJID)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorName), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorText), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_idObj), OBJID)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_idNextType), OBJID)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_idType), OBJID)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorKind), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorChild), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorAmount), DWORD)
        MK_NEXT(offsetof(CDlgCastleBuildingInfo, m_dwColorLevel), DWORD)
    }
};

TEST_CLASS(ClientDlgCastleBuildingInfoHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleBuildingInfoProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleBuildingInfo) == RoundUp(o, __alignof(CDlgCastleBuildingInfo)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndCreatedFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleBuildingInfo, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleBuildingInfo, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleBuildingInfo, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
