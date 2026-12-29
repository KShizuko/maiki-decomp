#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsDiplomacy.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <string>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsDiplomacy>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsDiplomacy>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDiplomacy::Show), BOOL (CDlgCorpsDiplomacy::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDiplomacy::SetMode), void (CDlgCorpsDiplomacy::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsDiplomacy::ShowSynInfo), void (CDlgCorpsDiplomacy::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsDiplomacyProbe
{
    static_assert(CDlgCorpsDiplomacy::IDD == 608, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_ImgMagnifier), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_BtnUnbund), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaPopuTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaPopTi), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaPopAnt), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaPopAlly), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaNameTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaNameTi), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaNameAnt), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaNameAlly), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaLevTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaLevTi), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaLeaderTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaLeaderTi), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaAntTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_StaAllyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_LstAnt), CMyList)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_LstAlly), CMyList)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_BtnReconnoitre), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_BtnHostility), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_BtnBasedBund), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_strSynName), std::string)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_nIndex), int)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_nList), int)
        MK_NEXT(offsetof(CDlgCorpsDiplomacy, m_nMode), int)
    }
};

TEST_CLASS(ClientDlgCorpsDiplomacyHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsDiplomacyProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsDiplomacy) == RoundUp(o, __alignof(CDlgCorpsDiplomacy)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsDiplomacy, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsDiplomacy, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsDiplomacy, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCorpsDiplomacy, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
