#include "stdafx.h"
#include "MyShell.h"
#include "DlgSellToken.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSellToken>::value, "");
static_assert(std::is_polymorphic<CDlgSellToken>::value, "");
static_assert(std::is_same<decltype(&CDlgSellToken::Show), BOOL (CDlgSellToken::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSellTokenProbe
{
    static_assert(CDlgSellToken::IDD == 446, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSellToken, m_btMode), BYTE)
        MK_NEXT(offsetof(CDlgSellToken, m_dwEggCost), DWORD)
        MK_NEXT(offsetof(CDlgSellToken, m_nKind), int)
        MK_NEXT(offsetof(CDlgSellToken, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgSellToken, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgSellToken, m_RolePnt), CPoint)
        MK_NEXT(offsetof(CDlgSellToken, m_bChecked), BOOL)
        MK_NEXT(offsetof(CDlgSellToken, m_bPass), BOOL)
        MK_NEXT(offsetof(CDlgSellToken, m_setFailMsg), std::vector<std::string>)
        MK_NEXT(offsetof(CDlgSellToken, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaSubTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaText4), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_StaPet), CMyStatic)
        MK_NEXT(offsetof(CDlgSellToken, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgSellToken, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgSellToken, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgSellToken, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSellToken, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgSellTokenHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSellTokenProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSellToken) == RoundUp(o, __alignof(CDlgSellToken)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSellToken, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSellToken, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
