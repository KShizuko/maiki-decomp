#include "stdafx.h"
#include "MyShell.h"
#include "DlgEmblemBuy.h"
#include "NetCmd.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEmblemBuy>::value, "");
static_assert(std::is_same<decltype(&CNetCmd::SynBuyEmblem), BOOL (*)(DWORD)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEmblemBuyProbe
{
    static int Idd() { return CDlgEmblemBuy::IDD; }
    static size_t CurPage() { return offsetof(CDlgEmblemBuy, m_nCurPage); }
    static size_t CurIndex() { return offsetof(CDlgEmblemBuy, m_nCurIndex); }
    static size_t Ok() { return offsetof(CDlgEmblemBuy, m_BtnOk); }
    static size_t Img6() { return offsetof(CDlgEmblemBuy, m_Img6); }
    static size_t Img5() { return offsetof(CDlgEmblemBuy, m_Img5); }
    static size_t Img4() { return offsetof(CDlgEmblemBuy, m_Img4); }
    static size_t Img3() { return offsetof(CDlgEmblemBuy, m_Img3); }
    static size_t Img2() { return offsetof(CDlgEmblemBuy, m_Img2); }
    static size_t Img1() { return offsetof(CDlgEmblemBuy, m_Img1); }
};

TEST_CLASS(ClientDlgEmblemBuyHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(DlgEmblemBuyProbe::Idd() == 296);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgEmblemBuyProbe::CurPage(), int)
        MK_NEXT(DlgEmblemBuyProbe::CurIndex(), int)
        MK_NEXT(DlgEmblemBuyProbe::Ok(), CMyButton)
        MK_NEXT(DlgEmblemBuyProbe::Img6(), CMyImage)
        MK_NEXT(DlgEmblemBuyProbe::Img5(), CMyImage)
        MK_NEXT(DlgEmblemBuyProbe::Img4(), CMyImage)
        MK_NEXT(DlgEmblemBuyProbe::Img3(), CMyImage)
        MK_NEXT(DlgEmblemBuyProbe::Img2(), CMyImage)
        MK_NEXT(DlgEmblemBuyProbe::Img1(), CMyImage)
    }
};
