#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterHatch.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterHatch>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterHatch::Show), BOOL (CDlgMonsterHatch::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterHatch::OpenHatch), void (CDlgMonsterHatch::*)(OBJID, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef OBJID		MkEggs5[5];

struct DlgMonsterHatchProbe
{
    static_assert(CDlgMonsterHatch::IDD == 340, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterHatch, m_strBack), CString)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_IdAddEggs), MkEggs5)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_BtnCheckOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_StaNpcInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_ImgNpcFace), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_GridEggs), CMyGrid)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_nAddEggs), int)
        MK_NEXT(offsetof(CDlgMonsterHatch, m_dwNpcFace), DWORD)
    }
};

TEST_CLASS(ClientDlgMonsterHatchHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterHatchProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterHatch) == RoundUp(o, __alignof(CDlgMonsterHatch)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterHatch, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterHatch, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
