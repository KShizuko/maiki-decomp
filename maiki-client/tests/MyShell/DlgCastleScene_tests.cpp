#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleScene.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleScene>::value, "");
static_assert(std::is_polymorphic<CDlgCastleScene>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleScene::Show), BOOL (CDlgCastleScene::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleScene::Refresh), void (CDlgCastleScene::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleScene::RefreshAffiche), void (CDlgCastleScene::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleScene::RefreshInstruct), void (CDlgCastleScene::*)()>::value, "");
static_assert(std::is_same<MAP_CASTLESCENE_EFFECT::key_type, SynCastleInfo*>::value, "");
static_assert(std::is_same<MAP_CASTLESCENE_EFFECT::mapped_type, CRoleEffect*>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleSceneProbe
{
    static_assert(CDlgCastleScene::IDD == 613, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleScene, m_StaEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaEmoneyData), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnJobOrdain), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaInstructText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaInstruct), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnAfficheDetail), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_SliAffiche), CMySlider)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnAfficheDown), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnAfficheUp), CMyScrollButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnPage), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnTotemAltar), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnMagicGuild), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnCorpsHall), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnSoldierSmall), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnSoldierBig), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnCancelIssue), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnIssue), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaAfficheTime), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaAfficheWriter), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaHello), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaAfficheTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_EdtAffiche), CMyEdit)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHowUpCorpsGrade), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHowUpJob), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnCorpsFrame), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnAllOffer), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnPersonnel), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnAffichePos), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnGetOut), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnContribute), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnDiplomacy), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnMDetail), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaPopulation), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaPopulationText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaCorpsNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaCorpsLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaCorpsLevelText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaLeaderText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaFund), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaFundText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaPower), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaPowerText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaRank), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaRankText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaMTreatment), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaMTreatmentText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaMOffer), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaMOfferText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaHTreatment), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaHTreatmentText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaHOffer), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_StaHOfferText), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleScene, m_ImgCorpsBadge), CMyImage)
        MK_NEXT(offsetof(CDlgCastleScene, m_ImgBadge), CMyImage)
        MK_NEXT(offsetof(CDlgCastleScene, m_ImgFace), CMyImage)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnRecruit), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnMSecret), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnMEudRegister), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnMReconnoitre), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnCorpsInfoPos), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnSelfInfoPos), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHSecret), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHEudRegister), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHReconnoitre), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnHDetail), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_BtnOffer), CMyButton)
        MK_NEXT(offsetof(CDlgCastleScene, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgCastleScene, m_setEffectInfo), VECTOR_CASTLESCENE_INFO)
        MK_NEXT(offsetof(CDlgCastleScene, m_setFrontInfo), VECTOR_CASTLESCENE_INFO)
        MK_NEXT(offsetof(CDlgCastleScene, m_setBackInfo), VECTOR_CASTLESCENE_INFO)
        MK_NEXT(offsetof(CDlgCastleScene, m_bPageDown), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_nMode), int)
        MK_NEXT(offsetof(CDlgCastleScene, m_nType), int)
        MK_NEXT(offsetof(CDlgCastleScene, m_bWait), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_dwWaitTime), DWORD)
        MK_NEXT(offsetof(CDlgCastleScene, m_bDebug), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_bLButton), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_bRandom), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_rcFocus), CRect)
        MK_NEXT(offsetof(CDlgCastleScene, m_bAfficheDetail), bool)
        MK_NEXT(offsetof(CDlgCastleScene, m_mapEffect), MAP_CASTLESCENE_EFFECT)
        MK_NEXT(offsetof(CDlgCastleScene, m_DlgAdBoard), CDlgCorpsAdBoard[3])
    }
};

TEST_CLASS(ClientDlgCastleSceneHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleSceneProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleScene) == RoundUp(o, __alignof(CDlgCastleScene)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleScene, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleScene, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleScene, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
