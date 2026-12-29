#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchaseType.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchaseType>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchaseType>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchaseTypeProbe
{
    static_assert(CDlgEudPurchaseType::IDD == 474, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_pImg), CMyImage*[16])
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_pBtnSelect), CMyButton*[8])
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_pStaName), CMyStatic*[8])
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_nPage), int)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_nSelect), int)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_bEnd), BOOL)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1465), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1464), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1463), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1462), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1461), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1460), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1459), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1458), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1456), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1389), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1455), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1454), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1453), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1452), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1451), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1450), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1449), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1457), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1396), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1395), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1394), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1393), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1392), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1391), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Sta1390), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Img1448), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1543), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1541), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1542), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1540), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1539), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1538), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1537), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1536), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1535), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1114), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1534), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1113), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1180), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseType, m_Btn1258), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchaseTypeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchaseTypeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchaseType) == RoundUp(o, __alignof(CDlgEudPurchaseType)));
    }
};
