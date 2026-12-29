#include "stdafx.h"
#include "MyShell.h"
#include "DlgAdEdit.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <string>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgAdEdit>::value, "");
static_assert(std::is_polymorphic<CDlgAdEdit>::value, "");
static_assert(std::is_same<decltype(&CDlgAdEdit::Show), BOOL (CDlgAdEdit::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgAdEdit::AddName), bool (CDlgAdEdit::*)(const char*)>::value, "");
static_assert(ADEDIT_TEXT_MAX == 0x50 && ADEDIT_MARKED_MAX == 0xFA, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgAdEditProbe
{
    static_assert(CDlgAdEdit::IDD == 672, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgAdEdit, m_strText), std::string)
        MK_NEXT(offsetof(CDlgAdEdit, m_strSend), std::string)
        MK_NEXT(offsetof(CDlgAdEdit, m_nNameCount), int)
        MK_NEXT(offsetof(CDlgAdEdit, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgAdEdit, m_EditText), CMyEdit)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnFace), CMyButton)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnEnemy), CMyButton)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnBoothNum), CMyButton)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgAdEdit, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgAdEditHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgAdEditProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgAdEdit) == RoundUp(o, __alignof(CDlgAdEdit)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgAdEdit, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgAdEdit, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgAdEdit, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
