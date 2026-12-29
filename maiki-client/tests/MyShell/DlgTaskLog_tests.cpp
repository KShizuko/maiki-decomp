#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskLog.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskLog>::value, "");
static_assert(std::is_polymorphic<CDlgTaskLog>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskLog::Show), BOOL (CDlgTaskLog::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskLog::SetCurIndex), void (CDlgTaskLog::*)(int)>::value, "");
static_assert(sizeof(CRoleEffect) == 0x14, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskLogProbe
{
    static_assert(CDlgTaskLog::IDD == 386, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskLog, m_btNewTask), BYTE)
        MK_NEXT(offsetof(CDlgTaskLog, m_byData61), BYTE[3])
        MK_NEXT(offsetof(CDlgTaskLog, m_dwFlashTime), DWORD)
        MK_NEXT(offsetof(CDlgTaskLog, m_bFlash), bool)
        MK_NEXT(offsetof(CDlgTaskLog, m_nCurIndex), int)
        MK_NEXT(offsetof(CDlgTaskLog, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgTaskLog, m_nMode), int)
        MK_NEXT(offsetof(CDlgTaskLog, m_nKind), int)
        Assert::IsTrue(offsetof(CDlgTaskLog, m_setTaskIndex) == sizeof(CMyDialog) + 0x10C - 0xE0);
        MK_NEXT(offsetof(CDlgTaskLog, m_setTaskIndex), std::vector<OBJID>)
        MK_NEXT(offsetof(CDlgTaskLog, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkLegend), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkNormal), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkAll), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkMercenary), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkRoyal), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkPotential), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkCurrent), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_ChkComplete), CMyCheck)
        MK_NEXT(offsetof(CDlgTaskLog, m_EdtInfo), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskLog, m_LstTask), CMyList)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnLevel), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnName), CMyButton)
        MK_NEXT(offsetof(CDlgTaskLog, m_BtnDifficulty), CMyButton)
    }
};

TEST_CLASS(ClientDlgTaskLogHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskLogProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskLog) == RoundUp(o, __alignof(CDlgTaskLog)));
    }
    TEST_METHOD(TheBaseHoldsThePointAndTheShownFlag)
    {
        Assert::IsTrue(offsetof(CDlgTaskLog, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskLog, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
