#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterHeads.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterHeads>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterHeads::Show), BOOL (CDlgMonsterHeads::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef DWORD		MkDwords2[2];
typedef OBJID		MkIds12[12];
typedef CMyImage*	MkImages4[4];
typedef CMyStatic*	MkStatics4[4];
typedef CMyProgress*	MkProgresses4[4];
typedef CMyButton*	MkButtons4[4];
typedef CRoleEffect*	MkEffects4[4];

struct DlgMonsterHeadsProbe
{
    static_assert(CDlgMonsterHeads::IDD == 363, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bHeadClick1), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bHeadClick2), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bHeadClick3), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bHeadClick4), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bExpShow1), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bExpShow2), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bExpShow3), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bExpShow4), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_rcExp1), CRect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_rcExp2), CRect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_rcExp3), CRect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_rcExp4), CRect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Hp1), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Hp2), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Hp3), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Hp4), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Exp1), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Exp2), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Exp3), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Exp4), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Xp1), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Xp2), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Xp3), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_Xp4), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bAttached), bool)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_setMonsterHead), std::vector<OBJID>)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_setMonsterCall), MkIds12)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_EffectTip), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_dwTipTime), DWORD)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pImgHead), MkImages4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_idGenius), OBJID)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_nGenius), int)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_nWidth), int)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_nPage), int)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bExpand), bool)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_dwData16C), MkDwords2)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_bFirstOut), BOOL)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pHeadImg), MkImages4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pStaName), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pStaExp), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pPrgHp), MkProgresses4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pPrgExp), MkProgresses4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pPrgXp), MkProgresses4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pImgBuy), MkImages4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pBtnCall), MkButtons4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pBtnAttach), MkButtons4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pImgOrder), MkImages4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pBtnGenius), MkButtons4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pImgHeadBack), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pStaLev), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pBtnRide), MkButtons4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pStaXp), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pStaHp), MkStatics4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_pEffectHead), MkEffects4)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_EffectHead1), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_EffectHead2), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_EffectHead3), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_EffectHead4), CRoleEffect)
    }

    static void CheckControls(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnRide4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnRide3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnRide2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnRide1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgBuy4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgBuy3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgBuy2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgBuy1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgOrder1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgOrder2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgOrder3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgOrder4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnGenius4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnGenius3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnGenius2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnGenius1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaLev4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaXp4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaHp4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaExp4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressXp4), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressHp4), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressExp4), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHeadBack4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHead4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnCall4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnAttach4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaLev3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaLev2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaLev1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaXp1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaXp2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaXp3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaHp1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaHp2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaHp3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaExp1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaExp2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaExp3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressXp3), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressXp2), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressXp1), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressHp3), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressHp2), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressHp1), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressExp3), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressExp2), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ProgressExp1), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHeadBack3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHeadBack2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHeadBack1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnCall3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnCall2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnCall1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnAttach3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnAttach2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnAttach1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHeads, m_BtnDisplay), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterHeadsHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterHeadsProbe::CheckMembers(o);
        DlgMonsterHeadsProbe::CheckControls(o);
        Assert::IsTrue(sizeof(CDlgMonsterHeads) == RoundUp(o, __alignof(CDlgMonsterHeads)));
    }
};
