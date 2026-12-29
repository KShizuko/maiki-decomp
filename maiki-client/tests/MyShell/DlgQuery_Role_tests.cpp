#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Role.h"
#include "Item.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgQuery_Role>::value, "");
static_assert(std::is_polymorphic<CDlgQuery_Role>::value, "");
static_assert(CDlgQuery_Role::IDD == 132, "");
static_assert(IDC_STA_PK == 1566 && IDC_STA_LEV == 1390 && IDC_STA_FERE == 1395 && IDC_STA_FAMOR == 1567, "");
static_assert(_MAX_EQUIPMENT == 12 && ITEMPOSITION_TREASURE == 7, "");
static_assert(sizeof(GemInfo) == 12 && offsetof(GemInfo, btAtk) == 4 && offsetof(GemInfo, btMagicAtk) == 5, "");
static_assert(sizeof(ItemAdditionInfo) == 0x24, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgQuery_RoleProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgQuery_Role, m_DlgPnt), CPoint)
        MK_NEXT(offsetof(CDlgQuery_Role, m_nShowType), int)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaSoul), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaSoulTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgExpBall), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_BtnBuyIcon), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaBless), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaBlessTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_BtnBless), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_Role, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaPotencyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaMana), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaLife), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgLansquenet), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgNoble), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgLansquenetTxt), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgNoblesseTxt), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_ImgFace), CMyImage)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaTutorLevTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaTutorLev), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaTutorExpTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaTutorExp), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaDefTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaPkTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaManaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaMagicDefTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaMagicAtkTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaLifeTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaLevTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaHitTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaHit), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaDodgeTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaDodge), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaFereTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaAtkTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaDef), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaPk), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaFere), CMyStatic)
        MK_NEXT(offsetof(CDlgQuery_Role, m_StaFamor), CMyStatic)
        Assert::IsTrue(sizeof(CDlgQuery_Role) == RoundUp(o, __alignof(CDlgQuery_Role)));
    }
};

TEST_CLASS(ClientDlgQuery_RoleHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgQuery_RoleProbe::Order();
    }
};
