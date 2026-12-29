#include "stdafx.h"
#include "MyShell.h"
#include "DlgHead.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgHead>::value, "");
static_assert(std::is_same<decltype(&CDlgHead::Show), BOOL (CDlgHead::*)()>::value, "");
static_assert(CDlgHead::IDD == 277, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgHeadProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgHead, m_pSpVar), GlobalVariableInfo*)
        MK_NEXT(offsetof(CDlgHead, m_dwWarnTime), DWORD)
        MK_NEXT(offsetof(CDlgHead, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgHead, m_objEffectDanger), CRoleEffect)
        MK_NEXT(offsetof(CDlgHead, m_dwPkLockTime), DWORD)
        MK_NEXT(offsetof(CDlgHead, m_rcPk), CRect)
        MK_NEXT(offsetof(CDlgHead, m_dwDataB0), DWORD)
        MK_NEXT(offsetof(CDlgHead, m_dwLastLife), DWORD)
        MK_NEXT(offsetof(CDlgHead, m_btAlert), BYTE)
        MK_NEXT(offsetof(CDlgHead, m_rcTitle), CRect)
        MK_NEXT(offsetof(CDlgHead, m_btDataCC), BYTE)
        MK_NEXT(offsetof(CDlgHead, m_btDataCD), BYTE)
        MK_NEXT(offsetof(CDlgHead, m_Sta1882), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_Sta1881), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_PrgCounsellor), CMyProgress)
        MK_NEXT(offsetof(CDlgHead, m_BtnCurse), CMyButton)
        MK_NEXT(offsetof(CDlgHead, m_BtnAutoPet), CMyButton)
        MK_NEXT(offsetof(CDlgHead, m_BtnBless), CMyButton)
        MK_NEXT(offsetof(CDlgHead, m_StaSp), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_StaMp), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_StaHp), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_StaIconMask), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_PrgSp), CMyProgress)
        MK_NEXT(offsetof(CDlgHead, m_PrgSp2), CMyProgress)
        MK_NEXT(offsetof(CDlgHead, m_PrgMp), CMyProgress)
        MK_NEXT(offsetof(CDlgHead, m_PrgHp), CMyProgress)
        MK_NEXT(offsetof(CDlgHead, m_ChkPk), CMyCheck)
        MK_NEXT(offsetof(CDlgHead, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgHead, m_ImgHeadB), CMyImage)
        MK_NEXT(offsetof(CDlgHead, m_Sta1880), CMyStatic)
    }
};

TEST_CLASS(ClientDlgHeadHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgHeadProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgHead) == RoundUp(o, __alignof(CDlgHead)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgHead, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgHead, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
