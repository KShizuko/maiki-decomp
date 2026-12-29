#include "stdafx.h"
#include "MyShell.h"
#include "DlgPathFind.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPathFind>::value, "");
static_assert(std::is_polymorphic<CDlgPathFind>::value, "");
static_assert(std::is_same<decltype(&CDlgPathFind::Show), BOOL (CDlgPathFind::*)()>::value, "");
static_assert(sizeof(MapDestinationInfo) == 0x214, "");
static_assert(sizeof(PATH_MENU_ITEM) == 0x224, "");
static_assert(offsetof(PATH_MENU_ITEM, info) == 0x10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPathFindProbe
{
    static_assert(CDlgPathFind::IDD == 477, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPathFind, m_bTipShow), BOOL)
        MK_NEXT(offsetof(CDlgPathFind, m_strTip), std::string)
        MK_NEXT(offsetof(CDlgPathFind, m_nTipX), int)
        MK_NEXT(offsetof(CDlgPathFind, m_nTipY), int)
        MK_NEXT(offsetof(CDlgPathFind, m_bPressed), BOOL)
        MK_NEXT(offsetof(CDlgPathFind, m_bNone), BOOL)
        MK_NEXT(offsetof(CDlgPathFind, m_idSubParent), DWORD)
        MK_NEXT(offsetof(CDlgPathFind, m_idMap), OBJID)
        MK_NEXT(offsetof(CDlgPathFind, m_dwHoverTime), DWORD)
        MK_NEXT(offsetof(CDlgPathFind, m_nDestX), int)
        MK_NEXT(offsetof(CDlgPathFind, m_nDestY), int)
        MK_NEXT(offsetof(CDlgPathFind, m_strDest), std::string)
        MK_NEXT(offsetof(CDlgPathFind, m_rcRgn), RECT)
        MK_NEXT(offsetof(CDlgPathFind, m_setMenu), std::vector<PATH_MENU_ITEM>)
        MK_NEXT(offsetof(CDlgPathFind, m_setSubMenu), std::vector<PATH_MENU_ITEM>)
        MK_NEXT(offsetof(CDlgPathFind, m_itemData158), PATH_MENU_ITEM)
        MK_NEXT(offsetof(CDlgPathFind, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgPathFind, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgPathFind, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgPathFind, m_ImgAnchor), CMyImage)
    }
};

TEST_CLASS(ClientDlgPathFindHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPathFindProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPathFind) == RoundUp(o, __alignof(CDlgPathFind)));
    }
};
