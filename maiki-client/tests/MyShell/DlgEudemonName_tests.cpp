#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudemonName.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudemonName>::value, "");
static_assert(std::is_polymorphic<CDlgEudemonName>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonName::SetMsg), void (CDlgEudemonName::*)(const char*, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonName::HideNames), void (CDlgEudemonName::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonName::SetResult), void (CDlgEudemonName::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudemonNameProbe
{
    static_assert(CDlgEudemonName::IDD == 678, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudemonName, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgEudemonName, m_dwPetType), DWORD)
        MK_NEXT(offsetof(CDlgEudemonName, m_dwMsgTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonName, m_dwMsgColor), DWORD)
        MK_NEXT(offsetof(CDlgEudemonName, m_dwHideTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonName, m_nResult), int[2])
        MK_NEXT(offsetof(CDlgEudemonName, m_nMsgType), int)
        MK_NEXT(offsetof(CDlgEudemonName, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonName, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonName, m_StaMsg), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonName, m_ImgEud2), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonName, m_ImgEud1), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonName, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgEudemonName, m_EdtName2), CMyEdit)
        MK_NEXT(offsetof(CDlgEudemonName, m_EdtName1), CMyEdit)
        MK_NEXT(offsetof(CDlgEudemonName, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonName, m_BtnNoName), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudemonNameHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudemonNameProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudemonName) == RoundUp(o, __alignof(CDlgEudemonName)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudemonName, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudemonName, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudemonName, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
