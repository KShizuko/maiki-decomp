#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgQuery>::value, "");
static_assert(std::is_polymorphic<CDlgQuery>::value, "");
static_assert(std::is_same<decltype(&CDlgQuery::Show), BOOL (CDlgQuery::*)()>::value, "");
static_assert(CDlgQuery::IDD == 131, "");
static_assert(IDC_CHK_SKILL == 1611 && IDC_CHK_ROLE == 1609 && IDC_CHK_EQUIP == 1020 && IDC_CHK_TSKILL == 1612 && IDC_QUERY_CLOSE == 1027, "");
static_assert(IDD_DIALOG_EQUIP == 279 && IDD_DIALOG_QUERY_ROLE == 132 && IDD_DIALOG_SKILL == 136, "");
static_assert(std::is_base_of<CMyDialog, CDlgSkill>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgQuery_Role>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgQueryCount>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgQueryProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgQuery, m_bMouseMove), BOOL)
        MK_NEXT(offsetof(CDlgQuery, m_bLoad), BOOL)
        MK_NEXT(offsetof(CDlgQuery, m_btCurChildDlgID), BYTE)
        MK_NEXT(offsetof(CDlgQuery, m_DlgEquip), CDlgEquip)
        MK_NEXT(offsetof(CDlgQuery, m_DlgRole), CDlgQuery_Role)
        MK_NEXT(offsetof(CDlgQuery, m_DlgSkill), CDlgSkill)
        MK_NEXT(offsetof(CDlgQuery, m_DlgCount), CDlgQueryCount)
        MK_NEXT(offsetof(CDlgQuery, m_btLastDlgID), BYTE)
        MK_NEXT(offsetof(CDlgQuery, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgQuery, m_ChkSkill), CMyCheck)
        MK_NEXT(offsetof(CDlgQuery, m_ChkRole), CMyCheck)
        MK_NEXT(offsetof(CDlgQuery, m_ChkEquip), CMyCheck)
        MK_NEXT(offsetof(CDlgQuery, m_ChkTSkill), CMyCheck)
        MK_NEXT(offsetof(CDlgQuery, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery, m_QueryCloseBtn), CMyButton)
        Assert::IsTrue(sizeof(CDlgQuery) == RoundUp(o, __alignof(CDlgQuery)));
    }
};

TEST_CLASS(ClientDlgQueryHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgQueryProbe::Order();
    }
};
