#include "stdafx.h"
#include "MyShell.h"
#include "DlgTutor.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTutor>::value, "");
static_assert(std::is_polymorphic<CDlgTutor>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::Show), BOOL (CDlgTutor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::SetMode), void (CDlgTutor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::Refresh), void (CDlgTutor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::IsListA4), bool (CDlgTutor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::ShowHoverTip), void (CDlgTutor::*)(CRect)>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::NextListPage), void (CDlgTutor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::GetMemberName), std::string (CDlgTutor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTutor::SetMemberName), void (CDlgTutor::*)(std::string)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTutorProbe
{
    static_assert(CDlgTutor::IDD == 652, "");
    static_assert(CDlgTutor::ROW_AMOUNT == 10, "");
    static_assert(CDlgTutor::LEVEL_ROW_AMOUNT == 5, "");
    static_assert(CDlgTutor::TAB_AMOUNT == 3 && CDlgTutor::CROWN_AMOUNT == 3, "");
    static_assert(std::is_same<decltype(CDlgTutor::m_DlgSortA), CDlgListPopup>::value && std::is_same<decltype(CDlgTutor::m_DlgSortB), CDlgListPopup>::value, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTutor, m_BtnClose2), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_StaFriendExp), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_ImgFriendExpball), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_BtnFriendRank), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnFriendClaim), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_StaPageNumT), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaBlessFull), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaExpFull), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaEudFull), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_BtnPageDownT), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnPageUpT), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_ImgExpballL), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_StaRankTitleBg), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_BtnUpgrade), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_StaGainTx), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaGain), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevelTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevelTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevelTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevelTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevelTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevel5), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevel4), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevel3), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevel2), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaLevel1), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall5_2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall5_1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall4_2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall4_1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall3_2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall3_1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall2_2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall2_1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall1_2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgLevelBall1_1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_BtnMiji), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_ImgTip2Ball2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgTip2Ball1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgTutorExpball), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaTutorLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaTutorLevelTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaTutorExpTx), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaTutorExp), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos9), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos8), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos7), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos6), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos5), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos4), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos3), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos2), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos10), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnSos1), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_StaTipNoComment), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaColIdentity), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaColRank), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaColContrib), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaColName), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaRankTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaPageNumL), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_LstRank), CMyList)
        MK_NEXT(offsetof(CDlgTutor, m_ImgCrown3), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgCrown1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgCrown2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall9), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall8), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall7), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall6), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall5), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall4), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall3), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall2), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall10), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_ImgRowBall1), CMyImage)
        MK_NEXT(offsetof(CDlgTutor, m_BtnPageUpL), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnPageDownL), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnDropDown), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat9), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat8), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat7), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat6), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat5), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat3), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat2), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat10), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat1), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnChat4), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnRankExp), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnRankEud), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnRankBless), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaExpContribTx), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaExpContrib), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaEudContribTx), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaEudContrib), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaBlessContribTx), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_StaBlessContrib), CMyStatic)
        MK_NEXT(offsetof(CDlgTutor, m_ChkStudentRank), CMyCheck)
        MK_NEXT(offsetof(CDlgTutor, m_ChkContrib), CMyCheck)
        MK_NEXT(offsetof(CDlgTutor, m_ChkOnlineRank), CMyCheck)
        MK_NEXT(offsetof(CDlgTutor, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnClaimExp), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnClaimEud), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnClaimBless), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTutor, m_nPage), int)
        MK_NEXT(offsetof(CDlgTutor, m_strChatName), std::string)
        MK_NEXT(offsetof(CDlgTutor, m_strMemberName), std::string)
        MK_NEXT(offsetof(CDlgTutor, m_pChkTab), decltype(CDlgTutor::m_pChkTab))
        MK_NEXT(offsetof(CDlgTutor, m_pBtnChat), decltype(CDlgTutor::m_pBtnChat))
        MK_NEXT(offsetof(CDlgTutor, m_pBtnSos), decltype(CDlgTutor::m_pBtnSos))
        MK_NEXT(offsetof(CDlgTutor, m_pImgRowBall), decltype(CDlgTutor::m_pImgRowBall))
        MK_NEXT(offsetof(CDlgTutor, m_pImgCrown), decltype(CDlgTutor::m_pImgCrown))
        MK_NEXT(offsetof(CDlgTutor, m_nMode), int)
        MK_NEXT(offsetof(CDlgTutor, m_nNextMode), int)
        MK_NEXT(offsetof(CDlgTutor, m_nData68), int)
        MK_NEXT(offsetof(CDlgTutor, m_nData6C), int)
        MK_NEXT(offsetof(CDlgTutor, m_nData70), int)
        MK_NEXT(offsetof(CDlgTutor, m_nData74), int)
        MK_NEXT(offsetof(CDlgTutor, m_idMember), OBJID)
        MK_NEXT(offsetof(CDlgTutor, m_pStaLevel), decltype(CDlgTutor::m_pStaLevel))
        MK_NEXT(offsetof(CDlgTutor, m_pStaLevelTx), decltype(CDlgTutor::m_pStaLevelTx))
        MK_NEXT(offsetof(CDlgTutor, m_pImgLevelBall), decltype(CDlgTutor::m_pImgLevelBall))
        MK_NEXT(offsetof(CDlgTutor, m_nSort), int)
        MK_NEXT(offsetof(CDlgTutor, m_DlgSortA), CDlgListPopup)
        MK_NEXT(offsetof(CDlgTutor, m_DlgSortB), CDlgListPopup)
    }
};

TEST_CLASS(ClientDlgTutorHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTutorProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTutor) == RoundUp(o, __alignof(CDlgTutor)));
    }
};
