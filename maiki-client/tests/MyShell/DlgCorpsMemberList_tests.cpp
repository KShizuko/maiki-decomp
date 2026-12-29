#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsMemberList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsMemberList>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsMemberList>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsMemberList::Show), BOOL (CDlgCorpsMemberList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsMemberList::ShowMemberList), void (CDlgCorpsMemberList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsMemberList::GetMemberName), BOOL (CDlgCorpsMemberList::*)(int, char*)>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsMemberList::SetTargetName), void (CDlgCorpsMemberList::*)(std::string)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsMemberListProbe
{
    static_assert(CDlgCorpsMemberList::IDD == 612, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_DlgFacState), CDlgFacState)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark8), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark7), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark6), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark5), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark4), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark3), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark2), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_ImgMark1), CMyImage)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_StaRankName), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_LstMember), CMyList)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnExpel), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnUnpost), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnDemise), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnTenure), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_BtnAppoint), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_nType), int)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_strTargetName), std::string)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_idTarget), OBJID)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_idMember), OBJID)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_nMode), int)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_nUnpostMode), int)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_nFirst), int)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_nSel), int)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_wRank), WORD)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_strSelName), std::string)
        MK_NEXT(offsetof(CDlgCorpsMemberList, m_pImgMark), CMyImage*[8])
    }
};

TEST_CLASS(ClientDlgCorpsMemberListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsMemberListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsMemberList) == RoundUp(o, __alignof(CDlgCorpsMemberList)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedByteAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsMemberList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsMemberList, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsMemberList, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCorpsMemberList, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
