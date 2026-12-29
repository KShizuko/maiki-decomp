#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothMoney.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothMoney>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothMoneyProbe
{
    static size_t Type() { return offsetof(CDlgBoothMoney, m_nType); }
    static size_t Change() { return offsetof(CDlgBoothMoney, m_nChange); }
};

TEST_CLASS(ClientDlgBoothMoneyHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgBoothMoney::IDD == 452);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgBoothMoneyProbe::Type(), int)
        MK_NEXT(DlgBoothMoneyProbe::Change(), int)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaText4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_StaGold), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothMoney, m_ImgGold), CMyImage)
        MK_NEXT(offsetof(CDlgBoothMoney, m_ImgEmoney), CMyImage)
        MK_NEXT(offsetof(CDlgBoothMoney, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothMoney, m_EdtEmoney), CMyEdit)
        MK_NEXT(offsetof(CDlgBoothMoney, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBoothMoney, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgBoothMoney, m_BtnCancel), CMyButton)
        Assert::IsTrue(sizeof(CDlgBoothMoney) == RoundUp(o, __alignof(CDlgBoothMoney)));
    }
};
