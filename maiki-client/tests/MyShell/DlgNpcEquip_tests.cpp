#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcEquip.h"
#include "Item.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNpcEquip>::value, "");
static_assert(std::is_polymorphic<CDlgNpcEquip>::value, "");
static_assert(std::is_same<decltype(&CDlgNpcEquip::Show), BOOL (CDlgNpcEquip::*)()>::value, "");
static_assert(CDlgNpcEquip::IDD == 258, "");
static_assert(IDC_NPCEQUIP_CLOSE == 1384 && IDC_IMG_MOUNT == 1450 && IDC_IMG_WEAPON == 1565 && IDC_IMG_MANTLE == 1564 && IDC_IMG_SHOE == 1449
	&& IDC_IMG_NECK == 1470 && IDC_IMG_HEAD == 1438 && IDC_IMG_GEAR == 1471 && IDC_IMG_BODY == 1472, "");
static_assert(ITEMPOSITION_HELMET == 1 && ITEMPOSITION_NECKLACE == 2 && ITEMPOSITION_ARMOR == 3 && ITEMPOSITION_WEAPONR == 4
	&& ITEMPOSITION_TREASURE == 7 && ITEMPOSITION_SHOES == 8 && ITEMPOSITION_MOUNT == 9, "");
static_assert(NPCITEM_IMAGE == 6 && BG_IMAGE == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNpcEquipProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNpcEquip, m_btTurn), BYTE)
        MK_NEXT(offsetof(CDlgNpcEquip, m_nRotate), int)
        MK_NEXT(offsetof(CDlgNpcEquip, m_nMouseMovePosition), int)
        MK_NEXT(offsetof(CDlgNpcEquip, m_idDummyTemplate), OBJID)
        MK_NEXT(offsetof(CDlgNpcEquip, m_strNobleTip), std::string)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnAddContact), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnPowerAna), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_StaSharePotency), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnGodBless), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_StaFactionTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcEquip, m_StaFaction), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcEquip, m_StaPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgNoble), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ChkPet), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgVr), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcEquip, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgMount), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgWeapon), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgMantle), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgShoe), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgNeck), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgHead), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgGear), CMyImage)
        MK_NEXT(offsetof(CDlgNpcEquip, m_ImgBody), CMyImage)
        Assert::IsTrue(sizeof(CDlgNpcEquip) == RoundUp(o, __alignof(CDlgNpcEquip)));
    }
};

TEST_CLASS(ClientDlgNpcEquipHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNpcEquipProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNpcEquip, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNpcEquip, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
