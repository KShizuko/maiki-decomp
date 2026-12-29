#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterImprove.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterImprove>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterImprove::Show), BOOL (CDlgMonsterImprove::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterImproveProbe
{
    static_assert(CDlgMonsterImprove::IDD == 341, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterImprove, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_StaNpcInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_ImgSoulStone), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_ImgNpcFace), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_BtnAliveImp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_dwNpcFace), DWORD)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_nDlgMode), int)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_IdMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_IdSoulStone), OBJID)
        MK_NEXT(offsetof(CDlgMonsterImprove, m_nIconRealID), int)
    }
};

TEST_CLASS(ClientDlgMonsterImproveHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterImproveProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterImprove) == RoundUp(o, __alignof(CDlgMonsterImprove)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterImprove, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterImprove, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
