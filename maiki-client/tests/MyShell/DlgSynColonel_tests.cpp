#include "stdafx.h"
#include "MyShell.h"
#include "DlgSynColonel.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSynColonel>::value, "");
static_assert(std::is_polymorphic<CDlgSynColonel>::value, "");
static_assert(std::is_same<decltype(&CDlgSynColonel::Show), BOOL (CDlgSynColonel::*)()>::value, "");
static_assert(std::is_same<decltype(CDlgSynColonel::m_usRank), USHORT>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSynColonelProbe
{
    static_assert(CDlgSynColonel::IDD == 521, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSynColonel, m_ImgFull), CMyImage)
        MK_NEXT(offsetof(CDlgSynColonel, m_ChkAssist), CMyCheck)
        MK_NEXT(offsetof(CDlgSynColonel, m_ChkFavorite), CMyCheck)
        MK_NEXT(offsetof(CDlgSynColonel, m_StaDesc2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynColonel, m_StaFavorite), CMyStatic)
        MK_NEXT(offsetof(CDlgSynColonel, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgSynColonel, m_StaDesc1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynColonel, m_StaAssist), CMyStatic)
        MK_NEXT(offsetof(CDlgSynColonel, m_BtnRefuse), CMyButton)
        MK_NEXT(offsetof(CDlgSynColonel, m_BtnProbe), CMyButton)
        MK_NEXT(offsetof(CDlgSynColonel, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgSynColonel, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgSynColonel, m_pChk), CMyCheck*[2])
        MK_NEXT(offsetof(CDlgSynColonel, m_usRank), USHORT)
        MK_NEXT(offsetof(CDlgSynColonel, m_idMember), OBJID)
    }
};

TEST_CLASS(ClientDlgSynColonelHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgSynColonelProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgSynColonel) == RoundUp(o, __alignof(CDlgSynColonel)));
    }
};
