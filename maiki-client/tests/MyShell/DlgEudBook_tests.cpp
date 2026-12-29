#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudBook.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <vector>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudBook>::value, "");
static_assert(std::is_polymorphic<CDlgEudBook>::value, "");
static_assert(std::is_same<decltype(&CDlgEudBook::Show), BOOL (CDlgEudBook::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudBook::PlayGrowth), void (CDlgEudBook::*)(DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudBook::UpdateItem), void (CDlgEudBook::*)(DWORD)>::value, "");
static_assert(sizeof(EUDBOOK_SAY) == 0x10, "");
static_assert(offsetof(EUDBOOK_SAY, nDir) == 0x0C, "");
static_assert(offsetof(EUDBOOK_ITEM, dwExp) == 4, "");
static_assert(offsetof(EUDBOOK_ITEM, wFlag) == 8, "");
static_assert(offsetof(EUDBOOK_ITEM, rcExp) == 0x0C, "");
static_assert(offsetof(EUDBOOK_ITEM, rcDirection) == 0x1C, "");
static_assert(offsetof(EUDBOOK_ITEM, setSeal) == 0x2C, "");
static_assert(sizeof(RECT) == 0x10, "");
static_assert(offsetof(EUDBOOK_STRIP, nScrollStep) == 0x2C, "");
static_assert(offsetof(EUDBOOK_STRIP, dwRiseEnd) == 0x34, "");
static_assert(offsetof(EUDBOOK_STRIP, setItem) == 0x38, "");
static_assert(offsetof(EUDBOOK_ROLE, objRole) == 0, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudBookProbe
{
    static_assert(CDlgEudBook::IDD == 464, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudBook, m_rcLeft), RECT)
        MK_NEXT(offsetof(CDlgEudBook, m_rcRight), RECT)
        MK_NEXT(offsetof(CDlgEudBook, m_pStrip), EUDBOOK_STRIP*)
        MK_NEXT(offsetof(CDlgEudBook, m_setRole), std::vector<EUDBOOK_ROLE*>)
        MK_NEXT(offsetof(CDlgEudBook, m_setLevelEffect), std::vector<CRoleEffect*>)
        MK_NEXT(offsetof(CDlgEudBook, m_objEffect), CRoleEffect[3])
        MK_NEXT(offsetof(CDlgEudBook, m_pChkType), CMyCheck*[3])
        MK_NEXT(offsetof(CDlgEudBook, m_szSort), char[16])
        MK_NEXT(offsetof(CDlgEudBook, m_szItemName), char[16])
        MK_NEXT(offsetof(CDlgEudBook, m_szTypeName), char[16])
        MK_NEXT(offsetof(CDlgEudBook, m_dwLevel), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_idType), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_dwPlantbook), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_dwSayTime), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_dataUnused1AC), BYTE[0x10])
        MK_NEXT(offsetof(CDlgEudBook, m_dwCloseBegin), DWORD[3])
        MK_NEXT(offsetof(CDlgEudBook, m_dwUnused1C8), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_szPlantText), char[64])
        MK_NEXT(offsetof(CDlgEudBook, m_idOpenType), DWORD)
        MK_NEXT(offsetof(CDlgEudBook, m_nOpenLevel), int)
        MK_NEXT(offsetof(CDlgEudBook, m_nOpenIndex), int)
        MK_NEXT(offsetof(CDlgEudBook, m_nOpenKind), int)
        MK_NEXT(offsetof(CDlgEudBook, m_Sli1609), CMySlider)
        MK_NEXT(offsetof(CDlgEudBook, m_Btn1583), CMyButton)
        MK_NEXT(offsetof(CDlgEudBook, m_Btn1582), CMyButton)
        MK_NEXT(offsetof(CDlgEudBook, m_Chk2329), CMyCheck)
        MK_NEXT(offsetof(CDlgEudBook, m_Chk2330), CMyCheck)
        MK_NEXT(offsetof(CDlgEudBook, m_Chk2331), CMyCheck)
        MK_NEXT(offsetof(CDlgEudBook, m_Sta1863), CMyStatic)
        MK_NEXT(offsetof(CDlgEudBook, m_Chk2343), CMyCheck)
        MK_NEXT(offsetof(CDlgEudBook, m_Chk2338), CMyCheck)
        MK_NEXT(offsetof(CDlgEudBook, m_Btn1113), CMyButton)
        MK_NEXT(offsetof(CDlgEudBook, m_Btn1180), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudBookHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudBookProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudBook) == RoundUp(o, __alignof(CDlgEudBook)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudBook, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudBook, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudBook, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
