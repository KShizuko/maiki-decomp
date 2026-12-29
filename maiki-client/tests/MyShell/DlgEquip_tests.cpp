#include "stdafx.h"
#include "MyShell.h"
#include "DlgEquip.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEquip>::value, "");
static_assert(std::is_polymorphic<CDlgEquip>::value, "");
static_assert(IDD_DIALOG_EQUIP == 279, "");
static_assert(IDC_IMG_MOUNT == 1450 && IDC_IMG_WEAPON == 1565 && IDC_IMG_SHOE == 1449 && IDC_IMG_NECK == 1470 && IDC_IMG_HEAD == 1438
	&& IDC_IMG_GEAR == 1471 && IDC_IMG_BODY == 1472, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEquipProbe
{
    static int Idd() { return CDlgEquip::IDD; }
    static size_t SelPosition() { return offsetof(CDlgEquip, m_nSelPosition); }
    static size_t ImgEquip() { return offsetof(CDlgEquip, m_pImgEquip); }
    static size_t NumPos() { return offsetof(CDlgEquip, m_nNumPos); }
    static size_t Rotate() { return offsetof(CDlgEquip, m_nRotate); }
    static size_t Turn() { return offsetof(CDlgEquip, m_btTurn); }
    static size_t PickUpItemID() { return offsetof(CDlgEquip, m_nPickUpItemID); }
    static size_t NoteAmount() { return offsetof(CDlgEquip, m_nNoteAmount); }
    static size_t PickUpMousePnt() { return offsetof(CDlgEquip, m_PickUpMousePnt); }
    static size_t PickUpItemPosition() { return offsetof(CDlgEquip, m_nPickUpItemPosition); }
    static size_t MouseMovePosition() { return offsetof(CDlgEquip, m_nMouseMovePosition); }
    static size_t BtnSecret() { return offsetof(CDlgEquip, m_BtnSecret); }
    static size_t StaNote() { return offsetof(CDlgEquip, m_StaNote); }
    static size_t ImgNote() { return offsetof(CDlgEquip, m_ImgNote); }
    static size_t ImgNoteWeapon() { return offsetof(CDlgEquip, m_ImgNoteWeapon); }
    static size_t ImgNoteShoe() { return offsetof(CDlgEquip, m_ImgNoteShoe); }
    static size_t ImgNoteNeck() { return offsetof(CDlgEquip, m_ImgNoteNeck); }
    static size_t ImgNoteHead() { return offsetof(CDlgEquip, m_ImgNoteHead); }
    static size_t ImgNoteGear() { return offsetof(CDlgEquip, m_ImgNoteGear); }
    static size_t ImgNoteBody() { return offsetof(CDlgEquip, m_ImgNoteBody); }
    static size_t BtnRight() { return offsetof(CDlgEquip, m_BtnRight); }
    static size_t BtnLeft() { return offsetof(CDlgEquip, m_BtnLeft); }
    static size_t ImgVr() { return offsetof(CDlgEquip, m_ImgVr); }
    static size_t ImgMount() { return offsetof(CDlgEquip, m_ImgMount); }
    static size_t ImgWeapon() { return offsetof(CDlgEquip, m_ImgWeapon); }
    static size_t ImgMantle() { return offsetof(CDlgEquip, m_ImgMantle); }
    static size_t ImgShoe() { return offsetof(CDlgEquip, m_ImgShoe); }
    static size_t ImgNeck() { return offsetof(CDlgEquip, m_ImgNeck); }
    static size_t ImgHead() { return offsetof(CDlgEquip, m_ImgHead); }
    static size_t ImgGear() { return offsetof(CDlgEquip, m_ImgGear); }
    static size_t ImgBody() { return offsetof(CDlgEquip, m_ImgBody); }
};

TEST_CLASS(ClientDlgEquipHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgEquipProbe::Idd() == 279);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgEquip, m_iShowMode), int)
        MK_NEXT(DlgEquipProbe::SelPosition(), int)
        MK_NEXT(DlgEquipProbe::ImgEquip(), CMyImage*[8])
        MK_NEXT(DlgEquipProbe::NumPos(), int[4])
        MK_NEXT(DlgEquipProbe::Rotate(), int)
        MK_NEXT(DlgEquipProbe::Turn(), BYTE)
        MK_NEXT(DlgEquipProbe::PickUpItemID(), int)
        MK_NEXT(DlgEquipProbe::NoteAmount(), int)
        MK_NEXT(DlgEquipProbe::PickUpMousePnt(), CPoint)
        MK_NEXT(DlgEquipProbe::PickUpItemPosition(), int)
        MK_NEXT(DlgEquipProbe::MouseMovePosition(), int)
        MK_NEXT(DlgEquipProbe::BtnSecret(), CMyButton)
        MK_NEXT(DlgEquipProbe::StaNote(), CMyStatic)
        MK_NEXT(DlgEquipProbe::ImgNote(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteWeapon(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteShoe(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteNeck(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteHead(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteGear(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNoteBody(), CMyImage)
        MK_NEXT(DlgEquipProbe::BtnRight(), CMyButton)
        MK_NEXT(DlgEquipProbe::BtnLeft(), CMyButton)
        MK_NEXT(DlgEquipProbe::ImgVr(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgMount(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgWeapon(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgMantle(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgShoe(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgNeck(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgHead(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgGear(), CMyImage)
        MK_NEXT(DlgEquipProbe::ImgBody(), CMyImage)
        Assert::IsTrue(sizeof(CDlgEquip) == RoundUp(o, __alignof(CDlgEquip)));
    }
};
