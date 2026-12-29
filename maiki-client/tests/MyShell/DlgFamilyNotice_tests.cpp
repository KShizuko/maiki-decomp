#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyNotice.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyNotice>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyNotice>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyNoticeProbe
{
    static_assert(CDlgFamilyNotice::IDD == 466, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyNotice, m_bEdited), bool)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_nMode), int)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_StaNotice), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_EdtNotice), CMyEdit)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_BtnSend), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyNotice, m_BtnHelp), CMyButton)
    }
};

TEST_CLASS(ClientDlgFamilyNoticeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyNoticeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyNotice) == RoundUp(o, __alignof(CDlgFamilyNotice)));
    }
};
