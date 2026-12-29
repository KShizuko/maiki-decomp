#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudSell.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudSell>::value, "");
static_assert(std::is_polymorphic<CDlgEudSell>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudSellProbe
{
    static_assert(CDlgEudSell::IDD == 467, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudSell, m_idIcon), OBJID)
        MK_NEXT(offsetof(CDlgEudSell, m_idEudemon), OBJID)
        MK_NEXT(offsetof(CDlgEudSell, m_nPetX), int)
        MK_NEXT(offsetof(CDlgEudSell, m_nPetY), int)
        MK_NEXT(offsetof(CDlgEudSell, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgEudSell, m_btTurn), BYTE)
        MK_NEXT(offsetof(CDlgEudSell, m_nAngle), int)
        MK_NEXT(offsetof(CDlgEudSell, m_bQueried), BYTE)
        MK_NEXT(offsetof(CDlgEudSell, m_btMode), BYTE)
        MK_NEXT(offsetof(CDlgEudSell, m_StaMoney4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaMoney3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaMoney2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaMoney1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_ImgMoney3), CMyImage)
        MK_NEXT(offsetof(CDlgEudSell, m_ImgMoney2), CMyImage)
        MK_NEXT(offsetof(CDlgEudSell, m_ImgMoney1), CMyImage)
        MK_NEXT(offsetof(CDlgEudSell, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_StaPortrait), CMyStatic)
        MK_NEXT(offsetof(CDlgEudSell, m_ImgCrown), CMyImage)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnOK), CMyButton)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudSell, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudSellHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudSellProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudSell) == RoundUp(o, __alignof(CDlgEudSell)));
    }
};
