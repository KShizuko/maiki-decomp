#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskInfo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskInfo>::value, "");
static_assert(std::is_polymorphic<CDlgTaskInfo>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskInfo::Show), BOOL (CDlgTaskInfo::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskInfoProbe
{
    static_assert(CDlgTaskInfo::IDD == 387, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskInfo, m_idTask), OBJID)
        MK_NEXT(offsetof(CDlgTaskInfo, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskInfo, m_StaInfo1), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskInfo, m_StaInfo2), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskInfo, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnDownNext), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnUpNext), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnDownPrev), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnUpPrev), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_SliDown), CMySlider)
        MK_NEXT(offsetof(CDlgTaskInfo, m_SliUp), CMySlider)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_EdtDown), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskInfo, m_EdtUp), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnSynopsis), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnAbandon), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgTaskInfo, m_strUp), CString)
        MK_NEXT(offsetof(CDlgTaskInfo, m_strDown), CString)
    }
};

TEST_CLASS(ClientDlgTaskInfoHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskInfoProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskInfo) == RoundUp(o, __alignof(CDlgTaskInfo)));
    }
    TEST_METHOD(TheBaseHoldsThePointAndTheShownFlag)
    {
        Assert::IsTrue(offsetof(CDlgTaskInfo, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskInfo, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
