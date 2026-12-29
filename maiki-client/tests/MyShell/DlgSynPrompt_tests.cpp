#include "stdafx.h"
#include "MyShell.h"
#include "DlgSynPrompt.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSynPrompt>::value, "");
static_assert(std::is_polymorphic<CDlgSynPrompt>::value, "");
static_assert(std::is_same<decltype(&CDlgSynPrompt::Show), BOOL (CDlgSynPrompt::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgSynPrompt::SetPrompt), void (CDlgSynPrompt::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSynPromptProbe
{
    static_assert(CDlgSynPrompt::IDD == 515, "");

    static void CheckMembers(size_t& o)
    {        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip8), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip7), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip6), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip5), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip4), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_StaTip0), CMyStatic)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen8), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen7), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen6), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen5), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen4), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen3), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen2), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen1), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnOpen0), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext8), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext7), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext6), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext5), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext4), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext3), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext2), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext1), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnNext0), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore8), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore7), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore6), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore5), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore4), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore3), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore2), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore1), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnMore0), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose8), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose7), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose6), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose5), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose4), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose3), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose2), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose1), CMyButton)
        MK_NEXT(offsetof(CDlgSynPrompt, m_BtnClose0), CMyButton)

        MK_NEXT(offsetof(CDlgSynPrompt, m_pStaTip), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgSynPrompt, m_pBtnClose), CMyButton*[9])
        MK_NEXT(offsetof(CDlgSynPrompt, m_pBtnNext), CMyButton*[9])
        MK_NEXT(offsetof(CDlgSynPrompt, m_pBtnOpen), CMyButton*[9])
        MK_NEXT(offsetof(CDlgSynPrompt, m_pBtnMore), CMyButton*[9])
        MK_NEXT(offsetof(CDlgSynPrompt, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgSynPrompt, m_nType), int)
        MK_NEXT(offsetof(CDlgSynPrompt, m_dwPeriod), DWORD)
        MK_NEXT(offsetof(CDlgSynPrompt, m_dwTime), DWORD)
    }
};

TEST_CLASS(ClientDlgSynPromptHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgSynPromptProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgSynPrompt) == RoundUp(o, __alignof(CDlgSynPrompt)));
    }
};