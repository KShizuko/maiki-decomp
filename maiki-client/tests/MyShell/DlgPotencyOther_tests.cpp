#include "stdafx.h"
#include "MyShell.h"
#include "DlgPotencyOther.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPotencyOther>::value, "");
static_assert(std::is_polymorphic<CDlgPotencyOther>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyOther::Show), BOOL (CDlgPotencyOther::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyOther::SetPotency), void (CDlgPotencyOther::*)(DWORD)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPotencyOtherProbe
{
    static_assert(CDlgPotencyOther::IDD == 465, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPotencyOther, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2413), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2221), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2220), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2219), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2369), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2410), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Img3264), CMyImage)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Img3263), CMyImage)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Img3262), CMyImage)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2213), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2214), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2218), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2216), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2217), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2215), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2212), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2211), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2210), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2416), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2412), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2411), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2415), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2414), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2417), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2409), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2403), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2379), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2405), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2404), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2406), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2382), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2408), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2407), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2394), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2392), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2388), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2401), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2397), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2391), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2387), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2400), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2396), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2393), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2389), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2402), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2398), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2390), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2386), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2399), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2395), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2385), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2384), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2383), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta_54A0), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2381), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2380), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta_5890), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2372), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2371), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2370), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2378), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2377), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2376), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2375), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2374), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2373), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2367), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2368), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2366), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2365), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn1114), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn1180), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2363), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2361), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2364), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2362), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2360), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2359), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2345), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2234), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn2235), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Btn1113), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta1457), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2336), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2339), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2338), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2351), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2350), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2349), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2337), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2335), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2334), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2348), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2347), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2346), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2333), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2342), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2341), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2354), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2353), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2352), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2340), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2357), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2356), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2355), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2358), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2344), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_Sta2343), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaEudNameT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaEudName), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaEudTypeT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaEudType), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaStarT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaStar), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaBonusT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaBonus), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaGradeT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaGrade), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaTalentT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaTalent), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaTalentName), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_dwColorTitle), DWORD)
        MK_NEXT(offsetof(CDlgPotencyOther, m_dwColorValue), DWORD)
        MK_NEXT(offsetof(CDlgPotencyOther, m_dwColorBonus), DWORD)
        MK_NEXT(offsetof(CDlgPotencyOther, m_dwColorNone), DWORD)
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaCounsellor), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaCounsellorT), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgPotencyOther, m_pStaCounsellorBonus), CMyStatic*[3])
    }
};

TEST_CLASS(ClientDlgPotencyOtherHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPotencyOtherProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPotencyOther) == RoundUp(o, __alignof(CDlgPotencyOther)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPotencyOther, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPotencyOther, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgPotencyOther, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgPotencyOther, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
