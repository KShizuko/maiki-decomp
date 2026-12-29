#include "stdafx.h"
#include "MyShell.h"
#include "DlgRetrieveNotice.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgRetrieveNotice>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgOccupyNotice>::value, "");
static_assert(std::is_polymorphic<CDlgRetrieveNotice>::value && std::is_polymorphic<CDlgOccupyNotice>::value, "");
static_assert(std::is_same<decltype(&CDlgRetrieveNotice::Show), BOOL (CDlgRetrieveNotice::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgRetrieveNotice::SetNotice), void (CDlgRetrieveNotice::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgOccupyNotice::Show), BOOL (CDlgOccupyNotice::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgOccupyNotice::SetInfo), void (CDlgOccupyNotice::*)(int, const char*, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgRetrieveNoticeProbe
{
    static_assert(CDlgRetrieveNotice::IDD == 663, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgRetrieveNotice, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgRetrieveNotice, m_BtnGoto), CMyButton)
        MK_NEXT(offsetof(CDlgRetrieveNotice, m_BtnClose), CMyButton)
    }
};

struct DlgOccupyNoticeProbe
{
    static_assert(CDlgOccupyNotice::IDD == 514, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgOccupyNotice, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgOccupyNotice, m_BtnConfirm), CMyButton)
    }
};

TEST_CLASS(ClientDlgRetrieveNoticeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgRetrieveNoticeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgRetrieveNotice) == RoundUp(o, __alignof(CDlgRetrieveNotice)));
        o = sizeof(CMyDialog);
        DlgOccupyNoticeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgOccupyNotice) == RoundUp(o, __alignof(CDlgOccupyNotice)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgRetrieveNotice, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgRetrieveNotice, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgOccupyNotice, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgOccupyNotice, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
    TEST_METHOD(ALastPercentSignInAFormatIsLeftOut)
    {
        const char* pszName = "EarthProof3%";
        char szName[64] = "item";
        Assert::AreEqual(11, sprintf(szName, pszName));
        Assert::AreEqual("EarthProof3", szName);
    }
};
