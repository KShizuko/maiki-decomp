#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchasePost.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchasePost>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchasePost>::value, "");
static_assert(sizeof(EUD_PURCHASE_LIST) == 8, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchasePostProbe
{
    static_assert(CDlgEudPurchasePost::IDD == 473, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_pEdtValue), CMyEdit*[15])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_bItem), BOOL)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_pStaLimit), CMyStatic*[15])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_fLimit), float[15])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_pBtnAttr), CMyButton*[60])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_bDecimal), bool[15])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_bUtmost), bool)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_szValue), char[32])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_bShowList), bool)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nType), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nHold), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nEdit), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_setList), std::vector<EUD_PURCHASE_LIST>[3])
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nListCol), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nListRow), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_dlgList), CDlgDragHandle)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_rcList), CRect)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_nListMax), int)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Img2399), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2398), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Img1448), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1438), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1259), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1260), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2394), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2395), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2397), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2396), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1665), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1664), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2346), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2345), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2344), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2343), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2342), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2341), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2340), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2339), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2351), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2350), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2349), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2348), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2347), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta2338), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2360), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2359), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2358), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2357), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2356), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2355), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2354), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2353), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2365), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2364), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2363), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2362), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2361), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Edt2352), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2388), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2387), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2386), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2385), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2384), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2383), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2382), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2381), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2393), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2392), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2391), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2390), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2389), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2380), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2374), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2373), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2372), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2371), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2370), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2369), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2368), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2367), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2379), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2378), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2377), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2376), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2375), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn2366), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1658), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1657), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1656), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1655), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1654), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1653), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1652), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1651), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1663), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1662), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1661), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1660), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1659), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1650), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1644), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1643), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1642), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1641), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1640), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1639), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1638), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1637), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1649), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1648), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1647), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1646), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1645), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1636), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta1458), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Sta1457), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1114), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1115), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1113), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1180), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchasePost, m_Btn1258), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchasePostHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchasePostProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchasePost) == RoundUp(o, __alignof(CDlgEudPurchasePost)));
    }
};
