#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_RolePotency.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgQuery_RolePotency>::value, "");
static_assert(std::is_polymorphic<CDlgQuery_RolePotency>::value, "");
static_assert(std::is_same<decltype(&CDlgQuery_RolePotency::Show), BOOL (CDlgQuery_RolePotency::*)()>::value, "");
static_assert(CDlgQuery_RolePotency::IDD == 429, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgQuery_RolePotencyProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_dwOpenData), DWORD)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaCastleValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaCastlePotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaCastleTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaEquipBonus), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_ImgBar5), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_ImgBar4), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_ImgBar3), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_ImgBar2), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_ImgBar1), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnSecret4), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnSecret3), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnSecret2), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnSecret1), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSetCount), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSetCountValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaDouble), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaOtherPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaOtherValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaOther), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSetLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaBonusHead), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaBonusLine), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSuperGemTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSuperGemValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSuperGem), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaSuperGemPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaGemValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaGemPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaGem), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaGemTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaHoles), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaAddition), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaTotalTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaBaseHead), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaHolesTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaAdditionTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaQualityTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaLevTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaBaseLine), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetName3), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetName2), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetName1), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaHolesValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaAdditionValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaQualityValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaLevValue), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotency3), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotency2), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotency1), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaHolesPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaAdditionPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaQualityPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaLevPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotencyTitle3), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotencyTitle2), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaPetPotencyTitle1), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_RolePotency, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgQuery_RolePotency) == RoundUp(o, __alignof(CDlgQuery_RolePotency)));
    }
};

TEST_CLASS(ClientDlgQuery_RolePotencyHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgQuery_RolePotencyProbe::Order();
    }
};
