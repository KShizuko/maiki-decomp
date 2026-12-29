#include "stdafx.h"
#include "MyShell.h"
#include "DlgMindCompete.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMindCompete>::value, "");
static_assert(std::is_polymorphic<CDlgMindCompete>::value, "");
static_assert(std::is_same<decltype(&CDlgMindCompete::Show), BOOL (CDlgMindCompete::*)()>::value, "");
static_assert(MINDCOMPETE_RANK_AMOUNT == 3, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMindCompeteProbe
{
    static_assert(CDlgMindCompete::IDD == 494, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMindCompete, m_bActive), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dlgData0E4), BYTE[0xA0])
        MK_NEXT(offsetof(CDlgMindCompete, m_pCurSponsor), SPONSOR_INFO*)
        MK_NEXT(offsetof(CDlgMindCompete, m_pSponsorAlone), SPONSOR_INFO*)
        MK_NEXT(offsetof(CDlgMindCompete, m_setSponsor), std::deque<SPONSOR_INFO*>)
        MK_NEXT(offsetof(CDlgMindCompete, m_setSponsorDefault), std::deque<SPONSOR_INFO*>)
        MK_NEXT(offsetof(CDlgMindCompete, m_bMini), bool)
        MK_NEXT(offsetof(CDlgMindCompete, m_bShowSponsor), bool)
        MK_NEXT(offsetof(CDlgMindCompete, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgMindCompete, m_Browser), CWebBrowser)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData240), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_nHeight), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nMaxHeight), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nSlide), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nMode), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nNumWidth), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData258), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_bTimeFlash), BOOL)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwTimeFlash), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData264), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData268), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData26C), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData270), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwScore), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData278), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_strSearchUrl), std::string)
        MK_NEXT(offsetof(CDlgMindCompete, m_pSecret), SECRET_TEXT*)
        MK_NEXT(offsetof(CDlgMindCompete, m_nResultMode), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nPosX), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nPosY), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_nAnswerResult), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_bLastQuestion), bool)
        MK_NEXT(offsetof(CDlgMindCompete, m_bTimeOut), bool)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData2A4), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwEffectTime), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_nRank), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_dwData2B0), DWORD)
        MK_NEXT(offsetof(CDlgMindCompete, m_nAnswer), int)
        MK_NEXT(offsetof(CDlgMindCompete, m_bRightFast), bool)
        MK_NEXT(offsetof(CDlgMindCompete, m_bGift), bool)
    }

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgExpBall), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgTextBg2), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_BtnSearch), CMyButton)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAnswerTip), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgAd), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAd3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAd2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAd1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAd), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaQuestionAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_BtnMini), CMyButton)
        MK_NEXT(offsetof(CDlgMindCompete, m_BtnBooth), CMyButton)
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgTwoLine), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgCallBoard), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_Img1457), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_Img1456), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_BtnRefer), CMyButton)
        MK_NEXT(offsetof(CDlgMindCompete, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMindCompete, m_ChkAnswer4), CMyCheck)
        MK_NEXT(offsetof(CDlgMindCompete, m_ChkAnswer3), CMyCheck)
        MK_NEXT(offsetof(CDlgMindCompete, m_ChkAnswer2), CMyCheck)
        MK_NEXT(offsetof(CDlgMindCompete, m_ChkAnswer1), CMyCheck)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAnswer4), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAnswer3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAnswer2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaAnswer1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaQuestion), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_PrgTime), CMyProgress)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaSelf1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName1_1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName1_2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName1_3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaSelf2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName2_1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName2_2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName2_3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaSelf3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName3_1), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName3_2), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaName3_3), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_ImgTextBg), CMyImage)
        MK_NEXT(offsetof(CDlgMindCompete, m_StaHistory), CMyStatic)
        MK_NEXT(offsetof(CDlgMindCompete, m_pStaRank), CMyStatic*[MINDCOMPETE_RANK_AMOUNT][MINDCOMPETE_RANK_AMOUNT])
    }
};

TEST_CLASS(ClientDlgMindCompeteHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMindCompeteProbe::CheckMembers(o);
        DlgMindCompeteProbe::CheckWidgets(o);
        Assert::IsTrue(sizeof(CDlgMindCompete) == RoundUp(o, __alignof(CDlgMindCompete)));
    }
    TEST_METHOD(TheDrawnPointAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMindCompete, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
    TEST_METHOD(TheRewardFactorsAreTheRightFloats)
    {
        DWORD dwRate = 0, dwBase = 0;
        memcpy(&dwRate, &MINDCOMPETE_EXP_RATE, sizeof(dwRate));
        memcpy(&dwBase, &MINDCOMPETE_EXP_BASE, sizeof(dwBase));
        Assert::IsTrue(dwRate == 0x3ADA740E);
        Assert::IsTrue(dwBase == 0x39D1B717);
    }
    TEST_METHOD(TheSizedCopyCutsAtItsSize)
    {
        char szText[8]; memset(szText, 'x', sizeof(szText));
        CopyText(szText, "abc", 4);
        Assert::AreEqual("abc", szText); Assert::AreEqual('x', szText[4]);
        CopyText(szText, "abcd", 4);
        Assert::AreEqual("abc", szText); Assert::AreEqual('x', szText[4]);
        CopyText(szText, "zz", 0); CopyText(szText, "zz", -1); CopyText(szText, NULL, 4);
        Assert::AreEqual("abc", szText);
        CopyText(szText, "zz", 1);
        Assert::AreEqual("", szText);
    }
};
