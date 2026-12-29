#include "stdafx.h"
#include "MyShell.h"
#include "MyCombo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMyCombo::MyComboParameter) == 0x6C, "");
static_assert(sizeof(CMyCombo::MyComboFont) == 0x20, "");
static_assert(std::is_base_of<CEdit, CMyCombo>::value, "");
static_assert(std::is_polymorphic<CMyCombo>::value, "");

TEST_CLASS(ClientMyComboHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        const size_t b = sizeof(CEdit);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_Pnt) == b + 0x00);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_IntPnt) == b + 0x08);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_strBmpID) == b + 0x10);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_nWidth) == b + 0x50);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_nHeight) == b + 0x54);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_btRightLeft) == b + 0x58);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_btEndCharPos) == b + 0x59);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_nSelNum) == b + 0x5C);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_bBorder) == b + 0x60);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_bChinese) == b + 0x64);
        Assert::IsTrue(offsetof(CMyCombo, m_CobPar.m_nLastSelEnd) == b + 0x68);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_btFontWidth) == b + 0x6C);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_StartPoint) == b + 0x70);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_EndPoint) == b + 0x78);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_dwFontColor) == b + 0x80);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_dwBackColor) == b + 0x84);
        Assert::IsTrue(offsetof(CMyCombo, m_CobFnt.m_nCharNum) == b + 0x88);
        Assert::IsTrue(offsetof(CMyCombo, m_CobLstBox) == b + 0x8C);
        Assert::IsTrue(offsetof(CMyCombo, m_EditRect) == b + 0x90);
        Assert::IsTrue(offsetof(CMyCombo, m_bClearOnInput) == b + 0x90 + sizeof(CMyEditRect));
    }
};
