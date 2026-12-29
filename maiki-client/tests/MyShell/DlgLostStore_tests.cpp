#include "stdafx.h"
#include "MyShell.h"
#include "DlgLostStore.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgLostStore>::value, "");
static_assert(std::is_polymorphic<CDlgLostStore>::value, "");
static_assert(std::is_same<decltype(&CDlgLostStore::Show), BOOL (CDlgLostStore::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgLostStore::Refresh), void (CDlgLostStore::*)()>::value, "");
static_assert(LOSTSTORE_ROWS == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgLostStoreProbe
{
    static_assert(CDlgLostStore::IDD == 662, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgLostStore, m_BtnPageU), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnGet4), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnGet3), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnGet2), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnGet1), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnGet0), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnPageD), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgLostStore, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_StaName0), CMyStatic)
        MK_NEXT(offsetof(CDlgLostStore, m_ImgBack4), CMyImage)
        MK_NEXT(offsetof(CDlgLostStore, m_ImgBack3), CMyImage)
        MK_NEXT(offsetof(CDlgLostStore, m_ImgBack2), CMyImage)
        MK_NEXT(offsetof(CDlgLostStore, m_ImgBack1), CMyImage)
        MK_NEXT(offsetof(CDlgLostStore, m_ImgBack0), CMyImage)
        MK_NEXT(offsetof(CDlgLostStore, m_GridItem), CMyGrid)
        MK_NEXT(offsetof(CDlgLostStore, m_pBtnGet), decltype(CDlgLostStore::m_pBtnGet))
        MK_NEXT(offsetof(CDlgLostStore, m_pStaName), decltype(CDlgLostStore::m_pStaName))
        MK_NEXT(offsetof(CDlgLostStore, m_pImgBack), decltype(CDlgLostStore::m_pImgBack))
        MK_NEXT(offsetof(CDlgLostStore, m_nData79F4), int)
        MK_NEXT(offsetof(CDlgLostStore, m_nPage), int)
    }
};

TEST_CLASS(ClientDlgLostStoreHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgLostStoreProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgLostStore) == RoundUp(o, __alignof(CDlgLostStore)));
    }
};
