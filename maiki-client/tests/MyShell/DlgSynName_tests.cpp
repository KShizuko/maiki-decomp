#include "stdafx.h"
#include "MyShell.h"
#include "DlgSynName.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSynName>::value, "");
static_assert(std::is_polymorphic<CDlgSynName>::value, "");
static_assert(std::is_same<decltype(&CDlgSynName::Show), BOOL (CDlgSynName::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgSynName::SetRank), void (CDlgSynName::*)(USHORT)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSynNameProbe
{
    static_assert(CDlgSynName::IDD == 522, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSynName, m_StaCount), CMyStatic)
        MK_NEXT(offsetof(CDlgSynName, m_StaPlace), CMyStatic)
        MK_NEXT(offsetof(CDlgSynName, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark8), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark7), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark6), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark5), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark4), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark3), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark2), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark1), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark9), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_ImgMark0), CMyImage)
        MK_NEXT(offsetof(CDlgSynName, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgSynName, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgSynName, m_StaGrade), CMyStatic)
        MK_NEXT(offsetof(CDlgSynName, m_LstMember), CMyList)
        MK_NEXT(offsetof(CDlgSynName, m_BtnRefuse), CMyButton)
        MK_NEXT(offsetof(CDlgSynName, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSynName, m_dwData24F4), DWORD)
        MK_NEXT(offsetof(CDlgSynName, m_idMember), OBJID)
        MK_NEXT(offsetof(CDlgSynName, m_nSelIndex), int)
        MK_NEXT(offsetof(CDlgSynName, m_usRank), USHORT)
        MK_NEXT(offsetof(CDlgSynName, m_idTarget), OBJID)
        MK_NEXT(offsetof(CDlgSynName, m_nMode), int)
        MK_NEXT(offsetof(CDlgSynName, m_strName), std::string)
        MK_NEXT(offsetof(CDlgSynName, m_bList603), bool)
        MK_NEXT(offsetof(CDlgSynName, m_dwData2520), DWORD)
        MK_NEXT(offsetof(CDlgSynName, m_pImgMark), CMyImage*[10])
    }
};

TEST_CLASS(ClientDlgSynNameHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgSynNameProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgSynName) == RoundUp(o, __alignof(CDlgSynName)));
    }
};
